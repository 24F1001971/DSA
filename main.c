#include <stdio.h>
#include <stdlib.h>

typedef int DATA; // Use typedef struct {...} DATA for more complex use cases

typedef struct node
{
    DATA data;
    struct node* prev;
    struct node* next;
} NODE;

typedef struct
{
    NODE* head;
    NODE* tail;
} LINKED_LIST;

NODE* CreateNode(DATA data)
{
    NODE* node = (NODE*)malloc(sizeof(NODE));
    if(node != NULL)
    {
        node->data = data;
    }
    return node;
}

void InsertFirstNode(LINKED_LIST* list, NODE* node)
{
    list->head = node;
    list->tail = node;
    node->prev = NULL;
    node->next = NULL;
}

void InsertNodeAtBeginning(LINKED_LIST* list, NODE* new_node)
{
    NODE* head = list->head;
    if (head == NULL)
    {
        InsertFirstNode(list, new_node);
    }
    else
    {
        head->prev = new_node;
        new_node->next = head;
        new_node->prev = NULL;
        list->head = new_node;
    }
}

void InsertNodeAtEnd(LINKED_LIST* list, NODE* new_node)
{
    NODE* tail = list->tail;
    if (tail == NULL)
    {
        InsertFirstNode(list, new_node);
    }
    else
    {
        tail->next = new_node;
        new_node->prev = tail;
        new_node->next = NULL;
        list->tail = new_node;
    }
}

void InsertNodeAfterNode(LINKED_LIST* list, NODE* new_node, NODE* target_node)
{
    NODE* next = target_node->next;
    target_node->next = new_node;
    new_node->prev = target_node;
    new_node->next = next;

    if (list->tail == target_node)
    {
        list->tail = new_node;
    }
}

void InsertNodeBeforeNode(LINKED_LIST* list, NODE* new_node, NODE* target_node)
{
    NODE* prev = target_node->prev;
    target_node->prev = new_node;
    new_node->next = target_node;
    new_node->prev = prev;

    if (list->head == target_node)
    {
        list->head = new_node;
    }
}

void Insert(LINKED_LIST* list, DATA data, int MODE, NODE* target_node)
{
    NODE* new_node = CreateNode(data);
    if (new_node != NULL)
    {
        switch(MODE)
        {
            case 0: InsertNodeAtBeginning(list, new_node); break;
            case 1: InsertNodeAtEnd(list, new_node); break;
            case 2: InsertNodeAfterNode(list, new_node, target_node); break;
            case 3: InsertNodeBeforeNode(list, new_node, target_node); break;
        }
    }
}

NODE* Search(LINKED_LIST* list, DATA data);

void DeleteNode(LINKED_LIST* list, NODE* node)
{
    NODE* head = list->head;
    NODE* tail = list->tail;

    if (head == node && tail == node)
    {
        list->head = NULL;
        list->tail = NULL;
    }
    else if (head == node)
    {
        list->head->next = node->next;
    }
    else if (tail == node)
    {
        list->tail->prev = node->prev;
    }
    else
    {
        prev = node->prev;
        next = node->next;
        prev->next = next;
        next->prev = prev;
    }

    free(node);
}

void Delete(LINKED_LIST* list, DATA* data)
{
    NODE* node_to_delete = Search(list, data)
    if (node_to_delete != NULL)
    {
        DeleteNode(list, node_to_delete);
    }
};

int main()
{
    LINKED_LIST* list = (LINKED_LIST*)malloc(sizeof(LINKED_LIST));
    printf("Hello world!\n");
    return 0;
}

