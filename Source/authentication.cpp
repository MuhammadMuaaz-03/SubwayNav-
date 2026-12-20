
#include <iostream>
#include <fstream>
#include <string>
#include "../Include/authentication.h"

using namespace std;

// Constructor: Predefined admin credentials
Authentication::Authentication()
{
    adminID = 052;
    adminPassword = "admin123";
}

// Passenger Registration
bool Authentication::registerPassenger()
{
    int id;
    string password;

    cout << "\n========== PASSENGER REGISTRATION ==========\n";

    cout << "Enter New Passenger ID: ";
    cin >> id;

    // Check whether input is a valid number
    if (cin.fail())
    {
        cout << "\nInvalid ID! Please enter numbers only.\n";

        cin.clear();
        cin.ignore(10000, '\n');

        return false;
    }

    cout << "Enter Password: ";
    cin >> password;

    // Check whether ID already exists
    ifstream checkFile("Data/passengers.txt");

    int savedID;
    string savedPassword;

    while (checkFile >> savedID >> savedPassword)
    {
        if (savedID == id)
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

    file << id << " " << password << endl;

    file.close();

    cout << "\nRegistration successful!\n";

    return true;
}

// Passenger Login
bool Authentication::passengerLogin(int &passengerID)
{
    int enteredID;
    string password;

    cout << "\n========== PASSENGER LOGIN ==========\n";

   

    cout << "Enter Passenger ID: ";
    cin >> enteredID;

    // Check whether input is a valid number
    if (cin.fail())
    {
        cout << "\nInvalid ID! Please enter numbers only.\n";

        cin.clear();
        cin.ignore(10000, '\n');

        return false;
    }
  

    ifstream file("Data/passengers.txt");

    if (!file)
    {
        cout << "\nNo registered accounts found!\n";
        return false;
    }

    int savedID;
    string savedPassword;
    bool idFound = false;

    // Check whether passenger ID exists
    while (file >> savedID >> savedPassword)
    {
        if (savedID == enteredID)
        {
            idFound = true;
            break;
        }
    }

    file.close();

    if (!idFound)
    {
        cout << "\nInvalid Passenger ID!\n";
        return false;
    }

    // Ask password only if ID exists
    cout << "Enter Password: ";
    cin >> password;

    if (password == savedPassword)
    {
        passengerID = enteredID;

        cout << "\nLogin successful!\n";
        return true;
    }

    cout << "\nIncorrect Password!\n";
    return false;
}

// Admin Login
bool Authentication::adminLogin()
{
    int id;
    string password;

    cout << "\n========== ADMIN LOGIN ==========\n";

    cout << "Enter Admin ID: ";
    cin >> id;
    
    // Check whether input is a valid number
    if (cin.fail())
    {
        cout << "\nInvalid ID! Please enter numbers only.\n";

        cin.clear();
        cin.ignore(10000, '\n');

        return false;
    }

    // Validate admin ID first
    if (id != adminID)
    {
        cout << "\nInvalid Admin ID!\n";
        return false;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (password == adminPassword)
    {
        cout << "\nAdmin login successful!\n";
        return true;
    }

    cout << "\nIncorrect Admin Password!\n";
    return false;
}
