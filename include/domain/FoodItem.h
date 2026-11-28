#ifndef RESTAURANT_DOMAIN_FOODITEM_H
#define RESTAURANT_DOMAIN_FOODITEM_H

#include "MenuItem.h"

/*
 * FoodItem - kitchen-prepared dish.
 *
 * Overrides prepMinutes() because a spicier dish needs an extra pass on the
 * line, which feeds directly into kitchen queue priority.
 */
class FoodItem : public MenuItem {
private:
    bool vegetarian_;
    int  spiceLevel_;                     // 0 none .. 3 hot

protected:
    void printDetails(std::ostream& out) const override;

public:
    FoodItem();
    FoodItem(int id, const std::string& name, const Money& basePrice,
             int prepMinutes, bool vegetarian, int spiceLevel);
    FoodItem(const FoodItem& other);      // copy constructor
    ~FoodItem() override;

    bool isVegetarian() const;
    int  getSpiceLevel() const;
    void setVegetarian(bool vegetarian);
    void setSpiceLevel(int level);        // throws outside 0..3

    std::string category() const override;
    int         prepMinutes() const override;
    MenuItem*   clone() const override;
    std::string serialize() const override;
};

#endif // RESTAURANT_DOMAIN_FOODITEM_H
