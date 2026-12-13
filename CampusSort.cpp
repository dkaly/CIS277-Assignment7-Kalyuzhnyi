#include "CampusSort.h"

namespace {

bool comesBefore(const RoomRecord& a, const RoomRecord& b) {
    if (a.location != b.location)
        return a.location < b.location;
    return a.id < b.id;
}

void mergeRuns(std::vector<RoomRecord>& rooms, std::vector<RoomRecord>& scratch,
               std::size_t left, std::size_t mid, std::size_t right) {
    std::size_t i = left;
    std::size_t j = mid;
    std::size_t k = left;

    while (i < mid && j < right)
    {
        //equal keys take the left record so the merge stays stable.
        if (!comesBefore(rooms[j], rooms[i]))
            scratch[k++] = rooms[i++];
        else
            scratch[k++] = rooms[j++];
    }

    //copy whatever is still left in the left run.
    while (i < mid)
        scratch[k++] = rooms[i++];

    //copy whatever is still left in the right run.
    while (j < right)
        scratch[k++] = rooms[j++];

    for (std::size_t t = left; t < right; ++t)
        rooms[t] = scratch[t];
}

void mergeSort(std::vector<RoomRecord>& rooms, std::vector<RoomRecord>& scratch,
               std::size_t left, std::size_t right) {
    if (right - left <= 1)
        return;

    const std::size_t mid = left + (right - left) / 2;
    mergeSort(rooms, scratch, left, mid);
    mergeSort(rooms, scratch, mid, right);
    mergeRuns(rooms, scratch, left, mid, right);
}

}

void sortRooms(std::vector<RoomRecord>& rooms) {
    if (rooms.size() <= 1)
        return;

    std::vector<RoomRecord> scratch(rooms.size());
    mergeSort(rooms, scratch, 0, rooms.size());
}
