#include "../include/domain/DineInOrder.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int    DineInOrder::LARGE_PARTY_THRESHOLD        = 6;
const double DineInOrder::LARGE_PARTY_GRATUITY_PERCENT = 18.0;

DineInOrder::DineInOrder()
    : Order(), tableNumber_(0), serverName_("(unassigned)"), partySize_(1) {}

DineInOrder::DineInOrder(int orderId, long placedAtEpoch, int tableNumber,
                         const std::string& serverName, int partySize)
    : Order(orderId, placedAtEpoch), tableNumber_(tableNumber),
      serverName_(serverName), partySize_(partySize) {
    if (tableNumber <= 0) throw std::invalid_argument("DineInOrder: table number must be positive");
    if (serverName.empty()) throw std::invalid_argument("DineInOrder: server name must not be empty");
    if (partySize <= 0) throw std::invalid_argument("DineInOrder: party size must be positive");
}

DineInOrder::DineInOrder(const DineInOrder& other)
    : Order(other), tableNumber_(other.tableNumber_),
      serverName_(other.serverName_), partySize_(other.partySize_) {}

DineInOrder::~DineInOrder() {}

int                DineInOrder::getTableNumber() const { return tableNumber_; }
const std::string& DineInOrder::getServerName() const  { return serverName_; }
int                DineInOrder::getPartySize() const   { return partySize_; }

void DineInOrder::setTableNumber(int tableNumber) {
    if (tableNumber <= 0) throw std::invalid_argument("setTableNumber: must be positive");
    tableNumber_ = tableNumber;
}

void DineInOrder::setServerName(const std::string& name) {
    if (name.empty()) throw std::invalid_argument("setServerName: must not be empty");
    serverName_ = name;
}

void DineInOrder::setPartySize(int partySize) {
    if (partySize <= 0) throw std::invalid_argument("setPartySize: must be positive");
    partySize_ = partySize;
}

bool DineInOrder::isLargeParty() const { return partySize_ >= LARGE_PARTY_THRESHOLD; }

std::string DineInOrder::serviceType() const { return "DINEIN"; }

Money DineInOrder::serviceCharge() const {
    if (!isLargeParty()) return Money();          // no automatic gratuity
    return subtotal().percentOf(LARGE_PARTY_GRATUITY_PERCENT);
}

Order* DineInOrder::clone() const { return new DineInOrder(*this); }

std::string DineInOrder::serialize() const {
    std::ostringstream out;
    out << Order::serialize() << "|" << tableNumber_ << "," << serverName_ << "," << partySize_;
    return out.str();
}

void DineInOrder::printHeader(std::ostream& out) const {
    out << "  Order #" << getOrderId() << "  DINE-IN"
        << "  table " << tableNumber_
        << "  party of " << partySize_
        << "  server " << serverName_
        << "  [" << toString(getStatus()) << "]";
    if (isLargeParty()) out << "  (auto-gratuity applies)";
}
