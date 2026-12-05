#pragma once
// Menus for Function 3 (Product Management) and Function 4 (Stock In & Out).
// The ProductManager and StockManager are created ONCE in main() and passed in,
// so the data stays when the user goes Back to the main menu.

#include "stock.h"     // also includes product.h

void productMenu(ProductManager& pm, StockManager& sm);   // Function 3
void stockMenu(StockManager& sm);                         // Function 4