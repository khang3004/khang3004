"""Render the curated project list offline, or check it in CI."""

import argparse
from pathlib import Path

README = Path(__file__).resolve().parents[1] / "README.md"
START = "<!-- PROJECTS_START -->"
END = "<!-- PROJECTS_END -->"

REWARD = "https://github.com/khang3004/MultiColinearityReward_SYSTEM1CloudFlare"
DINO = "https://github.com/nhanvu10092001/DINOv1"

FEATURED = f"""### [Multicollinearity in LLM reward models]({REWARD})

I used Python and R to compare Cloudflare Clef's scores with human ratings on 2,000 HelpSteer2 responses. On the training split, the mean absolute pairwise correlation across four criteria was **0.627 for Clef-9B and 0.195 for humans**. I then tested the stability of the reward weights across 1,000 bootstrap samples.

[Interactive seminar](https://seminar.multicolinearitykhangds.workers.dev/) · [PDF (Vietnamese)]({REWARD}/blob/main/r_analysis/final_report.pdf)

### [Dr. DINO · Self-supervised object discovery]({DINO})

I wrote the Dr. GRPO loss and post-training loop in PyTorch, and built our team's 2×2 ablation benchmark. After ten epochs of post-training, our sparse vision transformer's policy mIoU on PASCAL VOC 2012 rose from **30.79% to 40.91%**.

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


def render_projects():
    others = "\n".join(
        f"- [{name}](https://github.com/khang3004/{repo}) · {summary}"
        for name, repo, summary in OTHER
    )
    return f"""{FEATURED}

<details>
<summary>More projects</summary>

{others}

</details>"""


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
    if updated == original:
        return
    if args.check:
        raise SystemExit("Run python3 scripts/update_projects.py and commit the updated README.md")
    README.write_text(updated, encoding="utf-8")


if __name__ == "__main__":
    main()
