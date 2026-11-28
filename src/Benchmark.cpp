#include "../include/perf/Benchmark.h"
#include "../include/domain/FoodItem.h"
#include "../include/domain/BeverageItem.h"
#include "../include/domain/SpecialItem.h"
#include "../include/domain/DineInOrder.h"
#include "../include/domain/TakeoutOrder.h"
#include "../include/io/Persistence.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

// ---------------------------------------------------------------- Timer

Timer::Timer() : start_(std::chrono::high_resolution_clock::now()), running_(false) {}

void Timer::start() {
    start_   = std::chrono::high_resolution_clock::now();
    running_ = true;
}

double Timer::elapsedMillis() const {
    std::chrono::duration<double, std::milli> delta =
        std::chrono::high_resolution_clock::now() - start_;
    return delta.count();
}

double Timer::elapsedMicros() const { return elapsedMillis() * 1000.0; }

bool Timer::isRunning() const { return running_; }

// ---------------------------------------------------------------- PerfEntry

PerfEntry::PerfEntry()
    : timestamp(""), operation(""), datasetSize(0), elapsedMillis(0.0), interpretation("") {}

PerfEntry::PerfEntry(const std::string& ts, const std::string& op,
                     std::size_t size, double ms, const std::string& note)
    : timestamp(ts), operation(op), datasetSize(size), elapsedMillis(ms), interpretation(note) {}

// ---------------------------------------------------------------- log

PerformanceLog::PerformanceLog(const std::string& logPath)
    : entries_(), logPath_(logPath) {}

std::string PerformanceLog::nowStamp() {
    std::time_t now = std::time(nullptr);
    std::tm     local;
#if defined(_WIN32)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &local);
    return std::string(buffer);
}

void PerformanceLog::record(const std::string& operation, std::size_t datasetSize,
                            double elapsedMillis, const std::string& interpretation) {
    entries_.add(PerfEntry(nowStamp(), operation, datasetSize, elapsedMillis, interpretation));
}

std::size_t      PerformanceLog::size() const { return entries_.size(); }
const PerfEntry& PerformanceLog::at(std::size_t index) const { return entries_.at(index); }
void             PerformanceLog::clear() { entries_.clear(); }
const std::string& PerformanceLog::getLogPath() const { return logPath_; }
void PerformanceLog::setLogPath(const std::string& path) { logPath_ = path; }

std::string PerformanceLog::render() const {
    std::ostringstream out;
    out << "  " << std::left
        << std::setw(30) << "OPERATION"
        << std::right << std::setw(10) << "RECORDS"
        << std::setw(14) << "ELAPSED (ms)" << "   "
        << std::left << "INTERPRETATION" << "\n";
    out << "  " << std::string(96, '-') << "\n";
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        const PerfEntry& e = entries_[i];
        out << "  " << std::left << std::setw(30) << e.operation
            << std::right << std::setw(10) << e.datasetSize
            << std::setw(14) << std::fixed << std::setprecision(4) << e.elapsedMillis
            << "   " << std::left << e.interpretation << "\n";
    }
    return out.str();
}

bool PerformanceLog::appendToFile() const {
    std::ofstream out(logPath_.c_str(), std::ios::app);
    if (!out) return false;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        const PerfEntry& e = entries_[i];
        out << e.timestamp << " | " << e.operation << " | n=" << e.datasetSize
            << " | " << std::fixed << std::setprecision(4) << e.elapsedMillis << " ms"
            << " | " << e.interpretation << "\n";
    }
    return out.good();
}

// ---------------------------------------------------------------- Benchmark

