import pandas as pd
import matplotlib.pyplot as plt


PROGRAMMES = [
    ("philosophes", "Problème des philosophes"),
    ("producer_consumer", "Producteurs / consommateurs"),
    ("reader_writer", "Lecteurs / écrivains"),
]
IMPLEMENTATIONS = [
    ("", "POSIX"),
    ("_tas", "TAS"),
    ("_tatas", "TATAS"),
]


def add_measurements(axis, csv_file, label):
    data = pd.read_csv(csv_file)
    threads = data["threads"]
    measurements = data.drop(columns="threads")
    axis.errorbar(
        threads,
        measurements.mean(axis=1),
        yerr=measurements.std(axis=1),
        marker="o",
        capsize=4,
        label=f"{label} (moyenne ± écart type)",
    )
    return threads


for program, title in PROGRAMMES:
    figure, axis = plt.subplots()
    thread_counts = None
    for suffix, label in IMPLEMENTATIONS:
        csv_file = f"results/{program}{suffix}.csv"
        thread_counts = add_measurements(axis, csv_file, label)

    axis.set_xlabel("Nombre total de threads")
    axis.set_ylabel("Temps d'exécution (s)")
    axis.set_title(f"{title} : temps d'exécution vs nombre de threads")
    axis.set_xscale("log", base=2)
    axis.set_xticks(thread_counts, labels=thread_counts)
    axis.set_ylim(bottom=0)
    axis.grid(True, alpha=0.3)
    axis.legend()
    image = f"results/{program}.pdf"
    figure.savefig(image)
    plt.close(figure)
    print(f"{image} généré")

data = pd.read_csv("results/compare_lock.csv")
threads = data["threads"]
figure, axis = plt.subplots()
for algorithm, label in (("tas", "TAS"), ("tatas", "TATAS")):
    columns = [column for column in data.columns if column.startswith(f"{algorithm}_")]
    measurements = data[columns]
    axis.errorbar(
        threads,
        measurements.mean(axis=1),
        yerr=measurements.std(axis=1),
        marker="o",
        capsize=4,
        label=f"{label} (moyenne ± écart type)",
    )
axis.set_xlabel("Nombre de threads")
axis.set_ylabel("Temps d'exécution (s)")
axis.set_title("Comparaison des verrous TAS et TATAS")
axis.set_xscale("log", base=2)
axis.set_xticks(threads, labels=threads)
axis.set_ylim(bottom=0)
axis.grid(True, alpha=0.3)
axis.legend()
figure.savefig("results/compare_lock.pdf")
plt.close(figure)
print("results/compare_lock.pdf généré")
