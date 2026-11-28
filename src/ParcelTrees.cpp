#include "ParcelTrees.h"
#include <ostream>

using namespace std;

ParcelTree::ParcelTree(bool useAVL) : balanced(useAVL) {}
ParcelTree::~ParcelTree() { clear(root); }
void ParcelTree::clear(Node* node) {
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

int ParcelTree::heightOf(const Node* node) { return node ? node->height : 0; }
int ParcelTree::height() const { return heightOf(root); }

void ParcelTree::update(Node* node) {
    int left = heightOf(node->left), right = heightOf(node->right);
    node->height = 1 + (left > right ? left : right);
}

ParcelTree::Node* ParcelTree::rotateRight(Node* node) {
    Node* pivot = node->left;
    node->left = pivot->right;
    pivot->right = node;
    update(node);
    update(pivot);
    return pivot;
}

ParcelTree::Node* ParcelTree::rotateLeft(Node* node) {
    Node* pivot = node->right;
    node->right = pivot->left;
    pivot->left = node;
    update(node);
    update(pivot);
    return pivot;
}

ParcelTree::Node* ParcelTree::insertNode(Node* node, Parcel* parcel) {
    if (!node) return new Node{parcel, nullptr, nullptr, 1};
    if (parcel->id < node->parcel->id) node->left = insertNode(node->left, parcel);
    else if (parcel->id > node->parcel->id) node->right = insertNode(node->right, parcel);
    else return node;
    update(node);
    if (!balanced) return node;
    int difference = heightOf(node->left) - heightOf(node->right);
    if (difference > 1) {
        if (parcel->id > node->left->parcel->id) node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (difference < -1) {
        if (parcel->id < node->right->parcel->id) node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

void ParcelTree::insert(Parcel* parcel) { root = insertNode(root, parcel); }

const Parcel* ParcelTree::find(int id) const {
    const Node* node = root;
    while (node && node->parcel->id != id)
        node = id < node->parcel->id ? node->left : node->right;
    return node ? node->parcel : nullptr;
}

void ParcelTree::inOrder(const Node* node, ostream& out) {
    if (!node) return;
    inOrder(node->left, out);
    out << ' ' << node->parcel->id;
    inOrder(node->right, out);
}
void ParcelTree::printInOrder(ostream& out) const { inOrder(root, out); }

