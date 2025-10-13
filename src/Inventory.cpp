#include "Inventory.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include "nlohmann/json.hpp"

using json = nlohmann::json;


Inventory::Inventory() {
    try {
        logger = spdlog::basic_logger_mt("inventory_logger", "inventory.log");
    } catch (const spdlog::spdlog_ex &ex) {
        std::cerr << "Logger initialization failed: " << ex.what() << std::endl;
    }
}

// ------------------ CRUD Operations ------------------

void Inventory::addItem(const Item& item){
    int id = item.getId();
    if(itemMap.find(id) != itemMap.end()){
        std::cout << "Item with ID: " << id << " already exists!" << std::endl;
        logger->warn("Attempted to add duplicate item with ID {}", id);
        return;
    }
    itemMap[id] = item;
    std::cout << "Item with ID: " << id << " added successfully." << std::endl;
    logger->info("Item added: ID {}, Name {}", id, item.getName());
}

void Inventory::removeItem(int id){
    auto it= itemMap.find(id);
    if(it != itemMap.end()){
        itemMap.erase(it);
        std::cout << "Item with ID: " << id << " removed successfully." << std::endl;
        logger->info("Item removed: ID {}", id);
    } else {
        std::cout << "Item with ID: " << id << " not found!" << std::endl;
        logger->warn("Attempted to remove non-existent item ID {}", id);
    }
}

void Inventory::updateItemQuantity(int id, int newQuantity){
    auto it = itemMap.find(id);
    if(it != itemMap.end()){
        it->second.setQuantity(newQuantity);
        std::cout << "Item with ID: " << id << " updated to quantity " << newQuantity << std::endl;
        logger->info("Item updated: ID {}, New Quantity {}", id, newQuantity);
    } else {
        std::cout << "Item with ID: " << id << " not found!" << std::endl;
        logger->warn("Attempted to update quantity for non-existent item ID {}", id);
    }
}

const std::map<int, Item>& Inventory::getAllItems() const {
    return itemMap;
}

int Inventory::getNextAvailableId() const {
    if (itemMap.empty()) return 1;
    return itemMap.rbegin()->first + 1;
}

// ------------------ Display Op ------------------

void Inventory::displayAllItems() const{
    if(itemMap.empty()){
        std::cout << "Inventory is empty." << std::endl;
        logger->info("Display all items requested: inventory empty");
        return;
    }
    std::cout << "\n--- Inventory Items ---\n";
    for(const auto& pair : itemMap){
        pair.second.displayItem();
    }
    logger->info("Displayed all items, total count: {}", itemMap.size());
}

void Inventory::displaySingleItem(int id) const{
    try {
        Item itemToDisplay = findItemById(id);
        itemToDisplay.displayItem();
        std::cout << "Item with ID: " << id << " displayed successfully." << std::endl;
        logger->info("Displayed item ID {}", id);
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        logger->error("Failed to display item ID {}: {}", id, e.what());
    }
}

void Inventory::displayTotalValue() const{
    double totalValue = 0.0;
    for(const auto& pair : itemMap){
        totalValue += pair.second.getPrice() * pair.second.getQuantity();
    }
    std::cout << "Total Inventory Value: $" << totalValue << std::endl;
    logger->info("Total inventory value calculated: ${}", totalValue);
}

// ------------------ Find Op------------------

Item Inventory::findItemById(int id) const{
    auto it = itemMap.find(id);
    if(it != itemMap.end()){
        return it->second;
    }
    throw std::runtime_error("Item with ID: " + std::to_string(id) + " not found!");
}

// ------------------ JSON File Op ------------------

void Inventory::saveToFile(const std::string& filename) const{
    json j;
    j["items"] = json::array();
    for(const auto& pair : itemMap){
        j["items"].push_back(pair.second.toJson());
    }

    std::ofstream file(filename);
    if(!file){
        std::cerr << "Error opening file for writing: " << filename << std::endl;
        logger->error("Failed to open file for writing: {}", filename);
        return;
    }

    file << j.dump(4);
    std::cout << "Inventory saved to file: " << filename << std::endl;
    logger->info("Inventory saved to file: {}", filename);
}

void Inventory::loadFromFile(const std::string& filename){
    std::ifstream file(filename);
    if(!file.is_open()){
        std::cerr << "No save file found, starting empty inventory." << std::endl;
        logger->warn("Load failed: file not found {}", filename);
        return;
    }

    try {
        json j;
        file >> j;
        itemMap.clear();
        for(const auto& itemJson : j["items"]){
            Item item = Item::fromJson(itemJson);
            itemMap[item.getId()] = item;
        }
        std::cout << "Inventory loaded from file: " << filename << std::endl;
        logger->info("Inventory loaded from file: {}, total items: {}", filename, itemMap.size());
    } catch(const json::exception& e){
        std::cerr << "Error parsing JSON file: " << e.what() << std::endl;
        logger->error("JSON parsing error for file {}: {}", filename, e.what());
    }
}
