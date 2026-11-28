#include "ParcelHash.h"

ParcelHash::ParcelHash() : slots(new Parcel*[capacity]()) {}
ParcelHash::~ParcelHash() { delete[] slots; }

Parcel* ParcelHash::find(int id, int& probes) const {
    probes = 0;
    if (id <= 0) return nullptr;
    int slot = id % capacity;
    while (probes < capacity) {
        ++probes;
        if (!slots[slot] || slots[slot]->id == id) return slots[slot];
        slot = (slot + 1) % capacity;
    }
    return nullptr;
}

void ParcelHash::place(Parcel* parcel) {
    int slot = parcel->id % capacity;
    while (slots[slot]) slot = (slot + 1) % capacity;
    slots[slot] = parcel;
}

void ParcelHash::grow() {
    const int oldCapacity = capacity;
    Parcel** oldSlots = slots;
    slots = new Parcel*[2 * capacity + 1]();
    capacity = 2 * capacity + 1;
    for (int i = 0; i < oldCapacity; ++i)
        if (oldSlots[i]) place(oldSlots[i]);
    delete[] oldSlots;
}

bool ParcelHash::insert(Parcel* parcel) {
    int probes;
    if (!parcel || parcel->id <= 0 || find(parcel->id, probes)) return false;
    if ((used + 1) * 10LL > capacity * 7LL) grow();
    place(parcel);
    ++used;
    return true;
}