void Benchmark::buildSynthetic(Restaurant& restaurant, std::size_t orderCount) {
    restaurant.clearAll();
    restaurant.addMenuItem(new FoodItem(101,     "Synthetic Curry",   Money(16,95), 14, false, 2));
    restaurant.addMenuItem(new FoodItem(102,     "Synthetic Salad",   Money(9,50),   6, true,  0));
    restaurant.addMenuItem(new BeverageItem(201, "Synthetic Tea",     Money(3,00),   2, 12,   false));
    restaurant.addMenuItem(new SpecialItem(301,  "Synthetic Special", Money(24,00), 12, 25.0,
                                           static_cast<int>(orderCount) + 1, "21:00"));
    for (int n = 1; n <= 40; ++n) restaurant.addTable(Table(n, (n % 4) + 2));

    // Takeout only: seating thousands of parties would exhaust the floor plan,
    // and the structures under test do not care which subtype is stored.
    const int menuIds[4] = { 101, 102, 201, 301 };
    for (std::size_t i = 0; i < orderCount; ++i) {
        int id = restaurant.openTakeoutOrder("Guest-" + std::to_string(i), "18:00");
        restaurant.addItemToOrder(id, menuIds[i % 4], static_cast<int>(i % 3) + 1);
        if (i % 2 == 0) {
            restaurant.sendToKitchen(id);
            KitchenTicket cooked;
            restaurant.cookNextTicket(cooked);
            restaurant.serveOrder(id);
            restaurant.payOrder(id, Money(2,00), PaymentMethod::Card, "xxxx-0000");
        }
    }
}

void Benchmark::runSuite(PerformanceLog& log, const ArrayList<std::size_t>& sizes) {
    for (std::size_t s = 0; s < sizes.size(); ++s) {
        const std::size_t n = sizes[s];
        Restaurant bench("Benchmark Kitchen");
        Timer timer;

        // 1. bulk insert - builds n orders through the hash table
        timer.start();
        buildSynthetic(bench, n);
        double buildMs = timer.elapsedMillis();
        log.record("Build + hash insert", n, buildMs,
                   "amortised O(1) per insert, plus occasional rehash");

        // 2. hash lookup - 1000 lookups by order id
        const int firstId = 5001;
        const int lastId  = firstId + static_cast<int>(n) - 1;
        timer.start();
        int found = 0;
        for (int repeat = 0; repeat < 1000; ++repeat) {
            int id = firstId + (repeat * 7919) % (n == 0 ? 1 : static_cast<int>(n));
            if (id <= lastId && bench.findOrder(id) != nullptr) ++found;
        }
        double lookupMs = timer.elapsedMillis();
        // 'found' is reported, not discarded: an unused result would let the
        // optimiser delete the whole loop and the measurement with it.
        log.record("Hash lookup x1000", n, lookupMs,
                   "flat as n grows -> consistent with O(1) average (" +
                   std::to_string(found) + " hits)");

        // 3. linear scan - search every order by status
        timer.start();
        ArrayList<int> paid;
        bench.findOrdersByStatus(OrderStatus::Paid, paid);
        double scanMs = timer.elapsedMillis();
        log.record("Linear scan by status", n, scanMs,
                   "grows in step with n -> O(n), the contrast case");

        // 4. ranked report - aggregation plus sort
        timer.start();
        ArrayList<int> ids; ArrayList<long> revenue;
        bench.rankItemsBySales(ids, revenue);
        double reportMs = timer.elapsedMillis();
        log.record("Ranked sales report", n, reportMs,
                   "O(n) aggregation over orders, then a sort of the item set");
    }
}

void Benchmark::runPersistenceSuite(PerformanceLog& log, Restaurant& restaurant,
                                    const std::string& directory) {
    Persistence store(directory);
    Timer timer;

    timer.start();
    PersistenceReport saved = store.saveAll(restaurant);
    log.record("Save all to CSV", restaurant.orderCount(), timer.elapsedMillis(),
               saved.succeeded ? "disk write, dominated by file I/O" : "SAVE FAILED");

    Restaurant reloaded("Reload Probe");
    timer.start();
    PersistenceReport loaded = store.loadAll(reloaded);
    log.record("Load all from CSV", reloaded.orderCount(), timer.elapsedMillis(),
               loaded.succeeded ? "parse plus rebuild of every structure" : "LOAD FAILED");
}
