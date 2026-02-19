#ifndef product_h
#define product_h
#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <jdbc/mysql_driver.h>
#include <jdbc/mysql_connection.h>
#include <jdbc/cppconn/statement.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/prepared_statement.h>
#pragma execution_character_set("utf-8")

using namespace std;

class Product {
private:
    int id;
    string name;
    double price;
    vector<Product> products;
    int productCounter = 1;

public:
    Product(int id, string name, double price) : id(id), name(name), price(price) {}
    
    Product();  // конструктор за замовчуванням
    ~Product(); // деструктор за замовчуванням
    
        // ініціалізація/оголошення
    void setID(int _id);
    void setNAME(string _name);
    void setPRICE(double _price);
    void fileRead();

    string getNAME(int findID);
    double getPRICE(int findID);
    int getMaxProducts();
    void getProduct(int findID);
    
    void addProduct();
    void editProduct();
    void deleteProduct(int deleteID);
    void listProducts();

    void fileSave();
    
};

#endif // !product_h

