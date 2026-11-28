#include "../include/core/Restaurant.h"
#include "../include/domain/DineInOrder.h"
#include "../include/domain/TakeoutOrder.h"

#include <cctype>
#include <ctime>
#include <sstream>
#include <stdexcept>

// ---------------------------------------------------------------- lifecycle

Restaurant::Restaurant(const std::string& name)
    : name_(name), menu_(), tables_(), ordersById_(), kitchenLine_(),
      undoHistory_(), completed_(), payments_(),
      nextOrderId_(5001), nextTicketId_(9001), nextPaymentId_(7001) {
    if (name.empty()) throw std::invalid_argument("Restaurant: name must not be empty");
}

void Restaurant::releaseOwned() {
    for (std::size_t i = 0; i < menu_.size(); ++i) delete menu_[i];
    menu_.clear();
    // Deleting through the forEach visitor: the pointer is const, the object
    // it points at is not, so this is a legal and complete cleanup.
    ordersById_.forEach([](const int&, Order* const& order) { delete order; });
    ordersById_ = HashMap<int, Order*>();
}

void Restaurant::copyFrom(const Restaurant& other) {
    name_          = other.name_;
    tables_        = other.tables_;
    kitchenLine_   = other.kitchenLine_;
    undoHistory_   = other.undoHistory_;
    completed_     = other.completed_;
    payments_      = other.payments_;
    nextOrderId_   = other.nextOrderId_;
    nextTicketId_  = other.nextTicketId_;
    nextPaymentId_ = other.nextPaymentId_;

    // Polymorphic members cannot be copied by assignment - the concrete type
    // is unknown here - so each one is cloned through its virtual clone().
    for (std::size_t i = 0; i < other.menu_.size(); ++i) {
        menu_.add(other.menu_[i]->clone());
    }
    other.ordersById_.forEach([this](const int& id, Order* const& order) {
        this->ordersById_.insert(id, order->clone());
    });
}

Restaurant::Restaurant(const Restaurant& other)
    : name_(other.name_), menu_(), tables_(), ordersById_(), kitchenLine_(),
      undoHistory_(), completed_(), payments_(),
      nextOrderId_(0), nextTicketId_(0), nextPaymentId_(0) {
    copyFrom(other);
}

Restaurant& Restaurant::operator=(const Restaurant& other) {
    if (this != &other) {
        releaseOwned();
        tables_.clear();
        payments_.clear();
        copyFrom(other);
    }
    return *this;
}

Restaurant::~Restaurant() { releaseOwned(); }

const std::string& Restaurant::getName() const { return name_; }

void Restaurant::setName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("setName: name must not be empty");
    name_ = name;
}

void Restaurant::clearAll() {
    releaseOwned();
    tables_.clear();
    payments_.clear();
    kitchenLine_ = Queue<KitchenTicket>();
    undoHistory_ = Stack<ActionRecord>();
    completed_   = Stack<int>();
    nextOrderId_ = 5001; nextTicketId_ = 9001; nextPaymentId_ = 7001;
}

// ---------------------------------------------------------------- menu

bool Restaurant::addMenuItem(MenuItem* item) {
    if (item == nullptr) throw std::invalid_argument("addMenuItem: null item");
    for (std::size_t i = 0; i < menu_.size(); ++i) {
        if (menu_[i]->getId() == item->getId()) {
            delete item;                 // reject duplicate id, do not leak it
            return false;
        }
    }
    menu_.add(item);
    return true;
}

MenuItem* Restaurant::findMenuItem(int itemId) {
    for (std::size_t i = 0; i < menu_.size(); ++i) {
        if (menu_[i]->getId() == itemId) return menu_[i];
    }
    return nullptr;
}

const MenuItem* Restaurant::findMenuItem(int itemId) const {
    for (std::size_t i = 0; i < menu_.size(); ++i) {
        if (menu_[i]->getId() == itemId) return menu_[i];
    }
    return nullptr;
}

bool Restaurant::removeMenuItem(int itemId) {
    for (std::size_t i = 0; i < menu_.size(); ++i) {
        if (menu_[i]->getId() == itemId) {
            delete menu_[i];
            return menu_.removeAt(i);
        }
    }
    return false;
}

std::size_t     Restaurant::menuSize() const { return menu_.size(); }
const MenuItem* Restaurant::menuAt(std::size_t index) const { return menu_.at(index); }

// ---------------------------------------------------------------- tables

