#include "../include/domain/OrderLine.h"
#include <iomanip>
#include <stdexcept>

OrderLine::OrderLine() : itemId_(0), itemName_("(empty)"), unitPrice_(), quantity_(0) {}

OrderLine::OrderLine(int itemId, const std::string& itemName,
                     const Money& unitPrice, int quantity)
    : itemId_(itemId), itemName_(itemName), unitPrice_(unitPrice), quantity_(quantity) {
    if (quantity < 1) throw std::invalid_argument("OrderLine: quantity must be at least 1");
    if (unitPrice.asCents() < 0) throw std::invalid_argument("OrderLine: price must not be negative");
}

int                OrderLine::getItemId() const    { return itemId_; }
const std::string& OrderLine::getItemName() const  { return itemName_; }
const Money&       OrderLine::getUnitPrice() const { return unitPrice_; }
int                OrderLine::getQuantity() const  { return quantity_; }

void OrderLine::setQuantity(int quantity) {
    if (quantity < 1) throw std::invalid_argument("setQuantity: quantity must be at least 1");
    quantity_ = quantity;
}

void OrderLine::addQuantity(int more) {
    if (more < 1) throw std::invalid_argument("addQuantity: must add at least 1");
    quantity_ += more;
}

Money OrderLine::lineTotal() const { return unitPrice_ * quantity_; }

bool OrderLine::operator==(const OrderLine& rhs) const { return itemId_ == rhs.itemId_; }

std::ostream& operator<<(std::ostream& out, const OrderLine& line) {
    out << std::setw(3) << line.quantity_ << " x "
        << std::left << std::setw(26) << line.itemName_ << std::right
        << std::setw(9) << line.unitPrice_.toString()
        << std::setw(11) << line.lineTotal().toString();
    return out;
}
