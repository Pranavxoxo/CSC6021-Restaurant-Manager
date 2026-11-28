#include "../include/domain/SpecialItem.h"
#include <sstream>
#include <stdexcept>

SpecialItem::SpecialItem()
    : MenuItem(), discountPercent_(0.0), portionsRemaining_(0), servedUntil_("21:00") {}

SpecialItem::SpecialItem(int id, const std::string& name, const Money& basePrice,
                         int prepMinutes, double discountPercent,
                         int portionsRemaining, const std::string& servedUntil)
    : MenuItem(id, name, basePrice, prepMinutes),
      discountPercent_(discountPercent), portionsRemaining_(portionsRemaining),
      servedUntil_(servedUntil) {
    if (discountPercent < 0.0 || discountPercent > 90.0)
        throw std::invalid_argument("SpecialItem: discount must be 0..90 percent");
    if (portionsRemaining < 0)
        throw std::invalid_argument("SpecialItem: portions must not be negative");
}

SpecialItem::SpecialItem(const SpecialItem& other)
    : MenuItem(other), discountPercent_(other.discountPercent_),
      portionsRemaining_(other.portionsRemaining_), servedUntil_(other.servedUntil_) {}

SpecialItem::~SpecialItem() {}

double             SpecialItem::getDiscountPercent() const   { return discountPercent_; }
int                SpecialItem::getPortionsRemaining() const { return portionsRemaining_; }
const std::string& SpecialItem::getServedUntil() const       { return servedUntil_; }

void SpecialItem::setDiscountPercent(double percent) {
    if (percent < 0.0 || percent > 90.0)
        throw std::invalid_argument("setDiscountPercent: must be 0..90");
    discountPercent_ = percent;
}

void SpecialItem::setPortionsRemaining(int portions) {
    if (portions < 0) throw std::invalid_argument("setPortionsRemaining: must not be negative");
    portionsRemaining_ = portions;
}

bool SpecialItem::claimPortion() {
    if (portionsRemaining_ <= 0) return false;   // sold out: caller must handle
    --portionsRemaining_;
    if (portionsRemaining_ == 0) setAvailable(false);
    return true;
}

std::string SpecialItem::category() const { return "SPECIAL"; }

Money SpecialItem::sellingPrice() const {
    return getBasePrice() - getBasePrice().percentOf(discountPercent_);
}

int SpecialItem::prepMinutes() const {
    // Specials are fired on a dedicated pan, so they plate two minutes faster,
    // but never instantly.
    int faster = getBasePrepMinutes() - 2;
    return faster < 1 ? 1 : faster;
}

MenuItem* SpecialItem::clone() const { return new SpecialItem(*this); }

std::string SpecialItem::serialize() const {
    std::ostringstream out;
    out << MenuItem::serialize() << "," << discountPercent_ << ","
        << portionsRemaining_ << "," << servedUntil_;
    return out.str();
}

void SpecialItem::printDetails(std::ostream& out) const {
    out << "  -" << discountPercent_ << "%  " << portionsRemaining_
        << " left, until " << servedUntil_;
}
