#include "Inventory.h"
#include "Item.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include "nlohmann/json.hpp"
using json = nlohmann::json;

void Inventory::addItem(const Item& item){

    int id = item.getId();
    if(itemMap.find(id) != itemMap.end()){ //find() function is used to check if key exists in a map which looks for key and returns its position if found.
        std::cout << "Item with ID: " << id << " already exists so it is not added to inventory again !" << std::endl;
        return;//If key is not present in the map, find() returns a special value called end(), meaning not found

    }
    itemMap[id] = item;
    std::cout << "Item with ID: " << id << " added to inventory successfully." << std::endl;

} 

void Inventory::removeItem(int id){
    auto it= itemMap.find(id);
    if(it != itemMap.end()){//if item found
        itemMap.erase(it);
        std::cout << "Item with ID: " << id << " removed from inventory successfully." << std::endl;
    } else {
        std::cout << "Item with ID: " << id << " not found in inventory, not removed from inventory !" << std::endl;
    }
}

void Inventory::updateItemQuantity(int id, int newQuantity){
    auto it = itemMap.find(id);
    if(it != itemMap.end()){//if item found
        it -> second.setQuantity(newQuantity);
        std::cout << "Item with ID: " << id << " is updated with new quantity: " << newQuantity << std::endl;
    }else{
        std::cout << "Item with ID: " << id << " not found in inventory, quantity not updated !" << std::endl;
    }


}


void Inventory::displayAllItems() const{
    if(itemMap.empty()){
        std::cout << "Inventory is empty." << std::endl;
        return;
    }
    std::cout << "\n--- Inventory Items ---\n";
    for(const auto& pair : itemMap){
        pair.second.displayItem();
    }

    
}

Item Inventory::findItemById(int id) const{
    auto it = itemMap.find(id);
    if(it != itemMap.end()){
        return it -> second;
    }
    throw std::runtime_error("Item with ID: " + std::to_string(id) + " not found in Inventory !");

}

void Inventory::saveToFile(const std::string& filename) const{
    json j;
    j["items"] = json::array();
    for(const auto& pair : itemMap){
        j["items"].push_back(pair.second.toJson());
    }

    std::ofstream file(filename);
    if(!file){
        std::cerr << "Error opening file for writing: " << filename << std::endl;
        return;
    }

    file << j.dump(4);
    std::cout << "Inventory saved to file: " << filename << std::endl;
}

void Inventory::loadFromFile(const std::string& filename){
    json j;
    std::ifstream file (filename);
    if(!file.is_open()){
        std::cerr << "No save file found, starting with an empty inventory. " << filename << std::endl;
        return;
    }
    file >> j;

    itemMap.clear();

    for(const auto& itemJson : j["items"]){
        Item item = Item::fromJson(itemJson);
        itemMap[item.getId()] = item;
    }

    std::cout << "Inventory Loaded from File: " << filename << std::endl;


}