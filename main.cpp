#include <iostream>
#include"clientManagement.h"
#include"supplierManagement.h"
#include "readNumber.h"
#include "productStockMenu.h"
using namespace std;

bool supplierIdExists(const string& id) {
    return allSuppliers.exists(id);
}

bool clientIdExists(const string& id) {
    return allClients.exists(id);
}


int main() {
    ProductManager pm;
    StockManager sm(&pm);

    while (true) {
        cout << "\n=====================================\n"
             << "     SUPPLIER MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << "              MAIN MENU\n\n"
             << " 1. Supplier Management\n"
             << "    Add, View, Details, Search, Update, Delete,\n"
             << "    Sort, Filter, Activate/Deactivate\n"
             << " 2. Client Management\n"
             << "    Add, View, Details, Search,Update,\n"
             << "    Delete, Sort, Filter,Activate/Deactivate\n"
             << " 3. Product Management\n"
             << "    Add, View, Search, Sell, Restock, Delete\n"
             << " 4. Stock In & Out\n"
             << "    Stock in, Stock out, Movement history\n"
             << " 7. Exit\n"
             << "    Close application\n";
        int c = readNumber("\nChoice: ",1,7);
        switch (c) {
            case 1: supplierMenu(); break;
            case 2: ClientManu(); break;
            case 3: productMenu(pm, sm); break;
            case 4: stockMenu(sm); break;
            
            case 7:
                
                cout << "Goodbye!\n";
                return 0;
            default: cout << "  Invalid choice.\n";
        }
    }
}