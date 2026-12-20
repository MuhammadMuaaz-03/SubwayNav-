
#include <iostream>
#include <string>

#include "../Include/graph.h"
#include "../Include/booking.h"
#include "../Include/tree.h"
#include "../Include/admin.h"
#include "../Include/networkData.h"
#include "../Include/authentication.h"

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

            case 0:
                cout << "\nThank you for using SubwayNav!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
