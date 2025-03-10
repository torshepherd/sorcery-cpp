# /// script
# requires-python = ">=3.12"
# dependencies = [
#   "art",
#   "sshkeyboard",
#   "jinja2",
# ]
# ///

import argparse
import os
import sys
import art
import subprocess
import jinja2
from sshkeyboard import listen_keyboard, stop_listening

FONTS_I_LIKE = [
    "amcaaa01",  # fill
    "c1",  # fill
    "colossal",  # fill
    "amc3line",  # lineart
    "bell",  # lineart
    "cyberlarge",  # lineart
    "cybermedium",  # lineart
    "doubleshorts",  # lineart
    "italic",  # lineart
    "mini",  # lineart
    "santaclara",  # lineart
    "script",  # lineart
    "slscript",  # lineart
    # "shimrod",
    "smscript",  # lineart
    "stampate",  # lineart
    "stampatello",  # lineart
    "straight",  # lineart
    "swan",  # lineart
    "thin",  # lineart
    "wavy",  # lineart
    "weird",  # lineart
    "big",  # bubble
    "rounded",  # bubble
    "slant",  # bubble
    "small",  # bubble
    "smslant",  # bubble
    "soft",  # bubble
    "standard",  # bubble
    "block2",  # other
    "shadow",  # other
    "smshadow",  # other
    "sub-zero",  # other
]

SHORTLIST = FONTS_I_LIKE + [
    "bell",
    "stampate",
    "slant",
    "standard",
    "sub-zero",
    "shadow",
]

ALSO_INTERESTING = ["fancy141", "fancy62", "vaporwave"]

SUBTITLE = (
    ""
    + "main.cpp:1:1: error: static assertion failed: by Tor Shepherd\n"
    + '  1 | static_assert(false, "by Tor Shepherd");               \n'
    + "    |               ^~~~~                                    \n"
)


def ascii_art(text, font):
    return str(art.text2art(text.encode("utf-8").decode("unicode_escape"), font=font))


if __name__ == "__main__":
    argparser = argparse.ArgumentParser()
    argparser.add_argument(
        "--compiler_with_flags",
        type=str,
        default="/home/tor/llvm-customizations/build/bin/clang -fno-diagnostics-show-line-numbers -fcaret-diagnostics-max-lines=0 -Wno-c23-extensions -std=c++2c",
        help="Compiler to use for the presentation with all necessary flags",
    )
    args = argparser.parse_args()

    # Make build dir if it doesn't exist
    if not os.path.exists("build"):
        os.mkdir("build")

    # Step 1: Read slides.jinja2.md and render it to build/slides.md
    with open("slides.jinja2.md", "r") as f:
        template = jinja2.Template(f.read())
        rendered = template.render(ascii_art=ascii_art)
        with open("build/slides.md", "w") as f:
            f.write(rendered)

    global idx
    idx = 0
    print("Press esc to quit, arrow keys to move")

    def on_press(key):
        global idx
        match key:
            case "up" | "left":
                idx = (idx - 1) % len(SHORTLIST)
            case "down" | "right":
                idx = (idx + 1) % len(SHORTLIST)
            case "esc":
                stop_listening()

        command = args.compiler_with_flags.split(" ") + [
            "-c",
            "render_slide_ansi.cpp",
            '-DSLIDES_PATH="build/slides.md"',
            f"-DSLIDE_NUMBER={idx}",
            f"-DLINES={os.get_terminal_size().lines}",
            f"-DCOLUMNS={os.get_terminal_size().columns}",
        ]

        # Invoke the compilation command on the render file, buffering stderr.
        result = subprocess.run(command, capture_output=True, text=True)
        if result.stderr:
            print(result.stderr, file=sys.stderr)

    on_press("dummy")
    listen_keyboard(on_press)
