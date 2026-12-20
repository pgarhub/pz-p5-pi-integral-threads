/**
 * @file main.cpp
 * @brief Wielowatkowe obliczanie przyblizonej wartosci liczby PI
 *        metoda calkowania numerycznego (regula punktu srodkowego).
 *
 * Wykorzystuje biblioteke std::thread (model POSIX z flaga -pthread)
 * oraz wyrazenia lambda w standardzie C++17.
 */

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

/**
 * @brief Oblicza przyblizenie liczby PI z calki oznaczonej 4 / (1 + x^2) na [0, 1].
 *
 * Dzieli zakres [0, num_intervals) mozliwie rowno pomiedzy watki.
 * Kazdy watek sumuje swoj przedzial w lokalnej zmiennej (bez mutexow w petli),
 * a nastepnie zapisuje wynik do dedykowanego indeksu w wektorze partial_sums.
 *
 * @param num_intervals Liczba podprzedzialow calkowania (N).
 * @param requested_threads Zadana liczba watkow (T).
 * @return Przyblizona wartosc liczby PI.
 */
double calculate_pi(uint64_t num_intervals, unsigned int requested_threads) {
    // Zabezpieczenie: nie tworzymy wiecej watkow niz mamy przedzialow
    const unsigned int active_threads =
        (num_intervals < requested_threads)
            ? static_cast<unsigned int>(num_intervals)
            : requested_threads;

    const double dx = 1.0 / static_cast<double>(num_intervals);
    std::vector<double> partial_sums(active_threads, 0.0);
    std::vector<std::thread> threads;
    threads.reserve(active_threads);

    const uint64_t base_chunk = num_intervals / active_threads;
    const uint64_t remainder = num_intervals % active_threads;
    uint64_t chunk_start = 0;

    for (unsigned int t = 0; t < active_threads; ++t) {
        const uint64_t count = base_chunk + (t < remainder ? 1 : 0);
        const uint64_t chunk_end = chunk_start + count;

        // Przechwytujemy zmienne zakresu przez wartosc, a wektor przez referencje.
        // Kazdy watek pisze wylacznie do swojej komorki partial_sums[t].
        threads.emplace_back([t, chunk_start, chunk_end, dx, &partial_sums]() {
            double local_sum = 0.0;
            for (uint64_t i = chunk_start; i < chunk_end; ++i) {
                const double x = (static_cast<double>(i) + 0.5) * dx;
                local_sum += 4.0 / (1.0 + x * x);
            }
            partial_sums[t] = local_sum;
        });

        chunk_start = chunk_end;
    }

    // Czekamy, az wszystkie watki zakoncza prace
    for (auto& th : threads) {
        th.join();
    }

    double total_sum = 0.0;
    for (double part : partial_sums) {
        total_sum += part;
    }

    return total_sum * dx;
}

/**
 * @brief Funkcja glowna programu.
 *
 * Przyjmuje parametry z wiersza polecen: ./pi_calc <N> <watki>
 * albo pyta o nie uzytkownika, jesli nie podano argumentow.
 *
 * @param argc Liczba argumentow wywolania.
 * @param argv Tablica argumentow wywolania.
 * @return Kod zakonczenia programu (0 = sukces, 1 = blad).
 */
int main(int argc, char* argv[]) {
    uint64_t num_intervals = 0;
    unsigned int num_threads = 0;

    try {
        if (argc >= 3) {
            num_intervals = std::stoull(argv[1]);
            unsigned long parsed_threads = std::stoul(argv[2]);
            num_threads = static_cast<unsigned int>(parsed_threads);
        } else {
            std::cout << "Podaj liczbe podzialow N (bez apostrofow, np. 100000000): ";
            if (!(std::cin >> num_intervals)) {
                std::cerr << "Blad: nieprawidlowa liczba podzialow.\n";
                return 1;
            }
            std::cout << "Podaj liczbe watkow T (np. 4): ";
            if (!(std::cin >> num_threads)) {
                std::cerr << "Blad: nieprawidlowa liczba watkow.\n";
                return 1;
            }
        }
    } catch (const std::exception&) {
        std::cerr << "Blad: podano niepoprawne argumenty liczbowe.\n";
        return 1;
    }

    if (num_intervals == 0 || num_threads == 0) {
        std::cerr << "Blad: N oraz liczba watkow musza byc wieksze od 0.\n";
        return 1;
    }

    const auto start_time = std::chrono::steady_clock::now();
    const double pi = calculate_pi(num_intervals, num_threads);
    const auto end_time = std::chrono::steady_clock::now();

    const std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "Parametry: N = " << num_intervals
              << ", watki = " << num_threads << "\n";
    std::cout << std::fixed << std::setprecision(15)
              << "Wynik PI: " << pi << "\n";
    std::cout << std::setprecision(6)
              << "Czas obliczen [s]: " << elapsed.count() << "\n";

    return 0;
}