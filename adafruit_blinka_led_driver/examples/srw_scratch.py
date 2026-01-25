#!/usr/bin/python3
# SPDX-FileCopyrightText: 2025 Tim Cocks for Adafruit Industries
#
# SPDX-License-Identifier: MIT
"""
Display a spiral around the display drawn with a rainbow color.

Run like this:

$ python rainbow_spiral.py

"""
import io, subprocess
import time
import numpy as np
import cairosvg
from PIL import Image, ImageDraw, ImageFont
from datetime import datetime, timezone
from zoneinfo import ZoneInfo
import io

import requests
STANDINGS = "https://api-web.nhle.com/v1/standings/now"
LOGO = "https://assets.nhle.com/logos/nhl/svg/MIN_light.svg"
WEEK_SCHEDULE_MN_WILD = "https://api-web.nhle.com/v1/club-schedule/MIN/week/now"
ICON = 40

import sys
print("PYTHON:", sys.executable)
print("PREFIX:", sys.prefix)
# import rainbowio
from PIL import Image, ImageDraw, ImageFont, ImageEnhance, ImageSequence

import adafruit_blinka_raspberry_pi5_piomatter as piomatter

width = 64
height = 32
pen_radius = 1

geometry = piomatter.Geometry(width=width, height=height, 
                              n_addr_lines=4,
                              rotation=piomatter.Orientation.Normal)

canvas = Image.new('RGB', (width, height), (0, 0, 0))
draw = ImageDraw.Draw(canvas)
framebuffer = np.asarray(canvas) + 0  # Make a mutable copy
matrix = piomatter.PioMatter(colorspace=piomatter.Colorspace.RGB888Packed,
                             pinout=piomatter.Pinout.AdafruitMatrixBonnet,
                             framebuffer=framebuffer,
                             geometry=geometry)

font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 10)




def blit_text(framebuffer: np.ndarray, text: str, x: int, y: int, 
              font: ImageFont.FreeTypeFont, color = (255, 255, 255),
              bg = None):
    
    tmp = Image.new("RGB", (1, 1))
    d = ImageDraw.Draw(tmp)
    bbox = d.textbbox((0, 0), text, font=font)
    w = bbox[2] - bbox[0]
    h = bbox[3] - bbox[1]

    patch = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    pd = ImageDraw.Draw(patch)
    
    if bg is not None:
        pd.rectangle((0, 0, w-1, h-1), fill=(bg[0], bg[1], bg[2], 255))
    
    pd.text((0, 0), text, font=font, fill=(color[0], color[1], color[2], 255))

    x0 = max(0, x)
    y0 = max(0, y)
    x1 = min(framebuffer.shape[1], x + w)
    y1 = min(framebuffer.shape[0], y + h)
    if x0 >= x1 or y0 >= y1:
        return

    patch = patch.crop((x0 - x, y0 - y, x1 - x, y1 - y))

    patch_np = np.asarray(patch, dtype=np.uint8)
    src_rgb = patch_np[..., :3].astype(np.float32)
    alpha = (patch_np[..., 3:4].astype(np.float32)) / 255.0
    
    dst = framebuffer[y0:y1, x0:x1, :].astype(np.float32)
    out = src_rgb * alpha + dst* (1.0 - alpha)

    framebuffer[y0:y1, x0:x1, :] = out.astype(np.uint8)


def make_high_contrast_logo(path, size):
    

    img = Image.open(path).convert("RGB")

    img = ImageEnhance.Contrast(img).enhance(2.5)
    img = ImageEnhance.Color(img).enhance(2.0)
    img = ImageEnhance.Brightness(img).enhance(1.2)

    img = img.resize(size, Image.Resampling.LANCZOS)

    img = img.quantize(colors=32).convert("RGB")

    return img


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
        if home == "MIN" or away == "MIN":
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

