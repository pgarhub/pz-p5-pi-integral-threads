import csv
import os
import re
import subprocess
import sys
import matplotlib.pyplot as plt

# Automatyczne wykrycie nazwy pliku wykonywalnego
EXECUTABLE = os.path.join(".", "pi_calc.exe" if os.name == "nt" else "pi_calc")

N_VALUES = [100_000_000, 1_000_000_000, 3_000_000_000]
THREAD_COUNTS = list(range(1, 51))
CSV_FILE = "wyniki.csv"
PLOT_FILE = "wykres_czas_watki.png"


def run_benchmark(n_val: int, threads: int) -> tuple[float, float]:
    """Uruchamia program C++ i zwraca krotke (czas_w_sekundach, wynik_pi)."""
    result = subprocess.run(
        [EXECUTABLE, str(n_val), str(threads)],
        capture_output=True,
        text=True,
        check=True,
    )
    output = result.stdout

    pi_match = re.search(r"Wynik PI:\s*([0-9.eE+-]+)", output)
    time_match = re.search(r"Czas obliczen \[s\]:\s*([0-9.eE+-]+)", output)

    if not pi_match or not time_match:
        raise RuntimeError(f"Nie udalo sie odczytac wyjscia programu:\n{output}")

    return float(time_match.group(1)), float(pi_match.group(1))


def main() -> None:
    if not os.path.exists(EXECUTABLE):
        print(f"Blad: nie znaleziono pliku '{EXECUTABLE}'.")
        print("Najpierw skompiluj main.cpp poleceniem:")
        print("  g++ -std=c++17 -O3 -pthread main.cpp -o pi_calc")
        sys.exit(1)

    results = {n: {"threads": [], "times": [], "pis": []} for n in N_VALUES}
    total_runs = len(N_VALUES) * len(THREAD_COUNTS)
    current_run = 0

    with open(CSV_FILE, mode="w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(["N", "Watki", "Czas_s", "PI"])

        for n_val in N_VALUES:
            print(f"\n=== Testy dla N = {n_val:,}".replace(",", " ") + " ===")
            for t in THREAD_COUNTS:
                current_run += 1
                elapsed, pi_val = run_benchmark(n_val, t)
                results[n_val]["threads"].append(t)
                results[n_val]["times"].append(elapsed)
                results[n_val]["pis"].append(pi_val)
                writer.writerow([n_val, t, f"{elapsed:.6f}", f"{pi_val:.15f}"])

                print(
                    f"[{current_run}/{total_runs}] N={n_val} | watki={t:2d} "
                    f"| czas={elapsed:.6f} s | PI={pi_val:.12f}"
                )

    print("\n=== Podsumowanie: najkrotszy czas ===")
    for n_val in N_VALUES:
        times = results[n_val]["times"]
        threads = results[n_val]["threads"]
        min_time = min(times)
        best_thread = threads[times.index(min_time)]
        print(
            f"N = {n_val:,}".replace(",", " ")
            + f" -> min czas: {min_time:.6f} s przy {best_thread} watkach"
        )

    # Rysowanie wykresu
    plt.figure(figsize=(10, 6))
    for n_val in N_VALUES:
        label = f"N = {n_val:,}".replace(",", " ")
        plt.plot(
            results[n_val]["threads"],
            results[n_val]["times"],
            marker="o",
            markersize=3.5,
            linewidth=1.8,
            label=label,
        )

    plt.title("Zaleznosc czasu obliczania liczby PI od liczby watkow")
    plt.xlabel("Liczba watkow")
    plt.ylabel("Czas obliczen [s]")
    plt.xticks(range(0, 51, 5))
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(PLOT_FILE, dpi=300)
    print(f"\nZapisano wyniki do: {CSV_FILE}")
    print(f"Zapisano wykres do: {PLOT_FILE}")
    plt.show()


if __name__ == "__main__":
    main()