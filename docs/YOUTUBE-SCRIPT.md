# YouTube presentation and demonstration — script

**Worth 20 points (§6).** The brief is blunt about what loses them:

> "The video must show that you understand the implementation; simply reading slide
> text is not sufficient." … "Explain what is happening while you run the program
> rather than silently clicking through menus."

Target length **14–16 minutes**. Every keystroke below has been run end to end; the
only errors that appear are the two you trigger on purpose.

---

## Before you hit record

```bash
cd ~/Documents/CSC6021-Restaurant-Manager && rm -rf data && mkdir -p data && make
```

Open and arrange: the deck (`docs/CSC6021-Restaurant-Manager.pptx`), a terminal with a
large font and a tall window, and a browser on the repository. Turn on Do Not Disturb.

`Cmd + Shift + 5` → **Options → pick your microphone** → Record Entire Screen.

---

## Part 1 — the deck (0:00 – 7:00)

| Time | Slide | What to say |
|---|---|---|
| 0:00 | 1 Title | Name, course, instructor. "Every container holding domain data is one I wrote — no STL container holds a domain object." |
| 0:40 | 2 Problem | Three queues of different shapes: parties, tickets, bills. Name your assigned domain explicitly. |
| 1:30 | 4 **Figure 1** | Five layers, each depending only on the one beneath. "Restaurant never prints; MenuSystem never computes a total. That's why `main()` is four lines." |
| 2:20 | 5 **Figure 2** | Walk the notation out loud — see `UML-EXPLANATION.md`. Hollow triangle = inheritance pointing at the parent; filled diamond = composition at the owner's end; italic = abstract; dashed corner box = template parameter. |
| 3:20 | 6 Containers | Why each one. "Separate chaining, not open addressing, because deletion unlinks a node with no tombstones." |
| 4:00 | 7 C++ features | Don't read it. Point at two rows: const correctness and the cascading template. |
| 4:40 | 8 Polymorphism | Read **one** row: the 20oz drink. "One menu row covers every size." |
| 5:20 | 9 Worked trace | The four steps of a hash lookup, with the real bucket numbers. |
| 6:00 | 11 Performance | "16× more data. The hash lookup barely moved; the scan grew ninefold." |
| 6:30 | 13 The two bugs | The catch-ordering one the compiler found; the FIFO one the tests didn't. |
| 6:50 | 14 Poster | Fifteen seconds. Say where it lives in the repo. |

---

## Part 2 — the live demonstration (7:00 – 13:30)

> Say what you expect to happen **before** each command, then run it. That is the
> difference between a demonstration and clicking.

### 7:00 — Build, and prove the templates compile

```bash
make clean && make && make tests
```

While it runs: "Zero warnings under `-Wall -Wextra`." When the tests finish, scroll to
the `ds_smoke` block and point at:

```
=== Cascading template: HashMap<int, Stack<string>> ===
  PASS  templated value stored by value
  PASS  nested structure is mutable in place
  PASS  original stack untouched (deep copy)
```

> **"That's the cascading template requirement — a template whose value type is
> another template. It isn't just declared, it's instantiated and tested."**

✅ *§6: custom template / cascading-template use*

### 7:50 — Start and seed

```bash
./bin/restaurant
```
Keys: **9** → **1** → *enter*

"No saved data, so it starts empty. Menu 9 generates synthetic records — nothing in
this project uses real personal or payment data."

### 8:10 — Polymorphism, on screen

Keys: **3** → **5** → *enter* → **0**

Point at three rows in the printed menu:

> **"Iced Tea's list price is $3.00 but it shows $3.75 — it's a 20-ounce drink and
> `BeverageItem::sellingPrice()` adds a 25% size upcharge. The Chef Tasting Plate is
> $24.00 list, showing $18.00, because `SpecialItem::sellingPrice()` subtracts its
> discount. The salad shows list price, because `FoodItem` doesn't override it.
>
> Same call — `item->sellingPrice()` — through a `MenuItem*`. Base class `MenuItem`,
> derived classes `FoodItem`, `BeverageItem` and `SpecialItem`. The caller never asks
> what type it's holding."**

✅ *§6: polymorphic behaviour, base and derived classes named*

### 8:50 — Create a record

Keys: **1** → **5** → **4** → **0** → `Maria` → **0**

"It suggests table 5 — the smallest free table that fits a party of four. A two-top
shouldn't take the eight-top a later group needs."

✅ *§6: add/create · a submenu*

### 9:20 — Service workflow and FIFO

Keys: **2** → **1** → `5005` → `101` → `2`
Keys: **2** → `5005`  (sends to kitchen — rail now has 3)
Keys: **3**

> **"It cooked order 5003, not mine. Two tickets were already ahead of it and the rail
> is strict FIFO — the oldest ticket leaves first regardless of who's watching."**

Keys: **3**, then **3** again — the third is your order 5005.
Keys: **5** → `5005` (serve), then **6** → `5005` → `10` → `2` → `xxxx-1111` (pay)

"Payment recorded, and the table released automatically."

✅ *§6: a second submenu*

### 10:30 — Operator overload

Keys: **3** → **1** → `5005` → *enter* → **0**

> **"That whole bill — header, line items, subtotal, tax, gratuity, total — comes from
> one `operator<<`. The header line is virtual, so a takeout order prints a customer
> and a pickup time where this one prints a table and a server."**

✅ *§6: operator overload · search/view*

### 11:00 — Getter and setter

Keys: **4** → **1** → `101` → `19.95` → **0**

