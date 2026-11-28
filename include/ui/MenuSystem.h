#ifndef RESTAURANT_UI_MENUSYSTEM_H
#define RESTAURANT_UI_MENUSYSTEM_H

#include <iostream>
#include <string>
#include "../core/Restaurant.h"
#include "../io/Persistence.h"
#include "../perf/Benchmark.h"

/*
 * MenuSystem - the only layer that talks to the user.
 *
 * It owns no domain data. It reads input, calls Restaurant, and formats what
 * comes back. Restaurant never prints and never prompts; this class never
 * computes a total or decides a business rule. That separation is what keeps
 * the application out of main(), which holds four lines.
 *
 * INPUT STRATEGY: every prompt reads a WHOLE LINE and parses it, rather than
 * using >> into an int. A stray letter typed at a number prompt therefore
 * cannot leave the stream in a failed state and spin the menu forever - the
 * classic bug in console programs. The line is simply rejected and re-asked.
 *
 * End of input (Ctrl-D, or a script running out of commands) raises
 * InputClosed, which unwinds to run() and exits through the normal save path
 * instead of killing the program mid-write.
 */

class InputClosed {};          // thrown when the input stream ends

class MenuSystem {
private:
    Restaurant&     restaurant_;
    Persistence&    store_;
    PerformanceLog& perfLog_;
    std::istream&   in_;
    std::ostream&   out_;
    bool            dirty_;          // unsaved changes exist

    // ---- input helpers ----------------------------------------------------
    std::string readLine(const std::string& prompt);
    std::string readNonEmpty(const std::string& prompt);
    int         readInt(const std::string& prompt, int min, int max);
    double      readDouble(const std::string& prompt, double min, double max);
    Money       readMoney(const std::string& prompt);
    bool        readYesNo(const std::string& prompt);
    static std::string trim(const std::string& text);

    // ---- presentation -----------------------------------------------------
    void banner(const std::string& title) const;
    void pause();
    void showMainMenu() const;
    void reportError(const std::string& message) const;
    void reportOk(const std::string& message) const;

    // ---- submenus ---------------------------------------------------------
    void recordsMenu();
    void operationsMenu();
    void searchMenu();
    void updateMenu();
    void deleteMenu();
    void reportsMenu();
    void persistenceMenu();
    void performanceMenu();
    void demoMenu();
    void adminMenu();

    // ---- record creation --------------------------------------------------
    void addFoodItem();
    void addBeverageItem();
    void addSpecialItem();
    void addTableRecord();
    void openDineIn();
    void openTakeout();

    // ---- reports ----------------------------------------------------------
    void reportFloorPlan() const;
    void reportSalesByCategory() const;
    void reportTopItems() const;
    void reportKitchenStatus() const;
    void reportOrderDetail(int orderId) const;

    void saveOnExit();

public:
    MenuSystem(Restaurant& restaurant, Persistence& store, PerformanceLog& perfLog,
               std::istream& in = std::cin, std::ostream& out = std::cout);

    void startup();      // load persisted data and report status
    void run();          // main loop; returns when the user exits
    bool isDirty() const;
};

#endif // RESTAURANT_UI_MENUSYSTEM_H