bool Restaurant::addTable(const Table& table) {
    for (std::size_t i = 0; i < tables_.size(); ++i) {
        if (tables_[i].getNumber() == table.getNumber()) return false;
    }
    tables_.add(table);
    return true;
}

Table* Restaurant::findTable(int tableNumber) {
    for (std::size_t i = 0; i < tables_.size(); ++i) {
        if (tables_[i].getNumber() == tableNumber) return &tables_[i];
    }
    return nullptr;
}

std::size_t  Restaurant::tableCount() const { return tables_.size(); }
const Table& Restaurant::tableAt(std::size_t index) const { return tables_.at(index); }

int Restaurant::findFreeTableFor(int partySize) const {
    // Smallest table that still fits the party, so a group of two does not
    // take the eight-top that a later group will need.
    int  bestNumber = 0;
    int  bestSeats  = 0;
    for (std::size_t i = 0; i < tables_.size(); ++i) {
        const Table& t = tables_[i];
        if (t.canSeat(partySize) && t.getStatus() == TableStatus::Free) {
            if (bestNumber == 0 || t.getSeats() < bestSeats) {
                bestNumber = t.getNumber();
                bestSeats  = t.getSeats();
            }
        }
    }
    return bestNumber;
}

// ---------------------------------------------------------------- orders

int Restaurant::openDineInOrder(int tableNumber, const std::string& server, int partySize) {
    Table* table = findTable(tableNumber);
    if (table == nullptr) {
        throw std::invalid_argument("openDineInOrder: no table numbered " +
                                    std::to_string(tableNumber));
    }
    int id = nextOrderId_;
    // assign() throws if the table is occupied or too small, which aborts
    // before any id is consumed or any order object is created.
    table->assign(id, partySize);

    Order* order = new DineInOrder(id, static_cast<long>(std::time(nullptr)),
                                   tableNumber, server, partySize);
    ordersById_.insert(id, order);
    ++nextOrderId_;

    undoHistory_.push(ActionRecord(ActionType::SeatTable, id, tableNumber, 0,
                                   "seated party of " + std::to_string(partySize) +
                                   " at table " + std::to_string(tableNumber)));
    return id;
}

int Restaurant::openTakeoutOrder(const std::string& customer, const std::string& pickupSlot) {
    int id = nextOrderId_;
    Order* order = new TakeoutOrder(id, static_cast<long>(std::time(nullptr)),
                                    customer, pickupSlot, false);
    ordersById_.insert(id, order);
    ++nextOrderId_;
    return id;
}

Order* Restaurant::findOrder(int orderId) {
    if (!ordersById_.contains(orderId)) return nullptr;
    return ordersById_.at(orderId);
}

const Order* Restaurant::findOrder(int orderId) const {
    if (!ordersById_.contains(orderId)) return nullptr;
    return ordersById_.at(orderId);
}

bool Restaurant::addItemToOrder(int orderId, int itemId, int quantity) {
    Order*    order = findOrder(orderId);
    MenuItem* item  = findMenuItem(itemId);
    if (order == nullptr || item == nullptr) return false;
    if (!item->isAvailable()) {
        throw std::logic_error("addItemToOrder: '" + item->getName() + "' is unavailable");
    }
    order->addLine(OrderLine(item->getId(), item->getName(), item->sellingPrice(), quantity));
    undoHistory_.push(ActionRecord(ActionType::AddItem, orderId, itemId, quantity,
                                   "added " + std::to_string(quantity) + " x " + item->getName()));
    return true;
}

bool Restaurant::removeItemFromOrder(int orderId, int itemId) {
    Order* order = findOrder(orderId);
    if (order == nullptr) return false;

    int previousQuantity = 0;
    for (std::size_t i = 0; i < order->lineCount(); ++i) {
        if (order->lineAt(i).getItemId() == itemId) {
            previousQuantity = order->lineAt(i).getQuantity();
            break;
        }
    }
    if (previousQuantity == 0) return false;
    if (!order->removeItem(itemId)) return false;

    undoHistory_.push(ActionRecord(ActionType::RemoveItem, orderId, itemId, previousQuantity,
                                   "removed item " + std::to_string(itemId)));
    return true;
}

