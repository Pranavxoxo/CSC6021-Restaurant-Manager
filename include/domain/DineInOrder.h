#ifndef RESTAURANT_DOMAIN_DINEINORDER_H
#define RESTAURANT_DOMAIN_DINEINORDER_H

#include "Order.h"

/*
 * DineInOrder - an order attached to a table in the dining room.
 *
 * Adds an automatic gratuity for large parties, which is the whole reason the
 * service charge is virtual: takeout charges packaging instead, and neither
 * subtype needs to know the other exists.
 */
class DineInOrder : public Order {
private:
    int         tableNumber_;
    std::string serverName_;
    int         partySize_;

    static const int    LARGE_PARTY_THRESHOLD;
    static const double LARGE_PARTY_GRATUITY_PERCENT;

protected:
    void printHeader(std::ostream& out) const override;

public:
    DineInOrder();
    DineInOrder(int orderId, long placedAtEpoch, int tableNumber,
                const std::string& serverName, int partySize);
    DineInOrder(const DineInOrder& other);          // copy constructor
    ~DineInOrder() override;

    int                getTableNumber() const;
    const std::string& getServerName() const;
    int                getPartySize() const;
    void setTableNumber(int tableNumber);           // throws if <= 0
    void setServerName(const std::string& name);    // throws if empty
    void setPartySize(int partySize);               // throws if <= 0

    bool isLargeParty() const;

    std::string serviceType() const override;
    Money       serviceCharge() const override;
    Order*      clone() const override;
    std::string serialize() const override;
};

#endif // RESTAURANT_DOMAIN_DINEINORDER_H
