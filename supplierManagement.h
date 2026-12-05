#include <vector>
#include <cctype>
#include <algorithm>
#include <fstream>
#include "readNumber.h"
using namespace std;



class Supplier{
    public:
    string id,name,productID,email,phone,city;
    bool status;
    Supplier() = default;
    Supplier *next;
    Supplier(string Id ,string Name, string ProductID ,string Email,string Phone,string City,bool Status){
        id=Id,
        name=Name;
        productID=ProductID;
        email=Email;
        phone=Phone;
        city=City;
        status=Status;
        next=nullptr;
        
    }
};
 
class Suppliers {
private:
    Supplier* head = nullptr;

    static string toLowerStr(string s) {
        transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return tolower(c); });
        return s;
    }

    static void printSupplier(const Supplier* t) {
        cout << "ID: " << t->id
             << " | Name: " << t->name
             << " | ProductID: " << t->productID
             << " | Email: " << t->email
             << " | Phone: " << t->phone
             << " | City: " << t->city
             << " | Status: " << (t->status ? "Active" : "Inactive") << "\n";
    }

    Supplier* findById(const string& targetId) {
        Supplier* t = head;
        while (t != nullptr) {
            if (t->id == targetId) return t;
            t = t->next;
        }
        return nullptr;
    }

public:
    int total_of_suplier = 0;
    
    bool exists(const string& targetId) {
        return findById(targetId) != nullptr;
    }

    void addSupplier() {
        Supplier* New = new Supplier();
        New->next = nullptr;

        cout << "Enter ID of suplier:"; cin >> New->id;
        cout << "Enter Name of suplier:"; cin >> New->name;
        cout << "Enter productID that suplier supply:"; cin >> New->productID;
        cout << "Enter email of supler:"; cin >> New->email;
        cout << "Enter phone number of splier:"; cin >> New->phone;
        cout << "Enter city of suplier:"; cin >> New->city;
        cout << "Enter status of suplier(Ative=1/Inative=0):"; cin >> New->status;

        if (head == nullptr) {
            head = New;
        } else {
            Supplier* t = head;
            while (t->next != nullptr) {
                t = t->next;
            }
            t->next = New;
        }
        total_of_suplier++;
    }

    void viewAll() {
        Supplier* t = head;
        if (t == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        while (t != nullptr) {
            cout << "ID: " << t->id
                 << " | Name: " << t->name
                 << " | ProductID: " << t->productID
                 << " | Email: " << t->email
                 << " | Phone: " << t->phone
                 << " | City: " << t->city
                 << " | Status: " << (t->status ? "Active" : "Inactive") << "\n";
            t = t->next;
        }
    }

    void supplierDetails() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        string targetId;
        cout << "Enter Supplier ID: ";
        cin >> targetId;

        Supplier* s = findById(targetId);
        if (s == nullptr) {
            cout << "Supplier not found.\n";
            return;
        }
        cout << "\n--- Supplier Details ---\n"
             << "ID         : " << s->id << "\n"
             << "Name       : " << s->name << "\n"
             << "Product ID : " << s->productID << "\n"
             << "Email      : " << s->email << "\n"
             << "Phone      : " << s->phone << "\n"
             << "City       : " << s->city << "\n"
             << "Status     : " << (s->status ? "Active" : "Inactive") << "\n";
    }

    void search() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        string keyword;
        cout << "Enter keyword (ID, Name, ProductID, or City): ";
        getline(cin >> ws, keyword);
        string keyLower = toLowerStr(keyword);

        bool found = false;
        Supplier* t = head;
        while (t != nullptr) {
            if (toLowerStr(t->id).find(keyLower) != string::npos ||
                toLowerStr(t->name).find(keyLower) != string::npos ||
                toLowerStr(t->productID).find(keyLower) != string::npos ||
                toLowerStr(t->city).find(keyLower) != string::npos) {
                printSupplier(t);
                found = true;
            }
            t = t->next;
        }
        if (!found) {
            cout << "No matching suppliers found.\n";
        }
    }

    void update() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        string targetId;
        cout << "Enter Supplier ID to update: ";
        cin >> targetId;

        Supplier* s = findById(targetId);
        if (s == nullptr) {
            cout << "Supplier not found.\n";
            return;
        }

        cout << "1. Name\n2. ProductID\n3. Email\n4. Phone\n5. City\n6. All Fields\n";
        int field = readNumber("Choose field to update: ", 1, 6);

        if (field == 1 || field == 6) {
            cout << "New Name: ";
            getline(cin >> ws, s->name);
        }
        if (field == 2 || field == 6) {
            cout << "New ProductID: ";
            cin >> s->productID;
        }
        if (field == 3 || field == 6) {
            cout << "New Email: ";
            cin >> s->email;
        }
        if (field == 4 || field == 6) {
            cout << "New Phone: ";
            cin >> s->phone;
        }
        if (field == 5 || field == 6) {
            cout << "New City: ";
            getline(cin >> ws, s->city);
        }
        cout << "Supplier updated successfully.\n";
    }

    void deleteSupplier() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        string targetId;
        cout << "Enter Supplier ID to delete: ";
        cin >> targetId;

        Supplier* curr = head;
        Supplier* prev = nullptr;

        while (curr != nullptr && curr->id != targetId) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "Supplier not found.\n";
            return;
        }

        if (prev == nullptr) {
            head = curr->next;
        } else {
            prev->next = curr->next;
        }

        delete curr;
        total_of_suplier--;
        cout << "Supplier deleted successfully.\n";
    }

    void sortView() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        cout << "Sort by:\n1. ID (A-Z)\n2. Name (A-Z)\n3. City (A-Z)\n";
        int choice = readNumber("Choose: ", 1, 3);

        vector<Supplier*> list;
        for (Supplier* t = head; t != nullptr; t = t->next) {
            list.push_back(t);
        }

        sort(list.begin(), list.end(), [choice](const Supplier* a, const Supplier* b) {
            if (choice == 1) return toLowerStr(a->id) < toLowerStr(b->id);
            if (choice == 2) return toLowerStr(a->name) < toLowerStr(b->name);
            return toLowerStr(a->city) < toLowerStr(b->city);
        });

        for (const Supplier* s : list) {
            printSupplier(s);
        }
    }

    void filterView() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        cout << "Filter by:\n1. Active Suppliers\n2. Inactive Suppliers\n3. By City\n";
        int choice = readNumber("Choose: ", 1, 3);

        string cityFilter;
        if (choice == 3) {
            cout << "Enter City: ";
            getline(cin >> ws, cityFilter);
            cityFilter = toLowerStr(cityFilter);
        }

        bool found = false;
        for (Supplier* t = head; t != nullptr; t = t->next) {
            bool match = false;
            if (choice == 1 && t->status) match = true;
            else if (choice == 2 && !t->status) match = true;
            else if (choice == 3 && toLowerStr(t->city) == cityFilter) match = true;

            if (match) {
                printSupplier(t);
                found = true;
            }
        }
        if (!found) {
            cout << "No suppliers match the filter.\n";
        }
    }

    void toggle() {
        if (head == nullptr) {
            cout << "No suppliers found.\n";
            return;
        }
        string targetId;
        cout << "Enter Supplier ID to toggle status: ";
        cin >> targetId;

        Supplier* s = findById(targetId);
        if (s == nullptr) {
            cout << "Supplier not found.\n";
            return;
        }

        s->status = !s->status;
        cout << "Supplier " << s->id << " is now "
             << (s->status ? "Active" : "Inactive") << ".\n";
    }

    ~Suppliers() {
        while (head != nullptr) {
            Supplier* nextNode = head->next;
            delete head;
            head = nextNode;
        }
    }
};

Suppliers allSuppliers;

void supplierMenu(){
    Suppliers& s = allSuppliers ;
    while (true) {
        
        cout << "\n========== SUPPLIER MANAGEMENT ==========\n"
                " 1. Add Supplier\n 2. View Suppliers\n 3. Supplier Details\n"
                " 4. Search\n 5. Update\n 6. Delete\n 7. Sort\n 8. Filter\n"
                " 9. Activate / Deactivate\n 0. Back\n";
        switch (readNumber("Choose: ", 0, 9)) {
            case 1: s.addSupplier();            break;
            case 2: s.viewAll();        break;
            case 3: s.supplierDetails(); break;
            case 4: s.search();         break;
            case 5: s.update();         break;
            case 6: s.deleteSupplier();  break;
            case 7: s.sortView();       break;
            case 8: s.filterView();     break;
            case 9: s.toggle();         break;
            case 0: return;
        }
       
    }


    
    
}