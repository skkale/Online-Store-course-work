#include <iostream>
#include <vector>
#include <Windows.h>
#include "product.h"
#include "order.h"
#include "customer.h"
#include "user.h"
#pragma execution_character_set("utf-8")

using namespace std;

Product product;
Customer customer;
Order order;
User user;

class SalesManagerSystem {
private: 
    vector<Product> products;
public:
    void productMenu() {
        int choice;
        do {
            cout << "\n Меню ТОВАРІВ \n";
            cout << "\n1. Додати товар\n";
            cout << "\n2. Редагувати товар\n";
            cout << "\n3. Список товарів\n";
            cout << "\n4. Знайти товар\n";
            cout << "\n5. Видалити товар\n";
            cout << "\n0. Назад\n";
            cout << "Ваш вибір: ";
            cin >> choice;
            switch (choice) {
            case 1:
                system("cls");
                product.addProduct();
                break;
            case 2:
                system("cls");
                product.editProduct();
                break;
            case 3:
                system("cls");
                product.listProducts();
                break;
            case 4:
                system("cls");
                int findID;
                cout << "Введіть продукт ID для пошуку: ";
                cin >> findID;
                product.getProduct(findID);
                break;
            case 5:
                system("cls");
                int deleteID;
                cout << "Введіть продукт ID для видалення: ";
                cin >> deleteID;
                product.deleteProduct(deleteID);
                cout << "Видалено!\n";
                break;
            case 0:
                system("cls");
                //mainMenu();
                break;
            default:
                cout << "Невірний вибір, спробуйте ще раз!\n";
                break;
            }
        } while (choice != 0);
    }

    void customerMenu() {
        int choice;
        do {
            cout << "\n Меню ПОКУПЦІВ \n";
            cout << "\n1. Додати покупця\n";
            cout << "\n2. Редагувати покупця\n";
            cout << "\n3. Список покупців\n";
            cout << "\n4. Знайти покупця\n";
            cout << "\n5. Видалити покупця\n";
            cout << "\n0. Назад\n";
            cout << "Ваш вибір: ";
            cin >> choice;
            switch (choice) {
            case 1:
                system("cls");
                customer.addCustomer();
                break;
            case 2:
                system("cls");
                customer.editCustomer();
                break;
            case 3:
                system("cls");
                customer.listCustomers();
                break;
            case 4:
                system("cls");
                int findID;
                cout << "Введіть ID покупця для пошуку: ";
                cin >> findID;
                customer.getCustomer(findID);
                break;
            case 5:
                system("cls");
                int deleteID;
                cout << "Введіть ID покупця для видалення: ";
                cin >> deleteID;
                customer.deleteCustomer(deleteID);
                cout << "Видалено!\n";
                break;
            case 0:
                system("cls");
                //mainMenu();
                break;
            default:
                cout << "Невірний вибір, спробуйте ще раз\n";
                break;
            }
        } while (choice != 0);
    }

    void orderMenu() {
        int choice;
        do {
            cout << "\n Меню ЗАМОВЛЕНЬ \n";
            cout << "\n1. Додати замовлення\n";
            cout << "\n2. Редагувати замовлення\n";
            cout << "\n3. Список замовлень\n";
            cout << "\n4. Пошук замовлень\n";
            cout << "\n5. Видалення замовлень\n";
            cout << "\n0. Назад\n";
            cout << "Ваш вибір: ";
            cin >> choice;
            switch (choice) {
            case 1:
                system("cls");
                order.addOrder();
                break;
            case 2:
                system("cls");
                order.editOrder();
                break;
            case 3:
                system("cls");
                order.listOrders();
                break;
            case 4:
                system("cls");
                int findID;
                cout << "Введіть ID замовлення для пошуку: ";
                cin >> findID;
                order.getOrder(findID);
                break;
            case 5:
                system("cls");
                int deleteID;
                cout << "Введіть ID замовлення для видалення: ";
                cin >> deleteID;
                order.deleteOrder(deleteID);
                cout << "Видалено!\n";
                break;
            case 0:
                system("cls");
                //mainMenu();
                break;
            default:
                cout << "Невірний вибір, спробуйте ще раз\n";
                break;
            }
        } while (choice != 0);
    }

    void analyticsMenu() {

    }

    void mainMenu() {
        int choice;
        do {
            cout << "\nОБЛІК ОНЛАЙН МАГАЗИНУ\n";
            cout << "\n ГОЛОВНЕ МЕНЮ \n";
            cout << "\n1. Меню ПРОДУКТІВ\n";
            cout << "\n2. Меню ПОКУПЦІВ\n";
            cout << "\n3. Меню ЗАМОВЛЕНЬ\n";
            //cout << "\n4. Analytics\n";
            cout << "\n0. Вийти та зберегти\n";
            cout << "Ваш вибір: ";
            cin >> choice;
            switch (choice) {
            case 1:
                system("cls");
                productMenu();
                break;
            case 2:
                system("cls");
                customerMenu();
                break;
            case 3:
                system("cls");
                orderMenu();
                break;
            case 4:
                system("cls");
                analyticsMenu();
                break;
            case 0:
                product.fileSave();
                customer.fileSave();
                order.fileSave();
                cout << "Вихід та збереження...\n";
                break;
            default:
                cout << "Невірний вибір, спробуйте ще раз.\n";
                break;
            }
        } while (choice != 0);
    }

};

void setTextGreen() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}
void setTextRed() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_INTENSITY);
}

SalesManagerSystem sms;

BOOL WINAPI ConsoleHandler(DWORD event){
    product.fileSave();
    customer.fileSave();
    order.fileSave();
    setTextRed();
    cout << "\n\nEКСТРЕННЕ ЗБЕРІГАННЯ\n\n";
    Sleep(2000);
    return true;
}

int main() {
    SetConsoleCtrlHandler(ConsoleHandler, TRUE); // обробка події на випадок екстренного закриття програми через графічний інтерфейс
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);    setTextGreen();

    product.fileRead();
    customer.fileRead();
    order.fileRead();



    
    user.loggingIn();
    
    sms.mainMenu();
    //cout << "END!";
    return 0;
}