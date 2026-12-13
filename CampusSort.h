#pragma once

#include <string>
#include <vector>

struct RoomRecord
{
    unsigned id;
    std::string location;
};

//order the records by location, then by numeric ID. IDs are unique.
//use the normal case-sensitive ordering of std::string.
void sortRooms(std::vector<RoomRecord>& rooms);
