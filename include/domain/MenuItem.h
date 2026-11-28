#ifndef RESTAURANT_DOMAIN_MENUITEM_H
#define RESTAURANT_DOMAIN_MENUITEM_H

#include <iostream>
#include <string>
#include "Money.h"

/*
 * MenuItem - abstract base of the menu hierarchy.
 *
 *   MenuItem  (abstract)
 *      |-- FoodItem
 *      |-- BeverageItem
 *      |-- SpecialItem
 *
 * The restaurant stores MenuItem* and never asks what kind of item it holds.
 * sellingPrice() and prepMinutes() are virtual because each subtype prices and
 * times itself differently, and clone() lets the menu be deep-copied while the
 * concrete type is unknown to the copier.
 *
 * Holds no dynamic memory itself, but declares a virtual destructor so that
 * deleting through a MenuItem* destroys the derived part too.
 */
class MenuItem {
private:
    int         id_;
    std::string name_;
    Money       basePrice_;
    int         prepMinutes_;
    bool        available_;

protected:
    // Derived classes print their own extra fields after the shared ones.
    virtual void printDetails(std::ostream& out) const = 0;

public:
    MenuItem();
    MenuItem(int id, const std::string& name, const Money& basePrice, int prepMinutes);
    MenuItem(const MenuItem& other);                 // copy constructor
    MenuItem& operator=(const MenuItem& other);
    virtual ~MenuItem();                             // virtual: deleted via base ptr

    // --- getters (const: they promise not to modify the object) -------------
    int                getId() const;
    const std::string& getName() const;
    const Money&       getBasePrice() const;
    int                getBasePrepMinutes() const;
    bool               isAvailable() const;

    // --- setters (validate, so invariants cannot be broken from outside) ----
    void setName(const std::string& name);           // throws on empty
    void setBasePrice(const Money& price);           // throws on negative
    void setPrepMinutes(int minutes);                // throws on negative
    void setAvailable(bool available);

    // --- polymorphic interface ---------------------------------------------
    virtual std::string category() const = 0;        // "FOOD" / "BEVERAGE" / "SPECIAL"
    virtual Money       sellingPrice() const;        // base: the list price
    virtual int         prepMinutes() const;         // base: the list prep time
    virtual MenuItem*   clone() const = 0;           // virtual copy constructor
    virtual std::string serialize() const;           // one CSV record

    // --- operators ----------------------------------------------------------
    bool operator==(const MenuItem& rhs) const;      // identity: same id
    bool operator<(const MenuItem& rhs) const;       // orders reports by price

    friend std::ostream& operator<<(std::ostream& out, const MenuItem& item);
};

#endif // RESTAURANT_DOMAIN_MENUITEM_H
