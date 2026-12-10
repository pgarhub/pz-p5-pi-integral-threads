/**
 * @file main.cpp
 * @brief Program obliczajacy przyblizona wartosc liczby PI metoda calkowania numerycznego
 *        z wykorzystaniem wielowatkowosci (std::thread) oraz wyrazen lambda.
 * @author Projekt jednoosobowy - Programowanie zaawansowane (P5)
 * @date 2026
 */

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <string>
#include <numeric>
#include <algorithm>

/**
 * @brief Oblicza przyblizona wartosc liczby PI metoda prostokatow z punktem srodkowym.
 * 
 * Funkcja dzieli przedzial calkowania [0, 1] na zadana liczbe podprzedzialow
 * i rozdziela obliczenia rownomiernie pomiedzy okreslona liczbe watkow POSIX/C++.
 * 
 * @param num_steps Liczba podzialow przedzialu calkowania (np. 1000000000).
 * @param num_threads Liczba watkow roboczych (np. od 1 do 50).
 * @return Przyblizona wartosc liczby PI.
 */
double calculate_pi_parallel(unsigned long long num_steps, unsigned int num_threads) {
    if (num_threads == 0) {
        num_threads = 1;
    }
    if (num_steps < num_threads) {
        num_threads = static_cast<unsigned int>(num_steps);
    }

    const double step = 1.0 / static_cast<double>(num_steps);
    std::vector<double> partial_sums(num_threads, 0.0);
    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    // Wyrazenie lambda wykonujace obliczenia dla przypisanego zakresu podprzedzialow
    auto worker = [step, &partial_sums](unsigned int thread_id, unsigned long long start, unsigned long long end) {
        double local_sum = 0.0; // Zmienna lokalna eliminuje problem False Sharing
        for (unsigned long long i = start; i < end; ++i) {
            double x = (static_cast<double>(i) + 0.5) * step;
            local_sum += 4.0 / (1.0 + x * x);
        }
        partial_sums[thread_id] = local_sum;
    };

    // Rownomierny podzial pracy miedzy watki (uwzgledniajac reszte z dzielenia)
    unsigned long long chunk_size = num_steps / num_threads;
    unsigned long long remainder = num_steps % num_threads;
    unsigned long long current_start = 0;

    for (unsigned int t = 0; t < num_threads; ++t) {
        unsigned long long current_end = current_start + chunk_size + (t < remainder ? 1 : 0);
        threads.emplace_back(worker, t, current_start, current_end);
        current_start = current_end;
    }

    // Oczekiwanie na zakonczenie pracy wszystkich watkow
    for (auto& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    double total_sum = std::accumulate(partial_sums.begin(), partial_sums.end(), 0.0);
    return total_sum * step;
}

/**
 * @brief Glowna funkcja programu.
 * 
 * Pobiera parametry z argumentow wiersza polecen (jesli podano) lub ze standardowego wejscia,
 * mierzy czas obliczen i wypisuje wynik na ekran.
 * 
 * @param argc Liczba argumentow wiersza polecen.
 * @param argv Tablica argumentow wiersza polecen: [1] liczba_krokow, [2] liczba_watkow.
 * @return Kod wyjscia programu (0 w przypadku powodzenia).
 */
int main(int argc, char* argv[]) {
    unsigned long long num_steps = 0;
    unsigned int num_threads = 1;

    if (argc >= 3) {
        try {
            num_steps = std::stoull(argv[1]);
            num_threads = static_cast<unsigned int>(std::stoul(argv[2]));
        } catch (const std::exception& e) {
            std::cerr << "Blad parsowania argumentow: " << e.what() << "\n";
            return 1;
        }
    } else {
        std::cout << "Podaj liczbe podzialow przedzialu calki (np. 100000000): ";
        if (!(std::cin >> num_steps) || num_steps == 0) {
            std::cerr << "Nieprawidlowa liczba podzialow.\n";
            return 1;
        }
        std::cout << "Podaj liczbe watkow (np. 1 - 50): ";
        if (!(std::cin >> num_threads) || num_threads == 0) {
            std::cerr << "Nieprawidlowa liczba watkow.\n";
            return 1;
        }
    }

    auto start_time = std::chrono::high_resolution_clock::now();
    double pi = calculate_pi_parallel(num_steps, num_threads);
    auto end_time = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << std::fixed << std::setprecision(15);
    std::cout << "Wynik PI: " << pi << "\n";
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Czas obliczen: " << elapsed.count() << " s\n";

    return 0;
}