#!/usr/bin/python3
# SPDX-FileCopyrightText: 2025 Tim Cocks for Adafruit Industries
#
# SPDX-License-Identifier: MIT
"""
Display a spiral around the display drawn with a rainbow color.

Run like this:

$ python rainbow_spiral.py

"""

global g_play_goal_gif

def display_play_goal_gif():
    global g_play_goal_gif
    g_play_goal_gif = True

def display_stop_goal_gif():
    global g_play_goal_gif
    g_play_goal_gif = False

def display_read_goal_gif_state() -> bool:
    global g_play_goal_gif
    return g_play_goal_gif
