#include "../include/domain/TakeoutOrder.h"
#include <sstream>
#include <stdexcept>

const long TakeoutOrder::PACKAGING_FEE_CENTS = 150;   // flat $1.50

TakeoutOrder::TakeoutOrder()
    : Order(), customerName_("(walk-in)"), pickupSlot_("00:00"), prepaid_(false) {}

TakeoutOrder::TakeoutOrder(int orderId, long placedAtEpoch, const std::string& customerName,
                           const std::string& pickupSlot, bool prepaid)
    : Order(orderId, placedAtEpoch), customerName_(customerName),
      pickupSlot_(pickupSlot), prepaid_(prepaid) {
    if (customerName.empty()) throw std::invalid_argument("TakeoutOrder: customer name must not be empty");
    if (pickupSlot.empty())   throw std::invalid_argument("TakeoutOrder: pickup slot must not be empty");
}

TakeoutOrder::TakeoutOrder(const TakeoutOrder& other)
    : Order(other), customerName_(other.customerName_),
      pickupSlot_(other.pickupSlot_), prepaid_(other.prepaid_) {}

TakeoutOrder::~TakeoutOrder() {}

const std::string& TakeoutOrder::getCustomerName() const { return customerName_; }
const std::string& TakeoutOrder::getPickupSlot() const   { return pickupSlot_; }
bool               TakeoutOrder::isPrepaid() const       { return prepaid_; }

void TakeoutOrder::setCustomerName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("setCustomerName: must not be empty");
    customerName_ = name;
}

void TakeoutOrder::setPickupSlot(const std::string& slot) {
    if (slot.empty()) throw std::invalid_argument("setPickupSlot: must not be empty");
    pickupSlot_ = slot;
}

void TakeoutOrder::setPrepaid(bool prepaid) { prepaid_ = prepaid; }

std::string TakeoutOrder::serviceType() const { return "TAKEOUT"; }

Money TakeoutOrder::serviceCharge() const {
    if (lineCount() == 0) return Money();          // nothing to pack, nothing to charge
    return Money(PACKAGING_FEE_CENTS);
}

Order* TakeoutOrder::clone() const { return new TakeoutOrder(*this); }

std::string TakeoutOrder::serialize() const {
    std::ostringstream out;
    out << Order::serialize() << "|" << customerName_ << "," << pickupSlot_ << ","
        << (prepaid_ ? 1 : 0);
    return out.str();
}

void TakeoutOrder::printHeader(std::ostream& out) const {
    out << "  Order #" << getOrderId() << "  TAKEOUT"
        << "  for " << customerName_
        << "  pickup " << pickupSlot_
        << "  [" << toString(getStatus()) << "]"
        << (prepaid_ ? "  (prepaid)" : "");
}
