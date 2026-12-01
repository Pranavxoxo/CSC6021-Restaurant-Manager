# How to explain the two UML diagrams

The brief grades UML as *"technical communication, not merely a drawing requirement"*,
and §6 asks you to *"explain both UML diagrams briefly and connect them to the
implementation."* Below is what to say, and the notation you will be asked about.

Rule for both: **say what the diagram shows, then point at one concrete example.**
Never read boxes aloud.

---

## Figure 1 — Organisational / System Architecture

**30-second version:**

> "This one is about layers, not classes. There are five. Each layer depends only on
> the one beneath it. The menu layer talks to the user, `Restaurant` holds all the
> state and all the rules, the domain objects model the business, my four containers
> sit underneath them, and persistence and timing sit to the side.
>
> The line that matters is this: **`Restaurant` never prints anything, and
> `MenuSystem` never computes a total.** That separation is why `main()` is four
> lines of wiring instead of the whole application."

**The arrows** point from the thing that *uses* to the thing that *is used*.
`MenuSystem` → `Restaurant` means the menu calls the restaurant, never the reverse.

**If asked why it is layered that way:** because the rules have to be testable without
a keyboard. All 149 tests drive `Restaurant` directly; none of them type into a menu.

---

## Figure 2 — UML Class Diagram

**30-second version:**

> "This is the class model. Two inheritance hierarchies on the left and centre,
> the composition root at the top, my templated containers along the bottom.
> `Restaurant` owns everything; the containers hold everything."

Then explain the notation. **This is the part you are being graded on.**

### 1. Inheritance — the hollow triangle

> "The hollow triangle points **at the base class**. `FoodItem`, `BeverageItem` and
> `SpecialItem` all point at `MenuItem`, so they inherit from it. Same on the right:
> `DineInOrder` and `TakeoutOrder` point at `Order`."

**Why the base class names are in italics:** italic means **abstract**. `MenuItem` and
`Order` both have pure virtual functions, so neither can be instantiated — you can
never create "a MenuItem", only a FoodItem, a BeverageItem or a SpecialItem.

### 2. Polymorphism — the «virtual» and «pure» markers

> "`sellingPrice()` is marked virtual on the base. That means `Restaurant` can hold a
> `MenuItem*` without knowing what it really is, call `sellingPrice()`, and C++ picks
> the right version at runtime.
>
> Concretely: a 20-ounce beverage adds a 25% size upcharge, a special subtracts its
> discount, and a plain food item returns its list price. Same call, three answers,
> and the caller never asks what type it is holding."

`«pure»` means the base provides no implementation at all and every subclass **must**
override it — `clone()` and `category()` are pure.

### 3. Composition — the filled diamond

> "The filled diamond sits at the **owner's** end. It is on `Restaurant`, so
> `Restaurant` owns the orders, the menu, the tables and the payments. When the
> restaurant is destroyed, all of them are destroyed with it — they have no life of
> their own.
>
> `Order` composes `OrderLine` the same way. A line item cannot exist without its
> order."

**If asked composition vs aggregation:** composition owns and destroys the part;
aggregation just refers to something that outlives it (hollow diamond). This design
has no aggregation — every relationship is ownership, which is exactly why the Rule
of Three matters here.

### 4. Multiplicity — the 1..* and 0..*

> "One `Restaurant` to **one or more** menu items — `1..*` — because a restaurant with
> no menu is not a restaurant. One `Restaurant` to **zero or more** orders — `0..*` —
> because at startup there are none yet. One `Order` to one or more lines."

### 5. Templates — the dashed box in the corner

> "The dashed box in the top-right corner of a class is UML's template notation.
> `Queue<T>`, `Stack<T>` and `ArrayList<T>` take one type parameter. `HashMap<K,V>`
> takes two — a key type and a value type.
>
> And `HashMap<int, Stack<std::string>>` is the cascading template: a template whose
> parameter is itself another template. It compiles and the test suite exercises it."

### 6. const — on the operations

> "`const` on an operation means it cannot modify the object. Every getter is const,
> and so is every query a report uses — `total() const`, `findOrder() const`. There
> are two overloads of `findOrder`, a const one and a non-const one, so a read-only
> restaurant can still be searched."

### 7. Getters and setters — where they are, and why only some are drawn

Expect exactly this question. The honest answer:

> "They are on the diagram, one representative pair per class — `getName()` and
> `setBasePrice()` on MenuItem, `getOrderId()` and `setStatus()` on Order,
> `getSeats()` and `setSeats()` on Table, `getPriority()` and `setPriority()` on
> KitchenTicket, `getTip()` and `setTip()` on Payment.
>
> The classes actually declare **seventy** getters and setters between them. Drawing
> all seventy would make the diagram unreadable, and UML explicitly allows eliding
> members — that is what the note in the legend says.
>
> The important part is not the count, it is that **every attribute is private and
> there is no other way in.** And the setters are not pass-throughs: they validate.
> `setSeats` refuses to resize a table that is currently occupied. `setStatus`
> refuses to reopen an order that has already been paid. `setSpiceLevel` throws
> outside zero to three. That is what encapsulation buys — an invariant that cannot
> be broken from outside the class."

If pushed on a specific one, open `include/domain/Table.h` and show `setSeats`.

### 8. Visibility — the minus and plus signs

> "`-` is private, `+` is public. **Every attribute is private, without exception.**
> The only way in is through the public operations, and the setters validate, so an
> invariant cannot be broken from outside."

---

## The one design question to be ready for

**"Why does `MenuItem` need `clone()`?"**

> "Because `Restaurant` owns raw `MenuItem*` and `Order*`, so it needs the Rule of
> Three. But its copy constructor cannot just copy the pointers — that is a shallow
> copy and ends in a double free. And it cannot call a concrete constructor either,
> because at that point all it has is a base pointer; it does not know whether it is
> holding a food item or a special.
>
> So every polymorphic class has a virtual `clone()`, and the copy asks each object to
> copy itself. The test proves it: delete an item from the copy and the original is
> untouched."

---

## Likely follow-ups, with short answers

| Question | Answer |
|---|---|
| Why is that class name in italics? | It is abstract — it has pure virtual functions and cannot be instantiated. |
| Which way does the inheritance arrow point? | At the base class. Always. |
| What is the filled diamond? | Composition. The whole owns the part and destroys it. |
| Composition or aggregation here? | Composition throughout. Nothing outlives its owner. |
| What does `0..*` mean? | Zero or more — there are no orders until one is opened. |
| Where is polymorphism in the diagram? | The virtual markers on the base, plus the fact `Restaurant` stores `MenuItem*` rather than the concrete types. |
| What is the dashed corner box? | The template parameter. |
| Do the diagrams match the code? | Yes — the class names, operations and relationships are the real ones, and both diagrams are generated by a script in `tools/`. |

---

## If you blank

Say these three sentences, in order. They cover most of the marks:

1. "Figure 1 is the layers; Figure 2 is the classes."
2. "Hollow triangle is inheritance and points at the parent; filled diamond is
   composition and sits with the owner."
3. "Italic means abstract, `«virtual»` means a subclass can replace it, and that is
   where the polymorphism lives."
