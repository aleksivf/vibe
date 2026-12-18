import csv
import math
import statistics
from pathlib import Path

import matplotlib.pyplot as plt

folder = Path(__file__).parent
data = {}
with (folder / "results.csv").open() as file:
    for row in csv.DictReader(file):
        method = row["algorithm"]
        size = int(row["size"])
        data.setdefault(method, {}).setdefault(size, []).append(float(row["ms"]))

names = {"gnome": "Гномья", "quick": "Быстрая", "patience": "Терпеливая"}
figure, axes = plt.subplots(1, 3, figsize=(15, 5), layout="constrained")
figure.suptitle("Сортировка домов по году постройки · 12 повторов на точку")

with (folder / "summary.csv").open("w", newline="") as file:
    table = csv.writer(file)
    table.writerow(["algorithm", "size", "mean_ms", "standard_error_ms",
                    "fitted_ms", "absolute_error_ms", "relative_error_percent"])
    for ax, method in zip(axes, names):
        sizes = sorted(data[method])
        means = []
        errors = []
        factors = []
        for n in sizes:
            sample = data[method][n]
            means.append(statistics.mean(sample))
            errors.append(statistics.stdev(sample) / math.sqrt(len(sample)))
            if method == "gnome":
                factors.append(n * n)
            else:
                factors.append(n * math.log2(n))

        # Для t = a*f(n) подбираем a методом наименьших квадратов.
        a = sum(x * y for x, y in zip(factors, means)) / sum(x*x for x in factors)
        fitted = [a * x for x in factors]
        differences = []
        for n, mean, error, fit in zip(sizes, means, errors, fitted):
            diff = abs(mean - fit)
            differences.append(100 * diff / mean)
            table.writerow([method, n, mean, error, fit, diff, differences[-1]])

        model = "a·n²" if method == "gnome" else "a·n·log₂(n)"
        ax.errorbar(sizes, means, yerr=errors, fmt="o", capsize=4,
                    label="Среднее ± станд. ошибка")
        ax.plot(sizes, fitted, label=model)
        ax.set_title(f"{names[method]} · MAPE {statistics.mean(differences):.2f}%")
        ax.set_xlabel("Количество домов")
        ax.set_ylabel("Время, мс")
        ax.grid(alpha=0.3)
        ax.legend()
        print(method, "a =", f"{a:.6g}", "MAPE =", round(statistics.mean(differences), 2),
              "last mean, SE:", round(means[-1], 5), round(errors[-1], 5))

figure.savefig(folder / "graph.png", dpi=150)
