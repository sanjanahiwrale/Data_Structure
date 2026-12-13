#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} NODE, *PNODE, **PPNODE;

void InsertFirst(PPNODE first, int iNo)
{
    PNODE newn = NULL;

    newn = (PNODE)malloc(sizeof(NODE));
    if (newn == NULL)
    {
        return;
    }

    newn->data = iNo;
    newn->next = NULL;

    if (*first == NULL)
    {
        *first = newn;
    }
    else
    {
        newn->next = *first;
        *first = newn;
    }
}

void InsertLast(PPNODE first, int iNo)
{
    PNODE newn = NULL;
    PNODE temp = NULL;

    newn = (PNODE)malloc(sizeof(NODE));
    if (newn == NULL)
    {
        return;
    }

    newn->data = iNo;
    newn->next = NULL;

    if (*first == NULL)
    {
        *first = newn;
    }
    else
    {
        temp = *first;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newn;
    }
}

void DeleteFirst(PPNODE first)
{
    PNODE temp = NULL;
    if (*first == NULL) return;
    temp = *first;
    *first = (*first)->next;
    free(temp);
}

void DeleteLast(PPNODE first)
{
    PNODE temp = NULL;
    if (*first == NULL) return;

    if ((*first)->next == NULL)
    {
        free(*first);
        *first = NULL;
        return;
    }

    temp = *first;
    while (temp->next->next != NULL)
    {
        temp = temp->next;
    }

    free(temp->next);
    temp->next = NULL;
}

void Display(PNODE first)
{
    printf("Elements of Linked list are : \n");

    while (first != NULL)
    {
        printf("|%d|->", first->data);
        first = first->next;
    }

    printf("NULL\n");
}

int Count(PNODE first)
{
    int iCount = 0;

    while (first != NULL)
    {
        iCount++;
        first = first->next;
    }

    return iCount;
}

void InsertAtPos(PPNODE first, int iNo, int iPos)
{
    int iSize = Count(*first), i = 0;
    PNODE temp = NULL;
    PNODE newn = NULL;

    if (iPos < 1 || iPos > iSize + 1)
    {
        printf("Invalid Position\\n");
        return;
    }

    if (iPos == 1)
    {
        InsertFirst(first, iNo);
        return;
    }

    if (iPos == iSize + 1)
    {
        InsertLast(first, iNo);
        return;
    }

    newn = (PNODE)malloc(sizeof(NODE));
    if (newn == NULL) return;

    newn->data = iNo;
    temp = *first;

    for (i = 1; i < iPos - 1; i++)
    {
        temp = temp->next;
    }

    newn->next = temp->next;
    temp->next = newn;
}

void DeleteAtPos(PPNODE first, int iPos)
{
    int iSize = Count(*first), i = 0;
    PNODE temp = NULL;
    PNODE target = NULL;

    if (iPos < 1 || iPos > iSize)
    {
        printf("Invalid Position\\n");
        return;
    }

    if (iPos == 1)
    {
        DeleteFirst(first);
        return;
    }

    if (iPos == iSize)
    {
        DeleteLast(first);
        return;
    }

    temp = *first;
    for (i = 1; i < iPos - 1; i++)
    {
        temp = temp->next;
    }

    target = temp->next;
    temp->next = target->next;
    free(target);
}

int main()
{
    PNODE head = NULL;
    int iRet = 0;

    InsertFirst(&head, 51);
    InsertFirst(&head, 21);
    InsertFirst(&head, 11);

    Display(head);

    iRet = Count(head);
    printf("Number of Nodes are : %d\n", iRet);

    InsertLast(&head, 101);
    InsertLast(&head, 111);

    Display(head);

    iRet = Count(head);
    printf("Number of Nodes are : %d\n", iRet);

    InsertAtPos(&head, 105, 5);

    Display(head);

    iRet = Count(head);
    printf("Number of Nodes are : %d\n", iRet);

    while (head != NULL)
    {
        DeleteFirst(&head);
    }

    return EXIT_SUCCESS;
}