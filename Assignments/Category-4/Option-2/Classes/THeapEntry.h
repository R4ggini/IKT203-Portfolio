#pragma once

class TVertex;

struct THeapEntry {
    float distance;
    TVertex* vertex;

    bool operator<(const THeapEntry& other) const { return distance < other.distance; }
};
