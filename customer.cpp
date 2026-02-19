#include "customer.h"

Customer::Customer() {};
Customer::~Customer() {};

void Customer::setID(int _id) { id = _id; }
void Customer::setNAME(string _name) { name = _name; }
void Customer::setEMAIL(string _email) { email = _email; }

void Customer::fileRead() {
    ifstream file("customer.txt");
    if (!file.is_open()) {
        cerr << "‘айлу не ≥снуЇ\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        int firstSpace = line.find(' ');
        int lastSpace = line.find_last_of(' ');

        int id = stoi(line.substr(0, firstSpace));  
        string name = line.substr(firstSpace + 1, lastSpace - firstSpace - 1);
        string email = line.substr(lastSpace + 1);

        customers.push_back(Customer(id, name, email));
        customerCounter = id;
    }
    file.close();
}

string Customer::getNAME(int findID) {
    for (Customer customer : customers) {
        if (customer.id == findID) {
            return customer.name;
        }
        else if (findID > customers.size()) return "Ќ≈¬≤–Ќ»… ≈Ћ≈ћ≈Ќ“";
    }
}
string Customer::getEMAIL(int findID) {
    for (Customer customer : customers) {
        if (customer.id == findID) {
            return customer.email;
        }
        else if (findID > customers.size()) return "Ќ≈¬≤–Ќ»… ≈Ћ≈ћ≈Ќ“";
    }
}

int Customer::getMaxCustomers() {
    for (Customer customer : customers) {
        customerCounter = customer.id;
    }
    return customerCounter;
}

void Customer::addCustomer() {
    string name, email;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "¬вед≥ть ≥м'€ покупц€: ";
    getline(cin, name);
    cout << "¬вед≥ть email покупц€: ";
    getline(cin, email);
    customers.push_back(Customer(++customerCounter, name, email));
    cout << "ѕокупц€ додано!\n";
}

void Customer::editCustomer() {
    int editID;
    cout << "¬вед≥ть ID покупц€ дл€ редагуванн€: ";
    cin >> editID;
    cout << "¬и обрали:\n";
    getCustomer(editID);

    for (Customer& customer : customers) {
        if (customer.id == editID) {
            string newName;
            string newEmail;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "¬вед≥ть нове ≥м'€ покупц€: ";
            getline(cin, newName);
            cout << "¬вед≥ть новий email покупц€: ";
            getline(cin, newEmail);

            customer.name = newName;
            customer.email = newEmail;
            cout << "¬≥дредаговано!\n";
            return;
        }
    }
}

void Customer::deleteCustomer(int deleteID) {
    if (deleteID - 1 >= 0 && deleteID - 1 < customers.size()) {
        customers.erase(customers.begin() + deleteID - 1);
    }

}

void Customer::listCustomers() {
    cout << "—писок покупц≥в:\n";
    for (Customer customer : customers) {
        cout << "ID: " << customer.id << ", ≤м'€: " << customer.name << ", Email: " << customer.email << "\n";
    }
}

void Customer::getCustomer(int findID) {
    for (Customer customer : customers) {
        if (customer.id == findID) {
            cout << "ID: " << customer.id << ", ≤м'€: " << customer.name << ", Price: " << customer.email << "\n";
            return;
        }
    }
    cout << "ѕокупц€ не знайдено";
}

void Customer::fileSave() {
    ofstream file("customer.txt");
    if (!file.is_open()) { cerr << "‘айлу не ≥снуЇ\n"; return; }
    for (Customer customer : customers) {
        file << customer.id << " " << customer.name << " " << customer.email << endl;
    }
    file.close();
}


