#ifndef RESTAURANT_DOMAIN_ORDERLINE_H
#define RESTAURANT_DOMAIN_ORDERLINE_H

#include <iostream>
#include <string>
#include "Money.h"

/*
 * OrderLine - one menu item on one order, at the quantity ordered.
 *
 * The name and unit price are SNAPSHOTS taken when the line is added, not
 * links back to the live MenuItem. If the kitchen reprices a dish at 6pm, a
 * bill printed at 8pm for an order placed at 5pm must still show the price the
 * guest agreed to. Storing a pointer here would silently rewrite history.
 */
class OrderLine {
private:
    int         itemId_;
    std::string itemName_;
    Money       unitPrice_;
    int         quantity_;

public:
    OrderLine();                                      // required by ArrayList<T>
    OrderLine(int itemId, const std::string& itemName,
              const Money& unitPrice, int quantity);

    int                getItemId() const;
    const std::string& getItemName() const;
    const Money&       getUnitPrice() const;
    int                getQuantity() const;

    void setQuantity(int quantity);                   // throws if < 1
    void addQuantity(int more);                       // merging duplicate lines

    Money lineTotal() const;                          // unitPrice * quantity

    bool operator==(const OrderLine& rhs) const;      // same menu item
    friend std::ostream& operator<<(std::ostream& out, const OrderLine& line);
};

#endif // RESTAURANT_DOMAIN_ORDERLINE_H
