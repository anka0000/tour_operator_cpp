#include "tour.h"

using namespace std;

int main() {
    Database db;
    
    if (!db.loadFromFile()) {
        cerr << "Ошибка загрузки данных из файла!\n";
        return 1;
    }
    
    cout << "Добро пожаловать в систему управления туроператором!\n";
    cout << "Загружено туров: " << db.getCount() << "\n";
    
    int choice;
    bool running = true;
    
    while (running) {
        tour_utils::displayMenu();
        
        if (!(cin >> choice)) {
            cout << "Неверный ввод! Пожалуйста, введите число.\n";
            tour_utils::clearInputStream();
            continue;
        }
        
        switch (choice) {
            case 0:
                cout << "Сохранение данных...\n";
                if (db.saveToFile()) {
                    cout << "Все изменения сохранены. До свидания!\n";
                } else {
                    cout << "Ошибка сохранения!\n";
                }
                running = false;
                break;
                
            case 1:
                db.displayAll();
                break;
                
            case 2: {
                cout << "\n=== ДОБАВЛЕНИЕ НОВОГО ТУРА ===\n";
                
                tour_utils::clearInputStream();
                string destination = tour_utils::getLineInput("Введите направление: ");
                
                double price = tour_utils::getDoubleInput("Введите цену (руб): ");
                while (price <= 0) {
                    cout << "Цена должна быть положительной!\n";
                    price = tour_utils::getDoubleInput("Введите цену (руб): ");
                }
                
                int duration = tour_utils::getIntInput("Введите продолжительность (дней): ");
                while (duration <= 0) {
                    cout << "Длительность должна быть положительной!\n";
                    duration = tour_utils::getIntInput("Введите продолжительность (дней): ");
                }
                
                if (db.addTour(destination, price, duration)) {
                    cout << "Тур успешно добавлен!\n";
                } else {
                    cout << "Ошибка при добавлении тура!\n";
                }
                break;
            }
                
            case 3: {
                if (db.isEmpty()) {
                    cout << "\nСписок туров пуст.\n";
                    break;
                }
                
                db.displayAll();
                
                int position = tour_utils::getIntInput("\nВведите номер тура для удаления: ");
                
                if (db.removeTourByPosition(position)) {
                    cout << "Тур успешно удален!\n";
                } else {
                    cout << "Неверный номер тура!\n";
                }
                break;
            }
                
            case 4: {
                if (db.isEmpty()) {
                    cout << "\nСписок туров пуст.\n";
                    break;
                }
                
                db.displayAll();
                
                int position = tour_utils::getIntInput("\nВведите номер тура для редактирования: ");
                
                tour_utils::clearInputStream();
                
                if (db.editTourByPosition(position)) {
                    cout << "Тур успешно отредактирован!\n";
                } else {
                    cout << "Неверный номер тура!\n";
                }
                break;
            }
                
            case 5:
                db.searchMenu();
                break;
                
            case 6:
                if (db.saveToFile()) {
                    cout << "Данные успешно сохранены в файл!\n";
                } else {
                    cout << "Ошибка сохранения!\n";
                }
                break;
                
            default:
                cout << "Неверный выбор! Пожалуйста, выберите действие изменю.\n";
                break;
        }
    }
    
    return 0;
}
