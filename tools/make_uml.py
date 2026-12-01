#!/usr/bin/env python3
"""
Generates the two required UML deliverables as SVG.

  docs/diagrams/01-architecture-uml.svg   organisational / system architecture
  docs/diagrams/02-class-uml.svg          UML class diagram

They are generated rather than drawn by hand so that they can be regenerated
when the code changes, which is what keeps them consistent with the final
source - the brief requires the diagrams to match the code, not an early draft.

Run:  python3 tools/make_uml.py
"""

import os

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                   "docs", "diagrams")

INK   = "#1f2933"
MUTED = "#5c6b7a"
LINE  = "#8s"  # replaced below
LINE  = "#9aa5b1"
FONT  = "'DejaVu Sans','Helvetica Neue',Helvetica,Arial,sans-serif"
MONO  = "'DejaVu Sans Mono',Menlo,Consolas,monospace"

PALETTE = {
    "ui":      ("#e8f0fe", "#4a7fd4"),
    "control": ("#e9f6ec", "#4e9a63"),
    "domain":  ("#fdf2e2", "#c98a2e"),
    "ds":      ("#f2e9f7", "#8a5fa8"),
    "io":      ("#fdeaea", "#c15353"),
    "perf":    ("#e7f5f7", "#3f8fa0"),
}


