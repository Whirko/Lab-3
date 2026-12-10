import csv

import matplotlib.pyplot as plt

with open("timings.csv", encoding="utf-8", newline="") as file:
    rows = list(csv.DictReader(file))

sizes = [int(row["n"]) for row in rows]
insertion = [float(row["insertion_ms"]) for row in rows]
merge = [float(row["merge_ms"]) for row in rows]

plt.plot(sizes, insertion, "o-", label="Сортировка вставками")
plt.plot(sizes, merge, "s-", label="Сортировка слиянием")

plt.xlabel("Количество чисел")
plt.ylabel("Время, мс")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("timings.png", dpi=150)
