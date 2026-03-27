#ifndef TOUR_H
#define TOUR_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cstring>

using namespace std;

const int MAX_DESTINATION_LENGTH = 100;


struct Tour {
    int id;
    string destination;
    double price;
    int duration;
    

    Tour() : id(0), price(0.0), duration(0) {}
    Tour(int _id, const string& _destination, double _price, int _duration)
        : id(_id), destination(_destination), price(_price), duration(_duration) {}
    

    friend ostream& operator<<(ostream& os, const Tour& tour);
    friend istream& operator>>(istream& is, Tour& tour);
    

    void display(int index) const;
};


class Database {
private:
    vector<Tour> tours;
    int nextId;
    string filename;
    

    void updateNextId();
    int findIndexById(int id) const;
    int findIndexByPosition(int position) const;
    
public:

    Database(const string& file = "tours.txt");
    ~Database() = default;
    

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    

    bool loadFromFile();
    bool saveToFile() const;
    
    void displayAll() const;
    bool addTour(const string& destination, double price, int duration);
    bool removeTour(int id);
    bool removeTourByPosition(int position);
    bool editTour(int id);
    bool editTourByPosition(int position);
    

    void searchMenu() const;
    vector<Tour> searchByDestination(const string& query) const;
    vector<Tour> searchByMaxPrice(double maxPrice) const;
    vector<Tour> searchByMinDuration(int minDuration) const;
    

    int getCount() const { return tours.size(); }
    bool isEmpty() const { return tours.empty(); }
    const vector<Tour>& getTours() const { return tours; }
    

    friend ostream& operator<<(ostream& os, const Database& db);
    friend istream& operator>>(istream& is, Database& db);
    

    const Tour& operator[](int index) const;
    Tour& operator[](int index);
    

    const Tour* operator()(int id) const;
    Tour* operator()(int id);
};


namespace tour_utils {
    void displayMenu();
    void clearInputStream();
    void waitForEnter();
    string getStringInput(const string& prompt);
    double getDoubleInput(const string& prompt);
    int getIntInput(const string& prompt);
    string getLineInput(const string& prompt);
}

#endif








































