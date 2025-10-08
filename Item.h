#pragma once
#include <string>


class Item{
    private:

        int id;
        std::string name;
        int quantity;
        double price;

    
    public:
        Item() : id(0), name(""), quantity(0), price(0.0) {}

        Item(int id, const std::string& name, int quantity, double price);

        int getId() const;
        std::string getName() const;

        int getQuantity() const;
        void setQuantity(int newQuantity);
        
        double getPrice() const;
        void setPrice(double newPrice);

        void displayItem() const;

    
};