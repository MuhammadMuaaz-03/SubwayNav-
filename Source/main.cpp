
#include <iostream>
#include "../Include/graph.h"
#include "../Include/booking.h"
#include "../Include/tree.h"
using namespace std;

void loadStations(Graph &metro)
{
    // RED LINE
    metro.addStation(1, "Harbor");
    metro.addStation(2, "Central");
    metro.addStation(3, "Museum");
    metro.addStation(4, "City Hall");
    metro.addStation(5, "Airport");

    // BLUE LINE
    metro.addStation(6, "College");
    metro.addStation(7, "Library");
    metro.addStation(8, "Hospital");
    metro.addStation(9, "Stadium");
    metro.addStation(10, "Tech Park");

    // GREEN LINE
    metro.addStation(11, "Old Town");
    metro.addStation(12, "Market");
    metro.addStation(13, "Zoo");
    metro.addStation(14, "Riverside");
    metro.addStation(15, "Garden");

    // ORANGE LINE
    metro.addStation(16, "Lakeview");
    metro.addStation(17, "Terminal");
    metro.addStation(18, "Port");
    metro.addStation(19, "Bazaar");
    metro.addStation(20, "Hilltop");
}

void loadMetroLines(Graph &metro)
{
    // RED LINE
    metro.addConnection(1, 2, 2.5, 5, 1);
    metro.addConnection(2, 3, 3.0, 6, 1);
    metro.addConnection(3, 4, 2.0, 4, 1);
    metro.addConnection(4, 5, 6.0, 10, 1);

    // BLUE LINE
    metro.addConnection(6, 7, 1.8, 4, 1);
    metro.addConnection(7, 8, 2.4, 5, 1);
    metro.addConnection(8, 9, 2.1, 4, 1);
    metro.addConnection(9, 10, 3.2, 6, 1);

    // GREEN LINE
    metro.addConnection(11, 12, 2.0, 4, 1);
    metro.addConnection(12, 13, 1.6, 3, 1);
    metro.addConnection(13, 14, 2.3, 5, 1);
    metro.addConnection(14, 15, 2.7, 5, 1);

    // ORANGE LINE
    metro.addConnection(16, 17, 1.7, 4, 1);
    metro.addConnection(17, 18, 2.0, 4, 1);
    metro.addConnection(18, 19, 1.5, 3, 1);
    metro.addConnection(19, 20, 1.9, 4, 1);
}

void loadWalkingRoutes(Graph &metro)
{
    metro.addConnection(1, 6, 0.6, 8, 2);
    metro.addConnection(3, 8, 0.4, 5, 2);
    metro.addConnection(5, 10, 0.8, 10, 2);
    metro.addConnection(11, 16, 0.7, 9, 2);
    metro.addConnection(13, 18, 0.5, 7, 2);
}

// BST STATION LOADER
void loadStationTree(StationTree &tree)
{
    tree.insertStation(1, "Harbor");
    tree.insertStation(2, "Central");
    tree.insertStation(3, "Museum");
    tree.insertStation(4, "City Hall");
    tree.insertStation(5, "Airport");
    tree.insertStation(6, "College");
    tree.insertStation(7, "Library");
    tree.insertStation(8, "Hospital");
    tree.insertStation(9, "Stadium");
    tree.insertStation(10, "Tech Park");
    tree.insertStation(11, "Old Town");
    tree.insertStation(12, "Market");
    tree.insertStation(13, "Zoo");
    tree.insertStation(14, "Riverside");
    tree.insertStation(15, "Garden");
    tree.insertStation(16, "Lakeview");
    tree.insertStation(17, "Terminal");
    tree.insertStation(18, "Port");
    tree.insertStation(19, "Bazaar");
    tree.insertStation(20, "Hilltop");
}

