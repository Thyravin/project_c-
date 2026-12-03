#include "stock.h"

#include <cstdlib>
#include <fstream>

using namespace std;

StockManager::StockManager(ProductManager* productManager) {
    pm = productManager;
    head = NULL;
    tail = NULL;
    nextNo = 1;
}

StockManager::~StockManager() {
    clearList();
}

void StockManager::clearList() {
    Movement* cur = head;
    while (cur != NULL) {
        Movement* temp = cur;
        cur = cur->next;
        delete temp;
    }
    head = NULL;
    tail = NULL;
}

void StockManager::appendMovement(Movement* m) {
    m->next = NULL;
    m->prev = tail;
    if (head == NULL) {
        head = m;
    } else {
        tail->next = m;
    }
    tail = m;
}

bool StockManager::applyMovement(const string& productId, const string& type,
                                 int qty, const string& reason, string& err) {
    Product* p = pm->findProduct(productId);
    if (p == NULL) {
        err = "Product not found.";
        return false;
    }
    if (qty <= 0) {
        err = "Quantity must be greater than 0.";
        return false;
    }
    if (type == "OUT" && qty > p->quantity) {
        err = "Not enough stock. Available: " + to_string(p->quantity);
        return false;
    }

    // change the stock
    if (type == "IN") {
        p->quantity = p->quantity + qty;
    } else {
        p->quantity = p->quantity - qty;
    }

    // record the movement
    Movement* m = new Movement;
    m->id = makeId('M', nextNo);
    nextNo++;
    m->productId = productId;
    m->type = type;
    m->reason = reason;
    m->qty = qty;
    m->date = getCurrentDate();
    appendMovement(m);
    return true;
}

bool StockManager::stockIn(const string& productId, int qty, const string& reason,
                           string& err) {
    if (reason != "Purchase" && reason != "Return" && reason != "Adjustment") {
        err = "Stock in reason must be Purchase, Return, or Adjustment.";
        return false;
    }
    return applyMovement(productId, "IN", qty, reason, err);
}

bool StockManager::stockOut(const string& productId, int qty, const string& reason,
                            string& err) {
    if (reason != "Sale" && reason != "Damaged/Lost" && reason != "Adjustment") {
        err = "Stock out reason must be Sale, Damaged/Lost, or Adjustment.";
        return false;
    }
    return applyMovement(productId, "OUT", qty, reason, err);
}

int StockManager::getHistory(const string& productId, Movement* results[],
                             int maxResults) {
    int count = 0;
    Movement* cur = tail;                 // start from the newest
    while (cur != NULL && count < maxResults) {
        if (productId == "" || cur->productId == productId) {
            results[count] = cur;
            count++;
        }
        cur = cur->prev;                  // go backward
    }
    return count;
}

Movement* StockManager::getHead() {
    return head;
}

Movement* StockManager::getTail() {
    return tail;
}

bool StockManager::save(const string& fileName) {
    ofstream file(fileName.c_str());
    if (!file) return false;

    Movement* cur = head;
    while (cur != NULL) {
        file << cur->id << '|' << cur->productId << '|' << cur->type << '|'
             << cur->reason << '|' << cur->qty << '|' << cur->date << '\n';
        cur = cur->next;
    }
    file.close();
    return true;
}

void StockManager::load(const string& fileName) {
    clearList();
    nextNo = 1;

    ifstream file(fileName.c_str());
    if (!file) return;              // first run: no file yet

    string id, productId, type, reason, qtyText, date;
    int maxNo = 0;

    while (getline(file, id, '|')) {
        getline(file, productId, '|');
        getline(file, type, '|');
        getline(file, reason, '|');
        getline(file, qtyText, '|');
        getline(file, date);

        Movement* m = new Movement;
        m->id = id;
        m->productId = productId;
        m->type = type;
        m->reason = reason;
        m->qty = atoi(qtyText.c_str());
        m->date = date;
        appendMovement(m);

        int no = atoi(id.substr(1).c_str());
        if (no > maxNo) maxNo = no;
    }
    nextNo = maxNo + 1;
    file.close();
}