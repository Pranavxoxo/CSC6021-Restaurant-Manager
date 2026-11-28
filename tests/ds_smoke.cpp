// Smoke test for the data-structure layer.
// Verifies FIFO/LIFO order, deep-copy semantics (Rule of Three), empty-structure
// errors, duplicate-key rejection, and a cascading template instantiation.

#include <iostream>
#include <string>
#include "../include/ds/Queue.h"
#include "../include/ds/Stack.h"
#include "../include/ds/HashMap.h"

static int checks = 0, failures = 0;

static void check(bool condition, const std::string& label) {
    ++checks;
    if (condition) {
        std::cout << "  PASS  " << label << "\n";
    } else {
        ++failures;
        std::cout << "  FAIL  " << label << "\n";
    }
}

int main() {
    std::cout << "=== Queue ===\n";
    Queue<int> q;
    check(q.isEmpty(), "new queue is empty");
    q.enqueue(10); q.enqueue(20); q.enqueue(30);
    check(q.size() == 3,  "size tracks enqueues");
    check(q.peek() == 10, "peek returns the front");
    check(q.dequeue() == 10 && q.dequeue() == 20, "FIFO order preserved");

    Queue<int> qCopy = q;                      // copy constructor
    qCopy.enqueue(99);
    check(q.size() == 1 && qCopy.size() == 2,  "copy is deep, original unchanged");

    Queue<int> empty;
    bool threw = false;
    try { empty.dequeue(); } catch (const std::underflow_error&) { threw = true; }
    check(threw, "dequeue on empty queue throws");

    std::cout << "=== Stack ===\n";
    Stack<std::string> s;
    s.push("first"); s.push("second"); s.push("third");
    check(s.peek() == "third",  "peek returns the top");
    check(s.pop()  == "third",  "LIFO order preserved");

    Stack<std::string> sCopy;
    sCopy = s;                                 // copy assignment
    sCopy.pop();
    check(s.size() == 2 && sCopy.size() == 1,  "assignment is deep");

    threw = false;
    Stack<int> emptyStack;
    try { emptyStack.pop(); } catch (const std::underflow_error&) { threw = true; }
    check(threw, "pop on empty stack throws");

    std::cout << "=== HashMap ===\n";
    HashMap<int, std::string> orders;
    check(orders.insert(1001, "Table 4 - burger"),  "insert new key succeeds");
    check(!orders.insert(1001, "duplicate"),        "duplicate key rejected");
    orders.insert(1002, "Takeout - pasta");
    check(orders.contains(1002),                    "contains finds a live key");
    check(orders.at(1001) == "Table 4 - burger",    "at returns the stored value");
    check(orders.remove(1001) && !orders.contains(1001), "remove unlinks the entry");

    threw = false;
    try { orders.at(4040); } catch (const std::out_of_range&) { threw = true; }
    check(threw, "at on a missing key throws");

    // Force growth so rehashing is exercised, not just assumed.
    HashMap<int, int> big;
    for (int i = 0; i < 500; ++i) big.insert(i, i * 2);
    check(big.size() == 500,          "500 inserts all stored");
    check(big.bucketCount() > 101,    "table rehashed as it grew");
    check(big.loadFactor() <= 0.75,   "load factor held under threshold");
    check(big.at(499) == 998,         "values survive rehashing");

    std::cout << "=== Cascading template: HashMap<int, Stack<string>> ===\n";
    HashMap<int, Stack<std::string> > history;   // a template containing a template
    Stack<std::string> table7;
    table7.push("order placed");
    table7.push("item added");
    history.insert(7, table7);
    check(history.at(7).size() == 2,            "templated value stored by value");
    history.at(7).push("order closed");
    check(history.at(7).size() == 3,            "nested structure is mutable in place");
    check(table7.size() == 2,                   "original stack untouched (deep copy)");

    std::cout << "\n" << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
