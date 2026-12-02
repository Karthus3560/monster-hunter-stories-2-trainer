"""Regenerate Studio's per-language menu-text table from the supported game's own archives.

Usage (maintainers only; needs `pip install pycryptodome`):
    python -I native/tools/extract-menu-texts.py "<Steam>/steamapps/common/Monster Hunter Stories 2"

Kinship Studio waits for, and verifies, one original in-memory resource before loading: the
string section of message\\RushSystemMessage\\Menu_<lang> (989 strings). The game loads only
the archive for its current text language, so Studio needs that block's exact size, SHA-256
and leading bytes for every language. This script reads message_<lang>.arc (read-only),
checks that every language has the same string layout as English, and writes:

  native/battle/menu_texts.h            (DLL: per-language hash + in-place menu label patches)
  native/assets/manifest-template.json  ("Texts": launcher scan needles + hashes)

Nothing is written to the game folder.
"""
import hashlib
import json
import os
import struct
import sys
import zlib

from Crypto.Cipher import Blowfish

ARC_KEY = b"QZHaM;-5:)dV#"
STRINGS = 989
NEEDLE = 256
# Game archive code, Studio UI language, replacement title and description.
# Replacements are written in place and must fit the original UTF-8 byte length.
LANGUAGES = [
    ("eng", "en", "Mods", "Kinship Studio battle controls"),
    ("jpn", "ja", "MOD設定", "Kinship Studioの機能設定"),
    ("chS", "zh-Hans", "模组", "Kinship Studio 功能"),
    ("chT", "zh-Hant", "模組", "Kinship Studio 功能"),
    ("kor", "ko", "모드", "Kinship Studio 기능 설정"),
    ("fre", "en", "Mods", "Commandes Kinship Studio"),
    ("ger", "en", "Mods", "Kinship-Studio-Steuerung"),
    ("ita", "en", "Mod", "Controlli Kinship Studio"),
    ("spa", "en", "Mods", "Kinship Studio"),
    ("spL", "en", "Mods", "Kinship Studio"),
    ("ptB", "en", "Mods", "Controles Kinship Studio"),
    ("pol", "en", "Mody", "Kinship Studio"),
    ("rus", "en", "Моды", "Управление Kinship Studio"),
    ("ara", "en", "Mods", "Kinship Studio"),
]
# English string offsets of the two Options labels Studio relabels while its page is open.
ENGLISH_TITLE, ENGLISH_DESCRIPTION = 22558, 22527


def swap(data):
    out = bytearray(data)
    for i in range(0, len(out), 4):
        out[i:i + 4] = out[i:i + 4][::-1]
    return bytes(out)


def archive(path):
    data = open(path, "rb").read()
    if data[:4] != b"ARCC" or struct.unpack_from("<H", data, 4)[0] != 7:
        raise ValueError(f"unsupported archive {path}")
    count = struct.unpack_from("<H", data, 6)[0]
    body = data[8:]
    body = body[:len(body) - len(body) % 8]
    plain = data[:8] + swap(Blowfish.new(ARC_KEY, Blowfish.MODE_ECB).decrypt(swap(body)))
    for i in range(count):
        header = plain[8 + i * 144:8 + (i + 1) * 144]
        name = header[:header.index(0)].decode()
        compressed, flags, offset = struct.unpack_from("<III", header, 132)
        yield name, zlib.decompressobj().decompress(plain[offset:offset + compressed])[:flags & 0x3fffffff]


def menu_block(game, code):
    path = os.path.join(game, "nativeDX11x64", "archive", "message", f"message_{code}.arc")
    for name, data in archive(path):
        if name == "message\\RushSystemMessage\\Menu_" + code:
            magic, _, game_id, _, keys, strings, _, size, _ = struct.unpack_from("<4sIIQIIIII", data, 0)
            if magic != b"GMD\0" or keys != STRINGS or strings != STRINGS:
                raise ValueError(f"unexpected menu layout for {code}")
            return game_id, data[len(data) - size:]
    raise KeyError(code)


def split(block):
    result, at = [], 0
    for text in block.split(b"\0")[:STRINGS]:
        result.append((at, text))
        at += len(text) + 1
    if len(result) != STRINGS:
        raise ValueError("string count mismatch")
    return result


def c_string(text):
    # Octal escapes never merge with following characters and need no /utf-8 switch.
    out = []
    for byte in text.encode("utf-8") if isinstance(text, str) else text:
        out.append(chr(byte) if 32 <= byte < 127 and chr(byte) not in '"\\?' else "\\%03o" % byte)
    return '"' + "".join(out) + '"'


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    game = sys.argv[1]
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    _, english = menu_block(game, "eng")
    index = {offset: i for i, (offset, _) in enumerate(split(english))}
    rows, texts = [], []
    for code, ui, title, description in LANGUAGES:
        game_id, block = menu_block(game, code)
        strings = split(block)
        patches = []
        for english_offset, replacement in ((ENGLISH_TITLE, title), (ENGLISH_DESCRIPTION, description)):
            offset, original = strings[index[english_offset]]
            if len(replacement.encode("utf-8")) > len(original):
                raise ValueError(f"{code}: '{replacement}' does not fit '{original.decode()}'")
            patches.append(f"{{{offset},{c_string(original)},{c_string(replacement)}}}")
        digest = hashlib.sha256(block).hexdigest().upper()
        rows.append(f' {{"{code}","{ui}",{game_id},{len(block)},"{digest}",{patches[0]},{patches[1]}}},')
        texts.append({"Language": code, "Size": len(block), "Hash": digest, "Needle": block[:NEEDLE].hex()})
    needles = [t["Needle"] for t in texts]
    if len(set(needles)) != len(needles):
        raise ValueError("language needles are not distinct")
    header = [
        "#pragma once",
        "// Generated by native/tools/extract-menu-texts.py from the supported 1.6.1 message archives.",
        "// One entry per game text language: the original Options menu string block that the",
        "// launcher verifies (size + SHA-256) and the two labels relabelled while Studio is open.",
        "#include <cstddef>",
        "struct MenuTextPatch{size_t offset;const char* original;const char* modified;};",
        "struct MenuTextBlock{const char* code;const char* ui;unsigned gameId;size_t size;const char* hash;MenuTextPatch title,description;};",
        "inline constexpr MenuTextBlock kMenuTexts[]={",
        *rows,
        "};",
        "",
    ]
    with open(os.path.join(root, "battle", "menu_texts.h"), "w", encoding="ascii", newline="\n") as f:
        f.write("\n".join(header))
    manifest_path = os.path.join(root, "assets", "manifest-template.json")
    manifest = json.load(open(manifest_path, encoding="utf-8-sig"))
    for key in ("TextHash", "TextSize", "TextNeedle"):
        manifest.pop(key, None)
    manifest["Texts"] = texts
    with open(manifest_path, "w", encoding="utf-8", newline="\n") as f:
        json.dump(manifest, f, indent=2)
        f.write("\n")
    print(f"Wrote {len(rows)} language blocks.")


if __name__ == "__main__":
    main()
