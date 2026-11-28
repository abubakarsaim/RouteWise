#ifndef ROUTEWISE_PENDING_H
#define ROUTEWISE_PENDING_H
#include "Records.h"
#include <iosfwd>

struct Request {
    Parcel* parcel;
    long long arrival;
};

class NormalQueue {
    struct Node { Request request; Node* next; };
    Node *front = nullptr, *back = nullptr;
public:
    NormalQueue() = default;
    NormalQueue(const NormalQueue&) = delete;
    NormalQueue& operator=(const NormalQueue&) = delete;
    ~NormalQueue();
    void enqueue(Request request);
    void restoreFront(Request request);
    bool pop(Request& result);
    bool remove(int id);
    void print(std::ostream& out) const;
};

class UrgentHeap {
    Request* items = nullptr;
    int size = 0, capacity = 0;
    static bool precedes(Request a, Request b);
    void siftUp(int index);
    void siftDown(int index);
    void removeAt(int index);
public:
    UrgentHeap() = default;
    UrgentHeap(const UrgentHeap&) = delete;
    UrgentHeap& operator=(const UrgentHeap&) = delete;
    ~UrgentHeap();
    void push(Request request);
    bool pop(Request& result);
    bool remove(int id);
    void print(std::ostream& out) const;
};
#endif
