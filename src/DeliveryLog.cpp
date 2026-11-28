#include "DeliveryLog.h"
#include <ostream>

using namespace std;

DeliveryLog::~DeliveryLog() {
    while (latest) removeLatestDelivery();
    Change change;
    while (pop(change)) {}
}
void DeliveryLog::recordDelivery(const Parcel* parcel) {
    latest = new HistoryNode{parcel, latest};
}
void DeliveryLog::removeLatestDelivery() {
    if (!latest) return;
    HistoryNode* old = latest;
    latest = latest->next;
    delete old;
}
void DeliveryLog::push(Change change) { top = new UndoNode{change, top}; }
bool DeliveryLog::pop(Change& change) {
    if (!top) return false;
    UndoNode* old = top;
    change = top->change;
    top = top->next;
    delete old;
    return true;
}
void DeliveryLog::printHistory(ostream& out) const {
    out << "Delivery history (newest first)\n";
    if (!latest) out << "  (empty)\n";
    for (const HistoryNode* n = latest; n; n = n->next)
        out << "  #" << n->parcel->id << "  " << n->parcel->customer->name << '\n';
}
