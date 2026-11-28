#ifndef RESTAURANT_DOMAIN_SPECIALITEM_H
#define RESTAURANT_DOMAIN_SPECIALITEM_H

#include "MenuItem.h"

/*
 * SpecialItem - limited-run dish sold at a discount.
 *
 * Overrides both sellingPrice() (discount applied) and prepMinutes() (specials
 * are fired first and cooked in a dedicated pan), so a single MenuItem* can
 * behave differently in price AND in kitchen priority.
 */
class SpecialItem : public MenuItem {
private:
    double      discountPercent_;         // 0 .. 90
    int         portionsRemaining_;
    std::string servedUntil_;             // "21:00" - synthetic, display only

protected:
    void printDetails(std::ostream& out) const override;

public:
    SpecialItem();
    SpecialItem(int id, const std::string& name, const Money& basePrice,
                int prepMinutes, double discountPercent,
                int portionsRemaining, const std::string& servedUntil);
    SpecialItem(const SpecialItem& other);
    ~SpecialItem() override;

    double             getDiscountPercent() const;
    int                getPortionsRemaining() const;
    const std::string& getServedUntil() const;
    void setDiscountPercent(double percent);   // throws outside 0..90
    void setPortionsRemaining(int portions);   // throws if negative
    bool claimPortion();                       // false when sold out

    std::string category() const override;
    Money       sellingPrice() const override;
    int         prepMinutes() const override;
    MenuItem*   clone() const override;
    std::string serialize() const override;
};

#endif // RESTAURANT_DOMAIN_SPECIALITEM_H
