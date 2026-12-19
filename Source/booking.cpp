
#include "../Include/booking.h"

BookingSystem::BookingSystem()
{
    bookingCount = 0;
    nextBookingID = 1;
}

void BookingSystem::displayAvailableSeats(int from, int to)
{
    cout << "\n======= AVAILABLE SEATS =======\n";

    for (int seat = 1; seat <= TOTAL_SEATS; seat++)
    {
        bool booked = false;

        for (int i = 0; i < bookingCount; i++)
        {
            if (bookings[i].isActive &&
                bookings[i].fromStation == from &&
                bookings[i].toStation == to &&
                bookings[i].seatNumber == seat)
            {
                booked = true;
                break;
            }
        }

        cout << "Seat " << seat << ": ";

        if (booked)
            cout << "Booked\n";
        else
            cout << "Available\n";
    }
}

void BookingSystem::bookSeat(int passengerID, int from,
                             int to, int seat)
{
    if (bookingCount >= MAX_BOOKINGS)
    {
        cout << "Booking limit reached!\n";
        return;
    }

    if (passengerID <= 0 || from <= 0 || to <= 0 ||
        from == to || seat < 1 || seat > TOTAL_SEATS)
    {
        cout << "Invalid booking information!\n";
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].isActive &&
            bookings[i].fromStation == from &&
            bookings[i].toStation == to &&
            bookings[i].seatNumber == seat)
        {
            cout << "This seat is already booked!\n";
            return;
        }
    }

    bookings[bookingCount].bookingID = nextBookingID;
    bookings[bookingCount].passengerID = passengerID;
    bookings[bookingCount].fromStation = from;
    bookings[bookingCount].toStation = to;
    bookings[bookingCount].seatNumber = seat;
    bookings[bookingCount].isActive = true;

    cout << "\nBooking successful!\n";
    cout << "Booking ID: " << nextBookingID << endl;
    cout << "Seat Number: " << seat << endl;

    nextBookingID++;
    bookingCount++;
}

void BookingSystem::cancelBooking(int bookingID)
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].bookingID == bookingID &&
            bookings[i].isActive)
        {
            bookings[i].isActive = false;

            cout << "Booking cancelled successfully!\n";
            return;
        }
    }

    cout << "Active booking not found!\n";
}

void BookingSystem::displayBookings()
{
    cout << "\n========== ALL BOOKINGS ==========\n";

    if (bookingCount == 0)
    {
        cout << "No bookings found.\n";
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        cout << "\nBooking ID: " << bookings[i].bookingID;
        cout << "\nPassenger ID: " << bookings[i].passengerID;
        cout << "\nFrom Station: " << bookings[i].fromStation;
        cout << "\nTo Station: " << bookings[i].toStation;
        cout << "\nSeat Number: " << bookings[i].seatNumber;

        if (bookings[i].isActive)
            cout << "\nStatus: Active\n";
        else
            cout << "\nStatus: Cancelled\n";
    }
}

void BookingSystem::displayPassengerBookings(int passengerID)
{
    bool found = false;

    cout << "\n========== MY BOOKINGS ==========\n";

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].passengerID == passengerID)
        {
            found = true;

            cout << "\nBooking ID: " << bookings[i].bookingID;
            cout << "\nFrom Station: " << bookings[i].fromStation;
            cout << "\nTo Station: " << bookings[i].toStation;
            cout << "\nSeat Number: " << bookings[i].seatNumber;

            if (bookings[i].isActive)
                cout << "\nStatus: Active\n";
            else
                cout << "\nStatus: Cancelled\n";
        }
    }

    if (!found)
        cout << "No bookings found for this passenger.\n";
}
