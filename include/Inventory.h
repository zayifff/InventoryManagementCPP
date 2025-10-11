#pragma once
#include <vector>
#include <map>
#include <string>
#include "Item.h"


class Inventory {
    
    private:
        std::map<int, Item> itemMap; // Map for quick lookup by ID

    public:
        void saveToFile(const std::string& filename) const;
        void loadFromFile(const std::string& filename);
        void addItem(const Item& item);
        void removeItem(int id);
        void updateItemQuantity(int id, int newQuantity);
        void displayAllItems() const;
        Item findItemById(int id) const;

};