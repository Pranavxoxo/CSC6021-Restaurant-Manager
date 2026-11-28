#ifndef RESTAURANT_DOMAIN_MONEY_H
#define RESTAURANT_DOMAIN_MONEY_H

#include <iostream>
#include <string>

/*
 * Money - currency stored as whole cents.
 *
 * Deliberately NOT a double. Binary floating point cannot represent 0.10
 * exactly, so summing prices in a double drifts and a bill can end a cent
 * short. Storing an integer number of cents makes every total exact, and the
 * only rounding happens once, where a percentage is applied.
 *
 * Carries the project's arithmetic, comparison and stream operators.
 */
class Money {
private:
    long cents_;

public:
    Money();                                     // default: zero
    explicit Money(long cents);                  // from raw cents
    Money(long dollars, int cents);              // parameterised, readable
    // Compiler-generated copy constructor and copy assignment are correct
    // here: the class owns no dynamic memory, so the Rule of Three does not
    // apply. Classes in this project that DO own memory implement all three.

    long   asCents() const;
    double asDollars() const;                    // display only, never for maths
    std::string toString() const;                // "$12.50"

    static Money fromDollars(double dollars);    // parses seeded/CSV input
    Money percentOf(double percent) const;       // tips, surcharges, discounts

    Money  operator+(const Money& rhs) const;    // arithmetic
    Money  operator-(const Money& rhs) const;
    Money& operator+=(const Money& rhs);
    Money  operator*(int quantity) const;        // line total = price * qty

    bool operator==(const Money& rhs) const;     // comparison
    bool operator!=(const Money& rhs) const;
    bool operator<(const Money& rhs) const;
    bool operator>(const Money& rhs) const;

    friend std::ostream& operator<<(std::ostream& out, const Money& money);
};

#endif // RESTAURANT_DOMAIN_MONEY_H
