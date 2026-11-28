#ifndef RESTAURANT_CORE_ACTIONRECORD_H
#define RESTAURANT_CORE_ACTIONRECORD_H

#include <string>

/*
 * ActionRecord - one reversible operation, stored on the undo stack.
 *
 * The undo feature is the reason the history is a Stack and not a Queue: the
 * only action you can safely reverse is the most recent one, because an older
 * action may have been built on top of it. That is LIFO by definition.
 *
 * The record stores what is needed to reverse the action, not a copy of the
 * whole restaurant, so undo stays O(1) in memory per step.
 */

enum class ActionType { AddItem, RemoveItem, SeatTable, ChangeQuantity };

std::string toString(ActionType type);

class ActionRecord {
private:
    ActionType  type_;
    int         orderId_;
    int         subjectId_;        // menu item id, or table number for SeatTable
    int         previousValue_;    // quantity before the change
    std::string label_;            // human-readable, shown in the undo prompt

public:
    ActionRecord();                // required by Stack<T>
    ActionRecord(ActionType type, int orderId, int subjectId,
                 int previousValue, const std::string& label);

    ActionType         getType() const;
    int                getOrderId() const;
    int                getSubjectId() const;
    int                getPreviousValue() const;
    const std::string& getLabel() const;
};

#endif // RESTAURANT_CORE_ACTIONRECORD_H
