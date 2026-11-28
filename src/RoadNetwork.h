#ifndef ROUTEWISE_ROAD_NETWORK_H
#define ROUTEWISE_ROAD_NETWORK_H
#include <string>
#include <iosfwd>

class RoadNetwork {
    struct Edge { int to, km; Edge* next; };
    struct Location { std::string name; Edge* first = nullptr; };
    Location* cities = nullptr;
    int** matrix = nullptr;
    int count = 0, capacity = 0, roads = 0;
    void grow();
public:
    RoadNetwork() = default;
    RoadNetwork(const RoadNetwork&) = delete;
    RoadNetwork& operator=(const RoadNetwork&) = delete;
    ~RoadNetwork();
    int indexOf(const std::string& name) const;
    const std::string& nameOf(int index) const;
    int locationCount() const;
    int roadCount() const;
    bool addLocation(const std::string& name);
    bool addRoad(int from, int to, int km);
    void display(std::ostream& out) const;
    bool traverse(int from, int to, bool depthFirst, std::ostream& out) const;
    void shortestRoute(int from, int to, std::ostream& out) const;
    void minimumNetwork(std::ostream& out) const;
};
#endif
