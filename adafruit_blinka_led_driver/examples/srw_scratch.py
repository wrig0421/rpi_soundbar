#!/usr/bin/python3
# SPDX-FileCopyrightText: 2025 Tim Cocks for Adafruit Industries
#
# SPDX-License-Identifier: MIT
"""
Display a spiral around the display drawn with a rainbow color.

Run like this:

$ python rainbow_spiral.py

"""
from enum import Enum
from PIL import Image
from io import BytesIO
import requests
import io, subprocess
import time
import numpy as np
import cairosvg
from PIL import Image, ImageDraw, ImageFont
from datetime import datetime, timezone
from zoneinfo import ZoneInfo
import io
import json
import os
import requests
import sys
import adafruit_blinka_raspberry_pi5_piomatter as piomatter
from PIL import Image, ImageDraw, ImageFont, ImageEnhance, ImageSequence

# Display information
DISPLAY_WIDTH = 128 #128 #64
DISPLAY_HEIGHT = 64 #64
DISPLAY_NUM_ADDR_LINE = 5 #4
STANDINGS = "https://api-web.nhle.com/v1/standings/now"
LOGO = "https://assets.nhle.com/logos/nhl/svg/FLA_light.svg"
WEEK_SCHEDULE_MN_WILD = "https://api-web.nhle.com/v1/club-schedule/FLA/week/now"
# LOGO = "https://assets.nhle.com/logos/nhl/svg/MIN_light.svg"
# WEEK_SCHEDULE_MN_WILD = "https://api-web.nhle.com/v1/club-schedule/MIN/week/now"
ICON_PIXEL_HEIGHT = 60 # 40
BASE = "https://api-web.nhle.com/v1"
TEAM_ABBR = "MIN" #"ANA" #"MIN" #"OTT"
LOGO_Y_PLACEMENT = (DISPLAY_HEIGHT - ICON_PIXEL_HEIGHT) // 2
FONT_SPACE = 18

geometry = piomatter.Geometry(width=DISPLAY_WIDTH, height=DISPLAY_HEIGHT, 
                              n_addr_lines=DISPLAY_NUM_ADDR_LINE,
                              n_planes=6,rotation=piomatter.Orientation.Normal,
                              )

canvas = Image.new('RGB', (DISPLAY_WIDTH, DISPLAY_HEIGHT), (0, 0, 0))
draw = ImageDraw.Draw(canvas)
framebuffer = np.asarray(canvas) + 0  # Make a mutable copy
matrix = piomatter.PioMatter(colorspace=piomatter.Colorspace.RGB888Packed,
                             pinout=piomatter.Pinout.AdafruitMatrixBonnet,
                             framebuffer=framebuffer,
                             geometry=geometry)


class Display_state(Enum):
    DISPLAY_STATE_UPCOMING_GAME_FUTURE = 0
    DISPLAY_STATE_UPCOMING_GAME_TODAY = 1
    DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES = 2
    DISPLAY_STATE_GAME_LIVE = 3
    DISPLAY_STATE_GOAL = 4
    DISPLAY_STATE_RESULTS = 5
    DISPLAY_STATE_CLEAR = 6
    DISPLAY_STATE_GAME_LIVE_OVERTIME = 7
    DISPLAY_STATE_GAME_LIVE_INTERMISSION = 8
    DISPLAY_STATE_INVALID = 9

g_url_poll_intervals = {
    Display_state.DISPLAY_STATE_UPCOMING_GAME_FUTURE: 60,
    Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY: 30,
    Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES: 6,
    Display_state.DISPLAY_STATE_GAME_LIVE: 20,
    Display_state.DISPLAY_STATE_GOAL: 6,
    Display_state.DISPLAY_STATE_RESULTS: 6,
    Display_state.DISPLAY_STATE_CLEAR: 6,
    Display_state.DISPLAY_STATE_GAME_LIVE_OVERTIME: 6,
    Display_state.DISPLAY_STATE_GAME_LIVE_INTERMISSION: 6,
    Display_state.DISPLAY_STATE_INVALID: 6
}


def get_json(url: str) -> dict | None:
    ret_val = None
    if url != "":
        try:
            r = requests.get(url, timeout=10)
            r.raise_for_status()
            ret_val = r.json()
        except Exception as e:
            print(f"error on get_json: {e}")
    return ret_val

def find_wild_game_in_scoreboard(score_json: dict) -> dict | None:
    ret_val = None
    if None is not score_json:
        try:
            games = score_json.get("games")
            if games is not None:
                for g in games:
                    home = (g.get("homeTeam") or {}).get("abbrev")
                    away = (g.get("awayTeam") or {}).get("abbrev")
                    if home == TEAM_ABBR or away == TEAM_ABBR:
                        ret_val = g
        except Exception as e:
            print(f"error on find_wild_game_in_scoreboard: {e}")
    return ret_val


