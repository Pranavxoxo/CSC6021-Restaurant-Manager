// Exercises the composition root: ownership, deep copy (Rule of Three),
// the full service workflow, undo, search and reports.

#include <iostream>
#include <string>
#include "../include/core/Restaurant.h"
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

static void seed(Restaurant& r) {
    r.addMenuItem(new FoodItem(101,     "Spicy Chicken Curry", Money(16,95), 14, false, 3));
    r.addMenuItem(new FoodItem(102,     "Garden Salad",        Money(9,50),   6, true,  0));
    r.addMenuItem(new BeverageItem(201, "Iced Tea",            Money(3,00),   2, 20,   false));
    r.addMenuItem(new SpecialItem(301,  "Chef Tasting Plate",  Money(24,00), 12, 25.0, 8, "21:00"));
    for (int n = 1; n <= 6; ++n) r.addTable(Table(n, n <= 3 ? 2 : 8));
}

int main() {
    std::cout << "=== Setup ===\n";
    Restaurant bistro("Concordia Bistro");
    seed(bistro);
    check(bistro.menuSize() == 4,  "four menu items loaded");
    check(bistro.tableCount() == 6, "six tables on the floor");
    check(!bistro.addMenuItem(new FoodItem(101, "Dup", Money(1,0), 1, false, 0)),
          "duplicate menu id rejected without leaking");

    std::cout << "=== Table selection picks the smallest that fits ===\n";
    check(bistro.findFreeTableFor(2) == 1, "party of 2 gets a 2-top, not an 8-top");
    check(bistro.findFreeTableFor(7) == 4, "party of 7 gets the first 8-top");
    check(bistro.findFreeTableFor(99) == 0, "no table fits a party of 99");

    std::cout << "=== Service workflow ===\n";
    int orderId = bistro.openDineInOrder(4, "Maria", 7);
    check(orderId == 5001,                        "first order id issued");
    check(bistro.findTable(4)->getStatus() == TableStatus::Occupied, "table occupied on seating");

    bistro.addItemToOrder(orderId, 101, 2);
    bistro.addItemToOrder(orderId, 201, 7);
    bistro.addItemToOrder(orderId, 301, 1);
    check(bistro.findOrder(orderId)->lineCount() == 3, "three lines on the order");

    check(bistro.sendToKitchen(orderId),          "order sent to the kitchen");
    check(bistro.kitchenQueueLength() == 1,       "one ticket on the rail");
    check(bistro.findOrder(orderId)->getStatus() == OrderStatus::SentToKitchen,
          "status moved to SENT_TO_KITCHEN");

    KitchenTicket cooked;
    check(bistro.cookNextTicket(cooked),          "ticket cooked FIFO");
    check(cooked.getPrepMinutes() == 16,          "prep time is the slowest dish (curry 16m)");
    check(bistro.findOrder(orderId)->getStatus() == OrderStatus::Ready, "order now READY");

    check(bistro.serveOrder(orderId),             "order served");
    check(bistro.payOrder(orderId, Money(15,0), PaymentMethod::Card, "xxxx-4242"), "order paid");
    check(bistro.findTable(4)->getStatus() == TableStatus::Free, "table freed after payment");
    check(bistro.completedCount() == 1,           "completed-order history recorded it");
    check(bistro.paymentCount() == 1,             "payment recorded");

    std::cout << "=== Undo ===\n";
    int second = bistro.openTakeoutOrder("Guest-77", "18:45");
    bistro.addItemToOrder(second, 102, 3);
    check(bistro.findOrder(second)->lineCount() == 1, "takeout has one line");
    check(bistro.canUndo(),                           "undo is available");
    check(bistro.peekUndoLabel().find("Garden Salad") != std::string::npos,
          "undo label names the action");
    check(bistro.undoLast(),                          "undo executed");
    check(bistro.findOrder(second)->lineCount() == 0, "the added line was reversed");

    std::cout << "=== Partial undo of a repeated add ===\n";
    bistro.addItemToOrder(second, 102, 3);
    bistro.addItemToOrder(second, 102, 2);            // merges to 5
    check(bistro.findOrder(second)->lineAt(0).getQuantity() == 5, "quantities merged to 5");
    bistro.undoLast();
    check(bistro.findOrder(second)->lineAt(0).getQuantity() == 3,
          "undo removes only the last 2, leaving 3");

    std::cout << "=== Search ===\n";
    ArrayList<int> byStatus, byName, byTable;
    bistro.findOrdersByStatus(OrderStatus::Paid, byStatus);
    check(byStatus.size() == 1,                   "one paid order found");
    bistro.findMenuItemsByName("tea", byName);
    check(byName.size() == 1 && byName[0] == 201, "case-insensitive name search finds Iced Tea");
    bistro.findOrdersByTable(4, byTable);
    check(byTable.size() == 1,                    "order found by table number");

    std::cout << "=== Reports ===\n";
    Money food, beverage, special;
    bistro.salesByCategory(food, beverage, special);
    check(food == Money(33,90),      "food revenue 2 x 16.95");
    check(beverage == Money(26,25),  "beverage revenue 7 x 3.75 (20oz upcharge)");
    check(special == Money(18,0),    "special revenue 1 x 18.00 (25% off)");
    check(bistro.totalTips() == Money(15,0), "tips totalled");

    ArrayList<int> ids; ArrayList<long> revenue;
    bistro.rankItemsBySales(ids, revenue);
    check(ids.size() == 3,           "three distinct items sold");
    check(ids[0] == 101,             "ranked report puts the curry first");
    check(revenue[0] >= revenue[1],  "revenue is in descending order");

    std::cout << "=== Rule of Three on the composition root ===\n";
    Restaurant copy = bistro;                         // copy constructor
    check(copy.menuSize() == bistro.menuSize(),       "copy has the same menu size");
    check(copy.orderCount() == bistro.orderCount(),   "copy has the same orders");

    copy.removeMenuItem(101);
    copy.addItemToOrder(second, 102, 10);
    check(bistro.menuSize() == 4,                     "original menu untouched by copy's delete");
    check(bistro.findOrder(second)->lineAt(0).getQuantity() == 3,
          "original order untouched by copy's edit");
    check(copy.findMenuItem(101) == nullptr,          "copy really did delete its own item");

    Restaurant assigned("Temp");
    assigned = bistro;                                // copy assignment
    check(assigned.menuSize() == 4,                   "assignment deep-copies the menu");
    check(assigned.totalSales() == bistro.totalSales(), "assignment copies the sales record");

    std::cout << "=== Hash diagnostics (for the performance report) ===\n";
    std::cout << "  buckets=" << bistro.hashBucketCount()
              << "  collisions=" << bistro.hashCollisions()
              << "  longest chain=" << bistro.hashLongestChain()
              << "  load factor=" << bistro.hashLoadFactor() << "\n";
    check(bistro.hashLongestChain() <= 2, "chains stay short at this size");

    std::cout << "\n  " << bistro << "\n";

    std::cout << "\n" << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
