"""Render the curated project list offline, or check it in CI."""

import argparse
import re
from pathlib import Path
from xml.etree import ElementTree

from stack import STACK

README = Path(__file__).resolve().parents[1] / "README.md"
START = "<!-- PROJECTS_START -->"
END = "<!-- PROJECTS_END -->"

REWARD = "https://github.com/khang3004/MultiColinearityReward_SYSTEM1CloudFlare"
DINO = "https://github.com/nhanvu10092001/DINOv1"
GEO = "https://github.com/khang3004/NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground"
EDU = "https://github.com/khang3004/Edu_Omni_MyMind"
SQL = "https://github.com/khang3004/AgentSQL-Asym"
FILM = "image/film/selected-work.mp4"


def preview(repo, slug, alt):
    base = f"image/film/{slug}"
    return (
        f'<a href="{repo}"><picture>'
        f'<source media="(max-width: 600px) and (prefers-reduced-motion: reduce)" srcset="{base}-phone-still.webp">'
        f'<source media="(max-width: 600px)" srcset="{base}-phone.webp">'
        f'<source media="(prefers-reduced-motion: reduce)" srcset="{base}-still.webp">'
        f'<img src="{base}.webp" alt="{alt}">'
        '</picture></a>'
    )


FEATURED = f"""## Selected work

[Download the 30-second reel · 1080p MP4](https://github.com/khang3004/khang3004/raw/main/{FILM})

{preview(DINO, 'dino', 'Dr. DINO · An airplane, its attention map and the resulting object mask')}

**[Dr. DINO]({DINO})** · [Paper]({DINO}/blob/main/papers/dr_dino.pdf) · [Ablation results]({DINO}/blob/main/output/ablation_2x2_results.csv)

Our vision transformer learned to find objects without labeled masks. I implemented the Dr. GRPO loss, the post-training loop and the 2×2 evaluation. After ten epochs of post-training, our sparse model’s policy mIoU on PASCAL VOC 2012 rose from **30.79% to 40.91%**.

{preview(REWARD, 'clef', 'Clef-9B · Six pairs of scoring criteria, with mean absolute correlations of 0.195 for people and 0.627 for Clef')}

**[Clef-9B audit]({REWARD})** · [Demo](https://seminar.multicolinearitykhangds.workers.dev/) · [Report (VI)]({REWARD}/blob/main/r_analysis/final_report.pdf)

I compared how people and Clef-9B rated **2,000 HelpSteer2 responses**. Across four criteria, the mean absolute correlation on the training set was **0.195 for people and 0.627 for Clef**. The interactive demo lets you change one weight and see which answer wins.

{preview(GEO, 'geoips', 'GeoIPS · The three perpendicular projections of a moving point stay on the Simson line')}

**[GeoIPS]({GEO})** · [See the proof]({GEO}/blob/main/assets/demo_simson_line_collinear_proof.png) · [Problem 13]({GEO}/blob/main/geometry_test_suite.md#problem-13-simson-line-theorem)

As the green point moves, its three projections stay on the orange line. Why? GeoIPS turns the Vietnamese problem into geometric facts and asks its rule engine to prove `Collinear(X, Y, Z)`.

{preview(EDU, 'edumind', 'EduMIND · A lecture switches from Vietnamese to English mid-sentence')}

**[EduMIND]({EDU})** · [Transcription]({EDU}/blob/main/edumind/modules/speech_processor.py) · [Retrieval]({EDU}/blob/main/edumind/modules/rag_engine.py)

Search for **attention mechanism** even when the rest of the lecture is in Vietnamese. EduMIND uses Whisper to transcribe the recording and Qdrant to find relevant passages in both the transcript and the slides.

{preview(SQL, 'agentsql', 'AgentSQL · A BIRD question about the ratio of customers paying in EUR to those paying in CZK')}

**[AgentSQL]({SQL})** · [Two queries]({SQL}/blob/main/results/master_pipeline_evaluation.json#L2-L13) · [Workflow]({SQL}/blob/main/src/text2sql_agent/workflow/agent_workflow.py)

On **BIRD question 1471**, the reference query counts customers with `IIF`. The agent used `CASE WHEN` and got the same EUR-to-CZK ratio. The workflow routes failed queries back for correction."""


