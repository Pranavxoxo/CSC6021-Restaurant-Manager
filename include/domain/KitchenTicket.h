#ifndef RESTAURANT_DOMAIN_KITCHENTICKET_H
#define RESTAURANT_DOMAIN_KITCHENTICKET_H

#include <iostream>
#include <string>

/*
 * KitchenTicket - one order as the kitchen sees it.
 *
 * Tickets normally leave the line in arrival order (plain FIFO through
 * Queue<KitchenTicket>). Priority exists for the cases that genuinely jump the
 * line - an allergy refire or a comped remake - and the Kitchen submenu keeps
 * the two paths visibly separate so the demo can show FIFO first and the
 * exception second.
 *
 * Lower priority value means more urgent, matching how a real expo rail works.
 */
class KitchenTicket {
private:
    int         ticketId_;
    int         orderId_;
    int         priority_;                 // 0 urgent .. 5 routine
    int         prepMinutes_;
    std::string summary_;                  // "3 items: Curry, Salad, Tea"
    bool        fired_;                    // has the line started cooking it

    static const int DEFAULT_PRIORITY;

public:
    KitchenTicket();                       // required by Queue<T>
    KitchenTicket(int ticketId, int orderId, int prepMinutes,
                  const std::string& summary, int priority = DEFAULT_PRIORITY);
    KitchenTicket(const KitchenTicket& other);
    KitchenTicket& operator=(const KitchenTicket& other);

    int                getTicketId() const;
    int                getOrderId() const;
    int                getPriority() const;
    int                getPrepMinutes() const;
    const std::string& getSummary() const;
    bool               isFired() const;

    void setPriority(int priority);        // throws outside 0..5
    void fire();                           // kitchen starts cooking
    void escalate();                       // allergy refire etc.

    bool isUrgent() const;

    bool operator==(const KitchenTicket& rhs) const;  // same ticket
    bool operator<(const KitchenTicket& rhs) const;   // priority, then arrival

    friend std::ostream& operator<<(std::ostream& out, const KitchenTicket& ticket);
};

#endif // RESTAURANT_DOMAIN_KITCHENTICKET_H
