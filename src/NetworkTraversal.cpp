#include "RoadNetwork.h"
#include <ostream>

using namespace std;

namespace {
// Each BFS vertex is marked before enqueue, so at most V slots are ever used.
class VertexQueue {
    int* vertices;
    int front = 0, back = 0;
public:
    explicit VertexQueue(int capacity) : vertices(new int[capacity]) {}
    ~VertexQueue() { delete[] vertices; }
    void push(int v) { vertices[back++] = v; }
    bool empty() const { return front == back; }
    int pop() { return vertices[front++]; }
};
}

bool RoadNetwork::traverse(int from, int to, bool depthFirst, ostream& out) const {
    if (from < 0 || from >= count || to < 0 || to >= count) {
        out << "Unknown location.\n";
        return false;
    }
    bool* seen = new bool[count]();
    seen[from] = true;
    out << (depthFirst ? "DFS: " : "BFS: ") << nameOf(from);
    if (depthFirst) {
        // Each stack entry remembers the next neighbour of one active vertex.
        Edge** stack = new Edge*[count];
        int depth = 0;
        stack[depth++] = cities[from].first;
        while (depth) {
            Edge* edge = stack[depth - 1];
            if (!edge) {
                --depth;
                continue;
            }
            stack[depth - 1] = edge->next;
            if (!seen[edge->to]) {
                seen[edge->to] = true;
                out << " -> " << nameOf(edge->to);
                stack[depth++] = cities[edge->to].first;
            }
        }
        delete[] stack;
    } else {
        VertexQueue queue(count);
        queue.push(from);
        while (!queue.empty()) {
            int current = queue.pop();
            for (Edge* e = cities[current].first; e; e = e->next) {
                if (seen[e->to]) continue;
                seen[e->to] = true;
                out << " -> " << nameOf(e->to);
                queue.push(e->to);
            }
        }
    }
    bool reached = seen[to];
    out << "\nReachable from " << nameOf(from) << " to " << nameOf(to)
        << ": " << (reached ? "yes" : "no") << '\n';
    delete[] seen;
    return reached;
}
