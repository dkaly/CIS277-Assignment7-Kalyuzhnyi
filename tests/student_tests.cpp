#include "CampusSort.h"

#include <iostream>
#include <vector>

using Rooms = std::vector<RoomRecord>;

bool check(const char* label, Rooms input, const Rooms& expected) {
    sortRooms(input);
    if (input.size() != expected.size())
    {
        std::cerr << "FAIL  " << label << ": expected " << expected.size()
                  << " records, received " << input.size() << '\n';
        return false;
    }
    for (std::size_t i = 0; i < expected.size(); ++i)
    {
        if (input[i].id != expected[i].id || input[i].location != expected[i].location)
        {
            std::cerr << "FAIL  " << label << " at index " << i
                      << ": expected {" << expected[i].id << ", \"" << expected[i].location
                      << "\"}, received {" << input[i].id << ", \"" << input[i].location << "\"}\n";
            return false;
        }
    }
    std::cout << "PASS  " << label << '\n';
    return true;
}

int main() {
    int failed = 0;

    failed += !check("example",
                     {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
                      {10, "Library"}, {11, "Cafeteria"}},
                     {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
                      {31, "Library"}, {17, "Tutoring"}});
    failed += !check("empty", {}, {});
    failed += !check("one room", {{7, "Gym"}}, {{7, "Gym"}});

    const Rooms sorted = {{5, "Advising"}, {2, "Gym"}, {7, "Gym"}, {1, "Library"}};
    failed += !check("already sorted", sorted, sorted);
    failed += !check("reverse sorted", Rooms(sorted.rbegin(), sorted.rend()), sorted);

    failed += !check("empty name and ID zero",
                     {{8, "Gym"}, {0, ""}, {5, "Gym"}, {2, ""}},
                     {{0, ""}, {2, ""}, {5, "Gym"}, {8, "Gym"}});

    if (failed != 0)
        std::cerr << failed << " student case(s) failed.\n";
    return failed == 0 ? 0 : 1;
}
