
#ifndef ADMIN_H
#define ADMIN_H

#include "graph.h"
#include "booking.h"
#include "tree.h"

class Admin
{
public:

    void closeStation(Graph &metro);
    void reopenStation(Graph &metro);

    void displayStationStatus(Graph &metro);

    void viewAllBookings(BookingSystem &bookingSystem);

    void searchStation(StationTree &stationTree);

    void displayInorder(StationTree &stationTree);

    void displayPreorder(StationTree &stationTree);
};

#endif
