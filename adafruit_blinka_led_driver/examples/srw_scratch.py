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

DISPLAY_WIDTH = 64
DISPLAY_HEIGHT = 32
DISPLAY_NUM_ADDR_LINE = 4
STANDINGS = "https://api-web.nhle.com/v1/standings/now"
LOGO = "https://assets.nhle.com/logos/nhl/svg/MIN_light.svg"
WEEK_SCHEDULE_MN_WILD = "https://api-web.nhle.com/v1/club-schedule/MIN/week/now"
ICON_PIXEL_HEIGHT = 40 # 40
BASE = "https://api-web.nhle.com/v1"
TEAM_ABBR = "CHI" #"ANA" #"MIN" #"OTT"
LOGO_Y_PLACEMENT = (DISPLAY_HEIGHT - ICON_PIXEL_HEIGHT) // 2

geometry = piomatter.Geometry(width=DISPLAY_WIDTH, height=DISPLAY_HEIGHT, 
                              n_addr_lines=DISPLAY_NUM_ADDR_LINE,
                              rotation=piomatter.Orientation.Normal)

canvas = Image.new('RGB', (DISPLAY_WIDTH, DISPLAY_HEIGHT), (0, 0, 0))
draw = ImageDraw.Draw(canvas)
framebuffer = np.asarray(canvas) + 0  # Make a mutable copy
matrix = piomatter.PioMatter(colorspace=piomatter.Colorspace.RGB888Packed,
                             pinout=piomatter.Pinout.AdafruitMatrixBonnet,
                             framebuffer=framebuffer,
                             geometry=geometry)

print("PYTHON:", sys.executable)
print("PREFIX:", sys.prefix)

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

def get_json(url: str) -> dict:
    r = requests.get(url, timeout=10)
    r.raise_for_status()
    return r.json()


def find_wild_game_in_scoreboard(score_json: dict) -> dict | None:
    games = score_json.get("games")
    if games is None:
        print("no games")
        return None
    for g in games:
        home = (g.get("homeTeam") or {}).get("abbrev")
        away = (g.get("awayTeam") or {}).get("abbrev")
        if home == TEAM_ABBR or away == TEAM_ABBR:
            return g
    return None


def pick_next_future_game(schedule_json: dict) -> dict | None:
    games = schedule_json.get("games", [])
    now = datetime.now(timezone.utc)

    future = []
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
    return future[0][1] if future else None


