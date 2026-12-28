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

names = {"gnome": "Гномья", "quick": "QuickSort"}
figure, ax = plt.subplots(figsize=(10, 6), layout="constrained")
colors = {"gnome": "#bd4216", "quick": "#0064ba"}
last = {}

with (folder / "summary.csv").open("w", newline="") as file:
    table = csv.writer(file)
    table.writerow(["algorithm", "size", "mean_ms", "standard_error_ms",
                    "fitted_ms", "absolute_error_ms", "relative_error_percent"])
    for method in names:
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

        # Для t = a*f(n) подбираем a методом наименьших квадратов. - коэф аппроксимации вроде
        a = sum(x * y for x, y in zip(factors, means)) / sum(x*x for x in factors)
        fitted = [a * x for x in factors]
        differences = []
        for n, mean, error, fit in zip(sizes, means, errors, fitted):
            diff = abs(mean - fit)
            differences.append(100 * diff / mean)
            table.writerow([method, n, mean, error, fit, diff, differences[-1]])

        model = "a·n^2" if method == "gnome" else "a·n·log(n)"
        color = colors[method]
        last[method] = means[-1]
        ax.errorbar(sizes, means, yerr=errors, fmt="o-", color=color,
                    capsize=4, label=names[method])
        ax.plot(sizes, fitted, "--", color=color, alpha=0.7, label=model)
        ax.annotate(f"{means[-1]:.2f} мс", (sizes[-1], means[-1]),
                    xytext=(12, 2), textcoords="offset points", color=color,
                    weight="bold")
        print(method, "a =", f"{a:.6g}", "MAPE =", round(statistics.mean(differences), 2),
              "last mean, SE:", round(means[-1], 5), round(errors[-1], 5))

ratio = last["gnome"] / last["quick"]
ax.set_title(f"При {sizes[-1]} домах QuickSort быстрее в {ratio:.1f} раза\n"
             "Точки — среднее за 12 повторов ± стандартная ошибка, пунктир — модели")
ax.set_xlabel("Количество домов")
ax.set_ylabel("Время сортировки, мс")
ax.set_xlim(0, sizes[-1] * 1.15)
ax.set_ylim(bottom=0)
ax.grid(alpha=0.25)
ax.legend(loc="upper left")
figure.savefig(folder / "graph.png", dpi=150)
