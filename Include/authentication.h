
#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <iostream>
#include <string>

using namespace std;

class Authentication
{
private:
    string adminID;
    string adminPassword;

public:
    Authentication();

    // Passenger registration
    bool registerPassenger();

    // Passenger login
    bool passengerLogin(int &passengerID);

    // Admin login
    bool adminLogin();

};

#endif
