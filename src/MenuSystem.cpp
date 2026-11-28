#include "../include/ui/MenuSystem.h"
#include "../include/domain/FoodItem.h"
#include "../include/domain/BeverageItem.h"
#include "../include/domain/SpecialItem.h"
#include "../include/domain/DineInOrder.h"
#include "../include/domain/TakeoutOrder.h"

#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>

MenuSystem::MenuSystem(Restaurant& restaurant, Persistence& store, PerformanceLog& perfLog,
                       std::istream& in, std::ostream& out)
    : restaurant_(restaurant), store_(store), perfLog_(perfLog),
      in_(in), out_(out), dirty_(false) {}

bool MenuSystem::isDirty() const { return dirty_; }

// ---------------------------------------------------------------- input

std::string MenuSystem::trim(const std::string& text) {
    std::size_t first = 0;
    while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) ++first;
    std::size_t last = text.size();
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    return text.substr(first, last - first);
}

std::string MenuSystem::readLine(const std::string& prompt) {
    out_ << prompt;
    out_.flush();
    std::string line;
    if (!std::getline(in_, line)) throw InputClosed();
    return trim(line);
}

std::string MenuSystem::readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (!value.empty()) return Persistence::sanitiseField(value);
        reportError("that cannot be blank - please type something");
    }
}

int MenuSystem::readInt(const std::string& prompt, int min, int max) {
    while (true) {
        std::string raw = readLine(prompt);
        if (raw.empty()) { reportError("please enter a number"); continue; }
        try {
            std::size_t consumed = 0;
            int value = std::stoi(raw, &consumed);
            if (consumed != raw.size()) {
                reportError("'" + raw + "' has extra characters after the number");
                continue;
            }
            if (value < min || value > max) {
                reportError("enter a number between " + std::to_string(min) +
                            " and " + std::to_string(max));
                continue;
            }
            return value;
        } catch (const std::exception&) {
            reportError("'" + raw + "' is not a whole number");
        }
    }
}

double MenuSystem::readDouble(const std::string& prompt, double min, double max) {
    while (true) {
        std::string raw = readLine(prompt);
        if (raw.empty()) { reportError("please enter a number"); continue; }
        try {
            std::size_t consumed = 0;
            double value = std::stod(raw, &consumed);
            if (consumed != raw.size()) { reportError("'" + raw + "' has extra characters"); continue; }
            if (value < min || value > max) {
                std::ostringstream range;
                range << "enter a value between " << min << " and " << max;
                reportError(range.str());
                continue;
            }
            return value;
        } catch (const std::exception&) {
            reportError("'" + raw + "' is not a number");
        }
    }
}

Money MenuSystem::readMoney(const std::string& prompt) {
    while (true) {
        double dollars = readDouble(prompt + " (dollars, e.g. 12.50): ", 0.0, 100000.0);
        return Money::fromDollars(dollars);
    }
}

bool MenuSystem::readYesNo(const std::string& prompt) {
    while (true) {
        std::string raw = readLine(prompt + " (y/n): ");
        if (raw == "y" || raw == "Y" || raw == "yes") return true;
        if (raw == "n" || raw == "N" || raw == "no")  return false;
        reportError("please answer y or n");
    }
}

// ---------------------------------------------------------------- display

void MenuSystem::banner(const std::string& title) const {
    out_ << "\n" << std::string(74, '=') << "\n  " << title << "\n"
         << std::string(74, '=') << "\n";
}

void MenuSystem::pause() {
    readLine("\n  [enter] to continue ");
}

void MenuSystem::reportError(const std::string& message) const {
    out_ << "  !! " << message << "\n";
}

void MenuSystem::reportOk(const std::string& message) const {
    out_ << "  -> " << message << "\n";
}

void MenuSystem::showMainMenu() const {
    banner(restaurant_.getName() + "  -  MAIN MENU");
    out_ << "  " << restaurant_ << "\n"
         << (dirty_ ? "  * unsaved changes\n" : "")
         << "\n"
         << "   1. Records        add menu items, tables, open an order\n"
         << "   2. Operations     kitchen, service, payment, undo\n"
         << "   3. Search / View  find orders and menu items\n"
         << "   4. Update         change existing records\n"
         << "   5. Delete/Cancel  remove records, cancel orders\n"
         << "   6. Reports        floor, sales, ranked items, kitchen\n"
         << "   7. Persistence    save, reload, backup, status\n"
         << "   8. Performance    run the timing benchmark\n"
         << "   9. Demonstration  generate synthetic demo data\n"
         << "  10. Administration settings and diagnostics\n"
         << "   0. Exit           save and quit\n";
}

