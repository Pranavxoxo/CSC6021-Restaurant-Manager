// Exercises a realistic service workflow end to end: seat a party, build an
// order, send it to the kitchen, cook it FIFO, pay, and free the table.
// Also checks the invariants that protect the data from invalid operations.

#include <iostream>
#include <string>
#include "../include/ds/Queue.h"
#include "../include/ds/Stack.h"
#include "../include/ds/HashMap.h"
#include "../include/domain/DineInOrder.h"
#include "../include/domain/TakeoutOrder.h"
#include "../include/domain/Table.h"
#include "../include/domain/KitchenTicket.h"
#include "../include/domain/Payment.h"

static int checks = 0, failures = 0;
static void check(bool ok, const std::string& label) {
    ++checks;
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << label << "\n";
    if (!ok) ++failures;
}

int main() {
    std::cout << "=== Dine-in order, small party ===\n";
    DineInOrder small(5001, 1764000000L, 4, "Maria", 2);
    small += OrderLine(101, "Spicy Chicken Curry", Money(16,95), 2);
    small += OrderLine(201, "Iced Tea",            Money(3,00),  2);
    check(small.lineCount() == 2,                  "two distinct lines");
    check(small.subtotal() == Money(39,90),        "subtotal 2x16.95 + 2x3.00");
    check(small.serviceCharge() == Money(0,0),     "no auto-gratuity for a party of 2");

    small += OrderLine(101, "Spicy Chicken Curry", Money(16,95), 1);
    check(small.lineCount() == 2,                  "re-adding an item merges, no new line");
    check(small.lineAt(0).getQuantity() == 3,      "merged quantity is 3");

    std::cout << "=== Dine-in order, large party gets gratuity ===\n";
    DineInOrder big(5002, 1764000100L, 12, "Andre", 8);
    big += OrderLine(301, "Chef Tasting Plate", Money(18,00), 8);
    check(big.isLargeParty(),                      "party of 8 counts as large");
    check(big.subtotal() == Money(144,0),          "subtotal 8 x 18.00");
    check(big.serviceCharge() == Money(25,92),     "18% auto-gratuity applied");
    check(big.total() == Money(184,68),            "total = subtotal + tax + gratuity");

    std::cout << "=== Takeout charges packaging, not gratuity ===\n";
    TakeoutOrder togo(5003, 1764000200L, "Guest-77", "18:45", false);
    check(togo.serviceCharge() == Money(0,0),      "empty takeout charges nothing");
    togo += OrderLine(102, "Garden Salad", Money(9,50), 1);
    check(togo.serviceCharge() == Money(1,50),     "packaging fee once items exist");
    check(togo.serviceType() == "TAKEOUT",         "service type reported polymorphically");

    std::cout << "=== Polymorphism through Order* ===\n";
    Order* orders[2] = { &big, &togo };
    check(orders[0]->serviceCharge() > orders[1]->serviceCharge(),
          "same call, different charge rules");
    Order* cloned = orders[0]->clone();
    check(cloned->serviceType() == "DINEIN",       "clone keeps the concrete subtype");
    check(cloned->total() == big.total(),          "clone copies the lines deeply");
    delete cloned;

    std::cout << "=== Table invariants ===\n";
    Table t4(4, 4);
    check(t4.canSeat(4),                           "table for 4 seats a party of 4");
    check(!t4.canSeat(6),                          "table for 4 refuses a party of 6");
    t4.assign(5001, 2);
    check(t4.getStatus() == TableStatus::Occupied, "assignment occupies the table");

    bool threw = false;
    try { t4.assign(5099, 2); } catch (const std::logic_error&) { threw = true; }
    check(threw, "double-seating an occupied table is refused");

    threw = false;
    Table t2(2, 2);
    try { t2.assign(5100, 5); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "oversized party is refused");

    std::cout << "=== Kitchen queue is FIFO; escalation is the exception ===\n";
    Queue<KitchenTicket> line;
    line.enqueue(KitchenTicket(9001, 5001, 16, "3 items: Curry x3, Tea x2"));
    line.enqueue(KitchenTicket(9002, 5002, 12, "8 items: Tasting Plate x8"));
    line.enqueue(KitchenTicket(9003, 5003,  6, "1 item: Garden Salad"));
    check(line.size() == 3,                        "three tickets on the rail");
    check(line.peek().getTicketId() == 9001,       "oldest ticket is next out");

    KitchenTicket allergy(9004, 5003, 6, "REFIRE: Salad, no walnuts", 0);
    check(allergy.isUrgent(),                      "priority 0 is urgent");
    check(allergy < line.peek(),                   "urgent sorts ahead of routine");

    KitchenTicket cooking = line.dequeue();
    cooking.fire();
    check(cooking.isFired() && line.size() == 2,   "ticket fired and removed FIFO");

    std::cout << "=== Completed-order history is LIFO ===\n";
    Stack<int> history;
    history.push(5001); history.push(5002); history.push(5003);
    check(history.peek() == 5003,                  "most recent order on top");
    check(history.pop() == 5003,                   "undo reverses the latest action");

    std::cout << "=== Hash lookup by order id ===\n";
    HashMap<int, std::string> byId;
    byId.insert(5001, "table 4");
    byId.insert(5002, "table 12");
    byId.insert(5003, "takeout");
    check(byId.at(5002) == "table 12",             "O(1) average lookup by id");
    check(!byId.insert(5002, "duplicate"),         "duplicate order id rejected");

    std::cout << "=== Payment and status finality ===\n";
    Payment pay(7001, 5002, big.total(), Money(20,0), PaymentMethod::Card, "xxxx-4242");
    check(pay.grandTotal() == Money(204,68),       "grand total includes the tip");
    check(pay.tipPercent() > 10.0,                 "tip percentage computed");

    big.setStatus(OrderStatus::Served);
    big.setStatus(OrderStatus::Paid);
    threw = false;
    try { big.setStatus(OrderStatus::Open); } catch (const std::logic_error&) { threw = true; }
    check(threw, "a paid order cannot be reopened");

    threw = false;
    try { big += OrderLine(999, "Late Addition", Money(5,0), 1); }
    catch (const std::logic_error&) { threw = true; }
    check(threw, "a paid order refuses new items");

    t4.release();
    check(t4.getStatus() == TableStatus::Free,     "table freed after service");

    std::cout << "\n  --- a printed bill ---\n" << big << "\n";
    std::cout << "\n  --- the kitchen rail ---\n";
    line.forEach([](const KitchenTicket& t) { std::cout << "  " << t << "\n"; });

    std::cout << "\n" << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
