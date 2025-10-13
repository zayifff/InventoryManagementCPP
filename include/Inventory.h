#pragma once
#include <vector>
#include <map>
#include <string>
#include <memory>               // for shared_ptr
#include "Item.h"
#include <spdlog/spdlog.h>      // spdlog header
#include <spdlog/sinks/basic_file_sink.h> // basic file sink

class Inventory {
private:
    std::map<int, Item> itemMap; // Map for quick lookup by ID. Maybe use unordered_map for better performance later
    std::shared_ptr<spdlog::logger> logger;

public:
    Inventory();

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void addItem(const Item& item);
    void removeItem(int id);
    void updateItemQuantity(int id, int newQuantity);
    void displayAllItems() const;
    Item findItemById(int id) const;
    void displaySingleItem(int id) const;
    void displayTotalValue() const;
    const std::map<int, Item>& getAllItems() const;
    int getNextAvailableId() const;
};