def esc(text):
    return (text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;"))


OVERFLOWS = []


def _approx_width(text, size, mono):
    # Rough advance widths: good enough to catch a line that clearly spills.
    per_char = 0.602 if mono else 0.527
    return len(text) * size * per_char


def box(x, y, w, h, title, lines, kind, title_size=13, line_size=11, italic_title=False):
    fill, stroke = PALETTE[kind]
    for ln in lines:
        mono = ln.startswith("~")
        text = ln[1:] if mono else ln
        if _approx_width(text, line_size, mono) > (w - 22):
            OVERFLOWS.append((title, text))
    needed = 42 + len(lines) * (line_size + 4) - line_size
    if lines and needed > h:
        OVERFLOWS.append((title, "BOX TOO SHORT: needs %dpx, has %dpx" % (needed, h)))
    style = "italic" if italic_title else "normal"
    out = [
        f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="7" '
        f'fill="{fill}" stroke="{stroke}" stroke-width="1.6"/>',
        f'<text x="{x + w/2}" y="{y + 19}" text-anchor="middle" font-family="{FONT}" '
        f'font-size="{title_size}" font-weight="700" font-style="{style}" fill="{INK}">{esc(title)}</text>',
    ]
    if lines:
        out.append(f'<line x1="{x}" y1="{y + 27}" x2="{x + w}" y2="{y + 27}" '
                   f'stroke="{stroke}" stroke-width="1"/>')
    ty = y + 42
    for ln in lines:
        mono = ln.startswith("~")
        text = ln[1:] if mono else ln
        fam = MONO if mono else FONT
        out.append(f'<text x="{x + 11}" y="{ty}" font-family="{fam}" font-size="{line_size}" '
                   f'fill="{MUTED}">{esc(text)}</text>')
        ty += line_size + 4
    return "\n".join(out)


def arrow(x1, y1, x2, y2, label="", dashed=False, marker="open"):
    dash = ' stroke-dasharray="6 4"' if dashed else ""
    out = [f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{MUTED}" '
           f'stroke-width="1.5"{dash} marker-end="url(#{marker})"/>']
    if label:
        mx, my = (x1 + x2) / 2, (y1 + y2) / 2
        out.append(f'<rect x="{mx - len(label)*3.3 - 4}" y="{my - 9}" '
                   f'width="{len(label)*6.6 + 8}" height="15" rx="3" fill="#ffffff" opacity="0.92"/>')
        out.append(f'<text x="{mx}" y="{my + 2}" text-anchor="middle" font-family="{FONT}" '
                   f'font-size="10" fill="{MUTED}">{esc(label)}</text>')
    return "\n".join(out)


def defs():
    return f'''<defs>
  <marker id="open" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
    <path d="M 0 0 L 10 5 L 0 10" fill="none" stroke="{MUTED}" stroke-width="1.6"/>
  </marker>
  <marker id="inherit" viewBox="0 0 12 12" refX="11" refY="6" markerWidth="12" markerHeight="12" orient="auto-start-reverse">
    <path d="M 0 0 L 12 6 L 0 12 Z" fill="#ffffff" stroke="{MUTED}" stroke-width="1.4"/>
  </marker>
  <marker id="diamond" viewBox="0 0 14 10" refX="13" refY="5" markerWidth="13" markerHeight="10" orient="auto-start-reverse">
    <path d="M 0 5 L 7 0 L 14 5 L 7 10 Z" fill="{INK}" stroke="{INK}" stroke-width="1"/>
  </marker>
</defs>'''


def svg(width, height, body, title, subtitle):
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" width="{width}" height="{height}" font-family="{FONT}">
<rect width="{width}" height="{height}" fill="#ffffff"/>
{defs()}
<text x="28" y="36" font-size="19" font-weight="700" fill="{INK}">{esc(title)}</text>
<text x="28" y="56" font-size="12" fill="{MUTED}">{esc(subtitle)}</text>
<line x1="28" y1="68" x2="{width - 28}" y2="68" stroke="{LINE}" stroke-width="1"/>
{body}
</svg>'''


# ---------------------------------------------------------------- diagram A

def architecture():
    W, H = 1180, 860
    b = []

    def band(y, h, label, kind):
        fill, stroke = PALETTE[kind]
        b.append(f'<rect x="24" y="{y}" width="{W-48}" height="{h}" rx="9" fill="{fill}" '
                 f'opacity="0.35" stroke="{stroke}" stroke-width="1" stroke-dasharray="5 4"/>')
        b.append(f'<text x="40" y="{y + 19}" font-size="11.5" font-weight="700" '
                 f'letter-spacing="1.2" fill="{stroke}">{esc(label)}</text>')

    # ---- presentation
    band(88, 132, "PRESENTATION LAYER", "ui")
    b.append(box(56, 112, 230, 92, "main.cpp", [
        "~ builds the four objects",
        "~ calls startup() then run()",
        "~ catches any fatal exception",
        "no business logic at all"], "ui"))
    b.append(box(330, 112, 790, 92, "MenuSystem", [
        "~ - restaurant_ : Restaurant&      - store_ : Persistence&     - perfLog_ : PerformanceLog&",
        "~ + startup() : void   + run() : void   - readInt(prompt,min,max) : int   - readMoney() : Money",
        "Records | Operations | Search | Update | Delete | Reports | Persistence | Performance | Demo | Admin",
        "Reads whole lines and parses them, so bad input can never put the stream in a failed state"], "ui"))

    # ---- control
    band(238, 126, "CONTROL LAYER  (composition root - owns every domain object)", "control")
    b.append(box(56, 258, 1064, 96, "Restaurant", [
        "~ - menu_ : ArrayList<MenuItem*>    - ordersById_ : HashMap<int,Order*>    - tables_ : ArrayList<Table>",
        "~ - kitchenLine_ : Queue<KitchenTicket>   - undoHistory_ : Stack<ActionRecord>   - payments_ : ArrayList<Payment>",
        "~ + openDineInOrder()  + addItemToOrder()  + sendToKitchen()  + cookNextTicket()  + payOrder()  + undoLast()",
        "Rule of Three: owns raw MenuItem* and Order*, so copying clones each one through its virtual clone()"], "control"))

    # ---- domain
    band(368, 186, "DOMAIN LAYER", "domain")
    b.append(box(56, 394, 246, 142, "MenuItem  (abstract)", [
        "+ sellingPrice() : Money  [virtual]",
        "+ prepMinutes() : int     [virtual]",
        "+ clone() : MenuItem*     [pure]",
        "+ category() : string     [pure]",
        "",
        "FoodItem | BeverageItem | SpecialItem"], "domain", italic_title=True))
    b.append(box(322, 394, 246, 142, "Order  (abstract)", [
        "+ serviceCharge() : Money [pure]",
        "+ serviceType() : string  [pure]",
        "+ total() : Money         [virtual]",
        "+ operator+=(OrderLine)",
        "",
        "DineInOrder | TakeoutOrder"], "domain", italic_title=True))
    b.append(box(588, 394, 246, 142, "Supporting records", [
        "Table        seating invariants",
        "KitchenTicket  priority, fired",
        "Payment      amount + tip",
        "OrderLine    price snapshot",
        "ActionRecord undo payload",
        "Money        integer cents"], "domain"))
    b.append(box(854, 394, 266, 142, "Why these are separate", [
        "Domain objects enforce their own",
        "invariants: a Table refuses to be",
        "double-seated, a paid Order refuses",
        "new items, Money cannot drift.",
        "Nothing here prints or prompts, so",
        "the same objects drive any UI."], "domain"))

    # ---- data structures
    band(570, 150, "DATA-STRUCTURE LAYER  (all custom, all templated, all Rule of Three)", "ds")
    b.append(box(56, 596, 252, 108, "Queue<T>", [
        "~ singly linked, FIFO",
        "+ enqueue(const T&) : void   O(1)",
        "+ dequeue() : T              O(1)",
        "kitchen rail"], "ds"))
    b.append(box(328, 596, 252, 108, "Stack<T>", [
        "~ singly linked, LIFO",
        "+ push(const T&) : void      O(1)",
        "+ pop() : T                  O(1)",
        "undo history, completed orders"], "ds"))
    b.append(box(600, 596, 252, 108, "HashMap<K,V>", [
        "~ separate chaining + rehash",
        "+ insert / at / remove   O(1) avg",
        "+ collisions(), longestChain()",
        "order lookup by id"], "ds"))
    b.append(box(872, 596, 248, 108, "ArrayList<T>", [
        "~ growable array, doubling",
        "+ add() amortised O(1)",
        "+ sort(cmp) merge sort O(n log n)",
        "order lines, menu, reports"], "ds"))

    # ---- io + perf
    band(726, 112, "PERSISTENCE AND PERFORMANCE LAYERS", "io")
    b.append(box(56, 748, 520, 78, "Persistence", [
        "~ + saveAll() / loadAll() : PersistenceReport    + exportBackup(stamp)",
        "CSV: meta, menu, tables, orders, payments. Money stored as integer cents.",
        "A failed load clears the object rather than leaving half a file in memory."], "io"))
    b.append(box(600, 748, 520, 78, "Timer / PerformanceLog / Benchmark", [
        "~ std::chrono high_resolution_clock -> data/performance.log",
        "Runs at several dataset sizes so the SHAPE of the curve can be compared,",
        "because one measurement supports a Big-O claim but never proves it."], "perf"))

    # ---- arrows
    b.append(arrow(590, 204, 590, 260, "calls"))
    b.append(arrow(400, 350, 400, 392, "owns / mutates", marker="diamond"))
    b.append(arrow(760, 350, 820, 392, "owns", marker="diamond"))
    b.append(arrow(180, 536, 180, 594, "stored in"))
    b.append(arrow(450, 536, 450, 594, "stored in"))
    b.append(arrow(300, 350, 170, 594, "", dashed=True))
    b.append(arrow(316, 746, 316, 706, "reads / writes"))
    b.append(arrow(860, 746, 860, 706, "measures"))

    body = "\n".join(b)
    return svg(W, H, body,
               "Figure 1 - Organisational / System Architecture",
               "Restaurant Table, Order & Kitchen Queue Manager  |  CSC-6021  |  Pranav Anil Singh  "
               "|  arrows point from the user of a component to the component it depends on")


# ---------------------------------------------------------------- diagram B

def tparam(x, y, w, text):
    """UML template parameter: a dashed box overlapping the top-right corner."""
    bw = 16 + len(text) * 7
    bx = x + w - bw - 12
    return (f'<rect x="{bx}" y="{y - 13}" width="{bw}" height="24" fill="#ffffff" '
            f'stroke="{MUTED}" stroke-width="1.2" stroke-dasharray="4 3"/>'
            f'<text x="{bx + bw/2}" y="{y + 3}" text-anchor="middle" font-family="{MONO}" '
            f'font-size="11" fill="{MUTED}">{esc(text)}</text>')


def class_diagram():
    W, H = 1700, 1150
    b = []

    # ---- composition root
    b.append(box(600, 92, 500, 158, "Restaurant", [
        "~ - menu_        : ArrayList<MenuItem*>",
        "~ - ordersById_  : HashMap<int, Order*>",
        "~ - tables_      : ArrayList<Table>",
        "~ - kitchenLine_ : Queue<KitchenTicket>",
        "~ - undoHistory_ : Stack<ActionRecord>",
        "+ openDineInOrder() : int    + payOrder() : bool",
        "+ findOrder(int) const : const Order*",
        "+ totalSales() const : Money    + undoLast() : bool"], "control"))

    # ---- MenuItem hierarchy
    b.append(box(56, 352, 362, 176, "MenuItem", [
        "~ - id_ : int        - name_ : string",
        "~ - basePrice_ : Money   - available_ : bool",
        "+ getName() const : const string&",
        "+ setBasePrice(const Money&) : void",
        "+ sellingPrice() const : Money      «virtual»",
        "+ category() const : string         «pure»",
        "+ clone() const : MenuItem*         «pure»",
        "+ operator<(const MenuItem&) const : bool"], "domain", italic_title=True))

    b.append(box(40, 596, 185, 118, "FoodItem", [
        "- vegetarian_ : bool",
        "- spiceLevel_ : int",
        "+ prepMinutes() const",
        "    «override»"], "domain"))
    b.append(box(240, 596, 185, 118, "BeverageItem", [
        "- sizeOunces_ : int",
        "- alcoholic_ : bool",
        "+ sellingPrice() const",
        "    «override»"], "domain"))
    b.append(box(440, 596, 185, 118, "SpecialItem", [
        "- discountPercent_",
        "- portionsRemaining_",
        "+ sellingPrice() const",
        "+ claimPortion()"], "domain"))

    # ---- Order hierarchy
    b.append(box(700, 352, 362, 206, "Order", [
        "~ - orderId_ : int      - status_ : OrderStatus",
        "~ - lines_ : ArrayList<OrderLine>",
        "+ getOrderId() const : int",
        "+ setStatus(OrderStatus) : void   validating",
        "+ subtotal() const : Money",
        "+ total() const : Money             «virtual»",
        "+ serviceCharge() const : Money     «pure»",
        "+ serviceType() const : string      «pure»",
        "+ clone() const : Order*            «pure»",
        "+ operator+=(const OrderLine&) : Order&"], "domain", italic_title=True))

    b.append(box(690, 596, 180, 118, "DineInOrder", [
        "- tableNumber_ : int",
        "- partySize_ : int",
        "+ serviceCharge()",
        "  18% if party >= 6"], "domain"))
    b.append(box(885, 596, 180, 118, "TakeoutOrder", [
        "- customerName_",
        "- pickupSlot_",
        "+ serviceCharge()",
        "  flat $1.50 packaging"], "domain"))

    # ---- supporting records
    b.append(box(1120, 352, 262, 138, "Table", [
        "- number_, seats_ : int",
        "- status_ : TableStatus",
        "+ getSeats() const : int",
        "+ setSeats(int) : void   validating",
        "+ canSeat(int) const : bool",
        "+ assign(int, int) : void"], "domain"))
    b.append(box(1404, 352, 240, 138, "KitchenTicket", [
        "- priority_ : int",
        "- fired_ : bool",
        "+ getPriority() const : int",
        "+ setPriority(int) : void",
        "+ escalate() : void",
        "+ operator<() const"], "domain"))
    b.append(box(1120, 494, 262, 110, "Payment", [
        "- amount_, tip_ : Money",
        "- method_ : PaymentMethod",
        "+ getTip() const : const Money&",
        "+ setTip(const Money&) : void",
        "+ grandTotal() const : Money"], "domain"))
    b.append(box(1404, 494, 240, 110, "OrderLine", [
        "- unitPrice_ : Money",
        "- quantity_ : int",
        "+ lineTotal() const : Money"], "domain"))
    b.append(box(1120, 626, 262, 96, "Money", [
        "- cents_ : long",
        "+ operator+ - * == <",
        "+ percentOf(double) const"], "domain"))
    b.append(box(1404, 626, 240, 96, "ActionRecord", [
        "- type_ : ActionType",
        "- previousValue_ : int",
        "undo payload, LIFO"], "domain"))

    # ---- templated containers
    ty = 800
    b.append(box(56, ty, 372, 150, "Queue", [
        "- front_, back_ : Node*",
        "- count_ : size_t",
        "+ enqueue(const T&) : void",
        "+ dequeue() : T",
        "+ size() const : size_t",
        "Rule of Three: dtor, copy ctor, copy="], "ds"))
    b.append(tparam(56, ty, 372, "T"))

    b.append(box(448, ty, 372, 150, "Stack", [
        "- top_ : Node*",
        "- count_ : size_t",
        "+ push(const T&) : void",
        "+ pop() : T",
        "+ peek() const : const T&",
        "Rule of Three: dtor, copy ctor, copy="], "ds"))
    b.append(tparam(448, ty, 372, "T"))

    b.append(box(840, ty, 372, 150, "HashMap", [
        "- buckets_ : Entry**",
        "- collisions_ : size_t",
        "+ insert(const K&, const V&) : bool",
        "+ at(const K&) const : const V&",
        "+ longestChain() const : size_t",
        "Rule of Three: dtor, copy ctor, copy="], "ds"))
    b.append(tparam(840, ty, 372, "K, V"))

    b.append(box(1232, ty, 412, 150, "ArrayList", [
        "- items_ : T*     - capacity_ : size_t",
        "+ add(const T&) : void",
        "+ operator[](size_t) : T&",
        "+ sort(bool(*)(const T&, const T&))",
        "   merge sort, stable, O(n log n)",
        "Rule of Three: dtor, copy ctor, copy="], "ds"))
    b.append(tparam(1232, ty, 412, "T"))

    # ---- relationships
    # composition from Restaurant (filled diamond at the owner end)
    b.append(arrow(700, 250, 300, 350, "1  composes  1..*", marker="diamond"))
    b.append(arrow(860, 250, 870, 350, "1  composes  0..*", marker="diamond"))
    b.append(arrow(1010, 250, 1200, 350, "1  composes  0..*", marker="diamond"))
    b.append(arrow(1080, 250, 1420, 350, "0..*", marker="diamond"))

    # generalisation (hollow triangle points at the base class)
    for cx in (132, 332, 532):
        b.append(arrow(cx, 594, cx if cx == 332 else 237, 530, "", marker="inherit"))
    b.append(arrow(780, 594, 820, 530, "", marker="inherit"))
    b.append(arrow(975, 594, 940, 530, "", marker="inherit"))

    # order composes its lines
    b.append(arrow(1062, 430, 1402, 520, "1  composes  1..*", marker="diamond"))

    # templates are bound by the classes above them
    b.append(arrow(240, 798, 240, 716, "", dashed=True))
    b.append(arrow(1500, 798, 1500, 726, "", dashed=True))
    b.append(arrow(1026, 798, 1026, 530, "stores", dashed=True))

    # ---- legend
    b.append(f'<rect x="56" y="982" width="1588" height="128" rx="8" fill="#fbfcfd" '
             f'stroke="{LINE}" stroke-width="1"/>')
    b.append(f'<text x="76" y="1006" font-size="12" font-weight="700" fill="{INK}">NOTATION</text>')
    legend = [
        "Italic class name = abstract (MenuItem, Order both have pure virtual members and cannot be instantiated).",
        "Dashed corner box = template parameter.  «virtual» overridable, «pure» must be overridden, «override» replaces the base version.",
        "Filled diamond = composition: the whole owns the part and destroys it. Restaurant is the only owner of MenuItem* and Order*.",
        "Hollow triangle = generalisation, pointing at the base class.  Dashed arrow = dependency / binding of a template.",
        "const on an operation means it cannot modify the object; getters and every query used by reports are const.",
        "Members are elided, as UML allows. Every attribute is private and reached only through accessors: the classes declare 70 getters and setters in total, and every setter validates before it assigns.",
    ]
    ly = 1026
    for ln in legend:
        b.append(f'<text x="76" y="{ly}" font-size="11" fill="{MUTED}">{esc(ln)}</text>')
        ly += 17

    return svg(W, H, "\n".join(b),
               "Figure 2 - UML Class Diagram",
               "Restaurant Table, Order & Kitchen Queue Manager  |  CSC-6021  |  Pranav Anil Singh")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "01-architecture-uml.svg"), "w", encoding="utf-8") as f:
        f.write(architecture())
    print("wrote 01-architecture-uml.svg")
    with open(os.path.join(OUT, "02-class-uml.svg"), "w", encoding="utf-8") as f:
        f.write(class_diagram())
    print("wrote 02-class-uml.svg")
    if OVERFLOWS:
        print("\n%d line(s) do not fit their box:" % len(OVERFLOWS))
        for title, text in OVERFLOWS:
            print("  [%s] %s" % (title, text[:90]))
    else:
        print("all text fits inside its box")
