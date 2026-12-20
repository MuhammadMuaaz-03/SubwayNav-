
#include <iostream>
#include <string>

#include "../Include/graph.h"
#include "../Include/booking.h"
#include "../Include/tree.h"
#include "../Include/admin.h"
#include "../Include/networkData.h"
#include "../Include/authentication.h"
#include "../Include/stations.h"


using namespace std;

// Admin panel
void adminMenu(Graph &metro, BookingSystem &bookingSystem,
               StationTree &stationTree, Admin &admin)
{
    int choice;

    do
    {
        cout << "\n========== ADMIN PANEL ==========\n";
        cout << "1. Close Station\n";
        cout << "2. Reopen Station\n";
        cout << "3. Display Station Status\n";
        cout << "4. View All Bookings\n";
        cout << "5. Search Station\n";
        cout << "6. View Passenger Accounts\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                admin.closeStation(metro);
                break;

            case 2:
                admin.reopenStation(metro);
                break;

            case 3:
                admin.displayStationStatus(metro);
                break;

            case 4:
                admin.viewAllBookings(bookingSystem);
                break;

            case 5:
                admin.searchStation(stationTree);
                break;

            case 6:
                admin.viewPassengerAccounts();;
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
void passengerMenu(Graph &metro, BookingSystem &bookingSystem,
                   int passengerID)
{
    int choice;
    int fromStation;
    int toStation;
    int seatNumber;
    int bookingID;
    int walkingChoice;

    do
    {
        cout << "\n========== PASSENGER PANEL ==========\n";
        cout << "Welcome Passenger: " << passengerID << endl;

        cout << "1. Find Shortest Route\n";
        cout << "2. View Available Seats\n";
        cout << "3. Book a Seat\n";
        cout << "4. Cancel Booking\n";
        cout << "5. View My Bookings\n";
        cout << "0. Logout\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
               fromStation = metro.getValidStationID("Enter Starting Station ID: ");

               toStation = metro.getValidStationID("Enter Destination Station ID: ");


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
               fromStation = metro.getValidStationID("Enter Starting Station ID: ");

               toStation = metro.getValidStationID("Enter Destination Station ID: ");

                bookingSystem.displayAvailableSeats(
                    fromStation, toStation
                );
                break;

            case 3:
               fromStation = metro.getValidStationID("Enter Starting Station ID: ");

               toStation = metro.getValidStationID("Enter Destination Station ID: ");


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
                cout << "Logging out...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


// Passenger registration and login menu
void passengerAccess(Authentication &auth, Graph &metro,
                     BookingSystem &bookingSystem)
{
    int choice;
    int passengerID;

    do
    {
        cout << "\n========== PASSENGER ACCESS ==========\n";
        cout << "1. Register New Account\n";
        cout << "2. Login to Existing Account\n";
        cout << "0. Back to Main Menu\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                auth.registerPassenger();
                break;

            case 2:
                if (auth.passengerLogin(passengerID))
                {
                    passengerMenu(
                        metro,
                        bookingSystem,
                        passengerID
                    );
                }
                break;

            case 0:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}


void displayStructuredNetwork()
{
    cout << "\n============================================\n";
    cout << "       SUBWAYNAV STRUCTURED NETWORK\n";
    cout << "============================================\n";

    cout << "\n[ RED LINE - SUBWAY ]\n";
    cout << "Harbor (1) -> Central (2) -> Museum (3) "
         << "-> City Hall (4) -> Airport (5)\n";

    cout << "\n[ BLUE LINE - SUBWAY ]\n";
    cout << "College (6) -> Library (7) -> Hospital (8) "
         << "-> Stadium (9) -> Tech Park (10)\n";

    cout << "\n[ GREEN LINE - SUBWAY ]\n";
    cout << "Old Town (11) -> Market (12) -> Zoo (13) "
         << "-> Riverside (14) -> Garden (15)\n";

    cout << "\n[ ORANGE LINE - SUBWAY ]\n";
    cout << "Lakeview (16) -> Terminal (17) -> Port (18) "
         << "-> Bazaar (19) -> Hilltop (20)\n";

    cout << "\n============================================\n";
    cout << "       PEDESTRIAN PASSAGES\n";
    cout << "============================================\n";

    cout << "Harbor (1) <----> College (6) [0.6 km]\n";
    cout << "Museum (3) <----> Hospital (8) [0.4 km]\n";
    cout << "Airport (5) <----> Tech Park (10) [0.8 km]\n";
    cout << "Old Town (11) <----> Lakeview (16) [0.7 km]\n";
    cout << "Zoo (13) <----> Port (18) [0.5 km]\n";

    cout << "\n============================================\n";
    cout << "LEGEND:\n";
    cout << "Mode 1 = Subway Route\n";
    cout << "Mode 2 = Pedestrian Route\n";
    cout << "============================================\n";
}

// Main function
int main()
{
    Admin admin;
    Graph metro;
    BookingSystem bookingSystem;
    StationTree stationTree;
    NetworkData networkData;
    Authentication auth;

    // Load network data
    if (!networkData.loadNetwork(metro, stationTree))
    {
        cout << "Failed to load SubwayNav data!\n";
        return 1;
    }

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "           SUBWAYNAV SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Passenger\n";
        cout << "2. Admin\n";
        cout << "3. Display Metro Network\n";
        cout << "4. Display Structured Route Diagram\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                passengerAccess(
                    auth,
                    metro,
                    bookingSystem
                );
                break;

            case 2:
                if (auth.adminLogin())
                {
                    adminMenu(
                        metro,
                        bookingSystem,
                        stationTree,
                        admin
                    );
                }
                break;

            case 3:
                metro.displayStations();
                metro.displayConnections();
                break;

            case 4:
                displayStructuredNetwork();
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
