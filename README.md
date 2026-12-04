# Restaurant Table, Order & Kitchen Queue Manager

**Pranav Anil Singh**

## Project links

| Artifact | Link |
|---|---|
| GitHub repository | https://github.com/Pranavxoxo/CSC6021-Restaurant-Manager |
| YouTube presentation and demonstration | https://youtu.be/C1WI-fDJqCs |
| LinkedIn portfolio post | https://lnkd.in/p/gTk5K8Da |

The three public artifacts cross-link to each other, as the brief requires: the
LinkedIn post links to GitHub and YouTube, this README links to YouTube and
LinkedIn, and the YouTube description links back to GitHub and LinkedIn.

---

A menu-driven C++ application that runs a restaurant service floor: seating parties,
building orders, pushing tickets through a kitchen rail, taking payment, and reporting
on it afterwards. Every container it relies on — queue, stack, hash table and dynamic
array — is implemented from scratch and templated. No STL container holds domain data.

---

## Diagrams

Every diagram is generated from the headers themselves rather than drawn by hand, so
it cannot drift away from the code it documents.

### Figure 1 — Organisational / system architecture

![Organisational and system architecture](docs/diagrams/uml-architecture.png)

The six layers and what each is allowed to depend on. Dependencies point one way only:
`ui` → `core` → `domain` → `ds`. Nothing in `ds` or `domain` knows the application exists.
Editable source: [`01-architecture.drawio`](docs/diagrams/01-architecture.drawio).

### Figure 2 — Relationships: inheritance and composition

![Inheritance and composition relationships](docs/diagrams/uml-relationships.png)

Both inheritance hierarchies, the composition edges out of `Restaurant`, and the
cascading template instantiation `HashMap<int, Stack<string>>`. Hollow triangles are
inheritance; filled diamonds are composition, labelled with their multiplicity.
Editable source: [`02-relationships.drawio`](docs/diagrams/02-relationships.drawio).

### Figure 3 — Class diagram, one class per page

[`docs/diagrams/class-diagrams/`](docs/diagrams/class-diagrams/) holds all twenty
classes as separate pages, each showing its full private and public compartments —
every attribute, every operation, with parameter and return types.

| Group | Classes |
|---|---|
| Custom data structures | [Queue](docs/diagrams/class-diagrams/uml-01-queue.png) · [Stack](docs/diagrams/class-diagrams/uml-02-stack.png) · [HashMap](docs/diagrams/class-diagrams/uml-03-hashmap.png) · [ArrayList](docs/diagrams/class-diagrams/uml-04-arraylist.png) |
| Menu hierarchy | [MenuItem](docs/diagrams/class-diagrams/uml-05-menuitem.png) · [FoodItem](docs/diagrams/class-diagrams/uml-06-fooditem.png) · [BeverageItem](docs/diagrams/class-diagrams/uml-07-beverageitem.png) · [SpecialItem](docs/diagrams/class-diagrams/uml-08-specialitem.png) |
| Order hierarchy | [Order](docs/diagrams/class-diagrams/uml-09-order.png) · [DineInOrder](docs/diagrams/class-diagrams/uml-10-dineinorder.png) · [TakeoutOrder](docs/diagrams/class-diagrams/uml-11-takeoutorder.png) · [OrderLine](docs/diagrams/class-diagrams/uml-12-orderline.png) |
| Supporting records | [Money](docs/diagrams/class-diagrams/uml-13-money.png) · [Table](docs/diagrams/class-diagrams/uml-14-table.png) · [KitchenTicket](docs/diagrams/class-diagrams/uml-15-kitchenticket.png) · [Payment](docs/diagrams/class-diagrams/uml-16-payment.png) · [ActionRecord](docs/diagrams/class-diagrams/uml-17-actionrecord.png) |
| Application layer | [Restaurant](docs/diagrams/class-diagrams/uml-18-restaurant.png) · [Persistence](docs/diagrams/class-diagrams/uml-19-persistence.png) · [MenuSystem](docs/diagrams/class-diagrams/uml-20-menusystem.png) |