> **"`setBasePrice` doesn't just assign — it validates, and throws on a negative price.
> The line printed before and after comes from the getters. Every attribute in this
> project is private; this is the only way in."**

✅ *§6: getter/setter interaction · update*

### 11:30 — Delete, then reports

Keys: **5** → **2** → `5002` → `103` → **0**
Keys: **6** → **5** → *enter* → **0**

Four reports: floor plan, sales by category, top items ranked, kitchen rail.

✅ *§6: delete/cancel · report operations*

### 12:00 — Invalid input

Type `abc` at the main menu, then `99`.

> **"Every prompt reads a whole line and parses it instead of using `cin >> int`. A
> stray letter can't leave the stream in a failed state and spin the menu forever —
> which is the classic bug in console programs. It just re-asks."**

✅ *§6: invalid input, no crash*

### 12:30 — Timing, and what it does not prove

Keys: **8** → **1** → *enter*

> **"Sixteen times the data. Hash lookup went from 0.0020 to 0.0022 milliseconds —
> essentially flat. The linear scan went from 0.0017 to 0.0150, about ninefold, roughly
> in step with n.
>
> This does **not** prove the hash is O(1). It's *consistent* with O(1). What supports
> the claim is the shape of the two curves as n grows — which is why the suite runs at
> several sizes, and why the linear scan is in there as the contrast case."**

Keys: **6** → *enter* → **0**

"Buckets, collisions, longest chain. Longest chain is the real worst case — while it
stays small, lookup behaves like O(1)."

✅ *§6: timing output, explained*

### 13:00 — Persistence

Keys: **7** → **1** → *enter* → **0**, then **0** to exit.

```bash
./bin/restaurant
```

"Startup reports exactly what it loaded — 6 menu items, 8 tables, 5 orders, 2 payments."

Keys: **3** → **1** → `5005` → *enter*

> **"Same totals, to the cent. Money is stored as integer cents, not a double — 0.10
> has no exact binary representation, so a bill summed in doubles drifts."**

Optionally `cat data/orders.csv` for five seconds.

✅ *§6: persistence proven by restart*

---

## Part 3 — repository and close (13:30 – 15:00)

Browser → https://github.com/Pranavxoxo/CSC6021-Restaurant-Manager

1. Landing page: README, both UML diagrams rendering inline.
2. **Click "commits"** and scroll. Say the dates out loud — development across several
   days, not one upload. ✅ *§6: commit history shown*
3. Open `docs/` to show the poster, the deck and the performance log.
4. Open one source file — `include/ds/HashMap.h` is a good one.

Finish on deck slides 15 and 16: the four lessons, and what you'd improve next.

---

## The YouTube listing

**Title**

```
Restaurant Table, Order & Kitchen Queue Manager — C++ Data Structures Portfolio Project
```

**Description** — §9 requires both links here.

```
A menu-driven C++17 application built on four hand-written templated data structures:
a queue for the kitchen rail, a stack for undo history, a hash table for order lookup,
and a dynamic array for order lines. No Standard Library container holds a domain object.

CSC-6021 Data Structures and Algorithms II — Individual OOP Portfolio Project
Instructor: Dr. Victor Govindaswamy
Concordia University Chicago

GitHub repository:
https://github.com/Pranavxoxo/CSC6021-Restaurant-Manager

LinkedIn post:
<paste after posting>

CHAPTERS
00:00  Introduction
00:40  The problem and the assigned domain
01:30  Figure 1 — system architecture UML
02:20  Figure 2 — class diagram UML
03:20  The four data structures, and why each
04:00  C++ and OOP features
04:40  Polymorphism
05:20  Worked trace of a hash lookup
06:00  Performance evidence
06:30  Two bugs and how they were found
07:00  Live demo — build and tests
07:50  Seeding and the menu
08:50  Creating an order
09:20  Kitchen queue and FIFO
10:30  Operator overloading
11:00  Getters and setters
11:30  Delete and reports
12:00  Invalid input handling
12:30  Timing and Big-O
13:00  Persistence across a restart
13:30  Repository and commit history
14:30  Conclusions

Covered: encapsulation, inheritance and runtime polymorphism, composition, Rule of
Three, operator overloading, templates and cascading templates, const correctness,
CSV persistence, exception handling, and std::chrono benchmarking.

149 tests, zero memory leaks, zero warnings under -Wall -Wextra.

#CPlusPlus #DataStructures #OOP #ComputerScience #SoftwareEngineering
```

**Set the video to Public**, or your instructor can't open it. Adjust the chapter
timestamps to your actual recording — YouTube only builds chapters if the first is
`00:00`, there are at least three, and they ascend.

---

## Checklist against §6

| Requirement | Where |
|---|---|
| Use the final PowerPoint | Part 1 |
| Main menu + at least two submenus | Records, Operations, Search, Update, Delete, Reports, Performance, Persistence |
| add/create, search/view, update, delete/cancel, report | 8:50 · 10:30 · 11:00 · 11:30 · 11:30 |
| One polymorphic behaviour, base and derived named | 8:10 |
| One operator overload | 10:30 |
| One template / cascading template | 7:00 |
| One getter/setter interaction | 11:00 |
| Persistence proven by restart | 13:00 |
| Invalid input without crashing | 12:00 |
| Timing output explained | 12:30 |
| Repository and commit history | 13:30 |
| Both UML diagrams explained | 1:30 and 2:20 |
| Description links GitHub and LinkedIn | listing above |
