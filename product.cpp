#include "product.h"
#include "stock.h"

#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

// ---------------- helper functions ----------------

string makeId(char prefix, int no) {
    string num = to_string(no);
    while (num.length() < 3) {
        num = "0" + num;          // 1 -> "001"
    }
    return string(1, prefix) + num;
}

string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

bool isValidText(const string& s) {
    bool hasChar = false;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] == '|') return false;      // '|' is our file separator
        if (s[i] != ' ') hasChar = true;
    }
    return hasChar;
}

string getCurrentDate() {
    time_t t = time(0);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&t));
    return string(buf);
}

// ---------------- ProductManager ----------------

ProductManager::ProductManager() {
    head = NULL;
    tail = NULL;
    nextNo = 1;
}

ProductManager::~ProductManager() {
    clearList();
}

void ProductManager::clearList() {
    Product* cur = head;
    while (cur != NULL) {
        Product* temp = cur;
        cur = cur->next;
        delete temp;
    }
    head = NULL;
    tail = NULL;
}

bool ProductManager::supplierExists(const string& supplierId) {
    return supplierIdExists(supplierId);       // was: return true;
}

bool ProductManager::clientExists(const string& clientId) {
    return clientIdExists(clientId);           // was: return true;
}

string ProductManager::addProduct(const string& name, const string& supplierId,
                                  double price, string& err) {
    if (!isValidText(name)) {
        err = "Invalid product name.";
        return "";
    }
    if (price < 0) {
        err = "Price cannot be negative.";
        return "";
    }
    if (!supplierExists(supplierId)) {
        err = "Supplier not found.";
        return "";
    }

    Product* p = new Product;
    p->id = makeId('P', nextNo);
    nextNo++;
    p->name = name;
    p->supplierId = supplierId;
    p->price = price;
    p->quantity = 0;
    p->next = NULL;

    // insert at tail
    if (head == NULL) {
        head = p;
        tail = p;
    } else {
        tail->next = p;
        tail = p;
    }
    return p->id;
}

Product* ProductManager::findProduct(const string& id) {
    Product* cur = head;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

Product* ProductManager::getHead() {
    return head;
}

int ProductManager::searchProducts(const string& keyword, Product* results[],
                                   int maxResults) {
    string k = toLower(keyword);
    int count = 0;
    Product* cur = head;
    while (cur != NULL && count < maxResults) {
        if (k == "" ||
            toLower(cur->id).find(k) != string::npos ||
            toLower(cur->name).find(k) != string::npos ||
            toLower(cur->supplierId).find(k) != string::npos) {
            results[count] = cur;
            count++;
        }
        cur = cur->next;
    }
    return count;
}

bool ProductManager::sellProduct(StockManager* stock, const string& productId,
                                 const string& clientId, int qty,
                                 double& total, string& err) {
    Product* p = findProduct(productId);
    if (p == NULL) {
        err = "Product not found.";
        return false;
    }
    if (!clientExists(clientId)) {
        err = "Client not found.";
        return false;
    }
    if (!stock->stockOut(productId, qty, "Sale", err)) {
        return false;               // not enough stock, etc.
    }
    total = p->price * qty;
    return true;
}

bool ProductManager::restockProduct(StockManager* stock, const string& productId,
                                    int qty, double& cost, string& err) {
    Product* p = findProduct(productId);
    if (p == NULL) {
        err = "Product not found.";
        return false;
    }
    if (!stock->stockIn(productId, qty, "Purchase", err)) {
        return false;
    }
    cost = p->price * qty;
    return true;
}

bool ProductManager::deleteProduct(const string& productId, string& err) {
    Product* prev = NULL;
    Product* cur = head;
    while (cur != NULL && cur->id != productId) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        err = "Product not found.";
        return false;
    }

    if (prev == NULL) {             // deleting the first node
        head = cur->next;
    } else {
        prev->next = cur->next;
    }
    if (cur == tail) {              // deleting the last node
        tail = prev;
    }
    delete cur;
    return true;
}

bool ProductManager::save(const string& fileName) {
    ofstream file(fileName.c_str());
    if (!file) return false;

    Product* cur = head;
    while (cur != NULL) {
        file << cur->id << '|' << cur->name << '|' << cur->supplierId << '|'
             << cur->price << '|' << cur->quantity << '\n';
        cur = cur->next;
    }
    file.close();
    return true;
}

void ProductManager::load(const string& fileName) {
    clearList();
    nextNo = 1;

    ifstream file(fileName.c_str());
    if (!file) return;              // first run: no file yet

    string id, name, supplierId, priceText, qtyText;
    int maxNo = 0;

    while (getline(file, id, '|')) {
        getline(file, name, '|');
        getline(file, supplierId, '|');
        getline(file, priceText, '|');
        getline(file, qtyText);     // last field ends at the new line

        Product* p = new Product;
        p->id = id;
        p->name = name;
        p->supplierId = supplierId;
        p->price = atof(priceText.c_str());
        p->quantity = atoi(qtyText.c_str());
        p->next = NULL;

        if (head == NULL) {
            head = p;
            tail = p;
        } else {
            tail->next = p;
            tail = p;
        }

        int no = atoi(id.substr(1).c_str());    // "P005" -> 5
        if (no > maxNo) maxNo = no;
    }
    nextNo = maxNo + 1;
    file.close();
}