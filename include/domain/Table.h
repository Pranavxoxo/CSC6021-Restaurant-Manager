#ifndef RESTAURANT_DOMAIN_TABLE_H
#define RESTAURANT_DOMAIN_TABLE_H

#include <iostream>
#include <string>

/*
 * Table - one table in the dining room.
 *
 * Holds the invariant that a table can be linked to at most one open order.
 * assign() refuses to seat a party at an occupied table, which is what stops
 * two servers double-seating the same booth.
 */

enum class TableStatus { Free, Occupied, Reserved };

std::string toString(TableStatus status);
TableStatus tableStatusFromString(const std::string& text);

class Table {
private:
    int         number_;
    int         seats_;
    TableStatus status_;
    int         currentOrderId_;              // 0 means none

public:
    Table();
    Table(int number, int seats);
    Table(const Table& other);
    Table& operator=(const Table& other);

    int         getNumber() const;
    int         getSeats() const;
    TableStatus getStatus() const;
    int         getCurrentOrderId() const;

    void setSeats(int seats);                 // throws if <= 0
    void setStatus(TableStatus status);
    void reserve();

    bool canSeat(int partySize) const;
    void assign(int orderId, int partySize);  // throws if occupied or too small
    void release();                           // frees the table after payment

    // Used only by the persistence layer when rebuilding saved state. It
    // bypasses the seating rules on purpose: those were already enforced when
    // the party was originally seated, and the party size is not stored.
    void restore(int orderId, TableStatus status);

    bool operator==(const Table& rhs) const;  // same table number
    bool operator<(const Table& rhs) const;   // by number, for the floor report

    friend std::ostream& operator<<(std::ostream& out, const Table& table);
};

#endif // RESTAURANT_DOMAIN_TABLE_H
