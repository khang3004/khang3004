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

FEATURED = f"""### [Multicollinearity in LLM reward models]({REWARD})

I compared how Cloudflare Clef and human reviewers scored 2,000 HelpSteer2 responses. I collected the scores in Python and used 1,000 bootstrap samples in R to check how much the reward weights varied.

Clef's scores tracked each other more closely. Across four criteria, the mean absolute pairwise correlation on the training set was **0.195 for humans** and **0.627 for Clef-9B**.

[![Absolute correlations among four criteria. Brighter cells indicate stronger correlations.](image/README/clef.svg)]({REWARD}/blob/main/r_analysis/final_report.pdf)

[Interactive seminar](https://seminar.multicolinearitykhangds.workers.dev/) · [PDF (Vietnamese)]({REWARD}/blob/main/r_analysis/final_report.pdf)

### [Dr. DINO · Self-supervised object discovery]({DINO})

Our team trained a vision transformer to find objects without labeled masks. I implemented the Dr. GRPO loss and post-training loop in PyTorch and built the 2×2 ablation benchmark.

After ten epochs of post-training, our sparse model's policy mIoU on PASCAL VOC 2012 rose from **30.79% to 40.91%**.

[![Policy mIoU before and after Dr. GRPO on a scale of 0 to 100 percent](image/README/dino.svg)]({DINO}/blob/main/output/ablation_2x2_results.csv)

[Paper (PDF)]({DINO}/blob/main/papers/dr_dino.pdf) · [Ablation results]({DINO}/blob/main/output/ablation_2x2_results.csv)"""

OTHER = [
    ("EduMIND", "Edu_Omni_MyMind", "Search lecture transcripts that mix Vietnamese and English."),
    ("AgentSQL", "AgentSQL-Asym", "Select relevant tables and columns before generating SQL on BIRD."),
    ("OmniIPS", "NeuralSymbolic_OmniIPS_Knowledge_Representation_Playground",
     "Combine graph retrieval and symbolic rules to solve math and chemistry problems."),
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
    return f"""## {core[0]}

{render_tools(core[1])}

<details>
<summary>Full tech stack by category</summary>

{tools}

</details>

## Research projects

{FEATURED}

<details>
<summary>More projects</summary>

{others}

</details>"""


def check_assets(readme):
    sources = re.findall(r'!\[.*?\]\((.*?)\)|<img src="([^"]+)"', readme)
    paths = [markdown or html for markdown, html in sources]
    names = {f"image/stack/{slug}.svg": name for group in STACK.values() for slug, name, _ in group}
    if len(names) != sum(map(len, STACK.values())) or any(paths.count(p) != 1 for p in names):
        raise SystemExit("Missing or duplicated technology in the profile")
    for path in paths:
        if not path.startswith("image/") or not path.endswith(".svg"):
            raise SystemExit(f"Expected a local SVG, got {path}")
        asset = README.parent / path
        if not asset.is_file():
            raise SystemExit(f"Missing image: {path}")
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