OTHER = [
    ("Gaussian mixtures", "gmm-imputation-clustering", "Cluster incomplete data and estimate missing values."),
    ("DataAnalysis Agent", "DataAnalysis_Agent", "Ask questions about a CSV and plot the results."),
    ("Vietnamese financial news", "FINANCIAL-SENTIMENT-ANALYSIS-onVietnamese-Stock-Market-Headlines",
     "Classify sentiment in stock market headlines."),
    ("Hotel reviews", "Comprehensive-ML-DL-Approaches-for-Hotel-Room-Review-Score-Prediction",
     "Predict review scores for hotels in Ho Chi Minh City."),
    ("Artist revenue", "artist-revenue-management-project", "Track earnings and payouts for artists."),
]


def render_tools(items):
    # A raw HTML block keeps GitHub from inserting a line break after each link.
    links = "\n".join(
        f'<a href="{url}"><img src="image/stack/{slug}.svg" alt="{name}" width="132" /></a>'
        for slug, name, url in items
    )
    return f"<p>\n{links}\n</p>"


def render_projects():
    others = "\n".join(
        f"- [{name}](https://github.com/khang3004/{repo}) · {summary}"
        for name, repo, summary in OTHER
    )
    core, *groups = STACK.items()
    tools = "\n\n".join(f"### {name}\n\n{render_tools(items)}" for name, items in groups)
    return f"""{FEATURED}

<details>
<summary>Five more projects</summary>

{others}

</details>

## {core[0]}

{render_tools(core[1])}

<details>
<summary>Full tech stack by category</summary>

{tools}

</details>"""


def check_assets(readme):
    sources = re.findall(r'!\[.*?\]\((.*?)\)|<img src="([^"]+)"', readme)
    paths = [markdown or html for markdown, html in sources]
    paths.extend(re.findall(r'<source [^>]*srcset="([^"]+)"', readme))
    previews = [p for p in paths if p.endswith(".webp")]
    if len(previews) != 20 or len(set(previews)) != 20:
        raise SystemExit("Each of the five projects needs a preview and a poster for desktop and mobile")
    movie = README.parent / FILM
    if not movie.is_file():
        raise SystemExit("Missing MP4 reel")
    with movie.open("rb") as stream:
        header = stream.read(12)
    if header[4:8] != b"ftyp":
        raise SystemExit("Missing or invalid MP4 reel")
    names = {f"image/stack/{slug}.svg": name for group in STACK.values() for slug, name, _ in group}
    if len(names) != sum(map(len, STACK.values())) or any(paths.count(p) != 1 for p in names):
        raise SystemExit("Missing or duplicated technology in the profile")
    for path in paths:
        if not path.startswith("image/") or not path.endswith((".svg", ".webp")):
            raise SystemExit(f"Expected a local SVG or WebP, got {path}")
        asset = README.parent / path
        if not asset.is_file():
            raise SystemExit(f"Missing image: {path}")
        if path.endswith(".webp"):
            data = asset.read_bytes()
            if data[:4] != b"RIFF" or data[8:12] != b"WEBP" or len(data) != int.from_bytes(data[4:8], "little") + 8:
                raise SystemExit(f"Invalid WebP: {path}")
            animated = data[12:16] == b"VP8X" and bool(data[20] & 2)
            if animated == path.endswith("-still.webp"):
                raise SystemExit(f"Motion and still images switched: {path}")
            continue
        root = ElementTree.parse(asset).getroot()
        title = root.findtext("{http://www.w3.org/2000/svg}title")
        if not title or (path in names and title != names[path]):
            raise SystemExit(f"Check title in {path}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Fail if README.md is out of date")
    args = parser.parse_args()
    original = README.read_text(encoding="utf-8")
    if (
        original.count(START) != 1
        or original.count(END) != 1
        or original.index(START) > original.index(END)
    ):
        raise SystemExit("Expected one ordered pair of project markers in README.md")
    before, _, rest = original.partition(START)
    after = rest.partition(END)[2]
    updated = f"{before}{START}\n\n{render_projects()}\n\n{END}{after}"
    check_assets(updated)
    if updated == original:
        return
    if args.check:
        raise SystemExit("Run python3 scripts/update_projects.py and commit the updated README.md")
    README.write_text(updated, encoding="utf-8")


if __name__ == "__main__":
    main()
