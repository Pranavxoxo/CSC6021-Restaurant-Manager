#include "../include/domain/Payment.h"
#include <iomanip>
#include <stdexcept>

std::string toString(PaymentMethod method) {
    switch (method) {
        case PaymentMethod::Cash:     return "CASH";
        case PaymentMethod::Card:     return "CARD";
        case PaymentMethod::Mobile:   return "MOBILE";
        case PaymentMethod::GiftCard: return "GIFTCARD";
    }
    return "UNKNOWN";
}

PaymentMethod paymentMethodFromString(const std::string& text) {
    if (text == "CASH")     return PaymentMethod::Cash;
    if (text == "CARD")     return PaymentMethod::Card;
    if (text == "MOBILE")   return PaymentMethod::Mobile;
    if (text == "GIFTCARD") return PaymentMethod::GiftCard;
    throw std::invalid_argument("paymentMethodFromString: unknown method '" + text + "'");
}

Payment::Payment()
    : paymentId_(0), orderId_(0), amount_(), tip_(),
      method_(PaymentMethod::Cash), reference_("none") {}

Payment::Payment(int paymentId, int orderId, const Money& amount,
                 const Money& tip, PaymentMethod method, const std::string& reference)
    : paymentId_(paymentId), orderId_(orderId), amount_(amount), tip_(tip),
      method_(method), reference_(reference) {
    if (paymentId <= 0)      throw std::invalid_argument("Payment: id must be positive");
    if (orderId   <= 0)      throw std::invalid_argument("Payment: order id must be positive");
    if (amount.asCents() < 0) throw std::invalid_argument("Payment: amount must not be negative");
    if (tip.asCents()    < 0) throw std::invalid_argument("Payment: tip must not be negative");
}

Payment::Payment(const Payment& other)
    : paymentId_(other.paymentId_), orderId_(other.orderId_), amount_(other.amount_),
      tip_(other.tip_), method_(other.method_), reference_(other.reference_) {}

Payment& Payment::operator=(const Payment& other) {
    if (this != &other) {
        paymentId_ = other.paymentId_;
        orderId_   = other.orderId_;
        amount_    = other.amount_;
        tip_       = other.tip_;
        method_    = other.method_;
        reference_ = other.reference_;
    }
    return *this;
}

int                Payment::getPaymentId() const { return paymentId_; }
int                Payment::getOrderId() const   { return orderId_; }
const Money&       Payment::getAmount() const    { return amount_; }
const Money&       Payment::getTip() const       { return tip_; }
PaymentMethod      Payment::getMethod() const    { return method_; }
const std::string& Payment::getReference() const { return reference_; }

void Payment::setTip(const Money& tip) {
    if (tip.asCents() < 0) throw std::invalid_argument("setTip: tip must not be negative");
    tip_ = tip;
}

Money Payment::grandTotal() const { return amount_ + tip_; }

double Payment::tipPercent() const {
    if (amount_.asCents() == 0) return 0.0;
    return (static_cast<double>(tip_.asCents()) / static_cast<double>(amount_.asCents())) * 100.0;
}

bool Payment::operator==(const Payment& rhs) const { return paymentId_ == rhs.paymentId_; }
bool Payment::operator<(const Payment& rhs) const  { return grandTotal() < rhs.grandTotal(); }

Payment Payment::operator+(const Payment& rhs) const {
    if (orderId_ != rhs.orderId_) {
        throw std::logic_error("Payment::operator+ - cannot pool payments for different orders");
    }
    return Payment(paymentId_, orderId_, amount_ + rhs.amount_, tip_ + rhs.tip_,
                   method_, reference_ + "+" + rhs.reference_);
}

std::ostream& operator<<(std::ostream& out, const Payment& payment) {
    out << "Payment " << std::setw(4) << payment.paymentId_
        << "  order #" << std::setw(4) << payment.orderId_
        << std::setw(10) << payment.amount_.toString()
        << " + tip " << std::setw(8) << payment.tip_.toString()
        << " = " << std::setw(10) << payment.grandTotal().toString()
        << "  " << std::left << std::setw(9) << toString(payment.method_) << std::right
        << "  " << payment.reference_;
    return out;
}