// ---------------------------------------------------------------- startup

void MenuSystem::startup() {
    banner("STARTUP");
    if (!store_.dataFilesExist()) {
        out_ << "  No saved data found in " << store_.getDirectory()
             << "/ - starting with an empty restaurant.\n"
             << "  Use menu 9 (Demonstration) to generate synthetic records.\n";
        return;
    }
    PersistenceReport report = store_.loadAll(restaurant_);
    if (report.succeeded) {
        out_ << "  Loaded from " << store_.getDirectory() << "/\n"
             << "    menu items : " << report.menuItems << "\n"
             << "    tables     : " << report.tables    << "\n"
             << "    orders     : " << report.orders    << "\n"
             << "    payments   : " << report.payments  << "\n";
    } else {
        reportError(report.message);
        reportError("starting empty so nothing is overwritten by accident");
    }
}

// ---------------------------------------------------------------- main loop

void MenuSystem::run() {
    try {
        while (true) {
            showMainMenu();
            int choice = readInt("\n  choose: ", 0, 10);
            switch (choice) {
                case 1:  recordsMenu();     break;
                case 2:  operationsMenu();  break;
                case 3:  searchMenu();      break;
                case 4:  updateMenu();      break;
                case 5:  deleteMenu();      break;
                case 6:  reportsMenu();     break;
                case 7:  persistenceMenu(); break;
                case 8:  performanceMenu(); break;
                case 9:  demoMenu();        break;
                case 10: adminMenu();       break;
                case 0:  saveOnExit();      return;
                default: break;
            }
        }
    } catch (const InputClosed&) {
        out_ << "\n  (input ended)\n";
        saveOnExit();
    }
}

void MenuSystem::saveOnExit() {
    banner("EXIT");
    if (!dirty_) {
        out_ << "  No changes to save.\n";
    } else {
        PersistenceReport report = store_.saveAll(restaurant_);
        if (report.succeeded) {
            out_ << "  Saved " << report.menuItems << " menu items, "
                 << report.tables << " tables, " << report.orders << " orders, "
                 << report.payments << " payments to " << store_.getDirectory() << "/\n";
            dirty_ = false;
        } else {
            reportError(report.message);
            reportError("your data could NOT be saved - the previous file is untouched");
        }
    }
    out_ << "  Releasing memory and closing cleanly.\n";
}

// ---------------------------------------------------------------- records

