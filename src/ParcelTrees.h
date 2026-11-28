#ifndef ROUTEWISE_PARCEL_TREES_H
#define ROUTEWISE_PARCEL_TREES_H
#include "Records.h"
#include <iosfwd>

// The same insertion path starts both trees. Only the AVL index rebalances.
class ParcelTree {
    struct Node {
        Parcel* parcel;
        Node *left, *right;
        int height;
    };
    Node* root = nullptr;
    bool balanced;
    static int heightOf(const Node* node);
    static void update(Node* node);
    static Node* rotateRight(Node* node);
    static Node* rotateLeft(Node* node);
    Node* insertNode(Node* node, Parcel* parcel);
    static void inOrder(const Node* node, std::ostream& out);
    static void clear(Node* node);
public:
    explicit ParcelTree(bool useAVL);
    ~ParcelTree();
    ParcelTree(const ParcelTree&) = delete;
    ParcelTree& operator=(const ParcelTree&) = delete;
    void insert(Parcel* parcel);
    const Parcel* find(int id) const;
    int height() const;
    void printInOrder(std::ostream& out) const;
};
#endif
