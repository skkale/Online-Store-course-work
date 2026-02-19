#include "product.h"

Product::Product() {}

Product::~Product() {}

    
    // реалізація сеттерів (не використовуються черезе те що я тут використав вектор)
void Product::setID(int _id) { id = _id; }
void Product::setNAME(string _name) { name = _name; }
void Product::setPRICE(double _price) { price = _price; }

// модифіковане читання даних з файлу та запис в оперативну пам'ять
void Product::fileRead(){
    ifstream file("product.txt");
    if (!file.is_open()) {
        cerr << "Файлу не існує!\n";
        return;
    }
    string line;
    while (getline(file, line)) {
        int firstSpace = line.find(' '); // пошук першого пробілу для визначення айді
        int lastSpace = line.find_last_of(' '); // пошук останнього пробілу для визначення ім'я
        
        int id = stoi(line.substr(0, firstSpace)); // витягуємо строку від нульової позиції до першого пробілу та перетворюємо її на int
        double price = stod(line.substr(lastSpace + 1)); // витягуємо строку від останнього пробілу до кінця і перетворюємо її на double
        string name = line.substr(firstSpace + 1, lastSpace - firstSpace - 1); // знаходимо ім'я від першого до останнього пробілу

        products.push_back(Product(id, name, price));
        productCounter = id;
    }
 /*   try {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        std::unique_ptr<sql::Connection> con(driver->connect("127.0.0.1:3306", "root", "root"));
        con->setSchema("store");
        std::cout << "✅ Connected to database!" << std::endl;
    }
    catch (sql::SQLException& e) {
        std::cerr << "❌ SQL Error: " << e.what() << std::endl;
        std::cerr << "SQLState: " << e.getSQLState() << std::endl;
        std::cerr << "Error code: " << e.getErrorCode() << std::endl;
    }
    catch (std::bad_alloc& e) {
        std::cerr << "❌ Memory allocation error: " << e.what() << std::endl;
    }
    catch (std::exception& e) {
        std::cerr << "❌ General exception: " << e.what() << std::endl;
    }*/

    file.close();
}

    // реалізація різних типів геттерів з діапазонним циклом
string Product::getNAME(int findID) {
    for (Product product : products) {
        if (product.id == findID) {
            return product.name;
        }
        else if (findID > products.size()) return "WRONG ELEMENT";
    }
}
double Product::getPRICE(int findID) {
    for (Product product : products) {
        if (product.id == findID) {
            return product.price;
        }
        else if (findID > products.size()) return 9999.9999;
    }
}

int Product::getMaxProducts() {
    return products.size() + 1;
}

// діапазонний цикл для виводу вектору
void Product::listProducts() {
    cout << "Список товарів:\n";
    for (Product product : products) {
        cout << "ID: " << product.id << ", Назва: " << product.name << ", Ціна: " << product.price << "\n";
    }
}
// діапазонний цикл для пошуку продукту по айді в векторі
void Product::getProduct(int findID) {

    for (Product product : products) {
        if (product.id == findID) {
            cout << "ID: " << product.id << ", Назва: " << product.name << ", Ціна: " << product.price << "\n";
            return;
        }
    }
    cout << "Товар не знайдено";
}

void Product::addProduct() {
    string name;
    double price;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // цей рядок потрібен для того щоб очистити буфер вводу щоб getline() працювала коректно
    cout << "Введіть назву товару: ";
    getline(cin, name);
    cout << "Введіть ціну товару: ";
    cin >> price;
    products.push_back(Product(++productCounter, name, price));
    cout << "Товар додано!\n";
}

void Product::editProduct() {
    int editID;
    cout << "Введіть ID товару для редагування: ";
    cin >> editID;
    cout << "Ви обрали:\n";
    getProduct(editID);

    sql::Driver* driver = nullptr;
    std::unique_ptr<sql::Connection> con;

    for (Product& product : products) {
        if (product.id == editID) {
            string newName;
            double newPrice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очистка буфера вводу
            cout << "Введіть нову назву товару: ";
            getline(cin, newName);
            cout << "Введіть нову ціну товару: ";
            cin >> newPrice;

            product.name = newName;
            product.price = newPrice;
            cout << "Успішно відредаговано!\n";
            return;
        }
    }
}

void Product::deleteProduct(int deleteID) {
    if(deleteID-1 >= 0 && deleteID-1 < products.size()){
    products.erase(products.begin() + deleteID-1);
    }

}

// запис даних з оперативної пам'яті в файл
void Product::fileSave() {
    ofstream file("product.txt");
    if (!file.is_open()) { cerr << "Файлу не існує\n"; return; }
    for (Product product : products) {
    file << product.id << " " << product.name << " " << product.price << endl;
    }
    file.close();
}