Notation used on every page: `+` public, `−` private, `{query}` a `const` member
function, `{abstract}` pure virtual, `{virtual}` overridable, `{override}` an override
of a base declaration. Editable source: [`class-pages.drawio`](docs/diagrams/class-pages.drawio),
twenty pages in one file.

The two single-sheet SVG versions are kept as well, for when the whole model needs to
be seen at once: [`01-architecture-uml.svg`](docs/diagrams/01-architecture-uml.svg) and
[`02-class-uml.svg`](docs/diagrams/02-class-uml.svg).

### Slide deck

[`docs/Restaurant-Manager-Presentation.pptx`](docs/Restaurant-Manager-Presentation.pptx) —
twenty-seven slides, including ten walkthrough slides built from real captured program
output. Every slide carries speaker notes. Regenerate with `tools/deck/build.js`
(see [`tools/deck/README.md`](tools/deck/README.md)).

### Project poster

| File | Format |
|---|---|
| [`docs/poster.svg`](docs/poster.svg) | A0 portrait, vector |
| [`docs/ACCA-Poster-Restaurant-Manager.pptx`](docs/ACCA-Poster-Restaurant-Manager.pptx) | 48″ × 36″ landscape, editable |
| [`docs/ACCA-Poster-Restaurant-Manager.jpg`](docs/ACCA-Poster-Restaurant-Manager.jpg) | the same poster as an image |

Regenerate the generated artefacts from source:

```bash
python3 tools/make_uml.py      # the two SVG figures
python3 tools/make_poster.py   # the A0 poster
node    tools/poster-acca/poster.js   # the ACCA poster
node    tools/deck/build.js           # the slide deck
```

Each generator checks that every line of text fits inside its box and reports any that
do not, so a diagram cannot silently ship with clipped or overlapping labels.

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

## A guided tour

