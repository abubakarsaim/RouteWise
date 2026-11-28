#include "RoadNetwork.h"
#include <iomanip>
#include <ostream>

using namespace std;

RoadNetwork::~RoadNetwork() {
    for (int i = 0; i < count; ++i) {
        Edge* edge = cities[i].first;
        while (edge) {
            Edge* next = edge->next;
            delete edge;
            edge = next;
        }
    }
    for (int i = 0; i < capacity; ++i) delete[] matrix[i];
    delete[] matrix;
    delete[] cities;
}

void RoadNetwork::grow() {
    int nextCapacity = capacity ? 2 * capacity : 4;
    Location* larger = new Location[nextCapacity];
    int** weights = new int*[nextCapacity];
    for (int i = 0; i < nextCapacity; ++i) weights[i] = new int[nextCapacity]();
    for (int i = 0; i < count; ++i) {
        larger[i] = cities[i];
        for (int j = 0; j < count; ++j) weights[i][j] = matrix[i][j];
    }
    for (int i = 0; i < capacity; ++i) delete[] matrix[i];
    delete[] matrix;
    delete[] cities;
    cities = larger;
    matrix = weights;
    capacity = nextCapacity;
}

int RoadNetwork::indexOf(const string& name) const {
    for (int i = 0; i < count; ++i)
        if (cities[i].name == name) return i;
    return -1;
}

const string& RoadNetwork::nameOf(int index) const { return cities[index].name; }
int RoadNetwork::locationCount() const { return count; }
int RoadNetwork::roadCount() const { return roads; }

bool RoadNetwork::addLocation(const string& name) {
    if (name.empty() || indexOf(name) >= 0) return false;
    if (count == capacity) grow();
    cities[count++].name = name;
    return true;
}

bool RoadNetwork::addRoad(int from, int to, int km) {
    if (from < 0 || from >= count || to < 0 || to >= count || from == to || km <= 0)
        return false;
    if (matrix[from][to]) return false;
    cities[from].first = new Edge{to, km, cities[from].first};
    cities[to].first = new Edge{from, km, cities[to].first};
    matrix[from][to] = matrix[to][from] = km;
    ++roads;
    return true;
}

void RoadNetwork::display(ostream& out) const {
    out << "Adjacency list (km)\n";
    for (int i = 0; i < count; ++i) {
        out << i << " " << cities[i].name << ":";
        for (Edge* e = cities[i].first; e; e = e->next)
            out << "  " << cities[e->to].name << " (" << e->km << ")";
        out << '\n';
    }
    out << "Adjacency matrix (same location numbers, 0 = no road)\n";
    out << setw(5) << "";
    for (int j = 0; j < count; ++j) out << setw(5) << j;
    out << '\n';
    for (int i = 0; i < count; ++i) {
        out << setw(5) << i;
        for (int j = 0; j < count; ++j) out << setw(5) << matrix[i][j];
        out << '\n';
    }
}