void MenuSystem::addFoodItem() {
    try {
        int id = readInt("  item id (100-199): ", 100, 199);
        if (restaurant_.findMenuItem(id) != nullptr) { reportError("id already in use"); return; }
        std::string name = readNonEmpty("  name: ");
        Money price      = readMoney("  price");
        int   prep       = readInt("  prep minutes (0-120): ", 0, 120);
        bool  veg        = readYesNo("  vegetarian?");
        int   spice      = readInt("  spice level (0-3): ", 0, 3);
        if (restaurant_.addMenuItem(new FoodItem(id, name, price, prep, veg, spice))) {
            reportOk("added food item " + std::to_string(id));
            dirty_ = true;
        } else {
            reportError("could not add that item");
        }
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::addBeverageItem() {
    try {
        int id = readInt("  item id (200-299): ", 200, 299);
        if (restaurant_.findMenuItem(id) != nullptr) { reportError("id already in use"); return; }
        std::string name = readNonEmpty("  name: ");
        Money price      = readMoney("  price");
        int   prep       = readInt("  prep minutes (0-30): ", 0, 30);
        int   ounces     = readInt("  size in ounces (1-64): ", 1, 64);
        bool  alcoholic  = readYesNo("  alcoholic?");
        if (restaurant_.addMenuItem(new BeverageItem(id, name, price, prep, ounces, alcoholic))) {
            reportOk("added beverage " + std::to_string(id) +
                     (ounces > 16 ? "  (over 16oz - 25% size upcharge applies)" : ""));
            dirty_ = true;
        } else {
            reportError("could not add that item");
        }
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::addSpecialItem() {
    try {
        int id = readInt("  item id (300-399): ", 300, 399);
        if (restaurant_.findMenuItem(id) != nullptr) { reportError("id already in use"); return; }
        std::string name = readNonEmpty("  name: ");
        Money  price     = readMoney("  base price");
        int    prep      = readInt("  prep minutes (1-120): ", 1, 120);
        double discount  = readDouble("  discount percent (0-90): ", 0.0, 90.0);
        int    portions  = readInt("  portions available (0-500): ", 0, 500);
        std::string until= readNonEmpty("  served until (e.g. 21:00): ");
        if (restaurant_.addMenuItem(new SpecialItem(id, name, price, prep,
                                                    discount, portions, until))) {
            reportOk("added special " + std::to_string(id));
            dirty_ = true;
        } else {
            reportError("could not add that item");
        }
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::addTableRecord() {
    try {
        int number = readInt("  table number (1-200): ", 1, 200);
        int seats  = readInt("  seats (1-20): ", 1, 20);
        if (restaurant_.addTable(Table(number, seats))) {
            reportOk("added table " + std::to_string(number));
            dirty_ = true;
        } else {
            reportError("table " + std::to_string(number) + " already exists");
        }
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::openDineIn() {
    if (restaurant_.tableCount() == 0) { reportError("no tables exist yet"); return; }
    try {
        int party = readInt("  party size (1-20): ", 1, 20);
        int suggested = restaurant_.findFreeTableFor(party);
        if (suggested == 0) {
            reportError("no free table fits a party of " + std::to_string(party));
            return;
        }
        out_ << "  smallest free table that fits: " << suggested << "\n";
        int table = readInt("  table number (0 to accept the suggestion): ", 0, 200);
        if (table == 0) table = suggested;
        std::string server = readNonEmpty("  server name: ");

        int id = restaurant_.openDineInOrder(table, server, party);
        reportOk("opened order #" + std::to_string(id) + " at table " + std::to_string(table));
        dirty_ = true;
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    } catch (const std::logic_error& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::openTakeout() {
    try {
        std::string customer = readNonEmpty("  customer label (synthetic, e.g. Guest-12): ");
        std::string slot     = readNonEmpty("  pickup time (e.g. 18:45): ");
        int id = restaurant_.openTakeoutOrder(customer, slot);
        reportOk("opened takeout order #" + std::to_string(id));
        dirty_ = true;
    } catch (const std::invalid_argument& e) {
        reportError(std::string("rejected: ") + e.what());
    }
}

void MenuSystem::recordsMenu() {
    while (true) {
        banner("RECORDS");
        out_ << "   1. Add food item\n   2. Add beverage\n   3. Add special\n"
             << "   4. Add table\n   5. Open dine-in order\n   6. Open takeout order\n"
             << "   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 6);
        switch (choice) {
            case 1: addFoodItem();     break;
            case 2: addBeverageItem(); break;
            case 3: addSpecialItem();  break;
            case 4: addTableRecord();  break;
            case 5: openDineIn();      break;
            case 6: openTakeout();     break;
            case 0: return;
            default: break;
        }
    }
}

// ---------------------------------------------------------------- operations

void MenuSystem::operationsMenu() {
    while (true) {
        banner("OPERATIONS");
        out_ << "  kitchen queue: " << restaurant_.kitchenQueueLength() << " waiting"
             << "   |   undo available: " << (restaurant_.canUndo() ? "yes" : "no") << "\n\n"
             << "   1. Add item to an order\n   2. Send order to the kitchen\n"
             << "   3. Cook next ticket (FIFO)\n   4. Escalate a ticket (allergy refire)\n"
             << "   5. Serve an order\n   6. Take payment\n"
             << "   7. Undo last action\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 7);
        try {
            if (choice == 0) return;
            if (choice == 1) {
                int orderId = readInt("  order id: ", 1, 999999);
                if (restaurant_.findOrder(orderId) == nullptr) { reportError("no such order"); continue; }
                int itemId = readInt("  menu item id: ", 1, 999);
                if (restaurant_.findMenuItem(itemId) == nullptr) { reportError("no such item"); continue; }
                int qty = readInt("  quantity (1-99): ", 1, 99);
                if (restaurant_.addItemToOrder(orderId, itemId, qty)) {
                    reportOk("added to order"); dirty_ = true;
                } else {
                    reportError("could not add that item");
                }
            } else if (choice == 2) {
                int orderId = readInt("  order id: ", 1, 999999);
                if (restaurant_.sendToKitchen(orderId)) {
                    reportOk("ticket queued; kitchen now has " +
                             std::to_string(restaurant_.kitchenQueueLength()));
                    dirty_ = true;
                } else {
                    reportError("order must exist, be OPEN, and have at least one item");
                }
            } else if (choice == 3) {
                KitchenTicket cooked;
                if (restaurant_.cookNextTicket(cooked)) {
                    out_ << "  cooked: " << cooked << "\n";
                    reportOk("order " + std::to_string(cooked.getOrderId()) + " is READY");
                    dirty_ = true;
                } else {
                    reportError("the kitchen queue is empty");
                }
            } else if (choice == 4) {
                int ticketId = readInt("  ticket id: ", 1, 999999);
                if (restaurant_.escalateTicket(ticketId)) { reportOk("ticket escalated"); dirty_ = true; }
                else reportError("no such ticket on the rail");
            } else if (choice == 5) {
                int orderId = readInt("  order id: ", 1, 999999);
                if (restaurant_.serveOrder(orderId)) { reportOk("served"); dirty_ = true; }
                else reportError("the order must be READY before it can be served");
            } else if (choice == 6) {
                int orderId = readInt("  order id: ", 1, 999999);
                const Order* order = restaurant_.findOrder(orderId);
                if (order == nullptr) { reportError("no such order"); continue; }
                out_ << "  amount due: " << order->total() << "\n";
                Money tip = readMoney("  tip");
                int method = readInt("  method 1=cash 2=card 3=mobile 4=giftcard: ", 1, 4);
                PaymentMethod chosen = method == 1 ? PaymentMethod::Cash
                                     : method == 2 ? PaymentMethod::Card
                                     : method == 3 ? PaymentMethod::Mobile
                                                   : PaymentMethod::GiftCard;
                std::string reference = (chosen == PaymentMethod::Cash) ? "cash"
                                      : readNonEmpty("  reference (synthetic, e.g. xxxx-4242): ");
                if (restaurant_.payOrder(orderId, tip, chosen, reference)) {
                    reportOk("payment recorded and any table released"); dirty_ = true;
                } else {
                    reportError("that order is already paid or cancelled");
                }
            } else if (choice == 7) {
                if (!restaurant_.canUndo()) { reportError("nothing to undo"); continue; }
                out_ << "  will undo: " << restaurant_.peekUndoLabel() << "\n";
                if (readYesNo("  proceed?")) {
                    if (restaurant_.undoLast()) { reportOk("undone"); dirty_ = true; }
                    else reportError("that action could not be reversed");
                }
            }
        } catch (const std::invalid_argument& e) {
            reportError(std::string("rejected: ") + e.what());
        } catch (const std::logic_error& e) {
            reportError(std::string("rejected: ") + e.what());
        }
    }
}

// ---------------------------------------------------------------- search

void MenuSystem::reportOrderDetail(int orderId) const {
    const Order* order = restaurant_.findOrder(orderId);
    if (order == nullptr) { reportError("no such order"); return; }
    out_ << *order << "\n";                 // overloaded <<, polymorphic header
}

void MenuSystem::searchMenu() {
    while (true) {
        banner("SEARCH / VIEW");
        out_ << "   1. Order by id\n   2. Orders by status\n   3. Orders by table\n"
             << "   4. Menu items by name\n   5. Show the whole menu\n"
             << "   6. Show all orders\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 6);
        if (choice == 0) return;

        if (choice == 1) {
            reportOrderDetail(readInt("  order id: ", 1, 999999));
        } else if (choice == 2) {
            int s = readInt("  1=open 2=sent 3=ready 4=served 5=paid 6=cancelled: ", 1, 6);
            OrderStatus status = s == 1 ? OrderStatus::Open
                               : s == 2 ? OrderStatus::SentToKitchen
                               : s == 3 ? OrderStatus::Ready
                               : s == 4 ? OrderStatus::Served
                               : s == 5 ? OrderStatus::Paid
                                        : OrderStatus::Cancelled;
            ArrayList<int> matches;
            restaurant_.findOrdersByStatus(status, matches);
            out_ << "  " << matches.size() << " order(s) with status " << toString(status) << "\n";
            for (std::size_t i = 0; i < matches.size(); ++i) reportOrderDetail(matches[i]);
        } else if (choice == 3) {
            ArrayList<int> matches;
            restaurant_.findOrdersByTable(readInt("  table number: ", 1, 200), matches);
            out_ << "  " << matches.size() << " order(s) found\n";
            for (std::size_t i = 0; i < matches.size(); ++i) reportOrderDetail(matches[i]);
        } else if (choice == 4) {
            ArrayList<int> matches;
            restaurant_.findMenuItemsByName(readLine("  name contains: "), matches);
            out_ << "  " << matches.size() << " item(s) found\n";
            for (std::size_t i = 0; i < matches.size(); ++i) {
                const MenuItem* item = restaurant_.findMenuItem(matches[i]);
                if (item != nullptr) out_ << "  " << *item << "\n";
            }
        } else if (choice == 5) {
            out_ << "  " << restaurant_.menuSize() << " menu item(s)\n";
            for (std::size_t i = 0; i < restaurant_.menuSize(); ++i) {
                out_ << "  " << *restaurant_.menuAt(i) << "\n";
            }
        } else if (choice == 6) {
            out_ << "  " << restaurant_.orderCount() << " order(s)\n";
            for (int id = 1; id < restaurant_.getNextOrderId(); ++id) {
                if (restaurant_.findOrder(id) != nullptr) reportOrderDetail(id);
            }
        }
        pause();
    }
}

// ---------------------------------------------------------------- update

void MenuSystem::updateMenu() {
    while (true) {
        banner("UPDATE");
        out_ << "   1. Change a menu item price\n   2. Rename a menu item\n"
             << "   3. Toggle item availability\n   4. Change an order line quantity\n"
             << "   5. Change table seat count\n   6. Reserve a table\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 6);
        if (choice == 0) return;
        try {
            if (choice == 1 || choice == 2 || choice == 3) {
                int id = readInt("  menu item id: ", 1, 999);
                MenuItem* item = restaurant_.findMenuItem(id);
                if (item == nullptr) { reportError("no such item"); continue; }
                out_ << "  current: " << *item << "\n";
                if (choice == 1)      item->setBasePrice(readMoney("  new base price"));
                else if (choice == 2) item->setName(readNonEmpty("  new name: "));
                else                  item->setAvailable(!item->isAvailable());
                out_ << "  updated: " << *item << "\n";
                dirty_ = true;
            } else if (choice == 4) {
                int orderId = readInt("  order id: ", 1, 999999);
                int itemId  = readInt("  item id: ", 1, 999);
                int qty     = readInt("  new quantity (0 removes the line): ", 0, 99);
                if (restaurant_.changeItemQuantity(orderId, itemId, qty)) {
                    reportOk("quantity updated"); dirty_ = true;
                } else {
                    reportError("that order does not contain that item");
                }
            } else if (choice == 5) {
                Table* table = restaurant_.findTable(readInt("  table number: ", 1, 200));
                if (table == nullptr) { reportError("no such table"); continue; }
                table->setSeats(readInt("  new seat count (1-20): ", 1, 20));
                reportOk("table updated"); dirty_ = true;
            } else if (choice == 6) {
                Table* table = restaurant_.findTable(readInt("  table number: ", 1, 200));
                if (table == nullptr) { reportError("no such table"); continue; }
                table->reserve();
                reportOk("table reserved"); dirty_ = true;
            }
        } catch (const std::invalid_argument& e) {
            reportError(std::string("rejected: ") + e.what());
        } catch (const std::logic_error& e) {
            reportError(std::string("rejected: ") + e.what());
        }
    }
}

// ---------------------------------------------------------------- delete

void MenuSystem::deleteMenu() {
    while (true) {
        banner("DELETE / CANCEL");
        out_ << "   1. Remove a menu item\n   2. Remove an item from an order\n"
             << "   3. Cancel an order (frees its table)\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 3);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                int id = readInt("  menu item id: ", 1, 999);
                const MenuItem* item = restaurant_.findMenuItem(id);
                if (item == nullptr) { reportError("no such item"); continue; }
                out_ << "  " << *item << "\n";
                if (readYesNo("  remove permanently?")) {
                    if (restaurant_.removeMenuItem(id)) { reportOk("removed"); dirty_ = true; }
                    else reportError("could not remove it");
                }
            } else if (choice == 2) {
                int orderId = readInt("  order id: ", 1, 999999);
                int itemId  = readInt("  item id: ", 1, 999);
                if (restaurant_.removeItemFromOrder(orderId, itemId)) {
                    reportOk("line removed (undo is available)"); dirty_ = true;
                } else {
                    reportError("that order does not contain that item");
                }
            } else if (choice == 3) {
                int orderId = readInt("  order id: ", 1, 999999);
                if (restaurant_.findOrder(orderId) == nullptr) { reportError("no such order"); continue; }
                if (readYesNo("  cancel this order?")) {
                    if (restaurant_.cancelOrder(orderId)) {
                        reportOk("cancelled and any table released"); dirty_ = true;
                    } else {
                        reportError("could not cancel it");
                    }
                }
            }
        } catch (const std::logic_error& e) {
            reportError(std::string("rejected: ") + e.what());
        }
    }
}

// ---------------------------------------------------------------- reports

void MenuSystem::reportFloorPlan() const {
    out_ << "\n  FLOOR PLAN   (" << restaurant_.occupiedTableCount() << " of "
         << restaurant_.tableCount() << " occupied)\n";
    for (std::size_t i = 0; i < restaurant_.tableCount(); ++i) {
        out_ << "  " << restaurant_.tableAt(i) << "\n";
    }
}

void MenuSystem::reportSalesByCategory() const {
    Money food, beverage, special;
    restaurant_.salesByCategory(food, beverage, special);
    out_ << "\n  SALES BY CATEGORY (paid orders only)\n"
         << "    food      " << std::setw(12) << food.toString()     << "\n"
         << "    beverage  " << std::setw(12) << beverage.toString() << "\n"
         << "    special   " << std::setw(12) << special.toString()  << "\n"
         << "    ---------------------------\n"
         << "    net sales " << std::setw(12) << restaurant_.totalSales().toString() << "\n"
         << "    tips      " << std::setw(12) << restaurant_.totalTips().toString()  << "\n";
}

void MenuSystem::reportTopItems() const {
    ArrayList<int>  ids;
    ArrayList<long> revenue;
    restaurant_.rankItemsBySales(ids, revenue);
    out_ << "\n  TOP ITEMS BY REVENUE (ranked)\n";
    if (ids.isEmpty()) { out_ << "    (no paid orders yet)\n"; return; }
    for (std::size_t i = 0; i < ids.size(); ++i) {
        const MenuItem* item = restaurant_.findMenuItem(ids[i]);
        out_ << "    " << std::setw(2) << (i + 1) << ". "
             << std::left << std::setw(26)
             << (item != nullptr ? item->getName() : "(removed item)") << std::right
             << std::setw(12) << Money(revenue[i]).toString() << "\n";
    }
}

void MenuSystem::reportKitchenStatus() const {
    out_ << "\n  KITCHEN RAIL (" << restaurant_.kitchenQueueLength() << " waiting, FIFO)\n";
    if (restaurant_.kitchenQueueLength() == 0) { out_ << "    (empty)\n"; return; }
    std::ostream& out = out_;
    restaurant_.kitchenLine().forEach([&out](const KitchenTicket& t) {
        out << "    " << t << "\n";
    });
}

void MenuSystem::reportsMenu() {
    while (true) {
        banner("REPORTS");
        out_ << "   1. Floor plan\n   2. Sales by category\n   3. Top items by revenue (ranked)\n"
             << "   4. Kitchen status\n   5. All four\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1 || choice == 5) reportFloorPlan();
        if (choice == 2 || choice == 5) reportSalesByCategory();
        if (choice == 3 || choice == 5) reportTopItems();
        if (choice == 4 || choice == 5) reportKitchenStatus();
        pause();
    }
}

// ---------------------------------------------------------------- persistence

void MenuSystem::persistenceMenu() {
    while (true) {
        banner("PERSISTENCE");
        out_ << "  directory: " << store_.getDirectory() << "\n"
             << "  unsaved changes: " << (dirty_ ? "YES" : "no") << "\n\n"
             << store_.statusLine()
             << "\n   1. Save now\n   2. Reload from disk (discards unsaved changes)\n"
             << "   3. Export a timestamped backup\n   4. Refresh this status\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 4);
        if (choice == 0) return;

        if (choice == 1) {
            PersistenceReport report = store_.saveAll(restaurant_);
            if (report.succeeded) {
                reportOk(report.message);
                out_ << "    " << report.menuItems << " menu, " << report.tables << " tables, "
                     << report.orders << " orders, " << report.payments << " payments\n";
                dirty_ = false;
            } else {
                reportError(report.message);
            }
        } else if (choice == 2) {
            if (dirty_ && !readYesNo("  unsaved changes will be lost - continue?")) continue;
            PersistenceReport report = store_.loadAll(restaurant_);
            if (report.succeeded) {
                reportOk(report.message);
                out_ << "    " << report.menuItems << " menu, " << report.tables << " tables, "
                     << report.orders << " orders, " << report.payments << " payments\n";
                dirty_ = false;
            } else {
                reportError(report.message);
            }
        } else if (choice == 3) {
            std::time_t now = std::time(nullptr);
            std::tm local;
#if defined(_WIN32)
            localtime_s(&local, &now);
#else
            localtime_r(&now, &local);
#endif
            char stamp[32];
            std::strftime(stamp, sizeof(stamp), "%Y%m%d-%H%M%S", &local);
            PersistenceReport report = store_.exportBackup(restaurant_, stamp);
            if (report.succeeded) reportOk(report.message);
            else                  reportError(report.message);
        }
        pause();
    }
}

// ---------------------------------------------------------------- performance

void MenuSystem::performanceMenu() {
    while (true) {
        banner("PERFORMANCE");
        out_ << "  Measurements are taken with std::chrono on synthetic data in a\n"
             << "  throwaway restaurant, so your real records are never touched.\n\n"
             << "  A time measurement is EVIDENCE, not proof. What supports the Big-O\n"
             << "  claim is the shape of the curve as n grows: the hash lookup should\n"
             << "  stay roughly flat while the linear scan climbs in step with n.\n\n"
             << "   1. Run the standard suite (n = 250 / 1000 / 4000)\n"
             << "   2. Run a custom size\n"
             << "   3. Benchmark save and load on the current data\n"
             << "   4. Show this session's results\n"
             << "   5. Append results to " << perfLog_.getLogPath() << "\n"
             << "   6. Hash table diagnostics\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 6);
        if (choice == 0) return;

        if (choice == 1 || choice == 2) {
            ArrayList<std::size_t> sizes;
            if (choice == 1) { sizes.add(250); sizes.add(1000); sizes.add(4000); }
            else {
                int n = readInt("  number of synthetic orders (10-20000): ", 10, 20000);
                sizes.add(static_cast<std::size_t>(n));
            }
            out_ << "  running...\n";
            Benchmark::runSuite(perfLog_, sizes);
            out_ << "\n" << perfLog_.render();
        } else if (choice == 3) {
            out_ << "  running...\n";
            Benchmark::runPersistenceSuite(perfLog_, restaurant_, store_.getDirectory());
            out_ << "\n" << perfLog_.render();
        } else if (choice == 4) {
            if (perfLog_.size() == 0) reportError("no measurements this session yet");
            else out_ << "\n" << perfLog_.render();
        } else if (choice == 5) {
            if (perfLog_.appendToFile()) reportOk("appended to " + perfLog_.getLogPath());
            else reportError("could not write " + perfLog_.getLogPath());
        } else if (choice == 6) {
            out_ << "\n  ORDER HASH TABLE\n"
                 << "    entries       : " << restaurant_.orderCount()      << "\n"
                 << "    buckets       : " << restaurant_.hashBucketCount() << "\n"
                 << "    collisions    : " << restaurant_.hashCollisions()  << "\n"
                 << "    longest chain : " << restaurant_.hashLongestChain() << "\n"
                 << "    load factor   : " << std::fixed << std::setprecision(3)
                 << restaurant_.hashLoadFactor() << "\n"
                 << "\n    The longest chain is the worst-case probe length. While it\n"
                 << "    stays small, lookup behaves like O(1); if it grew towards n,\n"
                 << "    the table would be degenerating into a linked list.\n";
        }
        pause();
    }
}

// ---------------------------------------------------------------- demo data

void MenuSystem::demoMenu() {
    banner("DEMONSTRATION DATA");
    out_ << "  Generates synthetic records so the program can be shown quickly.\n"
         << "  No real names, cards or contact details are ever created.\n\n"
         << "   1. Small demo set (realistic menu, 8 tables, a few live orders)\n"
         << "   2. Synthetic load set (choose a size)\n"
         << "   0. Back\n";
    int choice = readInt("\n  choose: ", 0, 2);
    if (choice == 0) return;

    if (choice == 1) {
        if (restaurant_.menuSize() > 0 &&
            !readYesNo("  this replaces the current data - continue?")) return;
        restaurant_.clearAll();
        restaurant_.addMenuItem(new FoodItem(101,     "Spicy Chicken Curry", Money(16,95), 14, false, 3));
        restaurant_.addMenuItem(new FoodItem(102,     "Garden Salad",        Money(9,50),   6, true,  0));
        restaurant_.addMenuItem(new FoodItem(103,     "Margherita Pizza",    Money(13,75), 11, true,  0));
        restaurant_.addMenuItem(new BeverageItem(201, "Iced Tea",            Money(3,00),   2, 20,   false));
        restaurant_.addMenuItem(new BeverageItem(202, "House Lager",         Money(6,50),   1, 16,   true));
        restaurant_.addMenuItem(new SpecialItem(301,  "Chef Tasting Plate",  Money(24,00), 12, 25.0, 8, "21:00"));
        for (int n = 1; n <= 8; ++n) restaurant_.addTable(Table(n, n <= 4 ? 2 : 8));

        int a = restaurant_.openDineInOrder(5, "Maria", 6);
        restaurant_.addItemToOrder(a, 101, 2);
        restaurant_.addItemToOrder(a, 201, 6);
        restaurant_.sendToKitchen(a);

        int b = restaurant_.openDineInOrder(1, "Andre", 2);
        restaurant_.addItemToOrder(b, 103, 1);
        restaurant_.addItemToOrder(b, 202, 2);

        int c = restaurant_.openTakeoutOrder("Guest-77", "18:45");
        restaurant_.addItemToOrder(c, 301, 1);
        restaurant_.sendToKitchen(c);

        int d = restaurant_.openTakeoutOrder("Guest-81", "19:10");
        restaurant_.addItemToOrder(d, 102, 2);
        restaurant_.sendToKitchen(d);
        KitchenTicket cooked;
        restaurant_.cookNextTicket(cooked);
        restaurant_.serveOrder(a);
        restaurant_.payOrder(a, Money(12,0), PaymentMethod::Card, "xxxx-4242");

        reportOk("demo data ready: 6 menu items, 8 tables, 4 orders, 1 paid");
        dirty_ = true;
    } else {
        int n = readInt("  number of synthetic orders (10-20000): ", 10, 20000);
        if (!readYesNo("  this replaces the current data - continue?")) return;
        Benchmark::buildSynthetic(restaurant_, static_cast<std::size_t>(n));
        reportOk("generated " + std::to_string(restaurant_.orderCount()) + " synthetic orders");
        dirty_ = true;
    }
    pause();
}

// ---------------------------------------------------------------- admin

void MenuSystem::adminMenu() {
    while (true) {
        banner("ADMINISTRATION");
        out_ << "   1. Rename the restaurant\n   2. Change the data directory\n"
             << "   3. Change the performance log path\n   4. Clear all data\n"
             << "   5. About this build\n   0. Back\n";
        int choice = readInt("\n  choose: ", 0, 5);
        if (choice == 0) return;
        try {
            if (choice == 1) {
                restaurant_.setName(readNonEmpty("  new name: "));
                reportOk("renamed"); dirty_ = true;
            } else if (choice == 2) {
                store_.setDirectory(readNonEmpty("  new data directory: "));
                reportOk("data directory is now " + store_.getDirectory());
            } else if (choice == 3) {
                perfLog_.setLogPath(readNonEmpty("  new log path: "));
                reportOk("performance log is now " + perfLog_.getLogPath());
            } else if (choice == 4) {
                if (readYesNo("  erase every record in memory?")) {
                    restaurant_.clearAll();
                    reportOk("cleared - nothing is written to disk until you save");
                    dirty_ = true;
                }
            } else if (choice == 5) {
                out_ << "\n  Restaurant Table, Order & Kitchen Queue Manager\n"
                     << "  CSC-6021 Data Structures and Algorithms II - OOP Portfolio Project\n"
                     << "  Pranav Anil Singh, Concordia University Chicago\n\n"
                     << "  Custom structures : Queue, Stack, HashMap, ArrayList (all templated)\n"
                     << "  Kitchen rail      : Queue<KitchenTicket>        FIFO\n"
                     << "  Undo history      : Stack<ActionRecord>         LIFO\n"
                     << "  Order lookup      : HashMap<int, Order*>        O(1) average\n"
                     << "  Order lines       : ArrayList<OrderLine>        merge sort for reports\n";
            }
        } catch (const std::invalid_argument& e) {
            reportError(std::string("rejected: ") + e.what());
        }
        pause();
    }
}
