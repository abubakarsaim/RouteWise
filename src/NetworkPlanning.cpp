#include "RoadNetwork.h"
#include <limits>
#include <ostream>

using namespace std;

namespace {
const long long infinity = numeric_limits<long long>::max();
int cheapestUnused(const long long keys[], const bool used[], int count) {
    int best = -1;
    for (int i = 0; i < count; ++i)
        if (!used[i] && keys[i] != infinity && (best < 0 || keys[i] < keys[best]))
            best = i;
    return best;
}
}

void RoadNetwork::shortestRoute(int from, int to, ostream& out) const {
    if (from < 0 || from >= count || to < 0 || to >= count) {
        out << "Unknown location.\n";
        return;
    }
    long long* distance = new long long[count];
    int* parent = new int[count];
    bool* used = new bool[count]();
    for (int i = 0; i < count; ++i) {
        distance[i] = infinity;
        parent[i] = -1;
    }
    distance[from] = 0;
    for (int i = 0; i < count; ++i) {
        int u = cheapestUnused(distance, used, count);
        if (u < 0 || u == to) break;
        used[u] = true;
        for (int v = 0; v < count; ++v) {
            int km = matrix[u][v];
            if (!km || used[v]) continue;
            long long candidate = distance[u] + km;
            if (candidate < distance[v]) {
                distance[v] = candidate;
                parent[v] = u;
            }
        }
    }
    if (distance[to] == infinity) {
        out << "No route from " << nameOf(from) << " to " << nameOf(to) << ".\n";
    } else {
        int* path = new int[count];
        int length = 0;
        for (int v = to; v != -1; v = parent[v]) path[length++] = v;
        out << "Recommended route: ";
        for (int i = length - 1; i >= 0; --i) {
            if (i < length - 1) out << " -> ";
            out << nameOf(path[i]);
        }
        out << "\nTotal distance: " << distance[to] << " km\n";
        delete[] path;
    }
    delete[] distance;
    delete[] parent;
    delete[] used;
}

void RoadNetwork::minimumNetwork(ostream& out) const {
    if (!count) {
        out << "Network is empty.\n";
        return;
    }
    long long* key = new long long[count];
    int* parent = new int[count];
    bool* used = new bool[count]();
    for (int i = 0; i < count; ++i) {
        key[i] = infinity;
        parent[i] = -1;
    }
    long long total = 0, componentCost = 0;
    int components = 0;
    for (int step = 0; step < count; ++step) {
        int u = cheapestUnused(key, used, count);
        if (u < 0) {
            if (components) out << "Component cost: " << componentCost << " km\n";
            for (u = 0; used[u]; ++u) {}
            ++components;
            componentCost = 0;
            out << "Component " << components << " starts at " << nameOf(u) << '\n';
        } else {
            out << "  " << nameOf(parent[u]) << " -- " << nameOf(u)
                << "  " << key[u] << " km\n";
            componentCost += key[u];
            total += key[u];
        }
        used[u] = true;
        for (int v = 0; v < count; ++v) {
            int km = matrix[u][v];
            if (!used[v] && km && km < key[v]) {
                key[v] = km;
                parent[v] = u;
            }
        }
    }
    out << "Component cost: " << componentCost << " km\n";
    if (components == 1) out << "MST total: ";
    else out << "Disconnected network (" << components << " components). No citywide MST. Forest total: ";
    out << total << " km\n";
    delete[] key;
    delete[] parent;
    delete[] used;
}
