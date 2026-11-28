#include "../include/core/ActionRecord.h"

std::string toString(ActionType type) {
    switch (type) {
        case ActionType::AddItem:        return "ADD_ITEM";
        case ActionType::RemoveItem:     return "REMOVE_ITEM";
        case ActionType::SeatTable:      return "SEAT_TABLE";
        case ActionType::ChangeQuantity: return "CHANGE_QUANTITY";
    }
    return "UNKNOWN";
}

ActionRecord::ActionRecord()
    : type_(ActionType::AddItem), orderId_(0), subjectId_(0),
      previousValue_(0), label_("(no action)") {}

ActionRecord::ActionRecord(ActionType type, int orderId, int subjectId,
                           int previousValue, const std::string& label)
    : type_(type), orderId_(orderId), subjectId_(subjectId),
      previousValue_(previousValue), label_(label) {}

ActionType         ActionRecord::getType() const          { return type_; }
int                ActionRecord::getOrderId() const       { return orderId_; }
int                ActionRecord::getSubjectId() const     { return subjectId_; }
int                ActionRecord::getPreviousValue() const { return previousValue_; }
const std::string& ActionRecord::getLabel() const         { return label_; }
