#include <iostream>
#include"clientManagement.h"
#include"supplierManagement.h"
#include "readNumber.h"
using namespace std;





int main() {
   

    while (true) {
        cout << "\n=====================================\n"
             << "     SUPPLIER MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << "              MAIN MENU\n\n"
             << " 1. Supplier Management\n"
             << "    Add, View, Details, Search, Update, Delete,\n"
             << "    Sort, Filter, Activate/Deactivate\n"
             << " 2.  Client Management\n"
             << "     Add, View, Details, Search,Update,\n"
             << "     Delete, Sort, Filter,Activate/Deactivate\n"
             << " 7. Exit\n"
             << "    Close application\n";
        int c = readNumber("\nChoice: ",0,7);
        switch (c) {
            case 1: supplierMenu(); break;
            case 2: ClientManu(); break;
            
            case 7:
                
                cout << "Goodbye!\n";
                return 0;
            default: cout << "  Invalid choice.\n";
        }
    }
}