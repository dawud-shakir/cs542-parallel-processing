// main.cpp
#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>      // getenv
#ifdef _OPENMP
  #include <omp.h>
#endif

// Work: approximate pi by numerical integration (embarrassingly parallel)
double integrate_pi(std::size_t n_steps) {
    const double step = 1.0 / static_cast<double>(n_steps);
    double sum = 0.0;

    #pragma omp parallel for reduction(+:sum) schedule(static)
    for (long long i = 0; i < static_cast<long long>(n_steps); ++i) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }
    return step * sum;
}

int main(int argc, char** argv) {
    // Allow user to set threads by CLI arg; otherwise use OMP_NUM_THREADS or runtime default.
    int threads_cli = (argc >= 2) ? std::atoi(argv[1]) : 0;

#ifdef _OPENMP
    if (threads_cli > 0) omp_set_num_threads(threads_cli);
    int max_threads = omp_get_max_threads();
    int set_threads = omp_get_max_threads();
#else
    int max_threads = 1, set_threads = 1;
#endif

    // Show what we’re using
    std::cout << "OpenMP "
#ifdef _OPENMP
              << "enabled (version " << _OPENMP << ")"
#else
              << "NOT enabled"
#endif
              << "\n";

    const char* env_threads = std::getenv("OMP_NUM_THREADS");
    std::cout << "OMP_NUM_THREADS=" << (env_threads ? env_threads : "(unset)") << "\n";
    std::cout << "Requested threads (argv[1])=" << (threads_cli ? std::to_string(threads_cli) : "(none)") << "\n";
    std::cout << "Runtime max threads=" << max_threads << "\n";
    std::cout << "Using threads=" << set_threads << "\n\n";

#ifdef _OPENMP
    // Quick “hello” to show thread IDs
    #pragma omp parallel
    {
        #pragma omp critical
        std::cout << "Hello from thread " << omp_get_thread_num()
                  << " of " << omp_get_num_threads() << "\n";
    }
    std::cout << "\n";
#endif

    // Timed work
    const std::size_t N = 200'000'000; // increase/decrease for your machine
    auto t0 = std::chrono::high_resolution_clock::now();
    double pi = integrate_pi(N);
    auto t1 = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> dt = t1 - t0;
    std::cout << "pi ≈ " << pi << "\n";
    std::cout << "Elapsed: " << dt.count() << " s\n";

#ifndef _OPENMP
    std::cout << "\n(Compile with OpenMP flags to enable multithreading.)\n";
#endif
    return 0;
}
