#include "Records.h"

using namespace std;

const char* statusName(Status status) {
    switch (status) {
        case Status::Registered: return "Registered";
        case Status::PendingNormal: return "Pending normal";
        case Status::PendingUrgent: return "Pending urgent";
        case Status::InTransit: return "In transit";
        case Status::Delivered: return "Delivered";
    }
    return "Unknown";
}

RecordStore::~RecordStore() {
    while (parcels) {
        Parcel* next = parcels->next;
        delete parcels;
        parcels = next;
    }
    while (customers) {
        Customer* next = customers->next;
        delete customers;
        customers = next;
    }
}

const Customer* RecordStore::findCustomer(int id) const {
    for (const Customer* c = customers; c; c = c->next)
        if (c->id == id) return c;
    return nullptr;
}

Customer* RecordStore::addCustomer(int id, const string& name,
                                   const string& phone, const string& address) {
    customers = new Customer{id, name, phone, address, customers};
    return customers;
}

Parcel* RecordStore::addParcel(int id, const Customer* customer, int source,
                              int destination, double weight, int priority) {
    parcels = new Parcel{id, customer, source, destination, weight, priority,
                         Status::Registered, parcels};
    return parcels;
}

const Parcel* RecordStore::firstParcel() const { return parcels; }

int RecordStore::customerCount() const {
    int count = 0;
    for (const Customer* c = customers; c; c = c->next) ++count;
    return count;
}
