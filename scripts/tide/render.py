"""Rebuild the profile films on macOS with clang++, NumPy and Pillow."""

import argparse
import ctypes as ct
from concurrent.futures import ThreadPoolExecutor
from math import tau, sin, cos
from pathlib import Path
import subprocess
import tempfile

import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

HERE = Path(__file__).resolve().parent
DEST = HERE.parents[1] / "image" / "tide"
FONTS = Path("/System/Library/Fonts")


def type_layer(w, h):
    phone = w < h
    layer = Image.new("RGBA", (w * 2, h * 2))
    pen = ImageDraw.Draw(layer)

    def write(
        x, y, string, size, font="HelveticaNeue", index=1, color="#ffffff", tracking=0
    ):
        face = ImageFont.truetype(str(FONTS / (font + ".ttc")), 2 * size, index=index)
        for letter in string:
            pen.text((round(x * 2), y * 2), letter, font=face, fill=color, anchor="ls")
            x += (
                face.getlength(letter) / 2
                + tracking
                + (5 if letter == "K" and size > 100 else 0)
            )

    x, y = (54, 68) if phone else (72, 74)
    for j in range(8):
        angle = j * tau / 8
        points = [
            (2 * (x + 16 + r * cos(angle + a)), 2 * (y - 9 + r * sin(angle + a)))
            for r, a in ((0, 0), (9, -0.32), (20, 0), (9, 0.32))
        ]
        pen.polygon(points, "#ffcca5")
    write(x + 50, y, "KHANGDS", 24 if phone else 21, "Avenir Next", 2, "#ffe6d1", 3.2)
    if phone:
        write(47, 222, "Khang", 151, tracking=-6)
        write(47, 359, "Nguyen", 166, "Supplemental/Baskerville", 2, "#ffdeca", -2)
        write(53, 524, "Data science", 37, index=10, tracking=-1.4)
        write(53, 572, "& ML engineering", 37, index=10, tracking=-1.4)
    else:
        write(61, 251, "Khang", 178, tracking=-7)
        write(59, 410, "Nguyen", 199, "Supplemental/Baskerville", 2, "#ffdeca", -2)
        write(73, 555, "Data science & ML engineering", 36, index=10, tracking=-1.2)
    return layer.resize((w, h), Image.Resampling.LANCZOS)


def scene_labels(lib, w, h, mobile):
    # Place the words on the top faces of the attention tiles.
    overlays = []
    centers = np.empty((5, 2), dtype=np.float64)
    lib.word_centers(w, h, centers.ctypes.data_as(ct.c_void_p))
    cx = w * 0.746
    for scene, title in enumerate(
        ("Computer vision", "LLM attention", "Reinforcement learning")
    ):
        layer = Image.new("RGBA", (w * 2, h * 2))
        pen = ImageDraw.Draw(layer)
        font = ImageFont.truetype(
            str(FONTS / "Avenir Next.ttc"), 76 if mobile else 55, index=6
        )
        pen.text(
            (w if mobile else 2 * cx, h * 2 - 121 if mobile else 1091),
            title,
            fill="#ffe6d4",
            anchor="mm",
            font=font,
            stroke_width=2,
            stroke_fill="#22172d",
        )
        if scene == 1:
            face = ImageFont.truetype(
                str(FONTS / "HelveticaNeue.ttc"), 72 if mobile else 52, index=1
            )
            words = (
                ("We", "see", "the", "plane", "fly")
                if mobile
                else ("The", "plane", "flies", "over", "water")
            )
            for word, (x, y) in zip(words, centers):
                pen.text(
                    (2 * x, 2 * y),
                    word,
                    fill="#ffdeb5" if word == "plane" else "#ffffff",
                    anchor="mm",
                    font=face,
                )
        overlays.append(layer.resize((w, h), Image.Resampling.LANCZOS))

    return overlays


def render(lib, mobile, sample):
    w, h = (800, 960) if mobile else (1280, 624)
    stem = "khang-phone" if mobile else "khang"
    sky = np.empty((h, w, 3), dtype=np.float32)
    lib.frame(w, h, sky.ctypes.data_as(ct.c_void_p), None, ct.c_double(0))
    typography = type_layer(w, h)
    count = 180

    overlays = scene_labels(lib, w, h, mobile)

    def draw(i):
        buf = np.empty_like(sky)
        lib.frame(
            w,
            h,
            buf.ctypes.data_as(ct.c_void_p),
            sky.ctypes.data_as(ct.c_void_p),
            ct.c_double(i * tau / count),
        )
        img = Image.fromarray(np.uint8(255 * (1 - np.exp(-buf * 1.18))))
        bloom = img.resize((w // 4, h // 4)).point(lambda n: max(0, n - 136) * 1.45)
        glow = bloom.filter(ImageFilter.GaussianBlur(4)).resize((w, h))
        img = ImageChops.screen(img, glow)
        stage = i * 3 / count
        overlay = overlays[round(stage) % 3]
        opacity = max(0, min(1, (0.35 - abs(stage - round(stage))) / 0.06))
        img.paste(overlay, mask=overlay.getchannel("A").point(lambda a: a * opacity))
        img.paste(typography, mask=typography.getchannel("A"))
        return img.resize(
            (640, 768) if mobile else (1120, 546), Image.Resampling.LANCZOS
        )

    if sample:
        for i in (0, 60, 120):
            draw(i).save(f"{stem}-{i}.png")
        return
    DEST.mkdir(exist_ok=True)
    with ThreadPoolExecutor(max_workers=6) as pool:
        frames = list(pool.map(draw, range(count)))
    frames[0].save(DEST / f"{stem}-still.webp", quality=94, method=6)
    frames[0].save(
        DEST / f"{stem}.webp",
        save_all=True,
        append_images=frames[1:],
        loop=0,
        quality=68,
        method=4,
        duration=50,
    )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--sample",
        action="store_true",
        help="Render just three preview frames per layout",
    )
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        so = Path(folder) / "ocean.dylib"
        subprocess.run(
            [
                "clang++",
                "-std=c++17",
                "-O3",
                "-ffast-math",
                "-shared",
                str(HERE / "ocean.cpp"),
                "-o",
                str(so),
            ],
            check=True,
        )
        renderer = ct.CDLL(str(so))
        renderer.word_centers.restype = None
        renderer.frame.restype = None
        for phone in (False, True):
            render(renderer, phone, args.sample)
