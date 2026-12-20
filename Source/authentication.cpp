
#include <iostream>
#include <fstream>
#include <string>
#include "../Include/authentication.h"

using namespace std;

// Constructor: Predefined admin credentials
Authentication::Authentication()
{
    adminID = "9001";
    adminPassword = "admin123";
}

// Passenger Registration
bool Authentication::registerPassenger()
{
    int name;
    string password;

    cout << "\n========== PASSENGER REGISTRATION ==========\n";

    cout << "Enter New Passenger Name: ";
    cin >> name;

    cout << "Enter Password: ";
    cin >> password;

    // Check whether ID already exists
    ifstream checkFile("Data/passengers.txt");

    int savedID;
    string savedPassword;

    while (checkFile >> savedID >> savedPassword)
    {
        if (savedID == name)
        {
            cout << "\nPassenger ID already exists!\n";
            checkFile.close();
            return false;
        }
    }

    checkFile.close();

    // Save new account
    ofstream file("Data/passengers.txt", ios::app);

    if (!file)
    {
        cout << "Unable to open passenger file!\n";
        return false;
    }

    file << name << " " << password << endl;

    file.close();

    cout << "\nRegistration successful!\n";

    return true;
}

// Passenger Login
bool Authentication::passengerLogin(int &passengerID)
{
    int name;
    string password;

    cout << "\n========== PASSENGER LOGIN ==========\n";

    cout << "Enter Passenger Name: ";
    cin >> name;

    cout << "Enter Password: ";
    cin >> password;

    ifstream file("Data/passengers.txt");

    if (!file)
    {
        cout << "\nNo registered accounts found!\n";
        return false;
    }

    int savedID;
    string savedPassword;

    while (file >> savedID >> savedPassword)
    {
        if (savedID == name && savedPassword == password)
        {
            passengerID = name;

            file.close();

            cout << "\nLogin successful!\n";

            return true;
        }
    }

    file.close();

    cout << "\nInvalid Passenger name or Password!\n";

    return false;
}

// Admin Login
bool Authentication::adminLogin()
{
    string id;
    string password;

    cout << "\n========== ADMIN LOGIN ==========\n";

    cout << "Enter Admin ID: ";
    cin >> id;

    cout << "Enter Password: ";
    cin >> password;

    if (id == "052" && password == "1947")
    {
        cout << "\nAdmin login successful!\n";
        return true;
    }

    cout << "\nInvalid Admin ID or Password!\n";

    return false;
}
