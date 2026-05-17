from pathlib import Path
import os

import pandas as pd


ROOT = Path(__file__).resolve().parents[1]
INPUT = ROOT / "data" / "results.csv"
OUTPUT_DIR = ROOT / "results"
MPL_CONFIG_DIR = ROOT / ".matplotlib"

MPL_CONFIG_DIR.mkdir(parents=True, exist_ok=True)
os.environ.setdefault("MPLCONFIGDIR", str(MPL_CONFIG_DIR))

import matplotlib.pyplot as plt

plt.switch_backend("Agg")


def main() -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    data = pd.read_csv(INPUT)
    grouped = (
        data.groupby(["size", "dataset", "algorithm"], as_index=False)
        .agg(time_us=("time_us", "mean"), char_comparisons=("char_comparisons", "mean"))
    )

    for dataset, frame in grouped.groupby("dataset"):
        plot_metric(
            frame,
            "time_us",
            f"Runtime on {dataset}",
            "Time, microseconds",
            OUTPUT_DIR / f"{dataset}_time.png",
        )
        plot_metric(
            frame,
            "char_comparisons",
            f"Character comparisons on {dataset}",
            "Character comparisons",
            OUTPUT_DIR / f"{dataset}_comparisons.png",
        )

    summary_path = OUTPUT_DIR / "summary.csv"
    grouped.to_csv(summary_path, index=False)
    print(f"Saved plots and {summary_path}")


def plot_metric(frame: pd.DataFrame, metric: str, title: str, ylabel: str, path: Path) -> None:
    plt.figure(figsize=(11, 7))
    for algorithm, algorithm_frame in frame.groupby("algorithm"):
        algorithm_frame = algorithm_frame.sort_values("size")
        plt.plot(
            algorithm_frame["size"],
            algorithm_frame[metric],
            marker="o",
            linewidth=1.8,
            markersize=3,
            label=algorithm,
        )

    plt.title(title)
    plt.xlabel("Array size")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(path, dpi=160)
    plt.close()


if __name__ == "__main__":
    main()