bool Restaurant::changeItemQuantity(int orderId, int itemId, int newQuantity) {
    Order* order = findOrder(orderId);
    if (order == nullptr) return false;

    int previousQuantity = 0;
    for (std::size_t i = 0; i < order->lineCount(); ++i) {
        if (order->lineAt(i).getItemId() == itemId) {
            previousQuantity = order->lineAt(i).getQuantity();
            break;
        }
    }
    if (previousQuantity == 0) return false;
    if (!order->changeQuantity(itemId, newQuantity)) return false;

    undoHistory_.push(ActionRecord(ActionType::ChangeQuantity, orderId, itemId, previousQuantity,
                                   "quantity " + std::to_string(previousQuantity) +
                                   " -> " + std::to_string(newQuantity)));
    return true;
}

bool Restaurant::cancelOrder(int orderId) {
    Order* order = findOrder(orderId);
    if (order == nullptr) return false;
    order->setStatus(OrderStatus::Cancelled);

    // A cancelled dine-in order must free its table or the floor plan drifts
    // out of step with reality.
    DineInOrder* dineIn = dynamic_cast<DineInOrder*>(order);
    if (dineIn != nullptr) {
        Table* table = findTable(dineIn->getTableNumber());
        if (table != nullptr && table->getCurrentOrderId() == orderId) table->release();
    }
    return true;
}

std::size_t Restaurant::orderCount() const { return ordersById_.size(); }

bool Restaurant::adoptOrder(Order* order) {
    if (order == nullptr) throw std::invalid_argument("adoptOrder: null order");
    if (ordersById_.contains(order->getOrderId())) return false;   // caller deletes
    ordersById_.insert(order->getOrderId(), order);
    if (order->getOrderId() >= nextOrderId_) nextOrderId_ = order->getOrderId() + 1;
    if (order->getStatus() == OrderStatus::Paid) completed_.push(order->getOrderId());
    return true;
}

void Restaurant::adoptPayment(const Payment& payment) {
    payments_.add(payment);
    if (payment.getPaymentId() >= nextPaymentId_) nextPaymentId_ = payment.getPaymentId() + 1;
}

// ---------------------------------------------------------------- kitchen

bool Restaurant::sendToKitchen(int orderId) {
    Order* order = findOrder(orderId);
    if (order == nullptr || order->lineCount() == 0) return false;
    if (order->getStatus() != OrderStatus::Open) return false;

    // Build the ticket summary and prep estimate from the live menu, because
    // a special plates faster than the food item it is priced against.
    std::ostringstream summary;
    int longestPrep = 0;
    summary << order->lineCount() << (order->lineCount() == 1 ? " item: " : " items: ");
    for (std::size_t i = 0; i < order->lineCount(); ++i) {
        const OrderLine& line = order->lineAt(i);
        if (i > 0) summary << ", ";
        summary << line.getItemName() << " x" << line.getQuantity();

        const MenuItem* item = findMenuItem(line.getItemId());
        if (item != nullptr && item->prepMinutes() > longestPrep) {
            longestPrep = item->prepMinutes();   // the line cooks in parallel
        }
    }

    KitchenTicket ticket(nextTicketId_, orderId, longestPrep, summary.str());
    kitchenLine_.enqueue(ticket);
    ++nextTicketId_;
    order->setStatus(OrderStatus::SentToKitchen);
    return true;
}

bool Restaurant::cookNextTicket(KitchenTicket& cookedOut) {
    if (kitchenLine_.isEmpty()) return false;
    cookedOut = kitchenLine_.dequeue();       // strict FIFO
    cookedOut.fire();
    Order* order = findOrder(cookedOut.getOrderId());
    if (order != nullptr && order->getStatus() == OrderStatus::SentToKitchen) {
        order->setStatus(OrderStatus::Ready);
    }
    return true;
}

bool Restaurant::escalateTicket(int ticketId) {
    // Rebuild the rail with the named ticket escalated. The queue is walked
    // once, so this is O(n) - acceptable because escalation is the rare case,
    // and it keeps the normal path a plain O(1) dequeue.
    if (kitchenLine_.isEmpty()) return false;
    Queue<KitchenTicket> rebuilt;
    bool found = false;
    while (!kitchenLine_.isEmpty()) {
        KitchenTicket t = kitchenLine_.dequeue();
        if (t.getTicketId() == ticketId) { t.escalate(); found = true; }
        rebuilt.enqueue(t);
    }
    kitchenLine_ = rebuilt;
    return found;
}

std::size_t Restaurant::kitchenQueueLength() const { return kitchenLine_.size(); }
const Queue<KitchenTicket>& Restaurant::kitchenLine() const { return kitchenLine_; }

// ---------------------------------------------------------------- service

