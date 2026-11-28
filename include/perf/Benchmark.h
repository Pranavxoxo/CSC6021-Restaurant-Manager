#ifndef RESTAURANT_PERF_BENCHMARK_H
#define RESTAURANT_PERF_BENCHMARK_H

#include <chrono>
#include <string>
#include "../ds/ArrayList.h"
#include "../core/Restaurant.h"

/*
 * Timing and benchmarking.
 *
 * A measured millisecond count is evidence, not proof. A hash lookup that
 * takes 0.4 microseconds does not demonstrate O(1); it is consistent with
 * O(1). What actually supports the claim is the SHAPE of the curve as the
 * dataset grows - lookup time roughly flat while a linear scan climbs in
 * step with n - which is why every benchmark here runs at several sizes
 * rather than one.
 */

class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_;
    bool running_;

public:
    Timer();
    void   start();
    double elapsedMillis() const;        // since the last start()
    double elapsedMicros() const;
    bool   isRunning() const;
};

// One measured operation, as written to the performance log.
struct PerfEntry {
    std::string timestamp;
    std::string operation;
    std::size_t datasetSize;
    double      elapsedMillis;
    std::string interpretation;

    PerfEntry();
    PerfEntry(const std::string& timestamp, const std::string& operation,
              std::size_t datasetSize, double elapsedMillis,
              const std::string& interpretation);
};

class PerformanceLog {
private:
    ArrayList<PerfEntry> entries_;
    std::string          logPath_;

    static std::string nowStamp();

public:
    explicit PerformanceLog(const std::string& logPath = "data/performance.log");

    void record(const std::string& operation, std::size_t datasetSize,
                double elapsedMillis, const std::string& interpretation);

    std::size_t      size() const;
    const PerfEntry& at(std::size_t index) const;
    void             clear();

    std::string render() const;          // table for the screen
    bool        appendToFile() const;    // false if the file cannot be opened
    const std::string& getLogPath() const;
    void setLogPath(const std::string& path);
};

/*
 * Benchmark - runs the repeatable suite the Performance submenu offers.
 *
 * It works on a throwaway Restaurant built from synthetic records, so running
 * it never touches the user's real data.
 */
class Benchmark {
public:
    // Measures, at each dataset size: hash insert, hash lookup by id,
    // linear scan by status, and a ranked sales report (sort).
    static void runSuite(PerformanceLog& log, const ArrayList<std::size_t>& sizes);

    // Measures save and load against the given directory.
    static void runPersistenceSuite(PerformanceLog& log, Restaurant& restaurant,
                                    const std::string& directory);

    // Builds a synthetic restaurant of the requested size. No real names,
    // cards or contact details are ever generated.
    static void buildSynthetic(Restaurant& restaurant, std::size_t orderCount);
};

#endif // RESTAURANT_PERF_BENCHMARK_H
