
#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

// ==========================================
// STRUCTURE: CLASSROOM REQUEST
// ==========================================

struct Request
{
    string className;
    int strength;
    bool projectorRequired;
    int preferredFloor;
};

// ==========================================
// CLASS: ROOM
// ==========================================

class Room
{
private:

    int roomNumber;
    int capacity;
    int floor;
    bool hasProjector;
    bool isAvailable;
    string assignedClass;

public:

    // Default Constructor
    Room()
    {
        roomNumber = 0;
        capacity = 0;
        floor = 0;
        hasProjector = false;
        isAvailable = true;
        assignedClass = "None";
    }

   
    // Parameterized Constructor
    Room(int number, int cap, int fl, bool projector)
    {
        roomNumber = number;
        capacity = cap;
        floor = fl;
        hasProjector = projector;
        isAvailable = true;
        assignedClass = "None";
    }

    // Getter Functions
    int getRoomNumber() const
    {
        return roomNumber;
    }

    int getCapacity() const
    {
        return capacity;
    }

    int getFloor() const
    {
        return floor;
    }

    bool getProjectorStatus() const
    {
        return hasProjector;
    }

    bool getAvailability() const
    {
        return isAvailable;
    }


 

