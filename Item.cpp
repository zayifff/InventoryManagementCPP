#include <iostream>
#include "Item.h"



Item::Item(int id, const std::string& name, int quantity, double price)
    : id(id), name(name), quantity(quantity), price(price) {}

    int Item::getId() const {
    return id;  
    }

    std::string Item::getName() const {
    return name;
    }

    int Item::getQuantity() const {
    return quantity;
    }
    void Item::setQuantity(int newQuantity) {
    quantity = newQuantity;
    }

    double Item::getPrice() const {
    return price;
    }
    void Item::setPrice(double newPrice){
        price = newPrice;
    }


    void Item::displayItem() const {
    std::cout << "Item ID: " << id 
                << ", Name: " << name
                << ", Quantity: " << quantity 
                << ", Price: $" << price << std::endl;
    }
    