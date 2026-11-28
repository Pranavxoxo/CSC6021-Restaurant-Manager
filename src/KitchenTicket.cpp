#include "../include/domain/KitchenTicket.h"
#include <iomanip>
#include <stdexcept>

const int KitchenTicket::DEFAULT_PRIORITY = 3;

KitchenTicket::KitchenTicket()
    : ticketId_(0), orderId_(0), priority_(DEFAULT_PRIORITY),
      prepMinutes_(0), summary_("(empty ticket)"), fired_(false) {}

KitchenTicket::KitchenTicket(int ticketId, int orderId, int prepMinutes,
                             const std::string& summary, int priority)
    : ticketId_(ticketId), orderId_(orderId), priority_(priority),
      prepMinutes_(prepMinutes), summary_(summary), fired_(false) {
    if (ticketId <= 0)   throw std::invalid_argument("KitchenTicket: ticket id must be positive");
    if (orderId  <= 0)   throw std::invalid_argument("KitchenTicket: order id must be positive");
    if (prepMinutes < 0) throw std::invalid_argument("KitchenTicket: prep minutes must not be negative");
    if (priority < 0 || priority > 5)
        throw std::invalid_argument("KitchenTicket: priority must be 0..5");
}

KitchenTicket::KitchenTicket(const KitchenTicket& other)
    : ticketId_(other.ticketId_), orderId_(other.orderId_), priority_(other.priority_),
      prepMinutes_(other.prepMinutes_), summary_(other.summary_), fired_(other.fired_) {}

KitchenTicket& KitchenTicket::operator=(const KitchenTicket& other) {
    if (this != &other) {
        ticketId_    = other.ticketId_;
        orderId_     = other.orderId_;
        priority_    = other.priority_;
        prepMinutes_ = other.prepMinutes_;
        summary_     = other.summary_;
        fired_       = other.fired_;
    }
    return *this;
}

int                KitchenTicket::getTicketId() const    { return ticketId_; }
int                KitchenTicket::getOrderId() const     { return orderId_; }
int                KitchenTicket::getPriority() const    { return priority_; }
int                KitchenTicket::getPrepMinutes() const { return prepMinutes_; }
const std::string& KitchenTicket::getSummary() const     { return summary_; }
bool               KitchenTicket::isFired() const        { return fired_; }

void KitchenTicket::setPriority(int priority) {
    if (priority < 0 || priority > 5)
        throw std::invalid_argument("setPriority: must be 0..5");
    priority_ = priority;
}

void KitchenTicket::fire() { fired_ = true; }

void KitchenTicket::escalate() { if (priority_ > 0) --priority_; }

bool KitchenTicket::isUrgent() const { return priority_ <= 1; }

bool KitchenTicket::operator==(const KitchenTicket& rhs) const {
    return ticketId_ == rhs.ticketId_;
}

bool KitchenTicket::operator<(const KitchenTicket& rhs) const {
    // More urgent first; equal urgency falls back to arrival order, so the
    // comparison never depends on which ticket happened to be compared first.
    if (priority_ != rhs.priority_) return priority_ < rhs.priority_;
    return ticketId_ < rhs.ticketId_;
}

std::ostream& operator<<(std::ostream& out, const KitchenTicket& ticket) {
    out << "Ticket " << std::setw(4) << ticket.ticketId_
        << "  order #" << std::setw(4) << ticket.orderId_
        << "  P" << ticket.priority_
        << (ticket.isUrgent() ? "*" : " ")
        << std::setw(4) << ticket.prepMinutes_ << "m  "
        << std::left << std::setw(34) << ticket.summary_ << std::right
        << (ticket.fired_ ? "[cooking]" : "[waiting]");
    return out;
}
