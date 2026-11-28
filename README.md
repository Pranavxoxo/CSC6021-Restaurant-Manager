# Restaurant Table, Order & Kitchen Queue Manager

**Pranav Anil Singh**
CSC-6021 — Data Structures and Algorithms II
Instructor: Dr. Victor Govindaswamy
Concordia University Chicago
Individual OOP Portfolio Project

**YouTube demo:** _(paste link)_

---

A menu-driven C++ application that runs a restaurant service floor: seating parties,
building orders, pushing tickets through a kitchen rail, taking payment, and reporting
on it afterwards. Every container it relies on — queue, stack, hash table and dynamic
array — is implemented from scratch and templated. No STL container holds domain data.

---

## Build and run

Requires a C++17 compiler (g++ or clang). Tested with Apple clang on macOS.

```bash
make            # builds bin/restaurant
make run        # builds and launches
make tests      # builds and runs all five test suites
make clean      # removes build output
```

Or without make:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bin/restaurant
```

The project compiles clean with `-Wall -Wextra`. A warning is treated as a defect.

On first run there is no saved data, so start with **menu 9 → 1** to generate a
realistic demo set, or **menu 1** to enter records by hand.

---

## What it does

| Menu | Purpose |
|---|---|
| 1. Records | Add food / beverage / special items, add tables, open dine-in or takeout orders |
| 2. Operations | Add items to an order, send to kitchen, cook next ticket, escalate, serve, take payment, undo |
| 3. Search / View | Find an order by id, by status, by table; find menu items by name; list everything |
| 4. Update | Change prices, rename items, toggle availability, change quantities, resize or reserve tables |
| 5. Delete / Cancel | Remove menu items or order lines, cancel an order (which frees its table) |
| 6. Reports | Floor plan, sales by category, top items ranked by revenue, kitchen rail status |
| 7. Persistence | Save, reload, timestamped backup, current file status |
| 8. Performance | Run the timing benchmark at several dataset sizes, view hash diagnostics, append to the log |
| 9. Demonstration | Generate synthetic demo records |
| 10. Administration | Rename, change data directory, clear data, build info |
| 0. Exit | Saves if there are unsaved changes, then releases all memory |

---

## Data structures, and why each one

| Structure | Where it is used | Why this one |
|---|---|---|
| `Queue<T>` | Kitchen ticket rail | Tickets are cooked in arrival order. FIFO is the requirement, and a linked queue can never report a false overflow the way a fixed array can. `enqueue`/`dequeue` are O(1). |
| `Stack<T>` | Undo history, completed orders | Only the most recent action can be safely reversed — an older one may have been built on top of it. That is LIFO by definition. |
| `HashMap<K,V>` | Order lookup by id | Orders are fetched by id constantly, from payment, search and reporting. O(1) average beats scanning a list. Separate chaining was chosen over open addressing because deletion unlinks a node with no tombstone bookkeeping. |
| `ArrayList<T>` | Order lines, menu, report tables | Contiguous storage with index access, and a stable merge sort at O(n log n) for the ranked report. |

All four own heap memory and therefore implement the **Rule of Three** — destructor,
copy constructor and copy-assignment operator — verified leak-free with `leaks`.

### Complexity worth discussing

| Operation | Complexity | Note |
|---|---|---|
| `HashMap::insert` / `at` | O(1) average, O(n) worst | Worst case only if every key collides; `longestChain()` reports the real worst case |
| `Queue::enqueue` / `dequeue` | O(1) | No shifting, both ends tracked |
| `Stack::push` / `pop` | O(1) | |
| `ArrayList::add` | O(1) amortised | Capacity doubles |
| `ArrayList::sort` | O(n log n) | Merge sort, stable |
| `Restaurant::escalateTicket` | O(n) | Deliberate: rebuilds the rail so the common dequeue path stays O(1) |
| `findOrdersByStatus` | O(n) | Kept as the contrast case in the benchmark |

---

## File format

All state is stored as CSV in the data directory (`data/` by default). **Money is
stored as an integer number of cents, never a decimal string**, so a saved total
reloads to exactly the same value.

Commas and pipes are stripped from text fields at the point of entry, so a typed
comma can never shift every later column.

### `meta.csv`
```
name,nextOrderId,nextTicketId,nextPaymentId
```

### `menu.csv`
One record per item. The first field selects the subtype and therefore how many
fields follow.
```
FOOD,id,name,priceCents,prepMinutes,available,vegetarian,spiceLevel
BEVERAGE,id,name,priceCents,prepMinutes,available,sizeOunces,alcoholic
SPECIAL,id,name,priceCents,prepMinutes,available,discountPercent,portionsRemaining,servedUntil
```

### `tables.csv`
```
number,seats,status,currentOrderId
```
`status` is `FREE`, `OCCUPIED` or `RESERVED`. `currentOrderId` is `0` when none.

### `orders.csv`
Base fields, then the line items, then a `|`, then the subtype fields.
```
TYPE,id,status,epochSeconds,lineCount[,itemId,itemName,unitPriceCents,quantity]...|subtype fields

