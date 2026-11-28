#include "../include/io/Persistence.h"
#include "../include/domain/FoodItem.h"
#include "../include/domain/BeverageItem.h"
#include "../include/domain/SpecialItem.h"
#include "../include/domain/DineInOrder.h"
#include "../include/domain/TakeoutOrder.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <sys/stat.h>

PersistenceError::PersistenceError(const std::string& message)
    : std::runtime_error(message) {}

PersistenceReport::PersistenceReport()
    : succeeded(false), menuItems(0), tables(0), orders(0), payments(0), message("") {}

Persistence::Persistence(const std::string& directory) : directory_(directory) {}

const std::string& Persistence::getDirectory() const { return directory_; }
void Persistence::setDirectory(const std::string& directory) { directory_ = directory; }

std::string Persistence::path(const std::string& filename) const {
    return directory_ + "/" + filename;
}

// ---------------------------------------------------------------- helpers

std::string Persistence::sanitiseField(const std::string& raw) {
    std::string clean;
    clean.reserve(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) {
        char c = raw[i];
        if (c == ',' || c == '|' || c == '\n' || c == '\r') clean += ' ';
        else                                                clean += c;
    }
    return clean;
}

void Persistence::splitFields(const std::string& line, char delimiter,
                              ArrayList<std::string>& out) {
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == delimiter) { out.add(current); current.clear(); }
        else                      { current += line[i]; }
    }
    out.add(current);
}

int Persistence::parseInt(const std::string& text, const std::string& context) {
    try {
        std::size_t consumed = 0;
        int value = std::stoi(text, &consumed);
        if (consumed != text.size()) {
            throw PersistenceError(context + ": '" + text + "' has trailing characters");
        }
        return value;
    } catch (const PersistenceError&) {
        throw;
    } catch (const std::exception&) {
        throw PersistenceError(context + ": '" + text + "' is not a whole number");
    }
}

long Persistence::parseLong(const std::string& text, const std::string& context) {
    try {
        std::size_t consumed = 0;
        long value = std::stol(text, &consumed);
        if (consumed != text.size()) {
            throw PersistenceError(context + ": '" + text + "' has trailing characters");
        }
        return value;
    } catch (const PersistenceError&) {
        throw;
    } catch (const std::exception&) {
        throw PersistenceError(context + ": '" + text + "' is not a whole number");
    }
}

// ---------------------------------------------------------------- save

void Persistence::saveMeta(const Restaurant& restaurant) const {
    std::ofstream out(path("meta.csv").c_str());
    if (!out) throw PersistenceError("cannot open " + path("meta.csv") + " for writing");
    out << sanitiseField(restaurant.getName()) << ","
        << restaurant.getNextOrderId() << ","
        << restaurant.getNextTicketId() << ","
        << restaurant.getNextPaymentId() << "\n";
    if (!out.good()) throw PersistenceError("failed while writing meta.csv");
}

void Persistence::saveMenu(const Restaurant& restaurant) const {
    std::ofstream out(path("menu.csv").c_str());
    if (!out) throw PersistenceError("cannot open " + path("menu.csv") + " for writing");
    for (std::size_t i = 0; i < restaurant.menuSize(); ++i) {
        out << restaurant.menuAt(i)->serialize() << "\n";
    }
    if (!out.good()) throw PersistenceError("failed while writing menu.csv");
}

void Persistence::saveTables(const Restaurant& restaurant) const {
    std::ofstream out(path("tables.csv").c_str());
    if (!out) throw PersistenceError("cannot open " + path("tables.csv") + " for writing");
    for (std::size_t i = 0; i < restaurant.tableCount(); ++i) {
        const Table& t = restaurant.tableAt(i);
        out << t.getNumber() << "," << t.getSeats() << ","
            << toString(t.getStatus()) << "," << t.getCurrentOrderId() << "\n";
    }
    if (!out.good()) throw PersistenceError("failed while writing tables.csv");
}

void Persistence::saveOrders(const Restaurant& restaurant) const {
    std::ofstream out(path("orders.csv").c_str());
    if (!out) throw PersistenceError("cannot open " + path("orders.csv") + " for writing");
    // Orders live in a hash table, so iteration order is bucket order. Saving
    // and reloading therefore does not preserve insertion order, which is fine
    // because every order carries its own id and timestamp.
    for (int id = 1; id < restaurant.getNextOrderId(); ++id) {
        const Order* order = restaurant.findOrder(id);
        if (order != nullptr) out << order->serialize() << "\n";
    }
    if (!out.good()) throw PersistenceError("failed while writing orders.csv");
}

void Persistence::savePayments(const Restaurant& restaurant) const {
    std::ofstream out(path("payments.csv").c_str());
    if (!out) throw PersistenceError("cannot open " + path("payments.csv") + " for writing");
    for (std::size_t i = 0; i < restaurant.paymentCount(); ++i) {
        const Payment& p = restaurant.paymentAt(i);
        out << p.getPaymentId() << "," << p.getOrderId() << ","
            << p.getAmount().asCents() << "," << p.getTip().asCents() << ","
            << toString(p.getMethod()) << "," << sanitiseField(p.getReference()) << "\n";
    }
    if (!out.good()) throw PersistenceError("failed while writing payments.csv");
}

