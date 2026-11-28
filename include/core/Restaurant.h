#ifndef RESTAURANT_CORE_RESTAURANT_H
#define RESTAURANT_CORE_RESTAURANT_H

#include <iostream>
#include <string>

#include "ActionRecord.h"
#include "../ds/ArrayList.h"
#include "../ds/Queue.h"
#include "../ds/Stack.h"
#include "../ds/HashMap.h"
#include "../domain/MenuItem.h"
#include "../domain/Order.h"
#include "../domain/Table.h"
#include "../domain/KitchenTicket.h"
#include "../domain/Payment.h"

/*
 * Restaurant - the composition root and the only owner of domain objects.
 *
 * COMPOSITION: a Restaurant is composed of its menu, tables, orders, kitchen
 * line, payment record and undo history. None of those outlive it, and
 * destroying the Restaurant destroys all of them.
 *
 * Every container here is one of this project's own templated structures:
 *
 *   menu_          ArrayList<MenuItem*>      owned polymorphic items
 *   tables_        ArrayList<Table>          floor plan, by value
 *   ordersById_    HashMap<int, Order*>      O(1) average lookup by order id
 *   kitchenLine_   Queue<KitchenTicket>      FIFO rail
 *   undoHistory_   Stack<ActionRecord>       LIFO, reverse the newest first
 *   completed_     Stack<int>                completed-order history
 *   payments_      ArrayList<Payment>        sales record, by value
 *
 * This class owns raw MenuItem* and Order* and therefore implements the Rule
 * of Three. Copying clones every polymorphic object through its virtual
 * clone(), so two Restaurants never share an object.
 *
 * It deliberately contains NO input or output prompts: the menu layer talks to
 * the user, this class only changes state and reports results. That split is
 * what keeps the program out of main().
 */
class Restaurant {
private:
    std::string           name_;
    ArrayList<MenuItem*>  menu_;
    ArrayList<Table>      tables_;
    HashMap<int, Order*>  ordersById_;
    Queue<KitchenTicket>  kitchenLine_;
    Stack<ActionRecord>   undoHistory_;
    Stack<int>            completed_;
    ArrayList<Payment>    payments_;

    int nextOrderId_;
    int nextTicketId_;
    int nextPaymentId_;

    void releaseOwned();                       // delete every owned pointer
    void copyFrom(const Restaurant& other);    // deep copy via clone()

public:
    explicit Restaurant(const std::string& name = "Concordia Bistro");
    Restaurant(const Restaurant& other);       // copy constructor (deep)
    Restaurant& operator=(const Restaurant& other);
    ~Restaurant();

    const std::string& getName() const;
    void setName(const std::string& name);

    // ---- menu -------------------------------------------------------------
    bool            addMenuItem(MenuItem* item);      // takes ownership
    MenuItem*       findMenuItem(int itemId);
    const MenuItem* findMenuItem(int itemId) const;
    bool            removeMenuItem(int itemId);
    std::size_t     menuSize() const;
    const MenuItem* menuAt(std::size_t index) const;

    // ---- tables -----------------------------------------------------------
    bool        addTable(const Table& table);
    Table*      findTable(int tableNumber);
    std::size_t tableCount() const;
    const Table& tableAt(std::size_t index) const;
    int         findFreeTableFor(int partySize) const;   // 0 if none fits

    // ---- orders -----------------------------------------------------------
    int   openDineInOrder(int tableNumber, const std::string& server, int partySize);
    int   openTakeoutOrder(const std::string& customer, const std::string& pickupSlot);
    Order*       findOrder(int orderId);
    const Order* findOrder(int orderId) const;
    bool  addItemToOrder(int orderId, int itemId, int quantity);
    bool  removeItemFromOrder(int orderId, int itemId);
    bool  changeItemQuantity(int orderId, int itemId, int newQuantity);
    bool  cancelOrder(int orderId);
    std::size_t orderCount() const;

    // Used by the persistence layer to re-attach saved state. adoptOrder takes
    // ownership of the pointer and returns false if that id is already present,
    // in which case the caller still owns it and must delete it.
    bool adoptOrder(Order* order);
    void adoptPayment(const Payment& payment);

    // ---- kitchen ----------------------------------------------------------
    bool sendToKitchen(int orderId);
    bool cookNextTicket(KitchenTicket& cookedOut);       // FIFO
    bool escalateTicket(int ticketId);                   // allergy refire
    std::size_t kitchenQueueLength() const;
    const Queue<KitchenTicket>& kitchenLine() const;

    // ---- service and payment ----------------------------------------------
    bool serveOrder(int orderId);
    bool payOrder(int orderId, const Money& tip, PaymentMethod method,
                  const std::string& reference);
    std::size_t paymentCount() const;
    const Payment& paymentAt(std::size_t index) const;

    // ---- undo -------------------------------------------------------------
    bool        canUndo() const;
    std::string peekUndoLabel() const;
    bool        undoLast();
    std::size_t completedCount() const;

    // ---- search -----------------------------------------------------------
    void findOrdersByTable(int tableNumber, ArrayList<int>& matches) const;
    void findOrdersByStatus(OrderStatus status, ArrayList<int>& matches) const;
    void findMenuItemsByName(const std::string& fragment, ArrayList<int>& matches) const;

    // ---- reports (data only; formatting lives in the menu layer) ----------
    Money totalSales() const;
    Money totalTips() const;
    void  salesByCategory(Money& food, Money& beverage, Money& special) const;
    void  rankItemsBySales(ArrayList<int>& itemIds, ArrayList<long>& revenueCents) const;
    int   occupiedTableCount() const;

    // ---- hash diagnostics, for the performance report ---------------------
    std::size_t hashBucketCount() const;
    std::size_t hashCollisions() const;
    std::size_t hashLongestChain() const;
    double      hashLoadFactor() const;

    // ---- ids (persistence restores these so keys stay unique) -------------
    int  getNextOrderId() const;
    void setNextIds(int orderId, int ticketId, int paymentId);
    int  getNextTicketId() const;
    int  getNextPaymentId() const;

    void clearAll();                                   // used by Load/Reload

    friend std::ostream& operator<<(std::ostream& out, const Restaurant& r);
};

#endif // RESTAURANT_CORE_RESTAURANT_H
