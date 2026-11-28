#ifndef RESTAURANT_DOMAIN_BEVERAGEITEM_H
#define RESTAURANT_DOMAIN_BEVERAGEITEM_H

#include "MenuItem.h"

/*
 * BeverageItem - drink poured at the bar.
 *
 * Overrides sellingPrice() so larger sizes cost more without duplicating a
 * menu entry per size, and reports an age restriction the order layer checks.
 */
class BeverageItem : public MenuItem {
private:
    int  sizeOunces_;
    bool alcoholic_;

protected:
    void printDetails(std::ostream& out) const override;

public:
    BeverageItem();
    BeverageItem(int id, const std::string& name, const Money& basePrice,
                 int prepMinutes, int sizeOunces, bool alcoholic);
    BeverageItem(const BeverageItem& other);
    ~BeverageItem() override;

    int  getSizeOunces() const;
    bool isAlcoholic() const;
    void setSizeOunces(int ounces);       // throws if <= 0
    void setAlcoholic(bool alcoholic);

    std::string category() const override;
    Money       sellingPrice() const override;
    MenuItem*   clone() const override;
    std::string serialize() const override;
};

#endif // RESTAURANT_DOMAIN_BEVERAGEITEM_H
