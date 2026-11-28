#include "../include/domain/MenuItem.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

MenuItem::MenuItem()
    : id_(0), name_("(unnamed)"), basePrice_(), prepMinutes_(0), available_(true) {}

MenuItem::MenuItem(int id, const std::string& name, const Money& basePrice, int prepMinutes)
    : id_(id), name_(name), basePrice_(basePrice), prepMinutes_(prepMinutes), available_(true) {
    if (name.empty())     throw std::invalid_argument("MenuItem: name must not be empty");
    if (prepMinutes < 0)  throw std::invalid_argument("MenuItem: prep minutes must not be negative");
    if (basePrice.asCents() < 0) throw std::invalid_argument("MenuItem: price must not be negative");
}

MenuItem::MenuItem(const MenuItem& other)
    : id_(other.id_), name_(other.name_), basePrice_(other.basePrice_),
      prepMinutes_(other.prepMinutes_), available_(other.available_) {}

MenuItem& MenuItem::operator=(const MenuItem& other) {
    if (this != &other) {
        id_          = other.id_;
        name_        = other.name_;
        basePrice_   = other.basePrice_;
        prepMinutes_ = other.prepMinutes_;
        available_   = other.available_;
    }
    return *this;
}

MenuItem::~MenuItem() {}

int                MenuItem::getId() const              { return id_; }
const std::string& MenuItem::getName() const            { return name_; }
const Money&       MenuItem::getBasePrice() const       { return basePrice_; }
int                MenuItem::getBasePrepMinutes() const { return prepMinutes_; }
bool               MenuItem::isAvailable() const        { return available_; }

void MenuItem::setName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("setName: name must not be empty");
    name_ = name;
}

void MenuItem::setBasePrice(const Money& price) {
    if (price.asCents() < 0) throw std::invalid_argument("setBasePrice: price must not be negative");
    basePrice_ = price;
}

void MenuItem::setPrepMinutes(int minutes) {
    if (minutes < 0) throw std::invalid_argument("setPrepMinutes: minutes must not be negative");
    prepMinutes_ = minutes;
}

void MenuItem::setAvailable(bool available) { available_ = available; }

Money MenuItem::sellingPrice() const { return basePrice_; }
int   MenuItem::prepMinutes()  const { return prepMinutes_; }

std::string MenuItem::serialize() const {
    std::ostringstream out;
    out << category() << "," << id_ << "," << name_ << ","
        << basePrice_.asCents() << "," << prepMinutes_ << "," << (available_ ? 1 : 0);
    return out.str();
}

bool MenuItem::operator==(const MenuItem& rhs) const { return id_ == rhs.id_; }
bool MenuItem::operator<(const MenuItem& rhs) const  { return sellingPrice() < rhs.sellingPrice(); }

std::ostream& operator<<(std::ostream& out, const MenuItem& item) {
    out << "[" << std::setw(4) << item.id_ << "] "
        << std::left << std::setw(26) << item.name_ << std::right
        << std::setw(9)  << item.sellingPrice().toString()
        << std::setw(5)  << item.prepMinutes() << "m  "
        << std::left << std::setw(9) << item.category() << std::right
        << (item.available_ ? "" : "  (UNAVAILABLE)");
    item.printDetails(out);                      // virtual: subtype adds its own
    return out;
}
