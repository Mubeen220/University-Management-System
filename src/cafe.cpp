#include "cafe.h"

#include <iomanip>
#include <string>
#include <vector>

#include "input.h"

namespace {

struct Item {
    std::string name;
    int price;
};

struct Menu {
    std::string title;
    std::vector<Item> items;
};

const std::vector<Menu> kMenus = {
    {"Refreshments",
     {{"Green tea", 300}, {"Ice cream", 100}, {"Cold coffee", 400}, {"Cold drink", 400}, {"Fresh juice", 120}}},
    {"Desi food",
     {{"Chicken handi", 1000}, {"Pulao", 500}, {"Beef kabab", 1000}, {"Chicken kabab", 220}, {"Fish tikka", 300}}},
    {"Fast food",
     {{"Zinger burger", 400}, {"Pizza", 200}, {"Fries", 200}, {"Paratha roll", 220}, {"Sandwich", 300}}},
    {"Deals",
     {{"Chicken biryani + drink", 800},
      {"Zinger burger + drink + fries", 650},
      {"Pasta + soft drink", 700},
      {"Chicken korma + naan + drink + ice cream", 850}}},
};

struct OrderLine {
    Item item;
    int quantity;
};

void printPriced(std::ostream& out, const std::string& label, int rupees) {
    out << std::left << std::setw(48) << label << std::right << "Rs " << std::setw(6) << rupees << "\n";
}

}  // namespace

int runCafe(std::istream& in, std::ostream& out) {
    std::vector<OrderLine> order;
    out << "\n=== Cafe ===\n";
    while (true) {
        out << "\n";
        for (std::size_t i = 0; i < kMenus.size(); ++i) out << i + 1 << ". " << kMenus[i].title << "\n";
        out << "0. Finish and pay\n";
        const int menuChoice = readInt(in, out, "Choice: ", 0, static_cast<int>(kMenus.size()));
        if (menuChoice == 0) break;

        const Menu& menu = kMenus[static_cast<std::size_t>(menuChoice - 1)];
        out << "\n--- " << menu.title << " ---\n";
        for (std::size_t i = 0; i < menu.items.size(); ++i)
            printPriced(out, std::to_string(i + 1) + ". " + menu.items[i].name, menu.items[i].price);
        out << "0. Back\n";
        const int itemChoice = readInt(in, out, "Item: ", 0, static_cast<int>(menu.items.size()));
        if (itemChoice == 0) continue;
        const int quantity = readInt(in, out, "Quantity: ", 1, 100);
        order.push_back({menu.items[static_cast<std::size_t>(itemChoice - 1)], quantity});
    }

    int total = 0;
    out << "\n--- Your bill ---\n";
    for (const OrderLine& line : order) {
        const int cost = line.item.price * line.quantity;
        printPriced(out, std::to_string(line.quantity) + " x " + line.item.name, cost);
        total += cost;
    }
    printPriced(out, "Total", total);
    return total;
}
