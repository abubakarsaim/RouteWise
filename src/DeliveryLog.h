#ifndef ROUTEWISE_DELIVERY_LOG_H
#define ROUTEWISE_DELIVERY_LOG_H
#include "PendingRequests.h"
#include <iosfwd>

enum class Action { Schedule, Dispatch, Deliver };
struct Change { Action action; Request request; Status before; };

class DeliveryLog {
    struct HistoryNode { const Parcel* parcel; HistoryNode* next; };
    struct UndoNode { Change change; UndoNode* next; };
    HistoryNode* latest = nullptr;
    UndoNode* top = nullptr;
public:
    DeliveryLog() = default;
    DeliveryLog(const DeliveryLog&) = delete;
    DeliveryLog& operator=(const DeliveryLog&) = delete;
    ~DeliveryLog();
    void recordDelivery(const Parcel* parcel);
    void removeLatestDelivery();
    void push(Change change);
    bool pop(Change& change);
    void printHistory(std::ostream& out) const;
};
#endif
