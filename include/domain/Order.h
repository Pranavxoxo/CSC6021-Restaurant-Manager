#ifndef RESTAURANT_DOMAIN_ORDER_H
#define RESTAURANT_DOMAIN_ORDER_H

#include <iostream>
#include <string>
#include "Money.h"
#include "OrderLine.h"
#include "../ds/ArrayList.h"

/*
 * Order - abstract base of the order hierarchy.
 *
 *   Order  (abstract)
 *     |-- DineInOrder    (table, server, party size, gratuity on large parties)
 *     |-- TakeoutOrder   (customer, pickup slot, packaging fee)
 *
 * The two subtypes differ only in how they are serviced and charged, so
 * serviceCharge() and serviceType() are virtual and everything else - lines,
 * subtotal, tax, status transitions - is shared here.
 *
 * COMPOSITION: an Order contains an ArrayList<OrderLine> by value. The lines
 * have no life of their own; destroying the order destroys them.
 */

enum class OrderStatus { Open, SentToKitchen, Ready, Served, Paid, Cancelled };

std::string toString(OrderStatus status);
OrderStatus orderStatusFromString(const std::string& text);

class Order {
private:
    int                  orderId_;
    ArrayList<OrderLine> lines_;
    OrderStatus          status_;
    long                 placedAtEpoch_;       // seconds; synthetic in seeded data

    static const double TAX_PERCENT;           // single source of truth

protected:
    virtual void printHeader(std::ostream& out) const = 0;

public:
    Order();
    Order(int orderId, long placedAtEpoch);
    Order(const Order& other);                 // copy constructor
    Order& operator=(const Order& other);
    virtual ~Order();

    int         getOrderId() const;
    OrderStatus getStatus() const;
    long        getPlacedAtEpoch() const;
    std::size_t lineCount() const;
    const OrderLine& lineAt(std::size_t index) const;

    void setStatus(OrderStatus status);        // rejects illegal transitions
    void setPlacedAtEpoch(long epoch);

    // Adding the same menu item twice merges quantities rather than creating a
    // second line, which keeps the printed bill readable.
    void addLine(const OrderLine& line);
    bool removeItem(int itemId);
    bool changeQuantity(int itemId, int newQuantity);

    Money subtotal() const;
    Money taxAmount() const;
    int   totalPrepMinutes(int perItemMinutes) const;

    virtual std::string serviceType() const = 0;
    virtual Money       serviceCharge() const = 0;   // gratuity / packaging
    virtual Money       total() const;               // subtotal + tax + service
    virtual Order*      clone() const = 0;
    virtual std::string serialize() const;

    Order& operator+=(const OrderLine& line);        // domain operator: add a line
    bool   operator==(const Order& rhs) const;       // same order id
    bool   operator<(const Order& rhs) const;        // by total, for ranked reports

    friend std::ostream& operator<<(std::ostream& out, const Order& order);
};

#endif // RESTAURANT_DOMAIN_ORDER_H
