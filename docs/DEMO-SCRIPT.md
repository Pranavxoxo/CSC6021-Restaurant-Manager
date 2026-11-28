# Demo script and Q&A preparation

**Thursday, December 3, 2026** — approximately 8 minutes of demo, then 2 minutes of
instructor questions.

The brief is explicit: *"Be ready to compile/run the program, explain the UML, show
persistence and timing, and answer code questions without relying on another person."*
Required in the demo: **one normal workflow, one edge/error case, persistence reload,
timing output, and one OOP/DS design explanation.** All five are below.

---

## Before you start

Run this once so nothing compiles on camera:

```bash
cd ~/Documents/CSC6021-Restaurant-Manager && make clean && make && make tests
```

Then reset to an empty state so the demo starts predictably:

```bash
rm -rf data && mkdir -p data
```

Have open: the terminal (large font, tall window) and the two UML diagrams.

---

## Minute-by-minute

### 0:00–0:45 — What it is
"Restaurant table, order and kitchen queue manager. Menu-driven C++17. The point of
the project isn't the restaurant — it's that every container holding domain data is
one I wrote: a queue for the kitchen rail, a stack for undo, a hash table for order
lookup, and a dynamic array for order lines. No STL container holds a domain object."

Run `make` so they see it compile clean with `-Wall -Wextra`.

### 0:45–1:45 — Architecture UML (Figure 1)
Point at the five layers top to bottom. The sentence that matters:

> "Each layer only depends on the one beneath it. `Restaurant` never prints and
> `MenuSystem` never computes a total. That's why `main()` is four lines."

### 1:45–4:00 — NORMAL WORKFLOW (requirement 1)
Launch, then **9 → 1** to seed demo data.

Then walk one order end to end:
- **1 → 5** open a dine-in order. Point out it suggests the *smallest free table that
  fits* — "a party of two shouldn't take the eight-top a later group needs."
- **2 → 1** add items.
- **2 → 2** send to the kitchen. **6 → 4** show the rail — **three** tickets now, because
  the seeded data already had two waiting.
- **2 → 3** cook next. **It will cook order 5003, not yours.** This is the best thirty
  seconds in the demo — say:

  > "Notice it didn't cook my order. There were already two tickets ahead of mine, and
  > the rail is strict FIFO — the oldest ticket leaves first, regardless of who's
  > watching. My order waits its turn."

- **2 → 3** twice more to drain the rail. The third one is your order 5005, which is
  now READY.
- **2 → 5** serve 5005, **2 → 6** take payment (tip, method 2 = card, reference).
- Show the table freed automatically: **6 → 1**.

> **Do not skip the two extra cooks.** If you try to serve 5005 while it is still
> behind the other tickets, the program correctly refuses with *"the order must be
> READY before it can be served"*. That is the right behaviour, but it looks like a
> failure if you weren't expecting it.

Say while paying: *"Prep time is the slowest dish, not the sum — the line cooks in
parallel."*

### 4:00–5:00 — EDGE / ERROR CASE (requirement 2)
Three in about a minute:

1. At any menu, type `abc` → `!! 'abc' is not a whole number`, menu redisplays.
   Say: **"Every prompt reads a whole line and parses it instead of using `cin >> int`,
   so bad input can't leave the stream in a failed state and spin the menu forever."**
2. Try to pay the same order twice → refused, already paid.
3. **1 → 5** seat a party of 8 at a 2-top → refused with the capacity in the message.

### 5:00–6:00 — PERSISTENCE (requirement 3)
- **7** shows file status and that there are unsaved changes.
- **7 → 1** save. Note the counts.
- **0** to exit, then relaunch. Startup reports exactly what it loaded.
- **3 → 1** pull up the paid order — same totals, to the cent.

Say: *"Money is stored as integer cents, not a double. 0.10 has no exact binary
representation, so a bill summed in doubles drifts. Cents reload exactly."*

Then show `data/orders.csv` in another window for ten seconds.

### 6:00–7:15 — TIMING (requirement 4)
**8 → 1** runs the suite at n = 250 / 1000 / 4000.

