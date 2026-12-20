
#include <iostream>
#include <string>
#include "../Include/admin.h"

using namespace std;

// Close Station
void Admin::closeStation(Graph &metro)
{
    int stationID;
    string reason;

    cout << "Enter Station ID: ";
    cin >> stationID;

    cin.ignore();

    cout << "Enter closure reason: ";
    getline(cin, reason);

    metro.closeStation(stationID, reason);
}

// Reopen Station
void Admin::reopenStation(Graph &metro)
{
    int stationID;

    cout << "Enter Station ID: ";
    cin >> stationID;

    metro.openStation(stationID);
}

// Display Station Status
void Admin::displayStationStatus(Graph &metro)
{
    metro.displayStationStatus();
}

// View All Bookings
void Admin::viewAllBookings(BookingSystem &bookingSystem)
{
    bookingSystem.displayBookings();
}

// Search Station
void Admin::searchStation(StationTree &stationTree)
{
    int id;

    cout << "Enter Station ID to search: ";
    cin >> id;

    stationTree.searchStation(id);
}

// Display Inorder
void Admin::displayInorder(StationTree &stationTree)
{
    stationTree.displayInorder();
}

// Display Preorder
void Admin::displayPreorder(StationTree &stationTree)
{
    stationTree.displayPreorder();
}
