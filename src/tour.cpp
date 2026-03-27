#include "tour.h"

using namespace std;


ostream& operator<<(ostream& os, const Tour& tour) {
    os << tour.id << "\n"
       << tour.destination << "\n"
       << tour.price << "\n"
       << tour.duration;
    return os;
}

istream& operator>>(istream& is, Tour& tour) {
    if (!(is >> tour.id)) {
        is.setstate(ios::failbit);
        return is;
    }
    is.ignore();
    
    getline(is, tour.destination);
    is >> tour.price >> tour.duration;
    is.ignore();
    
    return is;
}

void Tour::display(int index) const {
    cout << "| " << left << setw(3) << index
         << "| " << setw(31) << destination
         << "| " << setw(9) << fixed << setprecision(2) << price
         << " | " << setw(8) << duration << " |\n";
}


Database::Database(const string& file) : nextId(1), filename(file) {}

void Database::updateNextId() {
    nextId = 1;
    for (const auto& tour : tours) {
        if (tour.id >= nextId) {
            nextId = tour.id + 1;
        }
    }
}

int Database::findIndexById(int id) const {
    for (size_t i = 0; i < tours.size(); ++i) {
        if (tours[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Database::findIndexByPosition(int position) const {
    if (position < 1 || position > static_cast<int>(tours.size())) {
        return -1;
    }
    return position - 1;
}

bool Database::loadFromFile() {
    ifstream file(filename);
    if (!file.is_open()) {
        return true;
    }
    
    tours.clear();
    Tour tour;
    while (file >> tour) {
        tours.push_back(tour);
    }
    
    file.close();
    updateNextId();
    return true;
}

bool Database::saveToFile() const {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла для записи!\n";
        return false;
    }
    
    for (const auto& tour : tours) {
        file << tour << "\n";
    }
    
    file.close();
    return true;
}

void Database::displayAll() const {
    if (tours.empty()) {
        cout << "\nСписок туров пуст.\n";
        return;
    }
    
    cout << "\n=== СПИСОК ТУРОВ ===\n";
    cout << "+-----+---------------------------------+-----------+----------+\n";
    cout << "| №   | Направление                     | Цена (руб)| Дней     |\n";
    cout << "+-----+---------------------------------+-----------+----------+\n";
    
    for (size_t i = 0; i < tours.size(); ++i) {
        tours[i].display(static_cast<int>(i + 1));
    }
    
    cout << "+-----+---------------------------------+-----------+----------+\n";
    cout << "Всего туров: " << tours.size() << "\n";
}

bool Database::addTour(const string& destination, double price, int duration) {
    if (destination.empty() || price <= 0 || duration <= 0) {
        return false;
    }
    
    Tour newTour(nextId++, destination, price, duration);
    tours.push_back(newTour);
    return true;
}

bool Database::removeTour(int id) {
    int index = findIndexById(id);
    if (index != -1) {
        tours.erase(tours.begin() + index);
        return true;
    }
    return false;
}

bool Database::removeTourByPosition(int position) {
    int index = findIndexByPosition(position);
    if (index != -1) {
        tours.erase(tours.begin() + index);
        return true;
    }
    return false;
}

bool Database::editTour(int id) {
    int index = findIndexById(id);
    if (index == -1) {
        return false;
    }
    
    Tour& tour = tours[index];
    
    cout << "\n=== РЕДАКТИРОВАНИЕ ТУРА ===\n";
    cout << "Текущие данные:\n";
    cout << "Направление: " << tour.destination << "\n";
    cout << "Цена: " << fixed << setprecision(2) << tour.price << " руб\n";
    cout << "Длительность: " << tour.duration << " дней\n";
    
    cout << "\nВведите новые данные (оставьте пустым для сохранения текущего):\n";
    
    string input;
    
    cout << "Новое направление (" << tour.destination << "): ";
    getline(cin, input);
    if (!input.empty()) {
        tour.destination = input;
    }
    
    cout << "Новая цена (" << tour.price << "): ";
    getline(cin, input);
    if (!input.empty()) {
        double newPrice = stod(input);
        if (newPrice > 0) {
            tour.price = newPrice;
        }
    }
    
    cout << "Новая длительность (" << tour.duration << "): ";
    getline(cin, input);
    if (!input.empty()) {
        int newDuration = stoi(input);
        if (newDuration > 0) {
            tour.duration = newDuration;
        }
    }
    
    return true;
}

bool Database::editTourByPosition(int position) {
    int index = findIndexByPosition(position);
    if (index == -1) {
        return false;
    }
    return editTour(tours[index].id);
}

void Database::searchMenu() const {
    if (tours.empty()) {
        cout << "\nСписок туров пуст.\n";
        return;
    }
    
    cout << "\n=== ПОИСК ТУРОВ ===\n";
    cout << "1. По направлению\n";
    cout << "2. По максимальной цене\n";
    cout << "3. По минимальной длительности\n";
    cout << "Выберите критерий поиска: ";
    
    int choice;
    cin >> choice;
    tour_utils::clearInputStream();
    
    vector<Tour> results;
    
    switch (choice) {
        case 1: {
            string query = tour_utils::getLineInput("Введите направление для поиска: ");
            results = searchByDestination(query);
            break;
        }
        case 2: {
            double maxPrice = tour_utils::getDoubleInput("Введите максимальную цену: ");
            results = searchByMaxPrice(maxPrice);
            break;
        }
        case 3: {
            int minDuration = tour_utils::getIntInput("Введите минимальную длительность (дней): ");
            results = searchByMinDuration(minDuration);
            break;
        }
        default:
            cout << "Неверный выбор!\n";
            return;
    }
    
    if (results.empty()) {
        cout << "Туры по заданным критериям не найдены.\n";
    } else {
        cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===\n";
        cout << "+-----+---------------------------------+-----------+----------+\n";
        cout << "| №   | Направление                     | Цена (руб)| Дней     |\n";
        cout << "+-----+---------------------------------+-----------+----------+\n";
        
        for (size_t i = 0; i < results.size(); ++i) {
            results[i].display(static_cast<int>(i + 1));
        }
        
        cout << "+-----+---------------------------------+-----------+----------+\n";
        cout << "Найдено туров: " << results.size() << "\n";
    }
}

vector<Tour> Database::searchByDestination(const string& query) const {
    vector<Tour> results;
    for (const auto& tour : tours) {
        if (tour.destination.find(query) != string::npos) {
            results.push_back(tour);
        }
    }
    return results;
}

vector<Tour> Database::searchByMaxPrice(double maxPrice) const {
    vector<Tour> results;
    for (const auto& tour : tours) {
        if (tour.price <= maxPrice) {
            results.push_back(tour);
        }
    }
    return results;
}

vector<Tour> Database::searchByMinDuration(int minDuration) const {
    vector<Tour> results;
    for (const auto& tour : tours) {
        if (tour.duration >= minDuration) {
            results.push_back(tour);
        }
    }
    return results;
}


ostream& operator<<(ostream& os, const Database& db) {
    for (const auto& tour : db.tours) {
        os << tour << "\n";
    }
    return os;
}

istream& operator>>(istream& is, Database& db) {
    db.tours.clear();
    Tour tour;
    while (is >> tour) {
        db.tours.push_back(tour);
    }
    db.updateNextId();
    return is;
}

const Tour& Database::operator[](int index) const
{
    if (index < 0 || index >= static_cast<int>(tours.size())) {
        throw out_of_range("Index out of range");
    }
    return tours[index];
}

Tour& Database::operator[](int index) {
    if (index < 0 || index >= static_cast<int>(tours.size())) {
        throw out_of_range("Index out of range");
    }
    return tours[index];
}

const Tour* Database::operator()(int id) const {
    int index = findIndexById(id);
    if (index != -1) {
        return &tours[index];
    }
    return nullptr;
}

Tour* Database::operator()(int id) {
    int index = findIndexById(id);
    if (index != -1) {
        return &tours[index];
    }
    return nullptr;
}



namespace tour_utils {
    
void displayMenu() {
    cout << "\n=== ТУРОПЕРАТОР - УПРАВЛЕНИЕ БАЗОЙ ДАННЫХ ===\n";
    cout << "1. Показать все туры\n";
    cout << "2. Добавить новый тур\n";
    cout << "3. Удалить тур\n";
    cout << "4. Редактировать тур\n";
    cout << "5. Поиск туров\n";
    cout << "6. Сохранить изменения в файл\n";
    cout << "0. Выход\n";
    cout << "Выберите действие: ";
}

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string getStringInput(const string& prompt) {
    cout << prompt;
    string input;
    cin >> input;
    return input;
}

double getDoubleInput(const string& prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Ошибка! Введите число: ";
        clearInputStream();
    }
    clearInputStream();
    return value;
}

int getIntInput(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Ошибка! Введите число: ";
        clearInputStream();
    }
    clearInputStream();
    return value;
}

string getLineInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

}































































































































































