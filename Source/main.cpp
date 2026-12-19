
#include <iostream>
#include <string>
#include "../Include/graph.h"
#include "../Include/booking.h"
#include "../Include/tree.h"
using namespace std;

// Load all stations
void loadStations(Graph &metro)
{
    metro.addStation(1, "Harbor");
    metro.addStation(2, "Central");
    metro.addStation(3, "Museum");
    metro.addStation(4, "City Hall");
    metro.addStation(5, "Airport");

    metro.addStation(6, "College");
    metro.addStation(7, "Library");
    metro.addStation(8, "Hospital");
    metro.addStation(9, "Stadium");
    metro.addStation(10, "Tech Park");

    metro.addStation(11, "Old Town");
    metro.addStation(12, "Market");
    metro.addStation(13, "Zoo");
    metro.addStation(14, "Riverside");
    metro.addStation(15, "Garden");

    metro.addStation(16, "Lakeview");
    metro.addStation(17, "Terminal");
    metro.addStation(18, "Port");
    metro.addStation(19, "Bazaar");
    metro.addStation(20, "Hilltop");
}

// Load metro connections
void loadMetroLines(Graph &metro)
{
    metro.addConnection(1, 2, 2.5, 5, 1);
    metro.addConnection(2, 3, 3.0, 6, 1);
    metro.addConnection(3, 4, 2.0, 4, 1);
    metro.addConnection(4, 5, 6.0, 10, 1);

    metro.addConnection(6, 7, 1.8, 4, 1);
    metro.addConnection(7, 8, 2.4, 5, 1);
    metro.addConnection(8, 9, 2.1, 4, 1);
    metro.addConnection(9, 10, 3.2, 6, 1);

    metro.addConnection(11, 12, 2.0, 4, 1);
    metro.addConnection(12, 13, 1.6, 3, 1);
    metro.addConnection(13, 14, 2.3, 5, 1);
    metro.addConnection(14, 15, 2.7, 5, 1);

    metro.addConnection(16, 17, 1.7, 4, 1);
    metro.addConnection(17, 18, 2.0, 4, 1);
    metro.addConnection(18, 19, 1.5, 3, 1);
    metro.addConnection(19, 20, 1.9, 4, 1);
}

// Load pedestrian connections
void loadWalkingRoutes(Graph &metro)
{
    metro.addConnection(1, 6, 0.6, 8, 2);
    metro.addConnection(3, 8, 0.4, 5, 2);
    metro.addConnection(5, 10, 0.8, 10, 2);
    metro.addConnection(11, 16, 0.7, 9, 2);
    metro.addConnection(13, 18, 0.5, 7, 2);
}

// Admin panel

void adminMenu(Graph &metro, BookingSystem &bookingSystem,
               StationTree &stationTree)
{
    int choice;
    int stationID;
    int id;
    string reason;

    do
    {
        cout << "\n========== ADMIN PANEL ==========\n";
        cout << "1. Close Station\n";
        cout << "2. Reopen Station\n";
        cout << "3. Display Station Status\n";
        cout << "4. View All Bookings\n";
        cout << "5. Search Station Using BST\n";
        cout << "6. Display Stations (Inorder)\n";
        cout << "7. Display Tree (Preorder)\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Station ID: ";
                cin >> stationID;

                cin.ignore();

                cout << "Enter closure reason: ";
                getline(cin, reason);

                metro.closeStation(stationID, reason);
                break;

            case 2:
                cout << "Enter Station ID: ";
                cin >> stationID;

                metro.openStation(stationID);
                break;

            case 3:
                metro.displayStationStatus();
                break;

            case 4:
                bookingSystem.displayBookings();
                break;

            case 5:
                cout << "Enter Station ID to search: ";
                cin >> id;

                stationTree.searchStation(id);
                break;

            case 6:
                stationTree.displayInorder();
                break;

            case 7:
                stationTree.displayPreorder();
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// Passenger panel
void passengerMenu(Graph &metro, BookingSystem &bookingSystem)
{
    int choice;
    int passengerID;
    int fromStation;
    int toStation;
    int seatNumber;
    int bookingID;
    int walkingChoice;

    cout << "\nEnter your Passenger ID: ";
    cin >> passengerID;

    if (passengerID <= 0)
    {
        cout << "Invalid Passenger ID!\n";
        return;
    }

    do
    {
        cout << "\n========== PASSENGER PANEL ==========\n";
        cout << "1. Find Shortest Route\n";
        cout << "2. View Available Seats\n";
        cout << "3. Book a Seat\n";
        cout << "4. Cancel Booking\n";
        cout << "5. View My Bookings\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Starting Station ID: ";
                cin >> fromStation;

                cout << "Enter Destination Station ID: ";
                cin >> toStation;

                cout << "Include Pedestrian Routes?\n";
                cout << "1. Yes\n";
                cout << "0. No\n";
                cout << "Enter choice: ";
                cin >> walkingChoice;

                if (walkingChoice == 0 || walkingChoice == 1)
                {
                    metro.shortestPath(
                        fromStation,
                        toStation,
                        walkingChoice == 1
                    );
                }
                else
                {
                    cout << "Invalid choice!\n";
                }
                break;

            case 2:
                cout << "Enter Starting Station ID: ";
                cin >> fromStation;

                cout << "Enter Destination Station ID: ";
                cin >> toStation;

                bookingSystem.displayAvailableSeats(
                    fromStation, toStation
                );
                break;

            case 3:
                cout << "Enter Starting Station ID: ";
                cin >> fromStation;

                cout << "Enter Destination Station ID: ";
                cin >> toStation;

                bookingSystem.displayAvailableSeats(
                    fromStation, toStation
                );

                cout << "Enter Seat Number (1-10): ";
                cin >> seatNumber;

                bookingSystem.bookSeat(
                    passengerID,
                    fromStation,
                    toStation,
                    seatNumber
                );
                break;

            case 4:
                cout << "Enter Booking ID: ";
                cin >> bookingID;

                bookingSystem.cancelBooking(bookingID);
                break;

            case 5:
                bookingSystem.displayPassengerBookings(
                    passengerID
                );
                break;

            case 0:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

// Main function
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

    // Load stations
    loadStations(metro);

    // Load metro connections
    loadMetroLines(metro);

    // Load pedestrian routes
    loadWalkingRoutes(metro);

    // Load station tree
    loadStationTree(stationTree);

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "           SUBWAYNAV SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Admin Panel\n";
        cout << "2. Passenger Panel\n";
        cout << "3. Display Metro Network\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                adminMenu(metro, bookingSystem, stationTree);
                break;

            case 2:
                passengerMenu(metro, bookingSystem);
                break;

            case 3:
                metro.displayStations();
                metro.displayConnections();
                break;

            case 0:
                cout << "\nThank you for using SubwayNav!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

