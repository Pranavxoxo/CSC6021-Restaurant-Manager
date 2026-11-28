/*
 * Restaurant Table, Order & Kitchen Queue Manager
 * CSC-6021 Data Structures and Algorithms II - Individual OOP Portfolio Project
 * Pranav Anil Singh, Concordia University Chicago
 *
 * main() deliberately does almost nothing: it wires the four layers together
 * and hands control to the menu. Every rule lives in Restaurant, every file
 * operation in Persistence, every measurement in Benchmark, and every prompt
 * in MenuSystem.
 */

#include <iostream>
#include "../include/core/Restaurant.h"
#include "../include/io/Persistence.h"
#include "../include/perf/Benchmark.h"
#include "../include/ui/MenuSystem.h"

int main() {
    try {
        Restaurant     restaurant("Concordia Bistro");
        Persistence    store("data");
        PerformanceLog perfLog("data/performance.log");
        MenuSystem     ui(restaurant, store, perfLog);

        ui.startup();
        ui.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "\nFATAL: " << error.what()
                  << "\nThe program is closing without saving to avoid writing"
                     " damaged data.\n";
        return 1;
    }
}