Point at two rows and say the key line:

> "The dataset grows 16 times. The hash lookup stays flat at about 0.002 ms. The
> linear scan grows about nine times — roughly in step with n. **The timing doesn't
> prove the complexity class; it's consistent with it.** What supports the claim is the
> shape of the two curves, which is why the suite runs at several sizes."

Then **8 → 6** for hash diagnostics: buckets, collisions, longest chain. "Longest chain
is the real worst case. While it stays small, lookup behaves like O(1)."

### 7:15–8:00 — ONE DESIGN EXPLANATION (requirement 5)
Open the class diagram (Figure 2) and explain `clone()`:

> "`Restaurant` owns raw `MenuItem*` and `Order*`, so it needs the Rule of Three. But
> the copy constructor can't just copy the pointers — that's a shallow copy and a
> double free. And it can't `new FoodItem(...)` either, because at that point it only
> has a `MenuItem*` and doesn't know the concrete type. So every polymorphic class has
> a virtual `clone()`, and the copy asks each object to copy itself. The test proves
> it: delete an item from the copy, and the original is untouched."

---

## Questions you should expect

**"Why a hash table and not a sorted array or a tree?"**
Orders are fetched by id constantly — payment, search, every report. Lookup is the hot
path, and a hash table is O(1) average there. A sorted array would be O(log n) to find
and O(n) to insert in the middle. A BST would be O(log n) for both. I don't need
ordered traversal by id, so I paid nothing for ordering I wasn't using.

**"What's the worst case for your hash table?"**
O(n), if every key lands in one bucket. That's why the Performance submenu reports
`longestChain()` — it shows the real worst-case probe length instead of me asserting
O(1). It rehashes when the load factor passes 0.75.

**"Why separate chaining instead of open addressing?"**
Deletion. With chaining I unlink a node and I'm done. Open addressing needs tombstones,
or the probe sequence breaks for every key that collided past the deleted slot.

**"Why is your kitchen queue not a priority queue?"**
Because a real rail is FIFO — tickets cook in arrival order. Priority only matters for
the exception, an allergy refire. I kept the normal path a plain O(1) dequeue and made
escalation O(n), since escalation is rare. A binary heap would invert that trade:
O(log n) escalation, but every normal dequeue gets more expensive.

**"Show me where you use the Rule of Three and why you need it."**
`Queue`, `Stack`, `HashMap`, `ArrayList` and `Restaurant`. Each owns heap memory.
Without a copy constructor the default one copies the pointer, two objects then own the
same memory, and the second destructor double-frees. Verified with `leaks --atExit`:
zero bytes.

**"What's cascading templates in your project?"**
`HashMap<int, Stack<std::string>>` — a template whose value type is another template.
It's instantiated and tested in `ds_smoke`, including checking the nested stack
deep-copies correctly.

**"Why is `OrderLine` storing a copy of the price instead of a pointer to the item?"**
Because a bill is a historical record. If the kitchen reprices a dish at 6pm, an order
placed at 5pm must still show the price the guest agreed to. A pointer would silently
rewrite history.

**"Where's your const-correctness?"**
Every getter and every query used by reports is `const`. Read-only parameters are
`const T&`. There are two overloads of `findOrder` and `findMenuItem`, a const and a
non-const one, so a const `Restaurant` can still be read.

**"What would you do differently?"**
Escape CSV fields instead of stripping commas. Also add a shrink to the hash table —
it grows but never shrinks after a large dataset is cleared.

**"What does your timing actually prove?"**
Nothing on its own. It's evidence consistent with the analysis. One run at one size
proves nothing at all; comparing the shape of two curves across sizes is what makes it
meaningful. That's why the linear scan is in the suite — it's the contrast case.

---

## If something goes wrong

- **Program won't build** — `make clean && make`.
- **Weird saved state** — `rm -rf data && mkdir -p data`, then **9 → 1** to reseed.
- **You lose your place** — `0` backs out of any submenu to the main menu.
- **Asked something you don't know** — "I'd have to check that in the code" is a better
  answer than guessing. Then say where you'd look.
