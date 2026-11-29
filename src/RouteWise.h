#ifndef ROUTEWISE_APP_H
#define ROUTEWISE_APP_H
#include "Records.h"
#include "ParcelHash.h"
#include "ParcelTrees.h"
#include "PendingRequests.h"
#include "DeliveryLog.h"
#include "RoadNetwork.h"

class RouteWise {
    RecordStore records;  // Declared first so it is destroyed last.
    ParcelHash tracking;
    ParcelTree bst{false}, avl{true};
    NormalQueue normal;
    UrgentHeap urgent;
    DeliveryLog log;
    RoadNetwork city;
    long long nextArrival = 1;
    Parcel* lookup(int id) const;
    void printParcel(const Parcel& parcel, std::ostream& out) const;
public:
    RoadNetwork& network();
    bool registerCustomer(int id, const std::string& name, const std::string& phone,
                          const std::string& address, std::ostream& out);
    bool registerParcel(int id, int customerId, const std::string& from,
                        const std::string& to, double kg, int priority, std::ostream& out);
    void track(int id, std::ostream& out) const;
    void schedule(int id, bool urgentRequest, std::ostream& out);
    void dispatch(std::ostream& out);
    void deliver(int id, std::ostream& out);
    void undo(std::ostream& out);
    void pending(std::ostream& out) const;
    void parcels(std::ostream& out) const;
    void compare(std::ostream& out) const;
    void treeSearch(int id, std::ostream& out) const;
    void history(std::ostream& out) const;
    void statistics(std::ostream& out) const;
    void parcelRoute(int id, std::ostream& out) const;
};
#endif
