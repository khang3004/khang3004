# Night tide

The profile serves pre-rendered WebP files. No browser scripts or third-party image services are needed. The jellyfish is a procedural illustration, independent of the project results below it.

Run these commands from the repository root on macOS with Python 3, NumPy, Pillow with WebP support, and the Xcode command line tools. The compositor uses the system copies of Helvetica Neue, Avenir Next and Baskerville.

```sh
python3 scripts/tide/render.py --sample
python3 scripts/tide/render.py
python3 -B scripts/update_projects.py --check
```

The first command writes six preview PNGs to the current directory. The second regenerates four files in `image/tide/`. Each animation spans five seconds at 20 fps. The first frame supplies the still image for reduced motion. The artwork and lettering are composed separately for phones and desktop screens.

`ocean.cpp` projects the bell and trailing filaments into a floating-point light buffer. The surface of the lake samples the sky and jellyfish above it. Keep all time-dependent phases periodic over one turn to preserve the loop. The Python compositor adds bloom before drawing the lettering so the name stays sharp.