PersistenceReport Persistence::saveAll(const Restaurant& restaurant) const {
    PersistenceReport report;
    try {
        saveMeta(restaurant);
        saveMenu(restaurant);
        saveTables(restaurant);
        saveOrders(restaurant);
        savePayments(restaurant);
        report.succeeded = true;
        report.menuItems = restaurant.menuSize();
        report.tables    = restaurant.tableCount();
        report.orders    = restaurant.orderCount();
        report.payments  = restaurant.paymentCount();
        report.message   = "saved to " + directory_ + "/";
    } catch (const PersistenceError& error) {
        report.succeeded = false;
        report.message   = std::string("SAVE FAILED - ") + error.what();
    }
    return report;
}

PersistenceReport Persistence::exportBackup(const Restaurant& restaurant,
                                            const std::string& stamp) const {
    Persistence backup(directory_ + "/backup-" + stamp);
    ::mkdir(backup.getDirectory().c_str(), 0755);
    PersistenceReport report = backup.saveAll(restaurant);
    if (report.succeeded) report.message = "backup written to " + backup.getDirectory() + "/";
    return report;
}

// ---------------------------------------------------------------- load

void Persistence::loadMeta(Restaurant& restaurant) const {
    std::ifstream in(path("meta.csv").c_str());
    if (!in) return;                       // first run: no meta yet, use defaults
    std::string line;
    if (!std::getline(in, line) || line.empty()) return;

    ArrayList<std::string> fields;
    splitFields(line, ',', fields);
    if (fields.size() < 4) throw PersistenceError("meta.csv: expected 4 fields");
    if (!fields[0].empty()) restaurant.setName(fields[0]);
    restaurant.setNextIds(parseInt(fields[1], "meta.csv nextOrderId"),
                          parseInt(fields[2], "meta.csv nextTicketId"),
                          parseInt(fields[3], "meta.csv nextPaymentId"));
}

std::size_t Persistence::loadMenu(Restaurant& restaurant) const {
    std::ifstream in(path("menu.csv").c_str());
    if (!in) return 0;
    std::string line;
    std::size_t lineNumber = 0, loaded = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        ArrayList<std::string> f;
        splitFields(line, ',', f);
        const std::string where = "menu.csv line " + std::to_string(lineNumber);
        if (f.size() < 6) throw PersistenceError(where + ": expected at least 6 fields");

        const std::string category = f[0];
        int   id          = parseInt(f[1], where + " id");
        const std::string name = f[2];
        long  priceCents  = parseLong(f[3], where + " price");
        int   prepMinutes = parseInt(f[4], where + " prep");
        bool  available   = parseInt(f[5], where + " available") != 0;

        MenuItem* item = nullptr;
        if (category == "FOOD") {
            if (f.size() < 8) throw PersistenceError(where + ": FOOD needs 8 fields");
            item = new FoodItem(id, name, Money(priceCents), prepMinutes,
                                parseInt(f[6], where + " vegetarian") != 0,
                                parseInt(f[7], where + " spice"));
        } else if (category == "BEVERAGE") {
            if (f.size() < 8) throw PersistenceError(where + ": BEVERAGE needs 8 fields");
            item = new BeverageItem(id, name, Money(priceCents), prepMinutes,
                                    parseInt(f[6], where + " size"),
                                    parseInt(f[7], where + " alcoholic") != 0);
        } else if (category == "SPECIAL") {
            if (f.size() < 9) throw PersistenceError(where + ": SPECIAL needs 9 fields");
            double discount = 0.0;
            try { discount = std::stod(f[6]); }
            catch (const std::exception&) {
                throw PersistenceError(where + " discount: '" + f[6] + "' is not a number");
            }
            item = new SpecialItem(id, name, Money(priceCents), prepMinutes, discount,
                                   parseInt(f[7], where + " portions"), f[8]);
        } else {
            throw PersistenceError(where + ": unknown category '" + category + "'");
        }
        item->setAvailable(available);
        if (restaurant.addMenuItem(item)) ++loaded;   // addMenuItem deletes duplicates
    }
    return loaded;
}

std::size_t Persistence::loadTables(Restaurant& restaurant) const {
    std::ifstream in(path("tables.csv").c_str());
    if (!in) return 0;
    std::string line;
    std::size_t lineNumber = 0, loaded = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        ArrayList<std::string> f;
        splitFields(line, ',', f);
        const std::string where = "tables.csv line " + std::to_string(lineNumber);
        if (f.size() < 4) throw PersistenceError(where + ": expected 4 fields");

        Table table(parseInt(f[0], where + " number"), parseInt(f[1], where + " seats"));
        table.restore(parseInt(f[3], where + " orderId"), tableStatusFromString(f[2]));
        if (restaurant.addTable(table)) ++loaded;
    }
    return loaded;
}