bool Restaurant::serveOrder(int orderId) {
    Order* order = findOrder(orderId);
    if (order == nullptr) return false;
    if (order->getStatus() != OrderStatus::Ready) return false;
    order->setStatus(OrderStatus::Served);
    return true;
}

bool Restaurant::payOrder(int orderId, const Money& tip, PaymentMethod method,
                          const std::string& reference) {
    Order* order = findOrder(orderId);
    if (order == nullptr) return false;
    if (order->getStatus() == OrderStatus::Paid ||
        order->getStatus() == OrderStatus::Cancelled) return false;

    payments_.add(Payment(nextPaymentId_, orderId, order->total(), tip, method, reference));
    ++nextPaymentId_;
    order->setStatus(OrderStatus::Paid);
    completed_.push(orderId);

    DineInOrder* dineIn = dynamic_cast<DineInOrder*>(order);
    if (dineIn != nullptr) {
        Table* table = findTable(dineIn->getTableNumber());
        if (table != nullptr && table->getCurrentOrderId() == orderId) table->release();
    }
    return true;
}

std::size_t    Restaurant::paymentCount() const { return payments_.size(); }
const Payment& Restaurant::paymentAt(std::size_t index) const { return payments_.at(index); }

// ---------------------------------------------------------------- undo

bool Restaurant::canUndo() const { return !undoHistory_.isEmpty(); }

std::string Restaurant::peekUndoLabel() const {
    if (undoHistory_.isEmpty()) return "(nothing to undo)";
    return undoHistory_.peek().getLabel();
}

bool Restaurant::undoLast() {
    if (undoHistory_.isEmpty()) return false;
    ActionRecord action = undoHistory_.pop();
    Order* order = findOrder(action.getOrderId());

    switch (action.getType()) {
        case ActionType::AddItem: {
            if (order == nullptr) return false;
            // Undo of an add is a reduction, not a blanket delete: the guest
            // may have ordered that dish twice in two separate actions.
            int remaining = 0;
            for (std::size_t i = 0; i < order->lineCount(); ++i) {
                if (order->lineAt(i).getItemId() == action.getSubjectId()) {
                    remaining = order->lineAt(i).getQuantity() - action.getPreviousValue();
                    break;
                }
            }
            if (remaining > 0) return order->changeQuantity(action.getSubjectId(), remaining);
            return order->removeItem(action.getSubjectId());
        }
        case ActionType::RemoveItem: {
            if (order == nullptr) return false;
            const MenuItem* item = findMenuItem(action.getSubjectId());
            if (item == nullptr) return false;
            order->addLine(OrderLine(item->getId(), item->getName(),
                                     item->sellingPrice(), action.getPreviousValue()));
            return true;
        }
        case ActionType::ChangeQuantity: {
            if (order == nullptr) return false;
            return order->changeQuantity(action.getSubjectId(), action.getPreviousValue());
        }
        case ActionType::SeatTable: {
            Table* table = findTable(action.getSubjectId());
            if (table == nullptr) return false;
            table->release();
            if (order != nullptr) order->setStatus(OrderStatus::Cancelled);
            return true;
        }
    }
    return false;
}

std::size_t Restaurant::completedCount() const { return completed_.size(); }

// ---------------------------------------------------------------- search

void Restaurant::findOrdersByTable(int tableNumber, ArrayList<int>& matches) const {
    ordersById_.forEach([&matches, tableNumber](const int& id, Order* const& order) {
        const DineInOrder* dineIn = dynamic_cast<const DineInOrder*>(order);
        if (dineIn != nullptr && dineIn->getTableNumber() == tableNumber) matches.add(id);
    });
}

void Restaurant::findOrdersByStatus(OrderStatus status, ArrayList<int>& matches) const {
    ordersById_.forEach([&matches, status](const int& id, Order* const& order) {
        if (order->getStatus() == status) matches.add(id);
    });
}

void Restaurant::findMenuItemsByName(const std::string& fragment, ArrayList<int>& matches) const {
    // Case-insensitive substring match so "tea" finds "Iced Tea".
    std::string needle;
    for (std::size_t i = 0; i < fragment.size(); ++i) {
        needle += static_cast<char>(std::tolower(static_cast<unsigned char>(fragment[i])));
    }
    for (std::size_t i = 0; i < menu_.size(); ++i) {
        std::string hay;
        const std::string& name = menu_[i]->getName();
        for (std::size_t j = 0; j < name.size(); ++j) {
            hay += static_cast<char>(std::tolower(static_cast<unsigned char>(name[j])));
        }
        if (needle.empty() || hay.find(needle) != std::string::npos) {
            matches.add(menu_[i]->getId());
        }
    }
}

