// Verifies runtime polymorphism, virtual clone (deep copy), operator
// overloading, validation, and the templated ArrayList sort.

#include <iostream>
#include <string>
#include "../include/ds/ArrayList.h"
#include "../include/domain/FoodItem.h"
#include "../include/domain/BeverageItem.h"
#include "../include/domain/SpecialItem.h"

static int checks = 0, failures = 0;
static void check(bool ok, const std::string& label) {
    ++checks;
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << label << "\n";
    if (!ok) ++failures;
}

static bool byPriceAscending(MenuItem* const& a, MenuItem* const& b) {
    return a->sellingPrice() < b->sellingPrice();
}

int main() {
    std::cout << "=== Money ===\n";
    Money a(12, 50), b(3, 75);
    check((a + b).toString()      == "$16.25", "addition is exact");
    check(a.percentOf(20).toString()=="$2.50", "percentOf rounds correctly");
    check(Money::fromDollars(19.99).asCents() == 1999, "19.99 survives the double round-trip");
    check(b < a,                               "operator< compares by value");
    check(Money(5,0) * 3 == Money(15,0),       "price * quantity");

    std::cout << "=== Runtime polymorphism through MenuItem* ===\n";
    ArrayList<MenuItem*> menu;
    menu.add(new FoodItem(101,     "Spicy Chicken Curry", Money(16,95), 14, false, 3));
    menu.add(new BeverageItem(201, "Iced Tea (20oz)",     Money(3,00),   2, 20,   false));
    menu.add(new SpecialItem(301,  "Chef Tasting Plate",  Money(24,00), 12, 25.0, 8, "21:00"));
    menu.add(new FoodItem(102,     "Garden Salad",        Money(9,50),   6, true,  0));

    check(menu.size() == 4, "four items on the menu");

    // Same call, four different behaviours -> this is the polymorphism marks.
    check(menu[0]->category() == "FOOD",     "FoodItem reports FOOD");
    check(menu[1]->category() == "BEVERAGE", "BeverageItem reports BEVERAGE");
    check(menu[2]->category() == "SPECIAL",  "SpecialItem reports SPECIAL");

    check(menu[0]->prepMinutes() == 16,      "spice level 3 adds 2 prep minutes (14 -> 16)");
    check(menu[1]->sellingPrice() == Money(3,75), "20oz drink takes the 25% upcharge");
    check(menu[2]->sellingPrice() == Money(18,0), "special applies its 25% discount");
    check(menu[2]->prepMinutes() == 10,      "special plates 2 minutes faster");

    std::cout << "=== Virtual clone (deep copy of an unknown subtype) ===\n";
    MenuItem* copy = menu[2]->clone();
    check(copy->category() == "SPECIAL",     "clone preserves the concrete type");
    copy->setName("Renamed Copy");
    check(menu[2]->getName() == "Chef Tasting Plate", "original unaffected by clone edit");
    delete copy;

    std::cout << "=== SpecialItem portion tracking ===\n";
    SpecialItem lastOne(302, "Final Portion", Money(10,0), 5, 10.0, 1, "20:00");
    check(lastOne.claimPortion(),             "claiming the last portion succeeds");
    check(!lastOne.claimPortion(),            "claiming again is refused");
    check(!lastOne.isAvailable(),             "item marks itself unavailable when sold out");

    std::cout << "=== Validation rejects bad data ===\n";
    bool threw = false;
    try { FoodItem bad(999, "Too Hot", Money(5,0), 5, false, 9); }
    catch (const std::invalid_argument&) { threw = true; }
    check(threw, "spice level 9 is rejected");

    threw = false;
    try { menu[0]->setBasePrice(Money(-100)); }
    catch (const std::invalid_argument&) { threw = true; }
    check(threw, "negative price is rejected");

    std::cout << "=== Templated sort + operator<< ===\n";
    menu.sort(byPriceAscending);
    check(menu[0]->getName() == "Iced Tea (20oz)", "cheapest item sorted to the front");
    check(menu[3]->getName() == "Chef Tasting Plate", "most expensive sorted to the back");

    std::cout << "\n  --- menu printed through operator<< ---\n";
    for (std::size_t i = 0; i < menu.size(); ++i) std::cout << "  " << *menu[i] << "\n";

    for (std::size_t i = 0; i < menu.size(); ++i) delete menu[i];   // virtual dtor

    std::cout << "\n" << (checks - failures) << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
