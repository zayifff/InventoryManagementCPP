#pragma once
#include <vector>
#include <map>
#include "Item.h"

class Inventory {
    
    private:
        std::map<int, Item> itemMap; // Map for quick lookup by ID

    public:

        void addItem(const Item& item);
        void removeItem(int id);
        void updateItemQuantity(int id, int newQuantity);
        void displayAllItems() const;
        Item findItemById(int id) const;

};