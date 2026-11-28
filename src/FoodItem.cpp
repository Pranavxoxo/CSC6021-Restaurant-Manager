#include "../include/domain/FoodItem.h"
#include <sstream>
#include <stdexcept>

FoodItem::FoodItem() : MenuItem(), vegetarian_(false), spiceLevel_(0) {}

FoodItem::FoodItem(int id, const std::string& name, const Money& basePrice,
                   int prepMinutes, bool vegetarian, int spiceLevel)
    : MenuItem(id, name, basePrice, prepMinutes),
      vegetarian_(vegetarian), spiceLevel_(spiceLevel) {
    if (spiceLevel < 0 || spiceLevel > 3)
        throw std::invalid_argument("FoodItem: spice level must be 0..3");
}

FoodItem::FoodItem(const FoodItem& other)
    : MenuItem(other), vegetarian_(other.vegetarian_), spiceLevel_(other.spiceLevel_) {}

FoodItem::~FoodItem() {}

bool FoodItem::isVegetarian() const  { return vegetarian_; }
int  FoodItem::getSpiceLevel() const { return spiceLevel_; }
void FoodItem::setVegetarian(bool vegetarian) { vegetarian_ = vegetarian; }

void FoodItem::setSpiceLevel(int level) {
    if (level < 0 || level > 3) throw std::invalid_argument("setSpiceLevel: must be 0..3");
    spiceLevel_ = level;
}

std::string FoodItem::category() const { return "FOOD"; }

int FoodItem::prepMinutes() const {
    // Hot dishes need one more minute on the line per spice level above mild.
    int extra = spiceLevel_ > 1 ? (spiceLevel_ - 1) : 0;
    return getBasePrepMinutes() + extra;
}

MenuItem* FoodItem::clone() const { return new FoodItem(*this); }

std::string FoodItem::serialize() const {
    std::ostringstream out;
    out << MenuItem::serialize() << "," << (vegetarian_ ? 1 : 0) << "," << spiceLevel_;
    return out.str();
}

void FoodItem::printDetails(std::ostream& out) const {
    if (vegetarian_) out << "  [veg]";
    if (spiceLevel_ > 0) {
        out << "  spice:";
        for (int i = 0; i < spiceLevel_; ++i) out << "*";
    }
}
