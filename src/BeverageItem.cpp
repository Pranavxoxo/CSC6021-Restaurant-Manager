#include "../include/domain/BeverageItem.h"
#include <sstream>
#include <stdexcept>

BeverageItem::BeverageItem() : MenuItem(), sizeOunces_(12), alcoholic_(false) {}

BeverageItem::BeverageItem(int id, const std::string& name, const Money& basePrice,
                           int prepMinutes, int sizeOunces, bool alcoholic)
    : MenuItem(id, name, basePrice, prepMinutes),
      sizeOunces_(sizeOunces), alcoholic_(alcoholic) {
    if (sizeOunces <= 0) throw std::invalid_argument("BeverageItem: size must be positive");
}

BeverageItem::BeverageItem(const BeverageItem& other)
    : MenuItem(other), sizeOunces_(other.sizeOunces_), alcoholic_(other.alcoholic_) {}

BeverageItem::~BeverageItem() {}

int  BeverageItem::getSizeOunces() const { return sizeOunces_; }
bool BeverageItem::isAlcoholic() const   { return alcoholic_; }

void BeverageItem::setSizeOunces(int ounces) {
    if (ounces <= 0) throw std::invalid_argument("setSizeOunces: size must be positive");
    sizeOunces_ = ounces;
}

void BeverageItem::setAlcoholic(bool alcoholic) { alcoholic_ = alcoholic; }

std::string BeverageItem::category() const { return "BEVERAGE"; }

Money BeverageItem::sellingPrice() const {
    // One menu row covers every size: anything over 16oz carries a 25% upcharge.
    if (sizeOunces_ > 16) return getBasePrice() + getBasePrice().percentOf(25.0);
    return getBasePrice();
}

MenuItem* BeverageItem::clone() const { return new BeverageItem(*this); }

std::string BeverageItem::serialize() const {
    std::ostringstream out;
    out << MenuItem::serialize() << "," << sizeOunces_ << "," << (alcoholic_ ? 1 : 0);
    return out.str();
}

void BeverageItem::printDetails(std::ostream& out) const {
    out << "  " << sizeOunces_ << "oz";
    if (alcoholic_) out << "  [21+]";
}
