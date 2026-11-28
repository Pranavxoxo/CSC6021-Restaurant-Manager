// Save -> destroy -> reload -> verify, plus the corrupt-file cases the brief
// asks for (bad numbers, truncated records, unknown categories).

#include <iostream>
#include <fstream>
#include <string>
#include "../include/core/Restaurant.h"
#include "../include/io/Persistence.h"
#include "../include/perf/Benchmark.h"
#include "../include/domain/FoodItem.h"
#include "../include/domain/BeverageItem.h"
#include "../include/domain/SpecialItem.h"
#include "../include/domain/DineInOrder.h"

static int checks = 0, failures = 0;
static void check(bool ok, const std::string& label) {
    ++checks;
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << label << "\n";
    if (!ok) ++failures;
}

int main() {
    const std::string dir = "data/test";
    ::system(("mkdir -p " + dir).c_str());
    ::system(("rm -f " + dir + "/*.csv").c_str());

    std::cout << "=== Build, save ===\n";
    Restaurant original("Concordia Bistro");
    original.addMenuItem(new FoodItem(101,     "Spicy Chicken Curry", Money(16,95), 14, false, 3));
    original.addMenuItem(new BeverageItem(201, "Iced Tea",            Money(3,00),   2, 20, false));
    original.addMenuItem(new SpecialItem(301,  "Chef Tasting Plate",  Money(24,00), 12, 25.0, 8, "21:00"));
    for (int n = 1; n <= 6; ++n) original.addTable(Table(n, n <= 3 ? 2 : 8));

    int dineIn = original.openDineInOrder(4, "Maria", 7);
    original.addItemToOrder(dineIn, 101, 2);
    original.addItemToOrder(dineIn, 201, 7);
    int togo = original.openTakeoutOrder("Guest-77", "18:45");
    original.addItemToOrder(togo, 301, 1);

    original.sendToKitchen(dineIn);
    KitchenTicket cooked;
    original.cookNextTicket(cooked);
    original.serveOrder(dineIn);
    original.payOrder(dineIn, Money(15,0), PaymentMethod::Card, "xxxx-4242");

    const Money salesBefore = original.totalSales();
    const Money takeoutTotalBefore = original.findOrder(togo)->total();

    Persistence store(dir);
    PersistenceReport saved = store.saveAll(original);
    check(saved.succeeded, std::string("save succeeded: ") + saved.message);
    check(store.dataFilesExist(), "data files are on disk");

    std::cout << "=== Reload into a fresh object ===\n";
    Restaurant reloaded("placeholder");
    PersistenceReport loaded = store.loadAll(reloaded);
    check(loaded.succeeded,                  std::string("load succeeded: ") + loaded.message);
    check(reloaded.getName() == "Concordia Bistro", "restaurant name restored");
    check(reloaded.menuSize() == 3,          "3 menu items restored");
    check(reloaded.tableCount() == 6,        "6 tables restored");
    check(reloaded.orderCount() == 2,        "2 orders restored");
    check(reloaded.paymentCount() == 1,      "1 payment restored");

    std::cout << "=== Values survive the round trip exactly ===\n";
    check(reloaded.totalSales() == salesBefore,       "sales total identical to the cent");
    check(reloaded.findOrder(togo)->total() == takeoutTotalBefore,
          "takeout total identical (packaging fee intact)");
    check(reloaded.findOrder(dineIn)->getStatus() == OrderStatus::Paid,
          "paid status restored, and lines loaded before it was applied");
    check(reloaded.findOrder(dineIn)->lineCount() == 2, "both lines restored");

    const MenuItem* special = reloaded.findMenuItem(301);
    check(special != nullptr && special->category() == "SPECIAL", "subtype restored, not sliced");
    check(special != nullptr && special->sellingPrice() == Money(18,0),
          "discount still applied after reload -> polymorphism survived");

    const Order* restoredTakeout = reloaded.findOrder(togo);
    check(restoredTakeout != nullptr && restoredTakeout->serviceType() == "TAKEOUT",
          "takeout subtype restored");

    std::cout << "=== Ids continue, they do not restart ===\n";
    int nextId = reloaded.openTakeoutOrder("Guest-78", "19:00");
    check(nextId > togo, "new order id continues past the loaded maximum");

    std::cout << "=== Corrupt files are rejected cleanly ===\n";
    {
        std::ofstream bad((dir + "/menu.csv").c_str());
        bad << "FOOD,101,Broken Item,NOT_A_NUMBER,14,1,0,2\n";
    }
    Restaurant victim("victim");
    PersistenceReport badLoad = store.loadAll(victim);
    check(!badLoad.succeeded,                "non-numeric price is rejected");
    check(badLoad.message.find("not a whole number") != std::string::npos,
          "error message names the problem");
    check(victim.menuSize() == 0 && victim.orderCount() == 0,
          "failed load leaves a clean empty object, not half the file");

    {
        std::ofstream bad((dir + "/menu.csv").c_str());
        bad << "DESSERT,101,Mystery,500,5,1\n";
    }
    PersistenceReport unknown = store.loadAll(victim);
    check(!unknown.succeeded && unknown.message.find("unknown category") != std::string::npos,
          "unknown category is rejected by name");

    {
        std::ofstream bad((dir + "/menu.csv").c_str());
        bad << "FOOD,101\n";
    }
    PersistenceReport truncated = store.loadAll(victim);
    check(!truncated.succeeded, "truncated record is rejected");

    std::cout << "=== Missing directory does not crash ===\n";
    Persistence missing("data/does-not-exist");
    Restaurant empty("empty");
    PersistenceReport none = missing.loadAll(empty);
    check(none.succeeded && empty.menuSize() == 0,
          "absent files are treated as a first run, not an error");
    PersistenceReport cannotSave = missing.saveAll(original);
    check(!cannotSave.succeeded, "save into a missing directory reports failure");

    std::cout << "=== Timing instrumentation ===\n";
    PerformanceLog log(dir + "/performance.log");
    ArrayList<std::size_t> sizes;
    sizes.add(100); sizes.add(400); sizes.add(1600);
    Benchmark::runSuite(log, sizes);
    check(log.size() == 12, "4 operations x 3 dataset sizes recorded");
    check(log.appendToFile(), "performance log written to disk");

    std::cout << "\n" << log.render() << "\n";

    std::cout << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
