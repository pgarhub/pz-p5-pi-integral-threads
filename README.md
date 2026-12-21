# Projekt P5 — Wielowątkowe obliczanie liczby $\pi$

Program w języku C++ (standard C++17) wyliczający przybliżoną wartość liczby $\pi$ metodą całkowania numerycznego (reguła punktu środkowego) z wykorzystaniem biblioteki `std::thread` (POSIX) oraz wyrażeń lambda.

$$\pi = \int_{0}^{1} \frac{4}{1 + x^2}\,dx$$

## Zawartość repozytorium
* `main.cpp` — kod źródłowy programu w C++ (obliczenia wielowątkowe, pomiar czasu w `chrono`, tryb `--benchmark` z zapisem CSV i wykresu SVG).
* `benchmark.py` — skrypt w Pythonie uruchamiający program dla $N \in \{10^8, 10^9, 3 \cdot 10^9\}$ i wątków od 1 do 50 oraz rysujący wykres `wykres_czas_watki.png`.
* `wyniki.csv` — tabela surowych wyników pomiarowych.
* `wykres_czas_watki.png` — wykres zależności czasu obliczeń od liczby wątków.
* `Doxyfile` / `html/` — konfiguracja oraz dokumentacja Doxygen.
* `dokumentacja.tex` / `dokumentacja.pdf` — sprawozdanie w LaTeX.

## Wymagania
* Kompilator C++ z obsługą C++17 i wątków POSIX (`g++`, np. MSYS2 UCRT64 lub Linux).
* Python 3 z biblioteką `matplotlib` (`pip install matplotlib` lub `pacman -S mingw-w64-ucrt-x86_64-python-matplotlib`).

## Kompilacja i uruchomienie

### 1. Kompilacja programu C++
```bash
g++ -std=c++17 -O3 -pthread main.cpp -o pi_calc
```

### 2. Pojedyncze uruchomienie
```bash
./pi_calc 100000000 4
```
Możesz też uruchomić `./pi_calc` bez argumentów i wpisać wartości z klawiatury.

### 3. Automatyczne testy i wykres

**Wersja w Pythonie (generuje `wyniki.csv` oraz `wykres_czas_watki.png`):**
```bash
python benchmark.py
```

**Wersja w samym C++ (generuje `wyniki.csv` oraz `wykres_czas_watki.svg`):**
```bash
./pi_calc --benchmark
```

