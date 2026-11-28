#include "../include/domain/Money.h"
#include <cmath>
#include <sstream>
#include <iomanip>

Money::Money() : cents_(0) {}

Money::Money(long cents) : cents_(cents) {}

Money::Money(long dollars, int cents) : cents_(dollars * 100 + cents) {}

long Money::asCents() const { return cents_; }

double Money::asDollars() const { return static_cast<double>(cents_) / 100.0; }

std::string Money::toString() const {
    std::ostringstream out;
    long whole = cents_ / 100;
    long part  = cents_ % 100;
    if (part < 0) part = -part;                  // negatives print as -$1.25
    out << "$" << whole << "." << std::setw(2) << std::setfill('0') << part;
    return out.str();
}

Money Money::fromDollars(double dollars) {
    // llround, not truncation: 19.99 * 100 is 1998.9999... in binary.
    return Money(static_cast<long>(std::llround(dollars * 100.0)));
}

Money Money::percentOf(double percent) const {
    return Money(static_cast<long>(std::llround(static_cast<double>(cents_) * percent / 100.0)));
}

Money  Money::operator+(const Money& rhs) const { return Money(cents_ + rhs.cents_); }
Money  Money::operator-(const Money& rhs) const { return Money(cents_ - rhs.cents_); }
Money& Money::operator+=(const Money& rhs)      { cents_ += rhs.cents_; return *this; }
Money  Money::operator*(int quantity) const     { return Money(cents_ * quantity); }

bool Money::operator==(const Money& rhs) const { return cents_ == rhs.cents_; }
bool Money::operator!=(const Money& rhs) const { return cents_ != rhs.cents_; }
bool Money::operator<(const Money& rhs)  const { return cents_ <  rhs.cents_; }
bool Money::operator>(const Money& rhs)  const { return cents_ >  rhs.cents_; }

std::ostream& operator<<(std::ostream& out, const Money& money) {
    out << money.toString();
    return out;
}
