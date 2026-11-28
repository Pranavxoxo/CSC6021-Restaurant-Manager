#ifndef RESTAURANT_DOMAIN_TAKEOUTORDER_H
#define RESTAURANT_DOMAIN_TAKEOUTORDER_H

#include "Order.h"

/*
 * TakeoutOrder - an order collected at the counter.
 *
 * Occupies no table and charges a flat packaging fee instead of gratuity.
 */
class TakeoutOrder : public Order {
private:
    std::string customerName_;
    std::string pickupSlot_;                       // "18:45" - synthetic
    bool        prepaid_;

    static const long PACKAGING_FEE_CENTS;

protected:
    void printHeader(std::ostream& out) const override;

public:
    TakeoutOrder();
    TakeoutOrder(int orderId, long placedAtEpoch, const std::string& customerName,
                 const std::string& pickupSlot, bool prepaid);
    TakeoutOrder(const TakeoutOrder& other);       // copy constructor
    ~TakeoutOrder() override;

    const std::string& getCustomerName() const;
    const std::string& getPickupSlot() const;
    bool               isPrepaid() const;
    void setCustomerName(const std::string& name); // throws if empty
    void setPickupSlot(const std::string& slot);   // throws if empty
    void setPrepaid(bool prepaid);

    std::string serviceType() const override;
    Money       serviceCharge() const override;
    Order*      clone() const override;
    std::string serialize() const override;
};

#endif // RESTAURANT_DOMAIN_TAKEOUTORDER_H
