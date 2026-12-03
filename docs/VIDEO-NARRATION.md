# Video narration — read this one

Everything you need, in order. **Bold = do this. Quoted text = say this.**
You don't have to read the quotes word for word, but you can.

---

# BEFORE YOU RECORD

## Open these four things, in this order

**1. Terminal.** Open VS Code, then press `Ctrl` + `` ` `` (control + backtick).
Paste this and press enter:

```bash
cd ~/Documents/CSC6021-Restaurant-Manager && rm -rf data && mkdir -p data && make
```

Last line should end in `-o bin/restaurant` with no word "error" anywhere.

**2. PowerPoint.** Open `docs/CSC6021-Restaurant-Manager.pptx`.
In PowerPoint: **Slide Show → Set Up Show → "Browsed by an individual (window)"**.
This lets you `Cmd`+`Tab` away from it. Start the slideshow.

**3. Browser.** Open https://github.com/Pranavxoxo/CSC6021-Restaurant-Manager

**4. VS Code with five files open as tabs.** Paste this in the terminal:

```bash
code include/domain/MenuItem.h src/MenuItem.cpp src/Order.cpp src/BeverageItem.cpp tests/ds_smoke.cpp
```

Those five tabs are your whole code demonstration. You will not need any other file.

## Then

- Turn on **Do Not Disturb** (control centre, top right).
- Press `Cmd` + `Shift` + `5`.
- Click **Options** → under Microphone **pick your microphone** (it says "None" by default — this is the single most common way the whole recording is wasted).
- Click **Record Entire Screen**, then click once anywhere.
- **Record 20 seconds, stop, play it back, check you can hear yourself.** Then start for real.

---

# PART 1 — THE SLIDES (about 7 minutes)

Switch to PowerPoint. Advance with the right arrow key.

### Slide 1 — Title

> "Hi, I'm Pranav. This is my individual OOP portfolio project for CSC-6021, Data
> Structures and Algorithms II, with Dr. Govindaswamy. My assigned domain was a
> restaurant table, order and kitchen queue manager.
>
> The point of this project isn't the restaurant. It's that every container holding
> data in it — the queue, the stack, the hash table, the list — is one I wrote myself.
> No Standard Library container holds a single domain object."

### Slide 2 — The problem

> "A restaurant floor is three queues of different shapes at the same time. Parties
> waiting for a table. Tickets waiting on the kitchen rail. Orders waiting to be paid.
> Each one needs a different structure, and that's why the project needs more than one."

### Slide 4 — Figure 1, the architecture

**Point at the layers top to bottom.**

> "This diagram is about layers, not classes. There are five. The menu layer talks to
> the user. Restaurant holds all the state and all the rules. Below it the domain
> objects, then my four containers, then persistence and timing.
>
> The important line is this: **Restaurant never prints anything, and MenuSystem never
> computes a total.** Because of that split, `main()` is four lines of wiring instead
> of the whole application."

### Slide 5 — Figure 2, the class diagram

**This is the slide they will ask about. Point at each thing as you name it.**

> "Here's the class model. Two inheritance hierarchies and the class that owns them.
>
> The **hollow triangle** points at the base class. FoodItem, BeverageItem and
> SpecialItem all point at MenuItem, so they inherit from it. On the right,
> DineInOrder and TakeoutOrder point at Order.
>
> MenuItem and Order are in **italics**, which in UML means abstract. They have pure
> virtual functions, so you can never create 'a MenuItem' — only a FoodItem, a
> BeverageItem or a SpecialItem.
>
> The **filled diamond** is composition, and it sits at the owner's end. It's on
> Restaurant, so Restaurant owns the orders, the menu, the tables and the payments.
> Destroy the restaurant and they're all destroyed with it.
>
> The **one-dot-dot-star** is multiplicity: one restaurant to one or more menu items.
> Zero-or-more for orders, because at startup there aren't any yet."

### Slide 6 — The four containers

> "A queue for the kitchen rail, because tickets cook in arrival order. A stack for
> undo, because only the newest action can safely be reversed. A hash table for looking
> orders up by id, because that happens constantly. And a dynamic array for the line
> items on a bill.
>
> I used separate chaining in the hash table rather than open addressing, because
> deletion just unlinks a node — no tombstones to clean up."

### Slide 7 — C++ features

**Don't read this slide. Point at two rows only.**

> "This maps each required C++ feature to where it actually lives. I'll point at two.
> Const correctness — every getter and every query a report uses is const. And
> cascading templates — HashMap of int to Stack of string, which I'll show compiling
> in a minute."

### Slide 8 — Polymorphism

> "Every row here is the same line of code running against a different type. I'll show
> this live shortly."

### Slide 11 — Performance

> "Sixteen times the data. The hash lookup barely moved. The linear scan grew about
> ninefold. I'll run this live too."

### Slide 13 — The two bugs

> "Two things went wrong worth mentioning. The compiler caught that I was catching
> `logic_error` before `invalid_argument` — and since invalid_argument derives from
> logic_error, the second handler could never run.
>
> The other one wasn't a code bug at all. Running my own demo, the serve step failed —
> because the kitchen queue was correctly cooking an older ticket first. The queue was
> right and my script was wrong."

### Slide 14 — Poster

> "The poster is in the repository and covers the same material in one sheet."

**Now press `Cmd`+`Tab` to the terminal.**

---

# PART 2 — THE LIVE DEMO (about 6 minutes)

## 2.1 — Build it and prove the templates compile

**Type:**
```bash
make clean && make && make tests
```

**While it runs:**
> "Full rebuild, zero warnings under -Wall and -Wextra. Now the test suites."

**When it finishes, scroll up to the lines that say `Cascading template`.**

> "This is the cascading template the brief asks for — a HashMap whose value type is
> itself another template, a Stack of strings. It isn't just declared somewhere, it's
> instantiated and tested, and the test proves the nested stack deep-copies correctly.
>
> A hundred and forty-nine checks across five suites, and zero memory leaks."

## 2.2 — Start the program

**Type:**
```bash
./bin/restaurant
```

> "No saved data yet, so it starts empty and tells me so."

**Press `9`, then `1`, then `Enter`.**

> "Menu 9 generates synthetic demonstration records. Everything in this project is
> synthetic — there's no real personal or payment data anywhere in it."

## 2.3 — Polymorphism, visible on screen

**Press `3`, then `5`, then `Enter`, then `0`.**

**Point at three rows of the printed menu as you say this:**

> "Look at these three. Iced Tea's list price is three dollars, but it's printing
> three seventy-five — because it's a twenty-ounce drink, and BeverageItem's
> sellingPrice adds a twenty-five percent size upcharge.
>
> The Chef Tasting Plate lists at twenty-four dollars and prints eighteen, because
> SpecialItem's sellingPrice subtracts its discount.
>
> The Garden Salad prints its list price, because FoodItem doesn't override it at all.
>
> That's one call — `item->sellingPrice()` — through a MenuItem pointer. The base class
> is MenuItem; the derived classes are FoodItem, BeverageItem and SpecialItem. The
> code calling it never asks what type it's holding."

## 2.4 — Create a record

**Press `1`, then `5`, then `4`, then `0`, type `Maria`, press Enter, then `0`.**

> "Party of four. It suggested table five — the smallest free table that fits. A party
> of two shouldn't be given the eight-top that a later group will need."

## 2.5 — The kitchen queue and FIFO

**Press `2`, then `1`, type `5005`, `101`, `2`.**
> "Adding two portions of the curry to order five thousand and five."

**Press `2`, type `5005`.**
> "Sent to the kitchen. The rail now has three tickets."

**Press `3`.**

> "**Notice it didn't cook my order.** Two tickets were already ahead of mine, and the
> rail is strict FIFO — the oldest ticket leaves first, regardless of who's watching.
> Mine waits its turn."

**Press `3` again. Press `3` a third time** — that one is your order.

**Press `5`, type `5005`.** → served
**Press `6`, type `5005`, `10`, `2`, `xxxx-1111`.** → paid

> "Payment recorded, and the table released automatically."

## 2.6 — Operator overloading

**Press `3`, then `1`, type `5005`, press Enter, then `0`.**

> "That entire bill — the header, the line items, subtotal, tax, gratuity, total —
> comes from a single overloaded `operator<<`. And the header line is virtual, so a
> takeout order prints a customer name and a pickup time where this one prints a table
> and a server."

**Now `Cmd`+`Tab` to VS Code. Click the `Order.cpp` tab. Press `Cmd`+`G`, type `140`, Enter.**

> "Here it is — `operator<<` for Order, line 140. It calls `printHeader`, which is the
> virtual part."

**`Cmd`+`Tab` back to the terminal.**

## 2.7 — Getter and setter

**Press `4`, then `1`, type `101`, then `19.95`, then `0`.**

> "It printed the item before and after using the getters, and changed it using
> `setBasePrice`."

**`Cmd`+`Tab` to VS Code. Click the `MenuItem.cpp` tab. `Cmd`+`G`, type `44`, Enter.**

> "And here's the setter, line 44. It doesn't just assign — it throws if the price is
> negative. Every attribute in this project is private, and this is the only way in.
> That's what encapsulation actually buys you: an invariant that can't be broken from
> outside the class."

**`Cmd`+`Tab` back to the terminal.**

## 2.8 — Delete and reports

**Press `5`, then `2`, type `5002`, `103`, then `0`.**
> "Removed a line item from an open order."

**Press `6`, then `5`, Enter, then `0`.**
> "Four reports — the floor plan, sales by category, top items ranked by revenue, and
> the kitchen rail."

## 2.9 — Invalid input

**Type `abc` and press Enter. Then type `99` and press Enter.**

> "It didn't crash and it didn't hang. Every prompt reads a whole line and parses it,
> instead of reading straight into an integer. A stray letter can't leave the input
> stream in a failed state and spin the menu forever — which is the classic bug in
> console programs. It just asks again."

## 2.10 — Timing, and what it does NOT prove

**Press `8`, then `1`, then Enter.**

> "Three dataset sizes — two hundred and fifty, a thousand, four thousand. Sixteen
> times the data from first to last.
>
> The hash lookup goes from 0.0020 to 0.0022 milliseconds. Essentially flat. The linear
> scan goes from 0.0017 to 0.0150 — about nine times, roughly in step with n.
>
> **Now the important part. This does not prove the hash table is O(1).** It's
> *consistent* with O(1). What actually supports the claim is the shape of the two
> curves as n grows — which is why the suite runs at several sizes instead of one, and
> why the linear scan is in there deliberately as the contrast case."

**Press `6`, then Enter, then `0`.**

> "Buckets, collisions, and longest chain. Longest chain is the real worst case — while
> it stays small, lookup behaves like O(1). If it grew towards n, the table would be
> degenerating into a linked list."

## 2.11 — Persistence

**Press `7`, then `1`, Enter, then `0`. Then press `0` to exit.**

**Type:**
```bash
./bin/restaurant
```

> "On startup it reports exactly what it loaded."

**Press `3`, then `1`, type `5005`, press Enter.**

> "Same order, same totals, to the cent. Money is stored as an integer number of cents,
> never a double — 0.10 has no exact representation in binary, so a bill summed in
> doubles drifts. Cents reload exactly."

**Press `0` twice to exit.**

---

# PART 3 — THE REPOSITORY (about 1 minute)

**`Cmd`+`Tab` to the browser.**

> "Everything is on GitHub."

**Scroll down the landing page.**
> "The README, and both UML diagrams rendering inline."

**Click the "commits" link near the top of the file list.**

> "And the commit history — you can see development happened across several days, not
> as one upload at the end."

**Click `docs`.**
> "The poster, the slide deck, the UML diagrams and the performance log are all here."

---

# PART 4 — CLOSE (30 seconds)

**`Cmd`+`Tab` back to PowerPoint, go to slide 15.**

> "Four things I took from building this. Storing money as a double would have been the
> quietest bug in the project. Catch order isn't cosmetic — a derived exception type has
> to be caught before its base. Owning polymorphic pointers forces a virtual clone,
> because the copy constructor only has a base pointer and can't know which constructor
> to call. And there's no free data structure — only a choice about where you put the
> cost.
>
> Thank you for watching. The repository link is in the description."

**Stop the recording: `Cmd` + `Control` + `Esc`.**

---

# THE FIVE CODE FILES, AND WHY EACH IS OPEN

You only ever show two of them on camera. The others are there in case you're asked.

| Tab | Line | What it is |
|---|---|---|
| `src/Order.cpp` | **140** | `operator<<` — prints the whole bill. **Show this one.** |
| `src/MenuItem.cpp` | **44** | `setBasePrice` — the validating setter. **Show this one.** |
| `src/BeverageItem.cpp` | 31 | `sellingPrice()` — the 25% upcharge, if asked about polymorphism |
| `include/domain/MenuItem.h` | 60 | `virtual clone() = 0`, if asked about the Rule of Three |
| `tests/ds_smoke.cpp` | 79 | `HashMap<int, Stack<string>>`, if asked about templates |

To jump to a line in VS Code: `Cmd` + `G`, type the number, press Enter.

---

# IF SOMETHING GOES WRONG

| Problem | Fix |
|---|---|
| Program won't build | `make clean && make` |
| Weird saved data | `rm -rf data && mkdir -p data`, then `9` → `1` to reseed |
| Lost in a menu | `0` goes back, every time |
| Said something wrong | Keep going. Correct it out loud — it reads as confidence, not error |
| Recording has no sound | Mic was set to None. Re-record. Always test 20 seconds first |
