import glob
import os
from PIL import Image, ImageDraw

FRAMES_PATTERN = "output/frame_*.ppm"
GIF_OUTPUT = "output/wave_simulation.gif"
MP4_OUTPUT = "output/wave_simulation.mp4"

SCALE = 3
DURATION_MS = 80
EXPORT_MP4 = False


def load_frames(pattern: str) -> list[Image.Image]:
    paths = sorted(glob.glob(pattern))
    if not paths:
        raise FileNotFoundError(f"No se encontraron cuadros con el patrón: {pattern}")

    frames = []
    for path in paths:
        img = Image.open(path).convert("RGB")
        if SCALE > 1:
            new_size = (img.width * SCALE, img.height * SCALE)
            img = img.resize(new_size, Image.Resampling.NEAREST)

        draw = ImageDraw.Draw(img)
        sx, sy = 220 * SCALE, 100 * SCALE
        r = max(2, SCALE)
        draw.ellipse((sx - r, sy - r, sx + r, sy + r), outline=(255, 215, 0), width=2)

        frames.append(img)
    return frames


def save_gif(frames: list[Image.Image], output_path: str, duration_ms: int) -> None:
    os.makedirs(os.path.dirname(output_path), exist_ok=True)
    frames[0].save(
        output_path,
        save_all=True,
        append_images=frames[1:],
        duration=duration_ms,
        loop=0,
        optimize=False,
    )
    print(f"GIF guardado en: {output_path} ({len(frames)} cuadros)")


def save_mp4(frames: list[Image.Image], output_path: str, fps: int = 15) -> None:
    try:
        import imageio.v3 as iio
        import numpy as np
    except ImportError:
        print("Para exportar MP4 instala: pip install imageio imageio-ffmpeg numpy")
        return

    os.makedirs(os.path.dirname(output_path), exist_ok=True)
    arrays = [np.array(frame) for frame in frames]
    iio.imwrite(output_path, arrays, fps=fps)
    print(f"MP4 guardado en: {output_path}")


def main() -> None:
    frames = load_frames(FRAMES_PATTERN)
    save_gif(frames, GIF_OUTPUT, DURATION_MS)
    if EXPORT_MP4:
        save_mp4(frames, MP4_OUTPUT, fps=15)


if __name__ == "__main__":
    main()
