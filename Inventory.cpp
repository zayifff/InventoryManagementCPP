#include "Inventory.h"
#include "Item.h"
#include <iostream>
#include <stdexcept>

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