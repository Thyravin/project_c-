#pragma once
// Stock Hub - Function 4: Stock In & Out
// Movement history is stored in a Doubly Linked List (DLL),
// so it can be shown oldest-first (head -> next) or newest-first (tail -> prev).

#include <string>
#include "product.h"

// One node of the DLL = one stock movement
struct Movement {
    std::string id;          // M001
    std::string productId;
    std::string type;        // "IN" or "OUT"
    std::string reason;      // Purchase, Return, Sale, Damaged/Lost, Adjustment
    int qty;
    std::string date;
    Movement* next;
    Movement* prev;
};

class StockManager {
private:
    ProductManager* pm;      // used to find and change product quantity
    Movement* head;
    Movement* tail;
    int nextNo;

    void clearList();
    void appendMovement(Movement* m);     // insert at tail

    // The ONE place where stock changes. Every change writes a movement record.
    bool applyMovement(const std::string& productId, const std::string& type,
                       int qty, const std::string& reason, std::string& err);

public:
    StockManager(ProductManager* productManager);
    ~StockManager();

    // Stock in. Reason: Purchase, Return, Adjustment.
    bool stockIn(const std::string& productId, int qty, const std::string& reason,
                 std::string& err);

    // Stock out. Reason: Sale, Damaged/Lost, Adjustment. Rejects qty > available.
    bool stockOut(const std::string& productId, int qty, const std::string& reason,
                  std::string& err);

    // Movement history, NEWEST first. productId "" = all products.
    // Fills results[], returns how many were found.
    int getHistory(const std::string& productId, Movement* results[], int maxResults);

    Movement* getHead();     // oldest movement
    Movement* getTail();     // newest movement

    bool save(const std::string& fileName = "movements.txt");
    void load(const std::string& fileName = "movements.txt");
};