// ---------------------------------------------------------------- reports

Money Restaurant::totalSales() const {
    Money sum;
    for (std::size_t i = 0; i < payments_.size(); ++i) sum += payments_[i].getAmount();
    return sum;
}

Money Restaurant::totalTips() const {
    Money sum;
    for (std::size_t i = 0; i < payments_.size(); ++i) sum += payments_[i].getTip();
    return sum;
}

void Restaurant::salesByCategory(Money& food, Money& beverage, Money& special) const {
    food = Money(); beverage = Money(); special = Money();
    ordersById_.forEach([this, &food, &beverage, &special](const int&, Order* const& order) {
        if (order->getStatus() != OrderStatus::Paid) return;
        for (std::size_t i = 0; i < order->lineCount(); ++i) {
            const OrderLine& line = order->lineAt(i);
            const MenuItem*  item = this->findMenuItem(line.getItemId());
            if (item == nullptr) continue;
            const std::string category = item->category();
            if      (category == "FOOD")     food     += line.lineTotal();
            else if (category == "BEVERAGE") beverage += line.lineTotal();
            else                             special  += line.lineTotal();
        }
    });
}

void Restaurant::rankItemsBySales(ArrayList<int>& itemIds, ArrayList<long>& revenueCents) const {
    HashMap<int, long> totals;
    ordersById_.forEach([&totals](const int&, Order* const& order) {
        if (order->getStatus() != OrderStatus::Paid) return;
        for (std::size_t i = 0; i < order->lineCount(); ++i) {
            const OrderLine& line = order->lineAt(i);
            long cents = line.lineTotal().asCents();
            if (totals.contains(line.getItemId())) totals.at(line.getItemId()) += cents;
            else                                    totals.insert(line.getItemId(), cents);
        }
    });
    totals.forEach([&itemIds, &revenueCents](const int& id, const long& cents) {
        itemIds.add(id);
        revenueCents.add(cents);
    });
    // Selection-style ordering on two parallel lists, highest revenue first.
    for (std::size_t i = 0; i < revenueCents.size(); ++i) {
        std::size_t best = i;
        for (std::size_t j = i + 1; j < revenueCents.size(); ++j) {
            if (revenueCents[j] > revenueCents[best]) best = j;
        }
        if (best != i) {
            long  tmpRevenue = revenueCents[i]; revenueCents[i] = revenueCents[best]; revenueCents[best] = tmpRevenue;
            int   tmpId      = itemIds[i];      itemIds[i]      = itemIds[best];      itemIds[best]      = tmpId;
        }
    }
}

int Restaurant::occupiedTableCount() const {
    int count = 0;
    for (std::size_t i = 0; i < tables_.size(); ++i) {
        if (tables_[i].getStatus() == TableStatus::Occupied) ++count;
    }
    return count;
}

// ---------------------------------------------------------------- diagnostics

std::size_t Restaurant::hashBucketCount() const  { return ordersById_.bucketCount(); }
std::size_t Restaurant::hashCollisions() const   { return ordersById_.collisions(); }
std::size_t Restaurant::hashLongestChain() const { return ordersById_.longestChain(); }
double      Restaurant::hashLoadFactor() const   { return ordersById_.loadFactor(); }

int  Restaurant::getNextOrderId() const   { return nextOrderId_; }
int  Restaurant::getNextTicketId() const  { return nextTicketId_; }
int  Restaurant::getNextPaymentId() const { return nextPaymentId_; }

void Restaurant::setNextIds(int orderId, int ticketId, int paymentId) {
    if (orderId   > nextOrderId_)   nextOrderId_   = orderId;
    if (ticketId  > nextTicketId_)  nextTicketId_  = ticketId;
    if (paymentId > nextPaymentId_) nextPaymentId_ = paymentId;
}

std::ostream& operator<<(std::ostream& out, const Restaurant& r) {
    out << r.name_
        << "  |  menu " << r.menu_.size()
        << "  tables " << r.tables_.size() << " (" << r.occupiedTableCount() << " occupied)"
        << "  orders " << r.ordersById_.size()
        << "  kitchen " << r.kitchenLine_.size()
        << "  payments " << r.payments_.size()
        << "  sales " << r.totalSales().toString();
    return out;
}
