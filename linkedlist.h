#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stddef.h>  // For NULL

/* ==========================================================
 *                          Data Types
 * ========================================================== */

/**
 * @brief User-defined data type for list elements.
 *
 * Modify this typedef if you want to store complex structures
 * instead of integers.
 */
typedef int DATA;

/**
 * @brief Represents a single node in a doubly linked list.
 */
typedef struct node
{
    DATA data;           /**< Data stored in the node */
    struct node* prev;   /**< Pointer to the previous node */
    struct node* next;   /**< Pointer to the next node */
} NODE;

/**
 * @brief Represents a doubly linked list.
 */
typedef struct
{
    NODE* head;  /**< Pointer to the first node */
    NODE* tail;  /**< Pointer to the last node */
    int count;   /**< Number of nodes in the list */
} LINKED_LIST;

/* ==========================================================
 *                        Constructors
 * ========================================================== */

/**
 * @brief Creates and returns a new empty linked list.
 *
 * @return Pointer to a newly allocated LINKED_LIST, or NULL
 *         if allocation fails.
 */
LINKED_LIST* CreateLinkedList(void);

/**
 * @brief Creates and returns a new node with the specified data.
 *
 * @param data Data to store in the node.
 * @return Pointer to the newly allocated NODE, or NULL if
 *         allocation fails.
 */
NODE* CreateNode(DATA data);

/* ==========================================================
 *                           Insert
 * ========================================================== */

/**
 * @brief Inserts a new node with given data into the list.
 *
 * @param list Pointer to the list.
 * @param data Data to store in the node.
 * @param MODE Determines insertion mode:
 *             0 -> Insert as first node (used automatically if list empty)
 *             1 -> Insert at beginning
 *             2 -> Insert at end
 *             3 -> Insert after target_node
 *             4 -> Insert before target_node
 * @param target_node Used in modes 3 and 4 as the reference node;
 *                    ignored otherwise.
 */
void Insert(LINKED_LIST* list, DATA data, int MODE, NODE* target_node);

/* ==========================================================
 *                           Search
 * ========================================================== */

/**
 * @brief Searches for a node containing a given value.
 *
 * @param list Pointer to the list.
 * @param data Data to search for.
 * @param MODE Search direction: 0 = from head, 1 = from tail.
 * @return Pointer to the found node, or NULL if not found.
 */
NODE* Search(LINKED_LIST* list, DATA data, int MODE);

/* ==========================================================
 *                           Delete
 * ========================================================== */

/**
 * @brief Unlinks and frees a specific node.
 *
 * @param list Pointer to the list.
 * @param node Node to delete.
 */
void DeleteNode(LINKED_LIST* list, NODE* node);

/**
 * @brief Deletes the first node containing the specified data.
 *
 * @param list Pointer to the list.
 * @param data Data to delete.
 */
void Delete(LINKED_LIST* list, DATA data);

/**
 * @brief Frees all nodes and the list itself.
 *
 * @param list Pointer to the list to delete.
 */
void DeleteList(LINKED_LIST* list);

/* ==========================================================
 *                          Utility
 * ========================================================== */

/**
 * @brief Prints all elements from head to tail.
 *
 * @param list Pointer to the list.
 */
void PrintList(LINKED_LIST* list);

#endif /* LINKEDLIST_H */