std::size_t Persistence::loadOrders(Restaurant& restaurant) const {
    std::ifstream in(path("orders.csv").c_str());
    if (!in) return 0;
    std::string line;
    std::size_t lineNumber = 0, loaded = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        const std::string where = "orders.csv line " + std::to_string(lineNumber);

        ArrayList<std::string> halves;
        splitFields(line, '|', halves);
        if (halves.size() < 2) throw PersistenceError(where + ": missing the subtype section");

        ArrayList<std::string> base, extra;
        splitFields(halves[0], ',', base);
        splitFields(halves[1], ',', extra);
        if (base.size() < 5) throw PersistenceError(where + ": expected at least 5 base fields");

        const std::string type = base[0];
        int  id        = parseInt(base[1], where + " id");
        const std::string statusText = base[2];
        long epoch     = parseLong(base[3], where + " epoch");
        int  lineCount = parseInt(base[4], where + " lineCount");

        Order* order = nullptr;
        if (type == "DINEIN") {
            if (extra.size() < 3) throw PersistenceError(where + ": DINEIN needs 3 subtype fields");
            order = new DineInOrder(id, epoch, parseInt(extra[0], where + " table"),
                                    extra[1], parseInt(extra[2], where + " party"));
        } else if (type == "TAKEOUT") {
            if (extra.size() < 3) throw PersistenceError(where + ": TAKEOUT needs 3 subtype fields");
            order = new TakeoutOrder(id, epoch, extra[0], extra[1],
                                     parseInt(extra[2], where + " prepaid") != 0);
        } else {
            throw PersistenceError(where + ": unknown order type '" + type + "'");
        }

        // Lines must go on while the order is still OPEN, so the status is
        // applied last. Loading in the other order would be rejected by the
        // same guard that protects a paid order at runtime.
        try {
            for (int i = 0; i < lineCount; ++i) {
                std::size_t base0 = 5 + static_cast<std::size_t>(i) * 4;
                if (base0 + 3 >= base.size()) {
                    throw PersistenceError(where + ": truncated line " + std::to_string(i + 1));
                }
                order->addLine(OrderLine(parseInt(base[base0],     where + " itemId"),
                                         base[base0 + 1],
                                         Money(parseLong(base[base0 + 2], where + " price")),
                                         parseInt(base[base0 + 3], where + " qty")));
            }
            order->setStatus(orderStatusFromString(statusText));
        } catch (...) {
            delete order;                 // never leak a half-built order
            throw;
        }

        if (!restaurant.adoptOrder(order)) { delete order; continue; }
        ++loaded;
    }
    return loaded;
}

std::size_t Persistence::loadPayments(Restaurant& restaurant) const {
    std::ifstream in(path("payments.csv").c_str());
    if (!in) return 0;
    std::string line;
    std::size_t lineNumber = 0, loaded = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        if (line.empty()) continue;
        ArrayList<std::string> f;
        splitFields(line, ',', f);
        const std::string where = "payments.csv line " + std::to_string(lineNumber);
        if (f.size() < 6) throw PersistenceError(where + ": expected 6 fields");

        restaurant.adoptPayment(Payment(parseInt(f[0], where + " paymentId"),
                                        parseInt(f[1], where + " orderId"),
                                        Money(parseLong(f[2], where + " amount")),
                                        Money(parseLong(f[3], where + " tip")),
                                        paymentMethodFromString(f[4]),
                                        f[5]));
        ++loaded;
    }
    return loaded;
}

PersistenceReport Persistence::loadAll(Restaurant& restaurant) const {
    PersistenceReport report;
    try {
        restaurant.clearAll();
        loadMeta(restaurant);
        report.menuItems = loadMenu(restaurant);
        report.tables    = loadTables(restaurant);
        report.orders    = loadOrders(restaurant);
        report.payments  = loadPayments(restaurant);
        report.succeeded = true;
        report.message   = "loaded from " + directory_ + "/";
    } catch (const PersistenceError& error) {
        // A partial load is worse than none: the caller is left with a clean,
        // empty restaurant and an explicit message rather than half a file.
        restaurant.clearAll();
        report.succeeded = false;
        report.message   = std::string("LOAD FAILED - ") + error.what();
    } catch (const std::exception& error) {
        restaurant.clearAll();
        report.succeeded = false;
        report.message   = std::string("LOAD FAILED - ") + error.what();
    }
    return report;
}

bool Persistence::dataFilesExist() const {
    struct stat info;
    return ::stat(path("menu.csv").c_str(), &info) == 0;
}

std::string Persistence::statusLine() const {
    std::ostringstream out;
    const char* names[5] = { "meta.csv", "menu.csv", "tables.csv", "orders.csv", "payments.csv" };
    for (int i = 0; i < 5; ++i) {
        struct stat info;
        out << "  " << names[i] << " : ";
        if (::stat(path(names[i]).c_str(), &info) == 0) {
            out << info.st_size << " bytes\n";
        } else {
            out << "(not present)\n";
        }
    }
    return out.str();
}
