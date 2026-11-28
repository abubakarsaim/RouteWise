#ifndef ROUTEWISE_PARCEL_HASH_H
#define ROUTEWISE_PARCEL_HASH_H
#include "Records.h"

class ParcelHash {
    int capacity = 11;
    int used = 0;
    Parcel** slots;
    void place(Parcel* parcel);
    void grow();
public:
    ParcelHash();
    ~ParcelHash();
    ParcelHash(const ParcelHash&) = delete;
    ParcelHash& operator=(const ParcelHash&) = delete;
    bool insert(Parcel* parcel);
    Parcel* find(int id, int& probes) const;
};
#endif