Prefer to watch? The full walkthrough and live demonstration is on YouTube:
**[Restaurant Table, Order & Kitchen Queue Manager — C++](https://youtu.be/C1WI-fDJqCs)**

### 1. See it run (about five minutes)

```bash
make && make run
```

Then, at the prompts:

| Step | Type | What it shows |
|---|---|---|
| 1 | `9` then `1` | Generates a realistic demo set — menu, tables, orders — so there is something to work with |
| 2 | `6` then `1` | The floor plan. Which tables are free, occupied or reserved |
| 3 | `1` then `5` | Open a dine-in order. It seats the party and marks the table occupied in one step |
| 4 | `2` then `1` | Add items to that order |
| 5 | `2` then `2` | Send it to the kitchen. The order is now a ticket on the rail |
| 6 | `6` then `4` | The kitchen rail, in arrival order. This is the queue, visible |
| 7 | `2` then `3` | Cook the next ticket — always the oldest, never the one you just sent. That is FIFO doing its job |
| 8 | `2` then `5`, `6` | Serve, then take payment. Dine-in parties of six or more pick up 18% gratuity automatically |
| 9 | `2` then `7` | Undo. The last action reverses; older ones do not. That is the stack |
| 10 | `8` then `1` | The benchmark, at several dataset sizes |
| 11 | `0` | Exit. It saves and releases every allocation |

### 2. Read the code, in this order

The project is about 2,950 lines of C++ across 25 headers and 18 translation units.
Read it bottom-up — the containers first, then what is stored in them, then what
drives it:

| Order | File | What to notice |
|---|---|---|
| 1 | [`include/ds/Queue.h`](include/ds/Queue.h) + [`.tpp`](include/ds/Queue.tpp) | A templated linked queue. Both ends tracked, so `enqueue` and `dequeue` are O(1). Rule of Three in full: destructor, copy constructor, copy assignment |
| 2 | [`include/ds/Stack.h`](include/ds/Stack.h), [`ArrayList.h`](include/ds/ArrayList.h) | The same pattern again. `ArrayList` adds capacity doubling and a stable merge sort |
| 3 | [`include/ds/HashMap.h`](include/ds/HashMap.h) + [`.tpp`](include/ds/HashMap.tpp) | Separate chaining, rehash at load factor 0.75, and `longestChain()` so the worst case can be reported rather than assumed |
| 4 | [`include/domain/Money.h`](include/domain/Money.h) | Integer cents, never a `double`. 0.10 has no exact binary representation, so money that round-trips through a `double` does not always come back |
| 5 | [`include/domain/MenuItem.h`](include/domain/MenuItem.h) → [`FoodItem.h`](include/domain/FoodItem.h), [`BeverageItem.h`](include/domain/BeverageItem.h), [`SpecialItem.h`](include/domain/SpecialItem.h) | An abstract base with pure virtual `category()`, `clone()` and `printDetails()`. `clone()` is a virtual copy constructor — it is what lets the owner copy a `MenuItem*` without knowing which subtype it holds |
| 6 | [`include/domain/Order.h`](include/domain/Order.h) → [`DineInOrder.h`](include/domain/DineInOrder.h), [`TakeoutOrder.h`](include/domain/TakeoutOrder.h) | The second hierarchy. The base computes a subtotal; each subtype overrides `total()` — gratuity for dine-in, a packaging fee for takeout |
| 7 | [`include/core/Restaurant.h`](include/core/Restaurant.h) | The composition root, and the single most important file. It owns every container, and its destructor is what makes the whole program leak-free |
| 8 | [`src/Restaurant.cpp`](src/Restaurant.cpp) | The service workflow, and every invariant: a paid order rejects new items, a cancelled order frees its table, a ticket cannot be served before it is cooked |
| 9 | [`include/io/Persistence.h`](include/io/Persistence.h), [`src/Persistence.cpp`](src/Persistence.cpp) | CSV save and load. Note that lines are restored **before** status is applied — a `PAID` order would reject them in the other order |
| 10 | [`src/MenuSystem.cpp`](src/MenuSystem.cpp) | All the input handling and printing, and nothing else. `Restaurant` never prints; `MenuSystem` never computes a total |
| 11 | [`src/main.cpp`](src/main.cpp) | Four lines of wiring. 33 lines in the file, and it does almost nothing — that is the point |

### 3. Check the claims

Nothing above has to be taken on trust:

```bash
make tests                                   # 149 checks across five suites
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bin/restaurant   # zero warnings
leaks --atExit -- ./bin/restaurant           # macOS: zero leaks
```

| If you want to verify | Read |
|---|---|
| The containers behave and deep-copy | [`tests/ds_smoke.cpp`](tests/ds_smoke.cpp) |
| Polymorphism and `clone()` actually dispatch | [`tests/domain_smoke.cpp`](tests/domain_smoke.cpp) |
| The service rules hold under sequence | [`tests/workflow_smoke.cpp`](tests/workflow_smoke.cpp) |
| Ownership and Rule of Three on the root | [`tests/restaurant_smoke.cpp`](tests/restaurant_smoke.cpp) |
| A save reloads to exactly the same state | [`tests/persistence_smoke.cpp`](tests/persistence_smoke.cpp) |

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
  perf/    Benchmark
  ui/      MenuSystem
src/       one .cpp per class, plus main.cpp
tests/     five test suites
docs/
  diagrams/
    class-diagrams/   twenty class pages, one PNG per class
    class-pages.drawio, 01-architecture.drawio, 02-relationships.drawio
    the two single-sheet SVGs and their PNG exports
  the slide deck, and the poster in three formats
tools/
  make_uml.py, make_poster.py   the SVG figures and the A0 poster
  poster-acca/                  the ACCA-format poster
  deck/                         the slide deck, and its layout checker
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
