#include"readNumber.h"
#include<string>
#include <vector>
#include <cctype>
#include <algorithm>


using namespace std;

string readText(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin >> ws, s);
    return s;
}

class Client{
    public:
    string id,name,email,phone,city;
    bool ative;
    Client *next;
    Client(string Id ,string Name, string Email,string Phone,string City,bool Ative){
        id=Id,
        name=Name;
        email=Email;
        phone=Phone;
        city=City;
        ative=Ative;
        next=nullptr;
        
    }
};

class Clients {
    private:
    Client *head;

    static string toLowerStr(string s) {
        transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return tolower(c); });
        return s;
    }

    static void printClientRow(const Client* c) {
        cout << "ID: " << c->id
             << " | Name: " << c->name
             << " | Email: " << c->email
             << " | Phone: " << c->phone
             << " | City: " << c->city
             << " | Status: " << (c->ative ? "Active" : "Inactive") << "\n";
    }

    Client* findById(const string& targetId) {
        Client* t = head;
        while (t != nullptr) {
            if (t->id == targetId) return t;
            t = t->next;
        }
        return nullptr;
    }
    public:
    int total_of_client;
    Clients(){
        head=nullptr;
        total_of_client=0; 
    }
    bool exists(const string& targetId) {
        return findById(targetId) != nullptr;
    }
    void addClient() {
        string id = readText("Enter Client ID: ");
        if (findById(id) != nullptr) {
            cout << "Client ID already exists.\n";
            return;
        }
        string name = readText("Enter Name: ");
        string email = readText("Enter Email: ");
        string phone = readText("Enter Phone: ");
        string city = readText("Enter City: ");

        cout << "Enter Status (Active=1 / Inactive=0): ";
        bool status = false;
        while (!(cin >> status)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter 1 or 0: ";
        }

        Client* New = new Client(id, name, email, phone, city, status);
        if (head == nullptr) {
            head = New;
        } else {
            Client* t = head;
            while (t->next != nullptr) {
                t = t->next;
            }
            t->next = New;
        }
        total_of_client++;
        cout << "Client added successfully.\n";
    }

    void viewClients() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        Client* t = head;
        while (t != nullptr) {
            printClientRow(t);
            t = t->next;
        }
    }

    void clientDetails() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        string targetId = readText("Enter Client ID: ");
        Client* c = findById(targetId);
        if (c == nullptr) {
            cout << "Client not found.\n";
            return;
        }
        cout << "\n--- Client Details ---\n"
             << "ID     : " << c->id << "\n"
             << "Name   : " << c->name << "\n"
             << "Email  : " << c->email << "\n"
             << "Phone  : " << c->phone << "\n"
             << "City   : " << c->city << "\n"
             << "Status : " << (c->ative ? "Active" : "Inactive") << "\n";
    }

    void searchClient(const string& defaultKeyword = "") {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        string keyword = defaultKeyword.empty()
            ? readText("Enter keyword (ID, Name, Email, Phone, or City): ")
            : defaultKeyword;
        string keyLower = toLowerStr(keyword);

        bool found = false;
        Client* t = head;
        while (t != nullptr) {
            if (toLowerStr(t->id).find(keyLower) != string::npos ||
                toLowerStr(t->name).find(keyLower) != string::npos ||
                toLowerStr(t->email).find(keyLower) != string::npos ||
                toLowerStr(t->phone).find(keyLower) != string::npos ||
                toLowerStr(t->city).find(keyLower) != string::npos) {
                printClientRow(t);
                found = true;
            }
            t = t->next;
        }
        if (!found) {
            cout << "No matching clients found for \"" << keyword << "\".\n";
        }
    }

    void updateClient() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        string targetId = readText("Enter Client ID to update: ");
        Client* c = findById(targetId);
        if (c == nullptr) {
            cout << "Client not found.\n";
            return;
        }

        cout << "1. Name\n2. Email\n3. Phone\n4. City\n5. All Fields\n";
        int field = readNumber("Choose field to update: ", 1, 5);

        if (field == 1 || field == 5) c->name = readText("New Name: ");
        if (field == 2 || field == 5) c->email = readText("New Email: ");
        if (field == 3 || field == 5) c->phone = readText("New Phone: ");
        if (field == 4 || field == 5) c->city = readText("New City: ");

        cout << "Client updated successfully.\n";
    }

    void deleteClient() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        string targetId = readText("Enter Client ID to delete: ");
        Client* curr = head;
        Client* prev = nullptr;

        while (curr != nullptr && curr->id != targetId) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "Client not found.\n";
            return;
        }

        if (prev == nullptr) {
            head = curr->next;
        } else {
            prev->next = curr->next;
        }

        delete curr;
        total_of_client--;
        cout << "Client deleted successfully.\n";
    }

    void sortClients() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        cout << "Sort by:\n1. ID (A-Z)\n2. Name (A-Z)\n3. City (A-Z)\n";
        int choice = readNumber("Choose: ", 1, 3);

        vector<Client*> list;
        for (Client* t = head; t != nullptr; t = t->next) {
            list.push_back(t);
        }

        sort(list.begin(), list.end(), [choice](const Client* a, const Client* b) {
            if (choice == 1) return toLowerStr(a->id) < toLowerStr(b->id);
            if (choice == 2) return toLowerStr(a->name) < toLowerStr(b->name);
            return toLowerStr(a->city) < toLowerStr(b->city);
        });

        for (const Client* c : list) {
            printClientRow(c);
        }
    }

    void filterClients() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        cout << "Filter by:\n1. Active Clients\n2. Inactive Clients\n3. By City\n";
        int choice = readNumber("Choose: ", 1, 3);

        string cityFilter;
        if (choice == 3) {
            cityFilter = toLowerStr(readText("Enter City: "));
        }

        bool found = false;
        for (Client* t = head; t != nullptr; t = t->next) {
            bool match = false;
            if (choice == 1 && t->ative) match = true;
            else if (choice == 2 && !t->ative) match = true;
            else if (choice == 3 && toLowerStr(t->city) == cityFilter) match = true;

            if (match) {
                printClientRow(t);
                found = true;
            }
        }
        if (!found) {
            cout << "No clients match the filter.\n";
        }
    }

    void toggleClient() {
        if (head == nullptr) {
            cout << "No clients found.\n";
            return;
        }
        string targetId = readText("Enter Client ID to toggle status: ");
        Client* c = findById(targetId);
        if (c == nullptr) {
            cout << "Client not found.\n";
            return;
        }

        c->ative = !c->ative;
        cout << "Client " << c->id << " is now "
             << (c->ative ? "Active" : "Inactive") << ".\n";
    }

    ~Clients() {
        while (head != nullptr) {
            Client* nextNode = head->next;
            delete head;
            head = nextNode;
        }
    }



};

Clients allClients;

void ClientManu(){
    Clients& c = allClients;

    while (true) {
       

        cout << "\n===== CLIENT MANAGEMENT =====\n"
             << "1. Add\n2. View\n3. Details\n4. Search\n5. Update\n"
             << "6. Delete\n7. Sort\n8. Filter\n9. Activate/Deactivate\n0. Back\n";
        int choice = readNumber("Choose: ", 0, 9);

        if (choice == 0) return;


        if      (choice == 1) c.addClient();
        else if (choice == 2) c.viewClients();
        else if (choice == 3) c.clientDetails();
        else if (choice == 4) c.searchClient();
        else if (choice == 5) c.updateClient();
        else if (choice == 6) c.deleteClient();
        else if (choice == 7) c.sortClients();
        else if (choice == 8) c.filterClients();
        else if (choice == 9) c.toggleClient();

         
    }

}


