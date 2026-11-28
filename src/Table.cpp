#include "../include/domain/Table.h"
#include <iomanip>
#include <stdexcept>

std::string toString(TableStatus status) {
    switch (status) {
        case TableStatus::Free:     return "FREE";
        case TableStatus::Occupied: return "OCCUPIED";
        case TableStatus::Reserved: return "RESERVED";
    }
    return "UNKNOWN";
}

TableStatus tableStatusFromString(const std::string& text) {
    if (text == "FREE")     return TableStatus::Free;
    if (text == "OCCUPIED") return TableStatus::Occupied;
    if (text == "RESERVED") return TableStatus::Reserved;
    throw std::invalid_argument("tableStatusFromString: unknown status '" + text + "'");
}

Table::Table() : number_(0), seats_(0), status_(TableStatus::Free), currentOrderId_(0) {}

Table::Table(int number, int seats)
    : number_(number), seats_(seats), status_(TableStatus::Free), currentOrderId_(0) {
    if (number <= 0) throw std::invalid_argument("Table: number must be positive");
    if (seats  <= 0) throw std::invalid_argument("Table: seats must be positive");
}

Table::Table(const Table& other)
    : number_(other.number_), seats_(other.seats_),
      status_(other.status_), currentOrderId_(other.currentOrderId_) {}

Table& Table::operator=(const Table& other) {
    if (this != &other) {
        number_         = other.number_;
        seats_          = other.seats_;
        status_         = other.status_;
        currentOrderId_ = other.currentOrderId_;
    }
    return *this;
}

int         Table::getNumber() const         { return number_; }
int         Table::getSeats() const          { return seats_; }
TableStatus Table::getStatus() const         { return status_; }
int         Table::getCurrentOrderId() const { return currentOrderId_; }

void Table::setSeats(int seats) {
    if (seats <= 0) throw std::invalid_argument("setSeats: must be positive");
    if (status_ == TableStatus::Occupied) {
        throw std::logic_error("setSeats: cannot resize table " + std::to_string(number_) +
                               " while it is occupied");
    }
    seats_ = seats;
}

void Table::setStatus(TableStatus status) { status_ = status; }

void Table::reserve() {
    if (status_ == TableStatus::Occupied) {
        throw std::logic_error("reserve: table " + std::to_string(number_) + " is occupied");
    }
    status_ = TableStatus::Reserved;
}

bool Table::canSeat(int partySize) const {
    return status_ != TableStatus::Occupied && partySize > 0 && partySize <= seats_;
}

void Table::assign(int orderId, int partySize) {
    if (status_ == TableStatus::Occupied) {
        throw std::logic_error("assign: table " + std::to_string(number_) +
                               " already holds order " + std::to_string(currentOrderId_));
    }
    if (partySize > seats_) {
        throw std::invalid_argument("assign: party of " + std::to_string(partySize) +
                                    " exceeds table " + std::to_string(number_) +
                                    " capacity of " + std::to_string(seats_));
    }
    currentOrderId_ = orderId;
    status_         = TableStatus::Occupied;
}

void Table::release() {
    currentOrderId_ = 0;
    status_         = TableStatus::Free;
}

void Table::restore(int orderId, TableStatus status) {
    currentOrderId_ = orderId;
    status_         = status;
}

bool Table::operator==(const Table& rhs) const { return number_ == rhs.number_; }
bool Table::operator<(const Table& rhs) const  { return number_ < rhs.number_; }

std::ostream& operator<<(std::ostream& out, const Table& table) {
    out << "Table " << std::setw(3) << table.number_
        << "  seats " << std::setw(2) << table.seats_
        << "  " << std::left << std::setw(9) << toString(table.status_) << std::right;
    if (table.currentOrderId_ != 0) out << "  order #" << table.currentOrderId_;
    return out;
}
