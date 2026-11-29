#include "RouteWise.h"
#include <limits>
#include <ostream>

using namespace std;

RoadNetwork& RouteWise::network() { return city; }
Parcel* RouteWise::lookup(int id) const {
    int probes;
    return tracking.find(id, probes);
}

static bool validPhone(const string& phone) {
    size_t start = !phone.empty() && phone[0] == '+' ? 1 : 0;
    size_t digits = phone.size() - start;
    if (digits < 7 || digits > 15) return false;
    for (size_t i = start; i < phone.size(); ++i)
        if (phone[i] < '0' || phone[i] > '9') return false;
    return true;
}

bool RouteWise::registerCustomer(int id, const string& name, const string& phone,
                                 const string& address, ostream& out) {
    if (id <= 0 || name.empty() || address.empty() || !validPhone(phone)) {
        out << "Invalid customer. Use a positive ID, name, address and 7-15 phone digits (optional leading +).\n";
        return false;
    }
    if (records.findCustomer(id)) {
        out << "Duplicate customer ID.\n";
        return false;
    }
    records.addCustomer(id, name, phone, address);
    out << "Registered customer #" << id << " (" << name << ").\n";
    return true;
}

bool RouteWise::registerParcel(int id, int customerId, const string& from,
                               const string& to, double kg, int priority, ostream& out) {
    const Customer* customer = records.findCustomer(customerId);
    int source = city.indexOf(from), destination = city.indexOf(to);
    const bool validWeight = kg > 0 && kg <= numeric_limits<double>::max();
    if (id <= 0 || !validWeight || priority < 0 || priority > 5) {
        out << "Invalid parcel. Use a positive tracking ID and weight, and priority 0-5.\n";
        return false;
    }
    if (lookup(id)) { out << "Duplicate tracking ID.\n"; return false; }
    if (!customer) { out << "Unknown customer.\n"; return false; }
    if (source < 0 || destination < 0) { out << "Unknown location.\n"; return false; }
    Parcel* p = records.addParcel(id, customer, source, destination, kg, priority);
    tracking.insert(p);
    bst.insert(p);
    avl.insert(p);
    out << "Registered parcel #" << id << ".\n";
    printParcel(*p, out);
    return true;
}

void RouteWise::printParcel(const Parcel& p, ostream& out) const {
    out << "#" << p.id << " | Customer #" << p.customer->id << " " << p.customer->name
        << " | " << city.nameOf(p.source) << " -> " << city.nameOf(p.destination)
        << " | " << p.weight << " kg | Priority " << p.priority << " | " << statusName(p.status) << '\n';
}

void RouteWise::track(int id, ostream& out) const {
    int probes;
    const Parcel* p = tracking.find(id, probes);
    out << "Hash probes: " << probes << '\n';
    if (p) printParcel(*p, out);
    else out << "Tracking ID not found.\n";
}

void RouteWise::schedule(int id, bool urgentRequest, ostream& out) {
    Parcel* p = lookup(id);
    if (!p) { out << "Tracking ID not found.\n"; return; }
    if (p->status != Status::Registered) { out << "Only registered parcels can be scheduled.\n"; return; }
    if ((p->priority > 0) != urgentRequest) { out << "Request type disagrees with parcel priority.\n"; return; }
    Request request{p, nextArrival++};
    log.push({Action::Schedule, request, p->status});
    if (urgentRequest) {
        urgent.push(request);
        p->status = Status::PendingUrgent;
    } else {
        normal.enqueue(request);
        p->status = Status::PendingNormal;
    }
    out << "Scheduled #" << id << " | " << statusName(p->status)
        << " | Arrival " << request.arrival << '\n';
}

void RouteWise::dispatch(ostream& out) {
    Request next;
    if (!urgent.pop(next) && !normal.pop(next)) {
        out << "No pending deliveries.\n";
        return;
    }
    Parcel* p = next.parcel;
    log.push({Action::Dispatch, next, p->status});
    p->status = Status::InTransit;
    out << "Dispatched #" << p->id << " | Priority " << p->priority
        << " | Arrival " << next.arrival << " | In transit\n";
}

void RouteWise::deliver(int id, ostream& out) {
    Parcel* p = lookup(id);
    if (!p) { out << "Tracking ID not found.\n"; return; }
    if (p->status != Status::InTransit) { out << "Only in-transit parcels can be delivered.\n"; return; }
    log.push({Action::Deliver, {p, 0}, p->status});
    log.recordDelivery(p);
    p->status = Status::Delivered;
    out << "Delivered #" << id << ".\n";
}

void RouteWise::undo(ostream& out) {
    Change change;
    if (!log.pop(change)) { out << "Nothing to undo.\n"; return; }
    Parcel* p = change.request.parcel;
    switch (change.action) {
        case Action::Schedule:
            if (p->priority) urgent.remove(p->id);
            else normal.remove(p->id);
            nextArrival = change.request.arrival;
            break;
        case Action::Dispatch:
            if (p->priority) urgent.push(change.request);
            else normal.restoreFront(change.request);
            break;
        case Action::Deliver:
            log.removeLatestDelivery();
            break;
    }
    p->status = change.before;
    out << "Restored #" << p->id << " to " << statusName(p->status) << ".\n";
}

void RouteWise::pending(ostream& out) const {
    out << "Urgent (dispatch order)\n";
    urgent.print(out);
    out << "Normal (FIFO)\n";
    normal.print(out);
}

void RouteWise::parcels(ostream& out) const {
    if (!records.firstParcel()) out << "No parcels registered.\n";
    for (const Parcel* p = records.firstParcel(); p; p = p->next) printParcel(*p, out);
}

void RouteWise::compare(ostream& out) const {
    out << "BST height: " << bst.height() << " | AVL height: " << avl.height() << '\n';
    out << "BST in-order:";
    bst.printInOrder(out);
    out << "\nAVL in-order:";
    avl.printInOrder(out);
    out << '\n';
}

void RouteWise::treeSearch(int id, ostream& out) const {
    const Parcel* a = bst.find(id);
    const Parcel* b = avl.find(id);
    out << "BST: " << (a ? "found" : "missing") << " | AVL: " << (b ? "found" : "missing") << '\n';
    if (a) printParcel(*a, out);
}

void RouteWise::history(ostream& out) const { log.printHistory(out); }

void RouteWise::statistics(ostream& out) const {
    int counts[5] = {}, total = 0;
    for (const Parcel* p = records.firstParcel(); p; p = p->next) {
        ++counts[static_cast<int>(p->status)];
        ++total;
    }
    out << "Customers: " << records.customerCount() << " | Parcels: " << total << '\n';
    for (int i = 0; i < 5; ++i)
        out << statusName(static_cast<Status>(i)) << ": " << counts[i] << '\n';
    out << "Locations: " << city.locationCount() << " | Roads: " << city.roadCount() << '\n';
}

void RouteWise::parcelRoute(int id, ostream& out) const {
    const Parcel* p = lookup(id);
    if (!p) { out << "Tracking ID not found.\n"; return; }
    out << "Route for parcel #" << id << '\n';
    city.shortestRoute(p->source, p->destination, out);
}
