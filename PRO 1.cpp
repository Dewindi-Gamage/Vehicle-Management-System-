#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct Vehicle {
    string id;
    string make;
    string model;
    int    year;
    string status; // Available / Unavailable
};

vector<Vehicle> vehicles;
bool isLoggedIn = false;

void loadVehicles();
void saveVehicles();
void login();
void logout();
void viewVehicles();
void addVehicle();
void updateVehicle();
void deleteVehicle();
void manageSales();   // submenu
void addSale();
void viewSales();
void viewCompanyInfo();
void menu();

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// ---------- load / save vehicles ----------
void loadVehicles() {
    vehicles.clear();
    ifstream file("vehicles.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Vehicle v;
        getline(ss, v.id, ',');
        getline(ss, v.make, ',');
        getline(ss, v.model, ',');
        string yearStr;
        getline(ss, yearStr, ',');
        getline(ss, v.status, ',');
        v.year = yearStr.empty() ? 0 : stoi(yearStr);
        vehicles.push_back(v);
    }
    file.close();
}

void saveVehicles() {
    ofstream file("vehicles.txt");
    for (const Vehicle& v : vehicles) {
        file << v.id << ","
             << v.make << ","
             << v.model << ","
             << v.year << ","
             << v.status << "\n";
    }
    file.close();
}

// ---------- auth ----------
void login() {
    string u, p;
    int attempts = 0;

    cout << "======= LOGIN =======\n";
    while (attempts < 3) {
        cout << "Username: "; cin >> u;
        cout << "Password: "; cin >> p;
        if (u == "dewindi" && p == "1234") {
            isLoggedIn = true;
            cout << "Login successful!\n";
            return; 
        } else {
            attempts++;
            cout << "Invalid credentials. (" << attempts << "/3)\n";
        }
    }
    cout << "Too many failed attempts. Exiting program...\n";
    exit(0); 
}


void logout() {
    isLoggedIn = false;
    cout << "You have been logged out.\n";
}

// ---------- vehicles ----------
void viewVehicles() {
    cout << "\n--- Vehicle List ---\n";
    if (vehicles.empty()) {
        cout << "No vehicles available.\n";
        pause(); return;
    }
    for (const Vehicle& v : vehicles) {
        cout << "ID: " << v.id
             << ", Make: " << v.make
             << ", Model: " << v.model
             << ", Year: " << v.year
             << ", Status: " << v.status << "\n";
    }
    pause();
}

void addVehicle() {
    Vehicle v;
    cout << "\n--- Add Vehicle ---\n";
    cout << "Enter Vehicle ID: "; cin >> v.id;

    // check duplicate using for-loop
    for (const auto& it : vehicles) {
        if (it.id == v.id) {
            cout << "ID already exists.\n";
            pause();
            return;
        }
    }

    cout << "Enter Make: ";  cin >> v.make;
    cout << "Enter Model: "; cin >> v.model;
    cout << "Enter Year: ";  cin >> v.year;
    cout << "Enter Status (Available/Unavailable): "; cin >> v.status;

    vehicles.push_back(v);
    saveVehicles();
    cout << "Vehicle added.\n";
    pause();
}

void updateVehicle() {
    cout << "\n--- Update Vehicle ---\n";
    string id; cout << "Enter Vehicle ID: "; cin >> id;

    for (auto& v : vehicles) {
        if (v.id == id) {
            cout << "New Make (- keep): ";  string s; cin >> s; if (s != "-") v.make = s;
            cout << "New Model (- keep): "; cin >> s; if (s != "-") v.model = s;
            cout << "New Year (0 keep): ";  int y;   cin >> y; if (y > 0)   v.year  = y;
            cout << "New Status (- keep): ";cin >> s; if (s != "-") v.status= s;
            saveVehicles();
            cout << "Vehicle updated.\n";
            pause();
            return;
        }
    }
    cout << "Vehicle not found.\n";
    pause();
}

void deleteVehicle() {
    cout << "\n--- Delete Vehicle ---\n";
    string id; cout << "Enter Vehicle ID: "; cin >> id;

    // sample-style iterator loop
    for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
        if (it->id == id) {
            vehicles.erase(it);
            saveVehicles();
            cout << "Vehicle deleted.\n";
            pause();
            return;
        }
    }
    cout << "Vehicle not found.\n";
    pause();
}

// ---------- sales ----------
void manageSales() {
    int ch;
    do {
        cout << "\n====== Sales Menu ======\n";
        cout << "1. Add Sale\n2. View Sales\n3. Back\n";
        cout << "Choice: "; cin >> ch;
        if (ch == 1) addSale();
        else if (ch == 2) viewSales();
        else if (ch == 3) cout << "Returning...\n";
        else cout << "Invalid choice.\n";
    } while (ch != 3);
}

void addSale() {
    cout << "\n--- Add Sale ---\n";
    string saleId, vehId, date;
    float amount;
    cout << "Sale ID: "; cin >> saleId;
    cout << "Vehicle ID: "; cin >> vehId;
    cout << "Date (YYYY-MM-DD): "; cin >> date;

    bool found = false;
    for (const auto& v : vehicles) {
        if (v.id == vehId) { found = true; break; }
    }
    if (!found) cout << "(Note: vehicle not found. Recording anyway.)\n";

    cout << "Amount: "; cin >> amount;

    ofstream out("sales.txt", ios::app);
    out << saleId << "," << vehId << "," << date << "," << amount << "\n";
    out.close();

    cout << "Sale recorded.\n";
    pause();
}

void viewSales() {
    ifstream in("sales.txt");
    string line;
    float total = 0;
    cout << "\nSaleID, VehID, Date, Amount\n";
    while (getline(in, line)) {
        if (line.empty()) continue;
        cout << line << "\n";
        stringstream ss(line);
        string a,b,c,amt;
        getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,amt,',');
        if (!amt.empty()) total += stof(amt);
    }
    in.close();
    cout << "Total Revenue: " << total << "\n";
    pause();
}

// ---------- company ----------
void viewCompanyInfo() {
    cout << "\n--- TOUR MATE Company Info ---\n";
    cout << "Name: TOUR MATE Cab Service\n";
    cout << "Address: 45 Central Road, Kurunegala, Sri Lanka\n";
    cout << "Contact: 037-2223456 | info@tourmate.lk\n";
    pause();
}

// ---------- ui ----------
void menu() {
    int choice;
    do {
        cout << "\n======= TOUR MATE SYSTEM =======\n";
        cout << "1. View Vehicles\n2. Add Vehicle\n3. Update Vehicle\n4. Delete Vehicle\n";
        cout << "5. Manage Sales\n6. View Company Info\n7. Logout\n8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: viewVehicles(); break;
            case 2: addVehicle(); break;
            case 3: updateVehicle(); break;
            case 4: deleteVehicle(); break;
            case 5: manageSales(); break;
            case 6: viewCompanyInfo(); break;
            case 7: logout(); return;   // back to login loop
            case 8: exit(0);
            default: cout << "Invalid choice.\n";
        }
    } while (isLoggedIn);
}

int main() {
    loadVehicles();
    while (true) {
        if (!isLoggedIn) login();
        if (isLoggedIn)  menu();
    }
    return 0;
}
