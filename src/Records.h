#ifndef ROUTEWISE_RECORDS_H
#define ROUTEWISE_RECORDS_H
#include <string>

enum class Status { Registered, PendingNormal, PendingUrgent, InTransit, Delivered };
const char* statusName(Status status);

struct Customer {
    int id;
    std::string name, phone, address;
    Customer* next;
};

struct Parcel {
    int id;
    const Customer* customer;
    int source, destination;
    double weight;
    int priority;
    Status status;
    Parcel* next;
};

// Records stay at stable addresses for the entire lifetime of the store.
class RecordStore {
    Customer* customers = nullptr;
    Parcel* parcels = nullptr;
public:
    RecordStore() = default;
    RecordStore(const RecordStore&) = delete;
    RecordStore& operator=(const RecordStore&) = delete;
    ~RecordStore();
    const Customer* findCustomer(int id) const;
    Customer* addCustomer(int id, const std::string& name, const std::string& phone,
                          const std::string& address);
    Parcel* addParcel(int id, const Customer* customer, int source, int destination,
                      double weight, int priority);
    const Parcel* firstParcel() const;
    int customerCount() const;
};
#endif
