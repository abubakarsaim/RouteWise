#include "PendingRequests.h"
#include <ostream>

using namespace std;

static void printRequest(Request request, ostream& out) {
    out << "  #" << request.parcel->id << "  priority " << request.parcel->priority
        << "  arrival " << request.arrival << '\n';
}

NormalQueue::~NormalQueue() {
    Request unused;
    while (pop(unused)) {}
}

void NormalQueue::enqueue(Request request) {
    Node* node = new Node{request, nullptr};
    if (back) back->next = node;
    else front = node;
    back = node;
}

void NormalQueue::restoreFront(Request request) {
    front = new Node{request, front};
    if (!back) back = front;
}

bool NormalQueue::pop(Request& result) {
    if (!front) return false;
    Node* old = front;
    result = old->request;
    front = front->next;
    if (!front) back = nullptr;
    delete old;
    return true;
}

bool NormalQueue::remove(int id) {
    Node* prev = nullptr;
    Node* node = front;
    while (node && node->request.parcel->id != id) {
        prev = node;
        node = node->next;
    }
    if (!node) return false;
    if (prev) prev->next = node->next;
    else front = node->next;
    if (node == back) back = prev;
    delete node;
    return true;
}

void NormalQueue::print(ostream& out) const {
    if (!front) out << "  (empty)\n";
    for (const Node* n = front; n; n = n->next) printRequest(n->request, out);
}

UrgentHeap::~UrgentHeap() { delete[] items; }

bool UrgentHeap::precedes(Request a, Request b) {
    if (a.parcel->priority != b.parcel->priority)
        return a.parcel->priority > b.parcel->priority;
    return a.arrival < b.arrival;
}

static void swapRequests(Request& a, Request& b) {
    Request temp = a;
    a = b;
    b = temp;
}

void UrgentHeap::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!precedes(items[index], items[parent])) break;
        swapRequests(items[index], items[parent]);
        index = parent;
    }
}

void UrgentHeap::siftDown(int index) {
    while (index < size / 2) {
        int best = index * 2 + 1;
        if (best + 1 < size && precedes(items[best + 1], items[best])) ++best;
        if (!precedes(items[best], items[index])) break;
        swapRequests(items[index], items[best]);
        index = best;
    }
}

void UrgentHeap::push(Request request) {
    if (size == capacity) {
        int nextCapacity = capacity ? capacity * 2 : 4;
        Request* larger = new Request[nextCapacity];
        for (int i = 0; i < size; ++i) larger[i] = items[i];
        delete[] items;
        items = larger;
        capacity = nextCapacity;
    }
    items[size] = request;
    ++size;
    siftUp(size - 1);
}

void UrgentHeap::removeAt(int index) {
    --size;
    if (index == size) return;
    items[index] = items[size];
    if (index > 0 && precedes(items[index], items[(index - 1) / 2])) siftUp(index);
    else siftDown(index);
}

bool UrgentHeap::pop(Request& result) {
    if (!size) return false;
    result = items[0];
    removeAt(0);
    return true;
}

bool UrgentHeap::remove(int id) {
    for (int i = 0; i < size; ++i) {
        if (items[i].parcel->id == id) {
            removeAt(i);
            return true;
        }
    }
    return false;
}

void UrgentHeap::print(ostream& out) const {
    if (!size) out << "  (empty)\n";
    UrgentHeap preview;
    for (int i = 0; i < size; ++i) preview.push(items[i]);
    Request next;
    while (preview.pop(next)) printRequest(next, out);
}