def get_display_state():
    score = get_json("https://api-web.nhle.com/v1/score/now")
    wild_today = find_wild_game_in_scoreboard(score)

    if wild_today:
        state = wild_today.get("gameState") or wild_today.get("gameScheduleState") or ""
        state = str(state).upper()
        print("state:" , state)

    if state and state != "FUT":
        return ("SCOREBOARD", wild_today)

    sched = get_json("https://api-web.nhle.com/v1/club-schedule/MIN/week/now")
    nxt = pick_next_future_game(sched)

    if not nxt:
        sched = get_json("https://api-web.nhle.com/v1/club-schedule/MIN/week/now")
        sched = get_json("https://api-web.nhle.com/v1/club-schedule-season/MIN/now")
        nxt = pick_next_future_game(sched)
    return ("NEXT_GAME", nxt)


def draw_text_centered(draw, y, text, font, screen_width, fill=(255, 255, 255)):
    text_width = draw.textlength(text, font=font)
    x = int((screen_width - text_width) // 2)
    draw.text((x, y), text, font=font, fill=fill)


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

# class Display_state(Enum):
#     DISPLAY_STATE_UPCOMING_GAME_FUTURE = 0

# g_display_state = 

def scratch():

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

    # away = payload.get("awayTeam", {})
    # home = payload.get("homeTeam", {})
    # away_logo = away.get("logo")
    # home_logo = home.get("logo")

    # away_logo = svg_to_rgba(away_logo, ICON)
    # home_logo = svg_to_rgba(home_logo, ICON)

    # # home logo is always on the right..

    # w, h = away_logo.size
    # third = w // 3
    # away_cropped = away_logo.crop((third, 0, w, h))

    # w, h = home_logo.size
    # third = w // 3
    # home_cropped = home_logo.crop((0, 0, w - third, h))

    # y = (height - ICON) // 2

    # img.paste(away_cropped, (0, y), away_cropped)
    # home_w, home_h = home_cropped.size

    # img.paste(home_cropped, (width - home_w, y), home_cropped)

    # local_dt = utc_to_cst_display_safe(payload)

    # month = local_dt.strftime("%b")
    # dow = local_dt.strftime("%a")
    # day = local_dt.day
    # hour12 = local_dt.strftime("%I").lstrip("0") or "12"
    # minute = local_dt.strftime("%M")
    # ampm = local_dt.strftime("%p")
    # year = local_dt.year
    # # print("Next game:", time_str)

    # time_str = hour12 + ":" + minute

    # font = ImageFont.truetype(
    #     "/usr/share/fonts/dotty/dotty.ttf",
    #     16
    # )
    # draw_text_centered(draw, 2, "Today", font, width)
    # draw_text_centered(draw, 12, "@", font, width)
    # draw_text_centered(draw, 20, time_str, font, width)

    # framebuffer[:] = np.asarray(img)

    # matrix.show()






    gif = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/goal_light_animation.gif")

    while True:
        for frame in ImageSequence.Iterator(gif):
            delay_ms = frame.info.get("duration", 60)
            delay_s = max(delay_ms / 1000.0, 0.01)

            fr = frame.convert("RGB")

            fr = fr.resize((width, height), Image.Resampling.NEAREST)

            framebuffer[:] = np.asarray(fr)
            matrix.show()
            time.sleep(0.05)









    # out = Image.new("RGB", (width, height), (0, 0, 0))



    # draw = ImageDraw.Draw(out)

    # logo = make_high_contrast_logo("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/minnesota-wild-seeklogo.png", (30, 18))
    # # img = Image.open("/home/spud/Adafruit_Blinka_Raspberry_Pi5_Piomatter/examples/minnesota-wild-seeklogo.png").convert("RGB")
    # # img = img.resize((32, 20), Image.Resampling.LANCZOS)
    # out.paste(logo, (30,18))
    
    
    # img.thumbnail((width, height), Image.Resampling.LANCZOS)
    # x = -30 #(width - img.size[0]) // 2
    # y = (height - img.size[1]) // 2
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
