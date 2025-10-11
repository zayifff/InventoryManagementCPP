#include <iostream>
#include <string>
#include "Inventory.h"
#include "Item.h"

using namespace std;

int main() {
    int opNum = 0;
    Inventory inventory;

    cout << "🧾 Inventory Management Application" << endl;
    inventory.loadFromFile("inventory.json");



    while (true) {
        cout << "\nPlease enter related number for operation:\n";
        cout << "1. Add Item\n";
        cout << "2. View All Items\n";
        cout << "3. Update Quantity\n";
        cout << "4. Remove Item\n";
        cout << "5. Save and Exit\n";
        cout << "Choice: ";

        // ✅ Fix: wrap this in braces to ensure `break` is part of the if
        if (!(cin >> opNum)) {
            cout << "Invalid input. Exiting...\n";
            break;
        }

        switch (opNum) {
        case 1: {
            int id, quantity;
            string name;
            double price;

            cout << "Please enter item details (ID Name Quantity Price): ";
            cin >> id >> name >> quantity >> price;

            Item newItem(id, name, quantity, price);
            inventory.addItem(newItem);
            break;
        }

        case 2:
            inventory.displayAllItems();
            break;

        case 3: {
            int updateId, newQuantity;
            cout << "Please enter item ID: ";
            cin >> updateId;
            cout << "Please enter new quantity: ";
            cin >> newQuantity;
            inventory.updateItemQuantity(updateId, newQuantity);
            break;
        }

        case 4: {
            int removeId;
            cout << "Please enter item ID to remove: ";
            cin >> removeId;
            inventory.removeItem(removeId);
            break;
        }

        case 5:
            inventory.saveToFile("inventory.json");
            cout << "Exiting the application. Goodbye!" << endl;
            return 0;

        default:
            cout << "Invalid option. Please try again." << endl;
            break;
        }
    }

    return 0;
}
