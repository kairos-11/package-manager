#include <iostream>
#include <fstream>
#include <chrono>
#include <memory>
#include <vector>
#include <thread>
#include <mutex>
#include "../src/model/repository/PackageRepository.h"
#include "../src/model/entities/Package.h"
#include "../src/model/services/PackageManagerService.h"

using Clock = std::chrono::high_resolution_clock;
using ms = std::chrono::duration<double, std::milli>;


std::shared_ptr<Package> makeAux(const std::string& name, size_t version) {
    auto p = std::make_shared<Package>(name, "bench", version, version);
    p->setType(PackageType::AUXILIARY);
    p->setInstalled(true);
    return p;
}

std::shared_ptr<Package> makeMain(
    const std::string& name,
    size_t version,
    const std::vector<std::string>& deps
) {
    auto p = std::make_shared<Package>(name, "bench", version, version);
    p->setType(PackageType::MAIN);
    p->setInstalled(true);
    for (const auto& d : deps)
        p->addRequiredPackage(d);
    return p;
}


int main() {
    std::ofstream out("benchmark_clean_unused.csv");
    out << "packages,threads,single_ms,parallel_ms\n";

    std::vector<size_t> sizes;
    for (size_t i = 10000; i <= 1000000; i += 10000)
        sizes.push_back(i);

    const size_t maxThreads = std::thread::hardware_concurrency();
    PackageManagerService service;

    size_t prev = 0;
    for (size_t N : sizes) {
        auto t_build_start = Clock::now();

        for (size_t i = prev; i < N; ++i) {
            service.getRepository()->addPackage(makeAux("lib" + std::to_string(i), 1), false);
        }

        for (size_t i = prev / 2; i < N / 2; ++i) {
            service.getRepository()->addPackage(makeMain(
                "app" + std::to_string(i),
                1,
                {"lib" + std::to_string(i)}
            ), false);
        }
        prev = N;

        auto t_build_end = Clock::now();
        std::cout << "Build N=" << N
                  << " took " << ms(t_build_end - t_build_start).count() << " ms\n";

        service.cleanUnusedAuxiliaryPackages();
        service.cleanUnusedAuxiliaryPackagesParallel();

        for (size_t threads = 1; threads <= maxThreads; threads *= 2) {
            for (auto& p : service.getRepository()->getAllPackages())
                p->setInstalled(true);

            auto t1 = Clock::now();
            service.cleanUnusedAuxiliaryPackages();
            auto t2 = Clock::now();
            double singleMs = ms(t2 - t1).count();

            for (auto& p : service.getRepository()->getAllPackages())
                p->setInstalled(true);

            auto t3 = Clock::now();
            service.cleanUnusedAuxiliaryPackagesParallel(threads);
            auto t4 = Clock::now();
            double parallelMs = ms(t4 - t3).count();

            std::cout
                << "N=" << N
                << " threads=" << threads
                << " single=" << singleMs << " ms"
                << " parallel=" << parallelMs << " ms"
                << " speedup=" << (singleMs / parallelMs) << "x\n";

            out << N << ","
                << threads << ","
                << singleMs << ","
                << parallelMs << "\n";
        }
    }

    std::cout << "\nBenchmark saved to benchmark_clean_unused.csv\n";
    return 0;
}