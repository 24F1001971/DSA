#include <stdio.h>
#include <stdlib.h>
#include "linkedlist.h"

/* ==========================================================
 *                        Constructors
 * ========================================================== */

/**
 * @brief Creates and returns a new empty linked list.
 *
 * @return Pointer to a newly allocated LINKED_LIST, or NULL
 *         if allocation fails.
 */
LINKED_LIST* CreateLinkedList(void)
{
    LINKED_LIST* list = (LINKED_LIST*)malloc(sizeof(LINKED_LIST));
    if (list != NULL)
    {
        list->head = NULL;
        list->tail = NULL;
        list->count = 0;
    }
    return list;
}

/**
 * @brief Creates and returns a new node with the given data.
 *
 * @param data Data to store in the node.
 * @return Pointer to the newly allocated NODE, or NULL if
 *         allocation fails.
 */
NODE* CreateNode(DATA data)
{
    NODE* node = (NODE*)malloc(sizeof(NODE));
    if (node != NULL)
    {
        node->data = data;
        node->prev = NULL;
        node->next = NULL;
    }
    return node;
}

/* ==========================================================
 *                        Insert Helpers
 * ========================================================== */

/**
 * @brief Inserts the first node into an empty list.
 *
 * @param list Pointer to the list.
 * @param node Node to insert.
 */
void InsertFirstNode(LINKED_LIST* list, NODE* node)
{
    list->head = node;
    list->tail = node;
}

/**
 * @brief Inserts a node at the beginning of the list.
 *
 * @param list Pointer to the list.
 * @param new_node Node to insert.
 */
void InsertNodeAtBeginning(LINKED_LIST* list, NODE* new_node)
{
    NODE* head = list->head;
    new_node->next = head;
    head->prev = new_node;
    list->head = new_node;
}

/**
 * @brief Inserts a node at the end of the list.
 *
 * @param list Pointer to the list.
 * @param new_node Node to insert.
 */
void InsertNodeAtEnd(LINKED_LIST* list, NODE* new_node)
{
    NODE* tail = list->tail;
    new_node->prev = tail;
    tail->next = new_node;
    list->tail = new_node;
}

/**
 * @brief Inserts a node immediately after a target node.
 *
 * Updates the tail if inserted at the end.
 *
 * @param list Pointer to the list.
 * @param new_node Node to insert.
 * @param target_node Node after which to insert.
 */
void InsertNodeAfterNode(LINKED_LIST* list, NODE* new_node, NODE* target_node)
{
    if (!target_node)
        return;

    NODE* next = target_node->next;
    new_node->prev = target_node;
    new_node->next = next;
    target_node->next = new_node;

    if (next)
        next->prev = new_node;
    else
        list->tail = new_node;
}

/**
 * @brief Inserts a node immediately before a target node.
 *
 * Updates the head if inserted at the beginning.
 *
 * @param list Pointer to the list.
 * @param new_node Node to insert.
 * @param target_node Node before which to insert.
 */
void InsertNodeBeforeNode(LINKED_LIST* list, NODE* new_node, NODE* target_node)
{
    if (!target_node)
        return;

    NODE* prev = target_node->prev;
    new_node->next = target_node;
    new_node->prev = prev;
    target_node->prev = new_node;

    if (prev)
        prev->next = new_node;
    else
        list->head = new_node;
}

/* ==========================================================
 *                        High-Level Insert
 * ========================================================== */

/**
 * @brief Inserts a new node with given data at a specified position or relation.
 *
 * @param list Pointer to the list.
 * @param data Data to store in the node.
 * @param MODE Determines insertion mode:
 *             0 -> first node (auto if list empty)
 *             1 -> at beginning
 *             2 -> at end
 *             3 -> after target_node
 *             4 -> before target_node
 * @param target_node Reference node for modes 3 and 4; ignored otherwise.
 */
void Insert(LINKED_LIST* list, DATA data, int MODE, NODE* target_node)
{
    NODE* new_node = CreateNode(data);
    if (!new_node)
        return;

    if (list->count == 0)
        MODE = 0;

    switch (MODE)
    {
        case 0: InsertFirstNode(list, new_node); break;
        case 1: InsertNodeAtBeginning(list, new_node); break;
        case 2: InsertNodeAtEnd(list, new_node); break;
        case 3: InsertNodeAfterNode(list, new_node, target_node); break;
        case 4: InsertNodeBeforeNode(list, new_node, target_node); break;
        default: free(new_node); return;
    }

    list->count++;
}

/* ==========================================================
 *                        Search
 * ========================================================== */

/**
 * @brief Searches for a node containing a given value starting from the head.
 *
 * @param list Pointer to the list.
 * @param data Data to search for.
 * @return Pointer to the found node, or NULL if not found.
 */
NODE* SearchFromBeginning(LINKED_LIST* list, DATA data)
{
    NODE* temp = list->head;
    while (temp)
    {
        if (temp->data == data)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

/**
 * @brief Searches for a node containing a given value starting from the tail.
 *
 * @param list Pointer to the list.
 * @param data Data to search for.
 * @return Pointer to the found node, or NULL if not found.
 */
NODE* SearchFromEnd(LINKED_LIST* list, DATA data)
{
    NODE* temp = list->tail;
    while (temp)
    {
        if (temp->data == data)
            return temp;
        temp = temp->prev;
    }
    return NULL;
}

/**
 * @brief General-purpose search wrapper.
 *
 * @param list Pointer to the list.
 * @param data Data to search for.
 * @param MODE Search direction: 0 = from head, 1 = from tail.
 * @return Pointer to the found node, or NULL if not found.
 */
NODE* Search(LINKED_LIST* list, DATA data, int MODE)
{
    return (MODE == 1) ? SearchFromEnd(list, data) : SearchFromBeginning(list, data);
}

/* ==========================================================
 *                        Delete
 * ========================================================== */

/**
 * @brief Unlinks and frees a specific node.
 *
 * @param list Pointer to the list.
 * @param node Node to delete.
 */
void DeleteNode(LINKED_LIST* list, NODE* node)
{
    if (!node || !list)
        return;

    if (list->head == node && list->tail == node)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else if (list->head == node)
    {
        list->head = node->next;
        if (list->head)
            list->head->prev = NULL;
    }
    else if (list->tail == node)
    {
        list->tail = node->prev;
        if (list->tail)
            list->tail->next = NULL;
    }
    else
    {
        NODE* prev = node->prev;
        NODE* next = node->next;
        prev->next = next;
        next->prev = prev;
    }

    free(node);
    list->count--;
}

/**
 * @brief Deletes the first node containing the specified data.
 *
 * @param list Pointer to the list.
 * @param data Data to delete.
 */
void Delete(LINKED_LIST* list, DATA data)
{
    NODE* node_to_delete = Search(list, data, 0);
    if (node_to_delete)
        DeleteNode(list, node_to_delete);
}

/**
 * @brief Frees all nodes and the list itself.
 *
 * @param list Pointer to the list to delete.
 */
void DeleteList(LINKED_LIST* list)
{
    NODE* temp = list->head;
    while (temp)
    {
        NODE* next = temp->next;
        free(temp);
        temp = next;
    }
    free(list);
}

/* ==========================================================
 *                        Utility
 * ========================================================== */

/**
 * @brief Prints all elements from head to tail.
 *
 * @param list Pointer to the list.
 */
void PrintList(LINKED_LIST* list)
{
    NODE* temp = list->head;
    printf("[ ");
    while (temp)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("]\n");
}
