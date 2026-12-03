#include <iostream>
#include <iomanip>
#include <cstdlib>
#include "stock.h"     // also includes product.h

using namespace std;

// ---------- input helpers (everything is read with getline) ----------

string readText(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int readInt(const string& prompt) {
    return atoi(readText(prompt).c_str());
}

double readDouble(const string& prompt) {
    return atof(readText(prompt).c_str());
}

// ---------- display helpers ----------

void printProductHeader() {
    cout << left << setw(8) << "ID" << setw(24) << "Name" << setw(10) << "Supplier"
         << setw(10) << "Price" << "Stock" << endl;
    cout << "------------------------------------------------------------" << endl;
}

void printProduct(Product* p) {
    cout << left << setw(8) << p->id << setw(24) << p->name << setw(10) << p->supplierId
         << setw(10) << p->price << p->quantity << endl;
}

void printMovementHeader() {
    cout << left << setw(8) << "ID" << setw(9) << "Product" << setw(6) << "Type"
         << setw(6) << "Qty" << setw(15) << "Reason" << "Date" << endl;
    cout << "------------------------------------------------------------" << endl;
}

void printMovement(Movement* m) {
    cout << left << setw(8) << m->id << setw(9) << m->productId << setw(6) << m->type
         << setw(6) << m->qty << setw(15) << m->reason << m->date << endl;
}

void showMenu() {
    cout << "\n===== STOCK HUB =====" << endl;
    cout << "--- Product Management ---" << endl;
    cout << " 1. Add product" << endl;
    cout << " 2. View all products" << endl;
    cout << " 3. Search products" << endl;
    cout << " 4. Sell product" << endl;
    cout << " 5. Restock product" << endl;
    cout << " 6. Delete product" << endl;
    cout << "--- Stock In & Out ---" << endl;
    cout << " 7. Stock in" << endl;
    cout << " 8. Stock out" << endl;
    cout << " 9. Movement history (all)" << endl;
    cout << "10. Movement history (one product)" << endl;
    cout << " 0. Exit" << endl;
}

// ---------- menu actions ----------

void addProduct(ProductManager& pm) {
    string name = readText("Product name: ");
    string supplierId = readText("Supplier ID : ");
    double price = readDouble("Price: ");
    string err;
    string id = pm.addProduct(name, supplierId, price, err);
    if (id == "") cout << "Error: " << err << endl;
    else cout << "Product added. ID = " << id << endl;
}

void viewProducts(ProductManager& pm) {
    Product* cur = pm.getHead();
    if (cur == NULL) {
        cout << "No products yet." << endl;
        return;
    }
    printProductHeader();
    while (cur != NULL) {
        printProduct(cur);
        cur = cur->next;
    }
}

void searchProducts(ProductManager& pm) {
    string keyword = readText("Search (ID, name or supplier): ");
    Product* found[100];
    int n = pm.searchProducts(keyword, found, 100);
    if (n == 0) {
        cout << "No product found." << endl;
        return;
    }
    printProductHeader();
    for (int i = 0; i < n; i++) printProduct(found[i]);
}

void sellProduct(ProductManager& pm, StockManager& sm) {
    string productId = readText("Product ID: ");
    string clientId = readText("Client ID (e.g. C001): ");
    int qty = readInt("Quantity: ");
    double total = 0;
    string err;
    if (pm.sellProduct(&sm, productId, clientId, qty, total, err))
        cout << "Sold. Total = " << total << endl;
    else
        cout << "Error: " << err << endl;
}

void restockProduct(ProductManager& pm, StockManager& sm) {
    string productId = readText("Product ID: ");
    int qty = readInt("Quantity: ");
    double cost = 0;
    string err;
    if (pm.restockProduct(&sm, productId, qty, cost, err))
        cout << "Restocked. Cost = " << cost << endl;
    else
        cout << "Error: " << err << endl;
}

void deleteProduct(ProductManager& pm) {
    string productId = readText("Product ID to delete: ");
    Product* p = pm.findProduct(productId);
    if (p == NULL) {
        cout << "Error: Product not found." << endl;
        return;
    }
    string answer = readText("Delete " + p->name + "? (y/n): ");   // confirmation
    if (answer != "y" && answer != "Y") {
        cout << "Cancelled." << endl;
        return;
    }
    string err;
    if (pm.deleteProduct(productId, err)) cout << "Product deleted." << endl;
    else cout << "Error: " << err << endl;
}

void stockIn(StockManager& sm) {
    string productId = readText("Product ID: ");
    int qty = readInt("Quantity: ");
    cout << "Reason: 1. Purchase  2. Return  3. Adjustment" << endl;
    int choice = readInt("Choose: ");
    string reason;
    if (choice == 1) reason = "Purchase";
    else if (choice == 2) reason = "Return";
    else if (choice == 3) reason = "Adjustment";
    else {
        cout << "Error: Invalid reason." << endl;
        return;
    }
    string err;
    if (sm.stockIn(productId, qty, reason, err)) cout << "Stock in recorded." << endl;
    else cout << "Error: " << err << endl;
}

void stockOut(StockManager& sm) {
    string productId = readText("Product ID: ");
    int qty = readInt("Quantity: ");
    cout << "Reason: 1. Sale  2. Damaged/Lost  3. Adjustment" << endl;
    int choice = readInt("Choose: ");
    string reason;
    if (choice == 1) reason = "Sale";
    else if (choice == 2) reason = "Damaged/Lost";
    else if (choice == 3) reason = "Adjustment";
    else {
        cout << "Error: Invalid reason." << endl;
        return;
    }
    string err;
    if (sm.stockOut(productId, qty, reason, err)) cout << "Stock out recorded." << endl;
    else cout << "Error: " << err << endl;
}

void showHistory(StockManager& sm, const string& productId) {
    Movement* hist[500];
    int n = sm.getHistory(productId, hist, 500);       // newest first
    if (n == 0) {
        cout << "No movements yet." << endl;
        return;
    }
    printMovementHeader();
    for (int i = 0; i < n; i++) printMovement(hist[i]);
}

// ---------- main ----------

int main() {
    ProductManager pm;
    StockManager sm(&pm);

    int choice = -1;
    while (choice != 0) {
        showMenu();
        choice = readInt("Choose: ");

        if (choice == 1) addProduct(pm);
        else if (choice == 2) viewProducts(pm);
        else if (choice == 3) searchProducts(pm);
        else if (choice == 4) sellProduct(pm, sm);
        else if (choice == 5) restockProduct(pm, sm);
        else if (choice == 6) deleteProduct(pm);
        else if (choice == 7) stockIn(sm);
        else if (choice == 8) stockOut(sm);
        else if (choice == 9) showHistory(sm, "");
        else if (choice == 10) showHistory(sm, readText("Product ID: "));
        else if (choice != 0) cout << "Invalid choice." << endl;
    }
    cout << "Goodbye." << endl;
    return 0;
}