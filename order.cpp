#include "order.h"

Customer Order::cust;
Product Order::prod;

Order::Order() {};
Order::~Order() {};

void Order::setID(int _id) { id = _id; }
void Order::setPRODUCTID(int _productId) { productId = _productId; }
void Order::setCUSTOMERID(int _customerId) { customerId = _customerId; }
void Order::setSTATUS(string _status) { status = _status; }

void Order::fileRead() {
    ifstream file("order.txt");
    if (!file.is_open()) {
        cerr << "Файлу не існує\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        int firstSpace = line.find(' ');
        int secondSpace = line.find(' ', firstSpace + 1); // пошук другого пробілу
        size_t thirdSpace = line.find(' ', secondSpace + 1); // пошук третього пробілу
        int lastSpace = line.find_last_of(' ');

        int id = stoi(line.substr(0, firstSpace));
        int productId = stoi(line.substr(firstSpace + 1, secondSpace - firstSpace - 1));
        int customerId = stoi(line.substr(secondSpace + 1, thirdSpace - secondSpace - 1));
        string status = line.substr(thirdSpace + 1);

        orders.push_back(Order(id, productId, customerId, status));
        orderCounter = id;
    }
    file.close();
}

int Order::getPRODUCTID(int findID) {
    for (Order order : orders) {
        if (order.id == findID) {
            return order.productId;
        }
        else if (findID > orders.size()) return 9999;
    }
}
int Order::getCUSTOMERID(int findID){
    for (Order order : orders) {
        if (order.id == findID) {
            return order.customerId;
        }
        else if (findID > orders.size()) return 9999;
    }
}
string Order::getSTATUS(int findID){
    for (Order order : orders) {
        if (order.id == findID) {
            return order.status;
        }
        else if (findID > orders.size()) return "НЕДІЙСНИЙ ЕЛЕМЕНТ";
    }
}
void Order::getOrder(int findID) {
    for (Order order : orders) {
        if (order.id == findID) {
            cout << "ID: " << order.id << ", ID товару: " << order.productId 
                << ", ID покупця: " << order.customerId << ", Статус: " << order.status<< "\n";
            return;
        }
    }
    cout << "Замовлення не знайдено";
}

void Order::addOrder() {
    int productId, customerId;
    string status;
    cout << prod.getMaxProducts();
    cout << "Введіть ID товару: ";
    cin >> productId;
    cout << "Введіть ID покупця: ";
    cin >> customerId;
    cout << "Введіть статус замовлення: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, status);
    //if (productId > product.getMaxProducts() || customerId > customer.getMaxCustomers()) {
    //    cout << "Wrong input data";
    //    return;
    //}
    orders.push_back(Order(++orderCounter, productId, customerId, status));
    cout <<"Замовлення успішно додано!\n";
}

void Order::editOrder() {
    int editID;
    cout << "Введіть ID замовлення для редагування: ";
    cin >> editID;
    cout << "Ви редагуєте:\n";
    getOrder(editID);

    for (Order& order : orders) {
        if (order.id == editID) {
            int newProductId;
            int newCustomerId;
            string newStatus;
            cout << "Введіть новий ID товару: ";
            cin >> newProductId;
            cout << "Введіть новий ID покупця: ";
            cin >> newCustomerId;
            cout << "Введіть новий статус замовлення: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, newStatus);

            order.productId = newProductId;
            order.customerId = newCustomerId;
            order.status = newStatus;
            cout << "Замовлення успішно відредаговано!\n";
            return;
        }
    }
}

void Order::deleteOrder(int deleteID) {
    if (deleteID - 1 >= 0 && deleteID - 1 < orders.size()) {
        orders.erase(orders.begin() + deleteID - 1);
    }

}

void Order::listOrders() {
    cout << "Список замовлень:\n";
    for (Order order : orders) {
        cout << "ID: " << order.id << ", ID товару: " << order.productId
            << ", ID покупця: " << order.customerId << ", Статус: " << order.status << "\n";
    }
}

void Order::fileSave() {
    ofstream file("order.txt");
    if (!file.is_open()) { cerr << "Файлу не існує\n"; return; }
    for (Order order : orders) {
        file << order.id << " " << order.productId << " " << order.customerId << " " << order.status << endl;
    }
    file.close();
}