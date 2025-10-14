#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>

/**
 * @brief Type stored in the linked list.
 *        Change this typedef to store more complex types.
 */
using DATA = int;

/**
 * @brief Node of a doubly linked list.
 */
struct Node {
    DATA data;
    Node* prev = nullptr;
    Node* next = nullptr;

    Node(DATA d) : data(d) {}
};

/**
 * @brief Doubly linked list class.
 */
class LinkedList {
private:
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    LinkedList() = default;
    ~LinkedList();

    void Insert(DATA data, int mode = 2, Node* target = nullptr);
    Node* Search(DATA data, int mode = 0) const;
    void DeleteNode(Node* node);
    void Delete(DATA data);
    void Print() const;
    int Size() const { return count; }

private:
    void InsertFirst(Node* node);
    void InsertAtBeginning(Node* node);
    void InsertAtEnd(Node* node);
    void InsertAfter(Node* node, Node* target);
    void InsertBefore(Node* node, Node* target);
};

#endif

