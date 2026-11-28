#ifndef RESTAURANT_IO_PERSISTENCE_H
#define RESTAURANT_IO_PERSISTENCE_H

#include <stdexcept>
#include <string>
#include "../core/Restaurant.h"

/*
 * Persistence - saves and restores the whole restaurant as CSV.
 *
 * FORMAT (documented here and in the README, as the brief requires):
 *
 *   meta.csv      name,nextOrderId,nextTicketId,nextPaymentId
 *   menu.csv      CATEGORY,id,name,priceCents,prepMinutes,available[,subtype fields]
 *   tables.csv    number,seats,status,currentOrderId
 *   orders.csv    TYPE,id,status,epoch,lineCount[,itemId,name,cents,qty]...|subtype fields
 *   payments.csv  paymentId,orderId,amountCents,tipCents,method,reference
 *
 * Money is stored as an integer number of CENTS, never as a decimal string,
 * so a saved total reloads to exactly the same value.
 *
 * Commas are the field separator, so any comma typed into a name is replaced
 * with a space before it is written. That is enforced at the point of entry,
 * which keeps the reader simple and means a hand-edited file cannot silently
 * shift every later column.
 */

class PersistenceError : public std::runtime_error {
public:
    explicit PersistenceError(const std::string& message);
};

// Outcome of a save or load, so the caller can report status without the
// persistence layer printing anything itself.
struct PersistenceReport {
    bool        succeeded;
    std::size_t menuItems;
    std::size_t tables;
    std::size_t orders;
    std::size_t payments;
    std::string message;

    PersistenceReport();
};

class Persistence {
private:
    std::string directory_;

    std::string path(const std::string& filename) const;

    void saveMeta(const Restaurant& restaurant) const;
    void saveMenu(const Restaurant& restaurant) const;
    void saveTables(const Restaurant& restaurant) const;
    void saveOrders(const Restaurant& restaurant) const;
    void savePayments(const Restaurant& restaurant) const;

    void loadMeta(Restaurant& restaurant) const;
    std::size_t loadMenu(Restaurant& restaurant) const;
    std::size_t loadTables(Restaurant& restaurant) const;
    std::size_t loadOrders(Restaurant& restaurant) const;
    std::size_t loadPayments(Restaurant& restaurant) const;

public:
    explicit Persistence(const std::string& directory = "data");

    const std::string& getDirectory() const;
    void setDirectory(const std::string& directory);

    PersistenceReport saveAll(const Restaurant& restaurant) const;
    PersistenceReport loadAll(Restaurant& restaurant) const;
    PersistenceReport exportBackup(const Restaurant& restaurant,
                                   const std::string& stamp) const;

    bool        dataFilesExist() const;
    std::string statusLine() const;

    // Shared helpers, exposed so the menu layer can sanitise input the same
    // way the writer does.
    static std::string sanitiseField(const std::string& raw);
    static void        splitFields(const std::string& line, char delimiter,
                                   ArrayList<std::string>& out);
    static int         parseInt(const std::string& text, const std::string& context);
    static long        parseLong(const std::string& text, const std::string& context);
};

#endif // RESTAURANT_IO_PERSISTENCE_H