def parse_live_from_pbp(pbp): # play-by-play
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
    return {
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

def parse_utc_iso(ts: str) -> datetime:
    if ts.endswith("Z"):
        ts = ts[:-1] + "+00:00"
    return datetime.fromisoformat(ts.astimezone(timezone.utc))

def seconds_until_game(start_time_utc_iso: str) -> int:
    start_dt = parse_utc_iso(start_time_utc_iso)
    now = datetime.now(timezone.utc)
    return int((start_dt - now).total_seconds())

def get_display_state():
    score = get_json("https://api-web.nhle.com/v1/score/now")
    game_today = find_wild_game_in_scoreboard(score)

    if game_today:
        state = game_today.get("gameState") or game_today.get("gameScheduleState") or ""
        state = str(state).upper()
        print("state:" , state)
        game_id = game_today.get("id")

        if state and "LIVE" == state and game_id:
            # pbp = get_json(f"{BASE}/gamecenter/{game_id}/play-by-play")
            # return (Display_state.DISPLAY_STATE_GAME_LIVE, parse_live_from_pbp(pbp))
            return (Display_state.DISPLAY_STATE_GAME_LIVE, game_today)
        elif state and "PRE" == state and game_id:
            # if seconds_until_game <= 60*30:
            #     return (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES, game_today)
            return (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES, game_today)
        elif state and "FUT" == state and game_id:
            return (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY, game_today)
        elif state and "OVER" == state and game_id:
            return (Display_state.DISPLAY_STATE_GAME_LIVE_OVERTIME, game_today)
        
    sched = get_json("https://api-web.nhle.com/v1/club-schedule/" + TEAM_ABBR + "/week/now")
    nxt = pick_next_future_game(sched)

    if not nxt:
        sched = get_json("https://api-web.nhle.com/v1/club-schedule/" + TEAM_ABBR + "/week/now")
        sched = get_json("https://api-web.nhle.com/v1/club-schedule-season/" +  + TEAM_ABBR + "/now")
        nxt = pick_next_future_game(sched)
    return (Display_state.DISPLAY_STATE_UPCOMING_GAME_FUTURE, nxt)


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

    tz_abbr = local_dt.tzname()

    month = local_dt.strftime("%b")
    dow = local_dt.strftime("%a")
    day = local_dt.day
    hour12 = local_dt.strftime("%I").lstrip("0") or "12"
    minute = local_dt.strftime("%M")
    ampm = local_dt.strftime("%p")
    year = local_dt.year
    
    return f"{dow} {month} {day}, {year} {hour12}:{minute} {ampm} {tz_abbr}"

def svg_to_rgba(svg_url, size_px):
    svg = requests.get(svg_url, timeout=10).content
    png = subprocess.run(
        ["rsvg-convert", "-w", str(size_px), "-h", str(size_px)],
        input=svg, stdout=subprocess.PIPE, check=True
    ).stdout
    return Image.open(io.BytesIO(png)).convert("RGBA")






g_display_state = Display_state.DISPLAY_STATE_CLEAR
gb_display_state_goal_play = True

JSON_GOAL_FILE = "/home/spud/rpi5-sport/json/rpi_soundbar_json.json"
def scratch():
    global matrix
    global g_display_state
    global framebuffer
    b_display_state_goal_first_pass = True
    # goal_gif = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/goal_light_animation.gif")
    # mode, payload = get_display_state()
    # g_display_state, payload = get_display_state()
    # print(payload)
    font = ImageFont.truetype(
                "/usr/share/fonts/truetype/terminus/TerminusTTF-4.46.0.ttf",
                12
            )
    while (True):
        # check the json to see if a goal was scored!!!
        try:
            with open(JSON_GOAL_FILE, "r") as f:
                data = json.load(f)
        except FileNotFoundError:
            return False

        framebuffer[:] = 0
        img = Image.new("RGB", (DISPLAY_WIDTH, DISPLAY_HEIGHT), (0, 0, 0))
        draw = ImageDraw.Draw(img)

        g_display_state, payload = get_display_state()
        
        away_team = payload.get("awayTeam", {})
        home_team = payload.get("homeTeam", {})
        away_logo = away_team.get("logo")
        home_logo = home_team.get("logo")

        away_logo = svg_to_rgba(away_logo, ICON_PIXEL_HEIGHT)
        home_logo = svg_to_rgba(home_logo, ICON_PIXEL_HEIGHT)
        
        away_logo_width, away_logo_height = away_logo.size
        away_logo_width_third = away_logo_width // 3
        away_cropped = away_logo.crop((away_logo_width_third, 0, away_logo_width, away_logo_height))

        home_logo_width, home_logo_height = home_logo.size
        home_logo_width_third = home_logo_width // 3
        home_cropped = home_logo.crop((0, 0, home_logo_width - home_logo_width_third, home_logo_height))

        y = (DISPLAY_HEIGHT - ICON_PIXEL_HEIGHT) // 2

        if data.get("goal_scored"):
            g_display_state = Display_state.DISPLAY_STATE_GOAL

        # Goal scored!  Highester priority play this! 
        if (Display_state.DISPLAY_STATE_GOAL == g_display_state):
            while data.get("goal_scored"):
                for frame in ImageSequence.Iterator(goal_gif):
                    try:
                        with open(JSON_GOAL_FILE, "r") as f:
                            data = json.load(f)
                    except FileNotFoundError:
                        return False
    
                    delay_ms = frame.info.get("duration", 60)
                    delay_s = max(delay_ms / 1000.0, 0.01)
                    fr = frame.convert("RGB")
                    fr = fr.resize((DISPLAY_WIDTH, DISPLAY_HEIGHT), Image.Resampling.NEAREST)
                    framebuffer[:] = np.asarray(fr)
                    matrix.show()
                    time.sleep(0.05)
            framebuffer[:] = 0
            matrix.show()

        elif (Display_state.DISPLAY_STATE_UPCOMING_GAME_FUTURE == g_display_state):
            img.paste(away_cropped, (0, LOGO_Y_PLACEMENT), away_cropped)
            img.paste(home_cropped, (DISPLAY_WIDTH - home_logo_width, LOGO_Y_PLACEMENT), home_cropped)
            
            local_dt = utc_to_cst_display_safe(payload)
            month = local_dt.strftime("%m")
            day = local_dt.day
            hour12 = local_dt.strftime("%I").lstrip("0") or "12"
            minute = local_dt.strftime("%M")

            month_date = month + "/" + str(day)
            hour_min = hour12 + ":" + minute
            
            draw_text_centered(draw, -2, month_date, font, DISPLAY_WIDTH)
            draw_text_centered(draw, 10, "@", font, DISPLAY_WIDTH)
            draw_text_centered(draw, 22, hour_min, font, DISPLAY_WIDTH)
            framebuffer[:] = np.asarray(img)
            matrix.show()

        elif (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY == g_display_state):
            img.paste(away_cropped, (0, LOGO_Y_PLACEMENT), away_cropped)
            img.paste(home_cropped, (DISPLAY_WIDTH - home_logo_width, LOGO_Y_PLACEMENT), home_cropped)
            
            local_dt = utc_to_cst_display_safe(payload)
            hour12 = local_dt.strftime("%I").lstrip("0") or "12"
            minute = local_dt.strftime("%M")

            hour_min = hour12 + ":" + minute
            
            draw_text_centered(draw, -2, "Today", font, DISPLAY_WIDTH)
            draw_text_centered(draw, 10, "@", font, DISPLAY_WIDTH)
            draw_text_centered(draw, 22, hour_min, font, DISPLAY_WIDTH)
            
            framebuffer[:] = np.asarray(img)
            matrix.show()
            
        elif (Display_state.DISPLAY_STATE_UPCOMING_GAME_TODAY_WITHIN_30_MINUTES == g_display_state):
            print("within 30 minutes!")
            img.paste(away_cropped, (0, LOGO_Y_PLACEMENT), away_cropped)
            img.paste(home_cropped, (DISPLAY_WIDTH - (away_logo_width - away_logo_width_third), LOGO_Y_PLACEMENT), home_cropped)
            
            # draw_text_centered(draw, -2, "Today", font, DISPLAY_WIDTH)
            draw_text_centered(draw, 10, "29:20", font, DISPLAY_WIDTH)
            # draw_text_centered(draw, 22, hour_min, font, DISPLAY_WIDTH)

            framebuffer[:] = np.asarray(img)
            matrix.show()

        elif (Display_state.DISPLAY_STATE_GAME_LIVE == g_display_state):
            print("live")
            game_id = payload.get("id")
            pbp = get_json(f"{BASE}/gamecenter/{game_id}/play-by-play")
            pbp_parsed = parse_live_from_pbp(pbp)

            img.paste(away_cropped, (0, LOGO_Y_PLACEMENT), away_cropped)
            img.paste(home_cropped, (DISPLAY_WIDTH - (away_logo_width - away_logo_width_third), LOGO_Y_PLACEMENT), home_cropped)
            
            draw_text_centered(draw, -2, str(pbp_parsed.get("period_num", {})), font, DISPLAY_WIDTH)
            draw_text_centered(draw, 10, str(pbp_parsed.get("away_score", {})) + "-" + str(pbp_parsed.get("home_score", {})), font, DISPLAY_WIDTH)
            draw_text_centered(draw, 22, pbp_parsed.get("time_left", {}), font, DISPLAY_WIDTH)

            framebuffer[:] = np.asarray(img)
            matrix.show()

        elif (Display_state.DISPLAY_STATE_RESULTS == g_display_state):
            continue

        




        time.sleep(0.5) # master loop delay
            # stay in this state until flag clear... 



    # STATE 1 - upcoming game... Display the time and the two team logos. 
    #       For games on the same day... display time. 
    #       For games a day away... display the date.

    # STATE 2 - game within 30 minutes.... Maybe display a countdown timer?
    
    # STATE 3 - game live... Display logos, period, time left in period, score (use logo for score)

    # STATE 4 - display the result of the game through end of day. The upcoming game on same day should take precedence!

    # STATE 5 - goal scored, separate flag should indicate the goal scored.  This should be the first thing checked!!


    # img = Image.fromarray(framebuffer, mode="RGB")
    # draw = ImageDraw.Draw(img)

    # mode, payload = get_display_state()

    # if not payload:
    #     return

    







        









    # out = Image.new("RGB", (DISPLAY_WIDTH, DISPLAY_HEIGHT), (0, 0, 0))



    # draw = ImageDraw.Draw(out)

    # logo = make_high_contrast_logo("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/minnesota-wild-seeklogo.png", (30, 18))
    # # img = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/minnesota-wild-seeklogo.png").convert("RGB")
    # # img = img.resize((32, 20), Image.Resampling.LANCZOS)
    # out.paste(logo, (30,18))
    
    
    # img.thumbnail((DISPLAY_WIDTH, DISPLAY_HEIGHT), Image.Resampling.LANCZOS)
    # x = -30 #(DISPLAY_WIDTH - img.size[0]) // 2
    # y = (DISPLAY_HEIGHT - img.size[1]) // 2
    # out.paste(img, (-20, 0))

    # framebuffer[:] = np.asarray(out)
    # matrix.show()





    # draw.rectangle((2, 2, 10, 10), fill=0x008800)
    # draw.circle((18, 6), 4, fill=0x880000)
    # draw.polygon([(28, 2), (32, 10), (24,10)], fill = 0x000088)
    # framebuffer[:] = np.asarray(canvas)
    # matrix.show()

if __name__ == "__main__":
    scratch()
    # input("Press to exit")
