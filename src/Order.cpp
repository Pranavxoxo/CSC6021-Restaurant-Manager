#include "../include/domain/Order.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

const double Order::TAX_PERCENT = 10.25;        // Cook County style rate, synthetic

std::string toString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Open:          return "OPEN";
        case OrderStatus::SentToKitchen: return "SENT_TO_KITCHEN";
        case OrderStatus::Ready:         return "READY";
        case OrderStatus::Served:        return "SERVED";
        case OrderStatus::Paid:          return "PAID";
        case OrderStatus::Cancelled:     return "CANCELLED";
    }
    return "UNKNOWN";
}

OrderStatus orderStatusFromString(const std::string& text) {
    if (text == "OPEN")            return OrderStatus::Open;
    if (text == "SENT_TO_KITCHEN") return OrderStatus::SentToKitchen;
    if (text == "READY")           return OrderStatus::Ready;
    if (text == "SERVED")          return OrderStatus::Served;
    if (text == "PAID")            return OrderStatus::Paid;
    if (text == "CANCELLED")       return OrderStatus::Cancelled;
    throw std::invalid_argument("orderStatusFromString: unknown status '" + text + "'");
}

Order::Order() : orderId_(0), lines_(), status_(OrderStatus::Open), placedAtEpoch_(0) {}

Order::Order(int orderId, long placedAtEpoch)
    : orderId_(orderId), lines_(), status_(OrderStatus::Open), placedAtEpoch_(placedAtEpoch) {
    if (orderId <= 0) throw std::invalid_argument("Order: id must be positive");
}

Order::Order(const Order& other)
    : orderId_(other.orderId_), lines_(other.lines_),
      status_(other.status_), placedAtEpoch_(other.placedAtEpoch_) {}

Order& Order::operator=(const Order& other) {
    if (this != &other) {
        orderId_       = other.orderId_;
        lines_         = other.lines_;        // ArrayList deep-copies itself
        status_        = other.status_;
        placedAtEpoch_ = other.placedAtEpoch_;
    }
    return *this;
}

Order::~Order() {}

int         Order::getOrderId() const       { return orderId_; }
OrderStatus Order::getStatus() const        { return status_; }
long        Order::getPlacedAtEpoch() const { return placedAtEpoch_; }
std::size_t Order::lineCount() const        { return lines_.size(); }

const OrderLine& Order::lineAt(std::size_t index) const { return lines_.at(index); }

void Order::setStatus(OrderStatus status) {
    // A paid or cancelled order is final; reopening it would corrupt the sales
    // report and the payment record.
    if (status_ == OrderStatus::Paid || status_ == OrderStatus::Cancelled) {
        throw std::logic_error("setStatus: order " + std::to_string(orderId_) +
                               " is already " + toString(status_) + " and cannot change");
    }
    status_ = status;
}

void Order::setPlacedAtEpoch(long epoch) { placedAtEpoch_ = epoch; }

void Order::addLine(const OrderLine& line) {
    if (status_ != OrderStatus::Open) {
        throw std::logic_error("addLine: order " + std::to_string(orderId_) +
                               " is " + toString(status_) + "; only OPEN orders accept items");
    }
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        if (lines_[i].getItemId() == line.getItemId()) {
            lines_[i].addQuantity(line.getQuantity());   // merge duplicates
            return;
        }
    }
    lines_.add(line);
}

bool Order::removeItem(int itemId) {
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        if (lines_[i].getItemId() == itemId) return lines_.removeAt(i);
    }
    return false;
}

bool Order::changeQuantity(int itemId, int newQuantity) {
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        if (lines_[i].getItemId() == itemId) {
            if (newQuantity < 1) return lines_.removeAt(i);   // 0 means remove
            lines_[i].setQuantity(newQuantity);
            return true;
        }
    }
    return false;
}

Money Order::subtotal() const {
    Money sum;
    for (std::size_t i = 0; i < lines_.size(); ++i) sum += lines_[i].lineTotal();
    return sum;
}

Money Order::taxAmount() const { return subtotal().percentOf(TAX_PERCENT); }

int Order::totalPrepMinutes(int perItemMinutes) const {
    int total = 0;
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        total += perItemMinutes * lines_[i].getQuantity();
    }
    return total;
}

Money Order::total() const { return subtotal() + taxAmount() + serviceCharge(); }

std::string Order::serialize() const {
    std::ostringstream out;
    out << serviceType() << "," << orderId_ << "," << toString(status_) << ","
        << placedAtEpoch_ << "," << lines_.size();
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        out << "," << lines_[i].getItemId()
            << "," << lines_[i].getItemName()
            << "," << lines_[i].getUnitPrice().asCents()
            << "," << lines_[i].getQuantity();
    }
    return out.str();
}

Order& Order::operator+=(const OrderLine& line) { addLine(line); return *this; }

bool Order::operator==(const Order& rhs) const { return orderId_ == rhs.orderId_; }
bool Order::operator<(const Order& rhs) const  { return total() < rhs.total(); }

std::ostream& operator<<(std::ostream& out, const Order& order) {
    order.printHeader(out);                      // virtual: subtype's own header
    out << "\n";
    if (order.lines_.isEmpty()) {
        out << "      (no items yet)\n";
    } else {
        for (std::size_t i = 0; i < order.lines_.size(); ++i) {
            out << "      " << order.lines_[i] << "\n";
        }
    }
    out << "      " << std::left << std::setw(32) << "Subtotal" << std::right
        << std::setw(11) << order.subtotal().toString() << "\n"
        << "      " << std::left << std::setw(32) << "Tax" << std::right
        << std::setw(11) << order.taxAmount().toString() << "\n"
        << "      " << std::left << std::setw(32) << (order.serviceType() == "DINEIN"
                                                      ? "Gratuity" : "Packaging") << std::right
        << std::setw(11) << order.serviceCharge().toString() << "\n"
        << "      " << std::left << std::setw(32) << "TOTAL" << std::right
        << std::setw(11) << order.total().toString();
    return out;
}
