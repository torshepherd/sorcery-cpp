# /// script
# requires-python = ">=3.12"
# dependencies = [
#   "art",
#   "sshkeyboard",
#   "jinja2",
# ]
# ///

import art

text_to_show = input("Text to show: ")
for font in art.ASCII_FONTS:
    print(font)
    print(
        art.text2art(text_to_show.encode("utf-8").decode("unicode_escape"), font=font)
    )