def pick_next_future_game(schedule_json: dict) -> dict | None:
    ret_val = None
    if None is not schedule_json:
        try:
            games = schedule_json.get("games", [])
            now = datetime.now(timezone.utc)
            future = []
            if None is not games:
                for g in games:
                    t = g.get("startTimeUTC") or g.get("gameDate")
                    if not t:
                        continue
                    try:
                        dt = datetime.fromisoformat(t.replace("Z", "+00.00"))
                    except ValueError:
                        continue
                    if dt > now:
                        future.append((dt, g))
            future.sort(key=lambda x: x[0])
            ret_val = future[0][1]
        except Exception as e:
            print(f"error on pick_next_future_game: {e}")
    return ret_val

def parse_live_from_pbp(pbp): # play-by-play
    ret_val = None
    if pbp is not None:
        away = pbp.get("awayTeam", {}) or {}
        home = pbp.get("homeTeam", {}) or {}

        away_abbrev = away.get("abbrev", "AWY")
        home_abbrev = home.get("abbrev", "HME")
        away_logo = away.get("logo")
        home_logo = home.get("logo")
        away_score = away.get("score", away.get("goals", 0))
        home_score = home.get("score", home.get("goals", 0))
        clock = pbp.get("clock", {}) or {}

        time_left = (
            clock.get("timeRemaining")
            or clock.get("timeRemainingFormatted")
            or clock.get("remainingTime")
            or "-:-"
        )
        running = bool(clock.get("running", True))

        pd = pbp.get("periodDescriptor", {}) or {}
        period_num = pd.get("number")
        period_type = (pd.get("periodType") or "").upper()
    
        if period_type in ("OT", "SO"):
            period_label = period_type
        elif period_num is not None:
            period_label = f"P{period_num}"
        else:
            period_label = "P?"
        
        line1 = f"{away_abbrev} {away_score} - {home_score} {home_abbrev}"
        line2 = f"{period_label} {time_left}"
        refresh_s = 1 if running else 10
        ret_val = {
            "mode": "LIVE_GAME",
            "away_logo": away_logo,
            "home_logo": home_logo,
            "away_score": away_score,
            "home_score": home_score,
            "period_label": period_label,
            "period_num": period_num,
            "period_type": period_type,
            "time_left": time_left,

            "line1": line1,
            "line2": line2,
            "refresh_s": refresh_s,
            "running": running,
        }
    return ret_val

def parse_utc_iso(ts: str) -> datetime:
    if ts.endswith("Z"):
        ts = ts[:-1] + "+00:00"
    return datetime.fromisoformat(ts.astimezone(timezone.utc))

def seconds_until_game(start_time_utc_iso: str) -> int:
    start_dt = parse_utc_iso(start_time_utc_iso)
    now = datetime.now(timezone.utc)
    return int((start_dt - now).total_seconds())

def get_display_state():
    try:
        score = get_json("https://api-web.nhle.com/v1/score/now")
        if score is not None:
            game_today = find_wild_game_in_scoreboard(score)
            if game_today:
                state = game_today.get("gameState") or game_today.get("gameScheduleState") or ""
                state = str(state).upper()
                print("state:" , state)
                game_id = game_today.get("id")
                if state and (("LIVE" == state) or ("CRIT" == state)) and game_id:
                    return (Display_state.DISPLAY_STATE_GAME_LIVE, game_today)
                elif state and "PRE" == state and game_id:
                    return (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES, game_today)
                elif state and "FUT" == state and game_id:
                    return (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY, game_today)
                elif state and "OVER" == state and game_id:
                    return (Display_state.DISPLAY_STATE_GAME_LIVE_OVERTIME, game_today)
        sched = get_json("https://api-web.nhle.com/v1/club-schedule/" + TEAM_ABBR + "/week/now")
        nxt = pick_next_future_game(sched)
        if not nxt:
            sched = get_json("https://api-web.nhle.com/v1/club-schedule/" + TEAM_ABBR + "/week/now")
            sched = get_json("https://api-web.nhle.com/v1/club-schedule-season/" + TEAM_ABBR + "/now")
            nxt = pick_next_future_game(sched)
        return (Display_state.DISPLAY_STATE_UPCOMING_GAME_FUTURE, nxt)
    except Exception as e:
        print(f"error on get_display_state: {e}")
        return (Display_state.DISPLAY_STATE_INVALID, None)

