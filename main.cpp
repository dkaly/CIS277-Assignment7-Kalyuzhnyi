#include "CampusSort.h"

#include <iostream>
#include <vector>

void printRooms(const std::vector<RoomRecord>& rooms) {
    for (const RoomRecord& room : rooms)
        std::cout << room.id << ' ' << room.location << '\n';
}

int main() {
    std::vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}
    };

    std::cout << "before\n";
    printRooms(rooms);

    sortRooms(rooms);

    std::cout << "after\n";
    printRooms(rooms);

    return 0;
}
