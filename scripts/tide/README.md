# Night tide

The GitHub profile plays a nine-second WebP loop at 20 fps. Three scenes share the same mountain lake and star field.

- **Computer vision** follows a jet as a grid of image patches scans its wings.
- **LLM attention** traces connections between the word “plane” and its context. The phone layout places the words below the subtitle.
- **Reinforcement learning** follows an agent across a reward surface toward a glowing summit.

These illustrations use procedural geometry. The project demos and experimental results appear separately in the README.

## Rebuild on macOS

Install Python 3, NumPy, Pillow with WebP support and the Xcode command line tools. The compositor uses the system copies of Helvetica Neue, Avenir Next and Baskerville. Run from the repository root.

```sh
python3 scripts/tide/render.py --sample
python3 scripts/tide/render.py
python3 -B scripts/update_projects.py --check
```

The first command writes a preview PNG for each scene and layout in the working directory. The second regenerates four files in `image/tide/`. Each layout uses its first frame as the still image for readers who prefer reduced motion.

## Motion and layout

`ocean.cpp` projects the models and light trails into a floating-point buffer. The lake samples the illuminated sky above it. Keep all motion periodic over one turn. The renderer also supplies the projected word positions to `render.py`, which adds bloom before drawing the lettering. Inspect the scene transitions and the last-to-first frame boundary in both layouts.