def draw_text_centered(draw, y, text, font, screen_width, fill=(255, 255, 255)):
    text_width = draw.textlength(text, font=font)
    x = int((screen_width - text_width) // 2)
    draw.text((x, y), text, font=font, fill=fill)

def parse_utc_iso(ts: str) -> datetime:
    if ts.endswith("Z"):
        ts = ts[:-1] + "+00:00"
    return datetime.fromisoformat(ts).astimezone(timezone.utc)

def seconds_until(start_time_utc_iso: str) -> int:
    start_dt = parse_utc_iso(start_time_utc_iso)
    now = datetime.now(timezone.utc)
    return int((start_dt - now).total_seconds())


def utc_to_cst_display_safe(game: dict):
    utc_str = game.get("startTimeUTC") or game.get("gameDate")
    if not utc_str:
        raise KeyError("Game dict missing startTimeUTC/gameDate")
    utc_dt = datetime.fromisoformat(utc_str.replace("Z", "+00:00"))
    local_dt = utc_dt.astimezone(ZoneInfo("America/Chicago"))
    return local_dt

def svg_to_rgba(svg_url, size_px):
    svg = requests.get(svg_url, timeout=10).content
    png = subprocess.run(
        ["rsvg-convert", "-w", str(size_px), "-h", str(size_px)],
        input=svg, stdout=subprocess.PIPE, check=True
    ).stdout
    return Image.open(io.BytesIO(png)).convert("RGBA")


def prepare_logo(img, target_height = 80):
    img = img.convert("RGBA")
    bbox = img.getbbox()
    if bbox:
        img = img.crop(bbox)

    new_width = round(img.width * target_height / img.height)
    return new_width

g_display_state = Display_state.DISPLAY_STATE_CLEAR
g_loop_count = 0
JSON_GOAL_FILE = "/home/spud/rpi5-sport/json/rpi_soundbar_json.json"
def scratch():
    global matrix
    global g_display_state
    global current_display_state
    global framebuffer
    global g_loop_count
    b_display_state_goal_first_pass = True
    # goal_gif = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/goal_light_animation.gif")
    # goal_gif = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/minnesota wild mullet GIF by Nordy Wild.gif")
    # goal_gif = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/Excited Ice Hockey GIF by NHL.gif")
    goal_gifs = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
    
    font = ImageFont.truetype(
                "/usr/share/fonts/bold_/BebasNeue-Regular.ttf",
                FONT_SPACE
            )
    current_display_state = Display_state.DISPLAY_STATE_INVALID
    state_change = False
    siren_light_just_ran = False
    force_display_update = False
    framebuffer[:] = 0
    matrix.show()
    while (True):
        # check the json to see if a goal was scored!!!
        try:
            with open(JSON_GOAL_FILE, "r") as f:
                data = json.load(f)
            f.close()
        except FileNotFoundError:
            return False
        
        while data.get("goal_scored"):
            for item in goal_gifs:
                goal_gif_string = "/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/goal_" + str(item) +".gif"
                goal_gif = Image.open(goal_gif_string)
                for frame in ImageSequence.Iterator(goal_gif):
                    try:
                        with open(JSON_GOAL_FILE, "r") as f:
                            data = json.load(f)
                        f.close()
                    except FileNotFoundError:
                        return False
                    if not data.get("goal_scored"):
                        break
                    delay_ms = frame.info.get("duration", 60)
                    delay_s = max(delay_ms / 1000.0, 0.01)
                    fr = frame.convert("RGB")
                    fr = fr.resize((DISPLAY_WIDTH, DISPLAY_HEIGHT), Image.Resampling.NEAREST)
                    framebuffer[:] = np.asarray(fr)
                    matrix.show()
                    time.sleep(0.03)
                    siren_light_just_ran = True

        framebuffer[:] = 0
        img = Image.new("RGB", (DISPLAY_WIDTH, DISPLAY_HEIGHT), (0, 0, 0))
        draw = ImageDraw.Draw(img)
        if (g_loop_count == 0) or ((g_loop_count % g_url_poll_intervals[current_display_state]) == 0):
            g_display_state, payload = get_display_state()
            print(g_display_state)
        if siren_light_just_ran:
            siren_light_just_ran = False
            force_state_update = True
        if (g_display_state != current_display_state) and \
            ((g_display_state != None)):
            state_change = True

            current_display_state = g_display_state
            print(current_display_state)
            if (None is not payload):
                away_team = payload.get("awayTeam", {})
                home_team = payload.get("homeTeam", {})

                away_logo = payload.get("awayTeam").get("logo")
                home_logo = payload.get("homeTeam").get("logo")

                svg_away = requests.get(away_logo).content
                png_away = cairosvg.svg2png(bytestring=svg_away)
                image_away = Image.open(BytesIO(png_away))
                image_away_reduction = image_away.height / ICON_PIXEL_HEIGHT
                image_away_width_reduction = image_away.width / image_away_reduction
                image_away = image_away.resize((int(image_away_width_reduction), ICON_PIXEL_HEIGHT), Image.Resampling.BOX)
                image_away = image_away.crop([image_away_width_reduction - ICON_PIXEL_HEIGHT, 0, image_away_width_reduction, ICON_PIXEL_HEIGHT])

                svg_home = requests.get(home_logo).content
                png_home = cairosvg.svg2png(bytestring=svg_home)
                image_home = Image.open(BytesIO(png_home))
                image_home_reduction = image_home.height / ICON_PIXEL_HEIGHT
                image_home_width_reduction = image_home.width / image_home_reduction
                image_home = image_home.resize((int(image_home_width_reduction), ICON_PIXEL_HEIGHT), Image.Resampling.BOX)
                image_home = image_home.crop([0, 0, image_home_width_reduction - (image_home_width_reduction - ICON_PIXEL_HEIGHT), ICON_PIXEL_HEIGHT])

                if data.get("goal_scored"):
                    g_display_state = Display_state.DISPLAY_STATE_GOAL
        else:
            state_change = False

        if ((Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY == g_display_state) or \
             (Display_state.DISPLAY_STATE_UPCOMING_GAME_FUTURE == g_display_state)):
            if (state_change and (None is not payload)):
                img.paste(image_home, (DISPLAY_WIDTH - image_home.width, 0))
                img.paste(image_away, (0, 0))
                local_dt = utc_to_cst_display_safe(payload)
                month = local_dt.strftime("%m")
                day = local_dt.day
                hour12 = local_dt.strftime("%I").lstrip("0") or "12"
                minute = local_dt.strftime("%M")

                month_date = month + "/" + str(day)
                hour_min = hour12 + ":" + minute
                
                draw_text_centered(draw, 0, str(month_date), font, DISPLAY_WIDTH, (255, 0, 0))
                draw_text_centered(draw, 22, "@", font, DISPLAY_WIDTH)
                draw_text_centered(draw, 44, str(hour_min), font, DISPLAY_WIDTH, (0, 0, 255))

                framebuffer[:] = np.asarray(img)
                matrix.show()
            
        elif (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES == g_display_state):
            if (None is not payload):
                img.paste(image_home, (DISPLAY_WIDTH - image_home.width, 0))
                img.paste(image_away, (0, 0))

                start = datetime.fromisoformat(payload.get("startTimeUTC").replace("Z", "+00:00"))
                now = datetime.now(timezone.utc)
                remaining = max(0, int((start - now).total_seconds()))
                minutes, seconds = divmod(remaining, 60)
                countdown = str(minutes) + ":" + str(seconds)
                draw_text_centered(draw, 0, "Starting in...", font, DISPLAY_WIDTH, (255, 0, 0))
                draw_text_centered(draw, 44, countdown, font, DISPLAY_WIDTH, (255, 0, 0))
                framebuffer[:] = np.asarray(img)
                matrix.show()

        elif (Display_state.DISPLAY_STATE_GAME_LIVE == g_display_state):
            game_id = payload.get("id")
            pbp = get_json(f"{BASE}/gamecenter/{game_id}/play-by-play")
            if ((None is not pbp) and (None is not payload)):
                pbp_parsed = parse_live_from_pbp(pbp)
                img.paste(image_home, (DISPLAY_WIDTH - image_home.width, 0))
                img.paste(image_away, (0, 0))
                if (payload.get("clock", {}).get("inIntermission")):
                    draw_text_centered(draw, 0, "INT " + str(pbp_parsed.get("period_num", {})), font, DISPLAY_WIDTH)
                else:
                    draw_text_centered(draw, 0, "P" + str(pbp_parsed.get("period_num", {})), font, DISPLAY_WIDTH)
                draw_text_centered(draw, (DISPLAY_HEIGHT / 2) - (FONT_SPACE /2), str(pbp_parsed.get("away_score", {})) + "-" + str(pbp_parsed.get("home_score", {})), font, DISPLAY_WIDTH)
                draw_text_centered(draw, DISPLAY_HEIGHT - FONT_SPACE, pbp_parsed.get("time_left", {}), font, DISPLAY_WIDTH)

                framebuffer[:] = np.asarray(img)
                matrix.show()

        elif (Display_state.DISPLAY_STATE_RESULTS == g_display_state):
            continue
        g_loop_count = g_loop_count + 1
        time.sleep(1) # master loop delay
            # stay in this state until flag clear... 

if __name__ == "__main__":
    scratch()
    # input("Press to exit")
