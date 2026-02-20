#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

// AVL Tree Template - Fixed to use .getID() consistently
template <typename T>
class AVLTree {
private:
    struct Node {
        T data;
        int height;
        Node *left, *right;
        Node(T val) : data(val), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root;

    int getHeight(Node* n) { return n ? n->height : 0; }
    int getBalance(Node* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    Node* SR_Right(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
        return x;
    }

    Node* SR_Left(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
        return y;
    }

    Node* insert(Node* node, T data) {
        if (!node) return new Node(data);
        if (data.getID() < node->data.getID())
            node->left = insert(node->left, data);
        else if (data.getID() > node->data.getID())
            node->right = insert(node->right, data);
        else return node;

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && data.getID() < node->left->data.getID()) return SR_Right(node);
        if (balance < -1 && data.getID() > node->right->data.getID()) return SR_Left(node);
        if (balance > 1 && data.getID() > node->left->data.getID()) {
            node->left = SR_Left(node->left);
            return SR_Right(node);
        }
        if (balance < -1 && data.getID() < node->right->data.getID()) {
            node->right = SR_Right(node->right);
            return SR_Left(node);
        }
        return node;
    }

    Node* search(Node* node, int id) const {
        if (!node || node->data.getID() == id) return node;
        if (id < node->data.getID()) return search(node->left, id);
        return search(node->right, id);
    }

    void inOrder(Node* node) const {
        if (node) {
            inOrder(node->left);
            node->data.display();
            inOrder(node->right);
        }
    }

public:
    AVLTree() : root(nullptr) {}
    void insert(T data) { root = insert(root, data); }
    T* find(int id) {
        Node* res = search(root, id);
        return res ? &(res->data) : nullptr;
    }
    bool exists(int id) const { return search(root, id) != nullptr; }
    void displayAll() const { inOrder(root); }
};

struct OverdueRecord {
    int bookID;
    int daysOverdue;
};

class PriorityQueue {
private:
    std::vector<OverdueRecord> heap;
    void heapifyUp(int idx) {
        while (idx > 0) {
            int p = (idx - 1) / 2;
            if (heap[idx].daysOverdue > heap[p].daysOverdue) {
                std::swap(heap[idx], heap[p]);
                idx = p;
            } else break;
        }
    }
    void heapifyDown(int idx) {
        int largest = idx, l = 2 * idx + 1, r = 2 * idx + 2;
        if (l < (int)heap.size() && heap[l].daysOverdue > heap[largest].daysOverdue) largest = l;
        if (r < (int)heap.size() && heap[r].daysOverdue > heap[largest].daysOverdue) largest = r;
        if (largest != idx) {
            std::swap(heap[idx], heap[largest]);
            heapifyDown(largest);
        }
    }

public:
    void push(int id, int days) {
        heap.push_back({id, days});
        heapifyUp(heap.size() - 1);
    }
    OverdueRecord pop() {
        if (heap.empty()) throw std::runtime_error("Empty Queue");
        OverdueRecord res = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
        return res;
    }
    bool isEmpty() const { return heap.empty(); }
};

#endif