DINEIN  subtype fields: tableNumber,serverName,partySize
TAKEOUT subtype fields: customerName,pickupSlot,prepaid
```
`status` is one of `OPEN`, `SENT_TO_KITCHEN`, `READY`, `SERVED`, `PAID`, `CANCELLED`.

### `payments.csv`
```
paymentId,orderId,amountCents,tipCents,method,reference
```
`method` is `CASH`, `CARD`, `MOBILE` or `GIFTCARD`. `reference` is synthetic
(e.g. `xxxx-4242`) — no real card data is ever stored.

### `performance.log`
Appended, never overwritten.
```
YYYY-MM-DD HH:MM:SS | operation | n=size | elapsed ms | interpretation
```

### Loading rules

- Lines are added to an order **before** its status is applied, because a `PAID`
  order rejects new items — the same guard that protects it at runtime.
- A failed load **clears the restaurant** rather than leaving half a file in memory,
  and reports which file and line failed.
- Missing files are treated as a first run, not an error.

---

## Performance

Measured with `std::chrono` on synthetic data in a throwaway restaurant, so the real
records are never touched. Representative run:

| Operation | n=100 | n=1600 | Growth |
|---|---|---|---|
| Hash lookup ×1000 | 0.0153 ms | 0.0227 ms | 1.5× |
| Linear scan by status | 0.0018 ms | 0.0247 ms | 13.7× |

The dataset grew 16×. The hash lookup barely moved; the linear scan grew almost in
step with n.

**A measurement is evidence, not proof.** A fast lookup does not demonstrate O(1) —
it is *consistent with* O(1). What supports the claim is the shape of the two curves
as n grows, which is why every benchmark runs at several sizes rather than one.

---

## Testing

```bash
make tests
```

| Suite | Checks | Covers |
|---|---|---|
| `ds_smoke` | 23 | FIFO/LIFO order, deep copy, empty-structure errors, duplicate keys, rehashing, `HashMap<int, Stack<string>>` |
| `domain_smoke` | 22 | Runtime polymorphism, virtual clone, operator overloads, validation, templated sort |
| `workflow_smoke` | 34 | Full service workflow, table invariants, status finality, gratuity and packaging rules |
| `restaurant_smoke` | 45 | Composition root, ownership, Rule of Three on the root, undo, search, reports |
| `persistence_smoke` | 25 | Save/reload exactness, corrupt files, truncated records, missing directories, timing |

**149 checks. Zero leaks** (`leaks --atExit`), zero warnings.

---

## Project structure

```
include/
  ds/      Queue, Stack, HashMap, ArrayList      (.h + .tpp, all templated)
  domain/  Money, MenuItem (+3), OrderLine, Order (+2), Table, KitchenTicket, Payment
  core/    Restaurant (composition root), ActionRecord
  io/      Persistence
  perf/    Timer, PerformanceLog, Benchmark
  ui/      MenuSystem
src/       one .cpp per class, plus main.cpp
tests/     five test suites
docs/diagrams/  the two UML deliverables
tools/     make_uml.py — regenerates the diagrams
```

`main()` is four lines of wiring. `Restaurant` never prints; `MenuSystem` never
computes a total. That separation is what keeps the application out of `main()`.

---

## Known limitations

- Kitchen escalation is O(n) by design; a binary heap would make it O(log n) but
  would slow the common path, which is a plain FIFO dequeue.
- The hash table never shrinks after a large dataset is cleared.
- CSV fields cannot contain commas; they are replaced with spaces on entry rather
  than escaped.
- All demonstration data is synthetic. No real personal, financial or payment data
  is stored anywhere in this project.
