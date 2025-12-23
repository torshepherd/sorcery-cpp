# /// script
# requires-python = ">=3.12"
# dependencies = [
#
# ]
# ///

import argparse
import os
import shutil
from pathlib import Path

INVISIBLE_ASCII = 127
INVISIBLE_CHARACTER = "."


def get_terminal_size() -> os.terminal_size:
    """Get the terminal size of the user's terminal."""
    try:
        return shutil.get_terminal_size()
    except OSError:
        raise RuntimeError("Terminal size could not be determined.")


def parse_markdown(file_path: Path) -> list[str]:
    """Parse the markdown file."""
    with open(file_path, "r") as f:
        slides = f.read().split("---")
        return [slide.strip() for slide in slides if slide.strip()]


# Step 3:


def format_slide(single_slide: str) -> str:
    """Format a slide, adding a line of padding to cover the error message and convert newlines.
    The C preprocessor #error renderer doesn't render any escaped characters, so we have to replace newlines with
      (n spaces = width of the terminal - number of characters in the slide)
    to induce line-wrapping."""
    terminal_width = get_terminal_size().columns
    terminal_height = get_terminal_size().lines
    error_message_estimated_padding = terminal_width - len(
        "generated.cpp:105:2: error: #error "
    )
    front_padding = ["-" * error_message_estimated_padding]

    content = [
        line + INVISIBLE_CHARACTER * (terminal_width - len(line))
        for line in single_slide.split("\n")
    ]

    # NOTE: we subtract 1 from the terminal height because the C preprocessor error message renderer adds a newline at the end
    after_padding = [INVISIBLE_CHARACTER * terminal_width] * (
        terminal_height - len(content) - 1
    )

    lines = front_padding + content + after_padding
    return "".join(lines)


def generate_c_file(slides: list[str]):
    """Generate a C++ file that looks like this:
    ```cpp
    #error SLIDE_1_CONTENT
    #embed "/dev/stdin" limit(1)
    #error SLIDE_2_CONTENT
    #embed "/dev/stdin" limit(1)
    #error SLIDE_3_CONTENT
    #embed "/dev/stdin" limit(1)
    ```
    """
    with open("generated.cpp", "w") as f:
        # Write 100 empty lines to start the line numbers in the error messages at triple digits
        for _ in range(100):
            f.write("// -empty-\n")
        for slide in slides:
            converted_slide = format_slide(slide)
            f.write(f"#error {converted_slide}\n")
            f.write('#embed "/dev/stdin" limit(1)\n')


if __name__ == "__main__":
    # CLI args
    argparser = argparse.ArgumentParser()
    argparser.add_argument(
        "--input",
        type=Path,
        default=Path("slides.md"),
        help="Path to the input markdown file.",
    )
    args = argparser.parse_args()

    slides = parse_markdown(args.input)
    cpp_file = generate_c_file(slides)
