#include "linkedlist.h"

/* -------------------- Destructor -------------------- */
LinkedList::~LinkedList() {
    Node* curr = head;
    while (curr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

/* -------------------- Insert Helpers -------------------- */
void LinkedList::InsertFirst(Node* node) {
    head = tail = node;
}

void LinkedList::InsertAtBeginning(Node* node) {
    node->next = head;
    head->prev = node;
    head = node;
}

void LinkedList::InsertAtEnd(Node* node) {
    node->prev = tail;
    tail->next = node;
    tail = node;
}

void LinkedList::InsertAfter(Node* node, Node* target) {
    node->prev = target;
    node->next = target->next;
    if (target->next)
        target->next->prev = node;
    else
        tail = node;
    target->next = node;
}

void LinkedList::InsertBefore(Node* node, Node* target) {
    node->next = target;
    node->prev = target->prev;
    if (target->prev)
        target->prev->next = node;
    else
        head = node;
    target->prev = node;
}

/* -------------------- High-Level Insert -------------------- */
void LinkedList::Insert(DATA data, int mode, Node* target) {
    Node* node = new Node(data);
    if (!node) return;

    if (count == 0) mode = 0;

    switch (mode) {
        case 0: InsertFirst(node); break;
        case 1: InsertAtBeginning(node); break;
        case 2: InsertAtEnd(node); break;
        case 3: InsertAfter(node, target); break;
        case 4: InsertBefore(node, target); break;
        default: delete node; return;
    }
    ++count;
}

/* -------------------- Search -------------------- */
Node* LinkedList::Search(DATA data, int mode) const {
    Node* curr = (mode == 1) ? tail : head;
    while (curr) {
        if (curr->data == data) return curr;
        curr = (mode == 1) ? curr->prev : curr->next;
    }
    return nullptr;
}

/* -------------------- Delete -------------------- */
void LinkedList::DeleteNode(Node* node) {
    if (!node) return;

    if (node == head && node == tail) {
        head = tail = nullptr;
    } else if (node == head) {
        head = head->next;
        head->prev = nullptr;
    } else if (node == tail) {
        tail = tail->prev;
        tail->next = nullptr;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    delete node;
    --count;
}

void LinkedList::Delete(DATA data) {
    Node* node = Search(data, 0);
    if (node) DeleteNode(node);
}

/* -------------------- Utility -------------------- */
void LinkedList::Print() const {
    Node* curr = head;
    std::cout << "[ ";
    while (curr) {
        std::cout << curr->data << " ";
        curr = curr->next;
    }
    std::cout << "]\n";
}
