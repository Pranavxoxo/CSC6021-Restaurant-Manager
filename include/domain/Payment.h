#ifndef RESTAURANT_DOMAIN_PAYMENT_H
#define RESTAURANT_DOMAIN_PAYMENT_H

#include <iostream>
#include <string>
#include "Money.h"

/*
 * Payment - money taken for one order.
 *
 * Stores only a synthetic method and a last-four placeholder. No real card
 * numbers, names or contact details are ever held, as the brief requires.
 */

enum class PaymentMethod { Cash, Card, Mobile, GiftCard };

std::string   toString(PaymentMethod method);
PaymentMethod paymentMethodFromString(const std::string& text);

class Payment {
private:
    int           paymentId_;
    int           orderId_;
    Money         amount_;
    Money         tip_;
    PaymentMethod method_;
    std::string   reference_;            // "xxxx-4242" synthetic

public:
    Payment();
    Payment(int paymentId, int orderId, const Money& amount,
            const Money& tip, PaymentMethod method, const std::string& reference);
    Payment(const Payment& other);
    Payment& operator=(const Payment& other);

    int                getPaymentId() const;
    int                getOrderId() const;
    const Money&       getAmount() const;
    const Money&       getTip() const;
    PaymentMethod      getMethod() const;
    const std::string& getReference() const;

    void setTip(const Money& tip);       // throws if negative

    Money  grandTotal() const;           // amount + tip
    double tipPercent() const;

    bool operator==(const Payment& rhs) const;
    bool operator<(const Payment& rhs) const;   // by grand total, for ranking
    Payment operator+(const Payment& rhs) const;// pooling a split bill

    friend std::ostream& operator<<(std::ostream& out, const Payment& payment);
};

#endif // RESTAURANT_DOMAIN_PAYMENT_H
