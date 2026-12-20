
#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <fstream>
using namespace std;

#define MAX_BOOKINGS 100
#define TOTAL_SEATS 10

struct Booking
{
    int bookingID;
    int passengerID;
    int fromStation;
    int toStation;
    int seatNumber;
    bool isActive;
};

class BookingSystem
{
private:
    Booking bookings[MAX_BOOKINGS];
    int bookingCount;
    int nextBookingID;

    void saveToFile();
    void loadFromFile();

public:
    BookingSystem();

    void displayAvailableSeats(int from, int to);

    void bookSeat(int passengerID, int from,
                  int to, int seat);

    void cancelBooking(int bookingID);

    void displayBookings();

    void displayPassengerBookings(int passengerID);
};

#endif
