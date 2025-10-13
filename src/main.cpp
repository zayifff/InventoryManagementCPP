#include <iostream>
#include <string>
#include <limits>
#include "Inventory.h"
#include "Item.h"
#include <spdlog/spdlog.h>

int main() {
    Inventory inventory;
    inventory.loadFromFile("inventory.json");
    spdlog::info("Application started");

    int opNum = 0;

    while(true){
        std::cout << "\n1. Add Item\n2. View All Items\n3. View Single Item\n4. Total Value\n"
                     "5. Update Quantity\n6. Remove Item\n7. Save and Exit\nChoice: ";
        if(!(std::cin >> opNum)){
            std::cout << "Invalid input. Exiting...\n";
            spdlog::error("Invalid input detected, exiting application");
            break;
        }


        switch(opNum){
            case 1:{
                int id, quantity;
                std::string name;
                double price;
                std::cout << "Enter item details (ID Name Quantity Price): ";
                std::cin >> id >> name >> quantity >> price;
                Item newItem(id, name, quantity, price);
                inventory.addItem(newItem);
                break;
            }
            case 2:
                inventory.displayAllItems();
                break;
            case 3:{
                int id;
                std::cout << "Enter item ID: ";
                if(!(std::cin >> id)){
                    std::cout << "Invalid input!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    spdlog::warn("Invalid ID input for Viewing Single Item");
                    break;
                }
                inventory.displaySingleItem(id);
                break;
            }
            case 4:
                inventory.displayTotalValue();
                break;
            case 5:{
                int updateId, newQuantity;
                std::cout << "Enter item ID: ";
                std::cin >> updateId;
                std::cout << "Enter new quantity: ";
                std::cin >> newQuantity;
                inventory.updateItemQuantity(updateId, newQuantity);
                break;
            }
            case 6:{
                int removeId;
                std::cout << "Enter item ID to remove: ";
                std::cin >> removeId;
                inventory.removeItem(removeId);
                break;
            }
            case 7:
                inventory.saveToFile("inventory.json");
                std::cout << "Exiting. Goodbye!" << std::endl;
                spdlog::info("Application exited");
                return 0;
            default:
                std::cout << "Invalid option. Try again.\n";
                spdlog::warn("Invalid menu option selected: {}", opNum);
                break;
        }
    }
}