int main()
{
    Graph metro;
    BookingSystem bookingSystem;
    StationTree stationTree;

    loadStations(metro);
    loadMetroLines(metro);
    loadWalkingRoutes(metro);
    loadStationTree(stationTree);

    cout << "\n================================\n";
    cout << "       SUBWAYNAV SYSTEM\n";
    cout << "================================\n";

    cout << "\nTotal Stations: "
         << metro.getStationCount() << endl;

    metro.displayStations();
    metro.displayConnections();

    int adminChoice;
    int stationID;
    string reason;

    cout << "\n========== ADMIN PANEL ==========\n";
    cout << "1. Close Station\n";
    cout << "2. Reopen Station\n";
    cout << "3. Display Station Status\n";
    cout << "5. Search Station Using BST\n";
    cout << "6. Display Stations (Inorder)\n";
    cout << "7. Display Tree (Preorder)\n";
    cout << "0. Skip Admin Panel\n";
    cout << "Enter choice: ";

    cin >> adminChoice;

    if (adminChoice == 1)
    {
        cout << "Enter Station ID to close: ";
        cin >> stationID;

        cin.ignore();

        cout << "Enter closure reason: ";
        getline(cin, reason);

        metro.closeStation(stationID, reason);
    }
    else if (adminChoice == 2)
    {
        cout << "Enter Station ID to reopen: ";
        cin >> stationID;

        metro.openStation(stationID);
    }
    else if (adminChoice == 3)
    {
        metro.displayStationStatus();
    }
    else if (adminChoice == 5)
    {
        int id;

        cout << "Enter Station ID to search: ";
        cin >> id;

        stationTree.searchStation(id);
    }
    else if (adminChoice == 6)
    {
        stationTree.displayInorder();
    }
    else if (adminChoice == 7)
    {
        stationTree.displayPreorder();
    }
    else if (adminChoice != 0)
    {
        cout << "Invalid choice!\n";
    }

    int startID, endID, choice;

    cout << "\n========== ROUTE FINDER ==========\n";
    cout << "Enter Starting Station ID: ";
    cin >> startID;

    cout << "Enter Destination Station ID: ";
    cin >> endID;

    cout << "\nInclude Pedestrian Routes?\n";
    cout << "1. Yes\n";
    cout << "0. No\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice != 0 && choice != 1)
    {
        cout << "Invalid choice!\n";
    }
    else
    {
        metro.shortestPath(startID, endID, choice == 1);
    }

    cout << "\nSubwayNav Network Loaded Successfully!\n";

    // SEAT BOOKING SYSTEM

    int bookingChoice;
    int passengerID;
    int fromStation;
    int toStation;
    int seatNumber;
    int bookingID;

    do
    {
        cout << "\n========== SUBWAYNAV BOOKING ==========\n";
        cout << "1. View Available Seats\n";
        cout << "2. Book a Seat\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Display All Bookings\n";
        cout << "0. Exit Booking System\n";

        cout << "Enter choice: ";
        cin >> bookingChoice;

        switch (bookingChoice)
        {
            case 1:
                cout << "Enter starting station ID: ";
                cin >> fromStation;

                cout << "Enter destination station ID: ";
                cin >> toStation;

                bookingSystem.displayAvailableSeats(fromStation, toStation);
                break;

            case 2:
                cout << "Enter Passenger ID: ";
                cin >> passengerID;

                cout << "Enter starting station ID: ";
                cin >> fromStation;

                cout << "Enter destination station ID: ";
                cin >> toStation;

                bookingSystem.displayAvailableSeats(fromStation, toStation);

                cout << "Enter seat number: ";
                cin >> seatNumber;

                bookingSystem.bookSeat(passengerID, fromStation,
                                       toStation, seatNumber);
                break;

            case 3:
                cout << "Enter Booking ID: ";
                cin >> bookingID;

                bookingSystem.cancelBooking(bookingID);
                break;

            case 4:
                bookingSystem.displayBookings();
                break;

            case 0:
                cout << "Leaving booking system...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (bookingChoice != 0);

    return 0;
}
