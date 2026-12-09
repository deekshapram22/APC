/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include<stdlib.h>
static Dlist *new_node(int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return NULL;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    return new;
}

static int append(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = new_node(data);

    if (new == NULL)
        return FAILURE;

    if (*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

static int prepend(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = new_node(data);

    if (new == NULL)
        return FAILURE;

    if (*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

static void clear_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while (temp != NULL)
    {
        Dlist *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;
}

static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL && (*head)->data == 0 &&
           *head != *tail)
    {
        Dlist *temp = *head;
        *head = temp->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

static int compare(Dlist *h1, Dlist *h2)
{
    int n1 = 0, n2 = 0;
    Dlist *p;

    for (p = h1; p != NULL; p = p->next)
        n1++;

    for (p = h2; p != NULL; p = p->next)
        n2++;

    if (n1 > n2)
        return 1;

    if (n1 < n2)
        return -1;

    while (h1 != NULL && h2 != NULL)
    {
        if (h1->data > h2->data)
            return 1;

        if (h1->data < h2->data)
            return -1;

        h1 = h1->next;
        h2 = h2->next;
    }

    return 0;
}
static int subtract_lists(Dlist *t1, Dlist *t2,
                          Dlist **hr, Dlist **tr)
{
    int borrow = 0;

    while (t1 != NULL)
    {
        int digit = t1->data - borrow;

        if (t2 != NULL)
        {
            digit -= t2->data;
            t2 = t2->prev;
        }

        if (digit < 0)
        {
            digit += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (prepend(hr, tr, digit) == FAILURE)
            return FAILURE;

        t1 = t1->prev;
    }

    remove_zeros(hr, tr);
    return SUCCESS;
}

int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR)
{
    Dlist *remH = NULL, *remT = NULL;
    Dlist *quotH = NULL, *quotT = NULL;
    Dlist *digit;
    int count;

    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    /* Check whether divisor is zero */
    Dlist *check = *head2;
    while (check != NULL)
    {
        if (check->data != 0)
            break;

        check = check->next;
    }
    if (check == NULL)
        return FAILURE;

    if (append(&remH, &remT, 0) == FAILURE)
        return FAILURE;

    digit = *head1;

    while (digit != NULL)
    {
        /* remainder = remainder * 10 + next digit */
        if (remH->data == 0 && remH == remT)
        {
            remH->data = digit->data;
        }
        else if (append(&remH, &remT, digit->data) == FAILURE)
        {
            clear_list(&remH, &remT);
            clear_list(&quotH, &quotT);
            return FAILURE;
        }

        remove_zeros(&remH, &remT);

        count = 0;

        /* Subtract divisor until remainder < divisor. */
        while (compare(remH, *head2) >= 0)
        {
            Dlist *newH = NULL, *newT = NULL;

            if (subtract_lists(remT, *tail2,
                               &newH, &newT) == FAILURE)
            {
                clear_list(&remH, &remT);
                clear_list(&quotH, &quotT);
                clear_list(&newH, &newT);
                return FAILURE;
            }

            clear_list(&remH, &remT);

            remH = newH;
            remT = newT;
            count++;
        }

        if (append(&quotH, &quotT, count) == FAILURE)
        {
            clear_list(&remH, &remT);
            clear_list(&quotH, &quotT);
            return FAILURE;
        }

        digit = digit->next;
    }

    remove_zeros(&quotH, &quotT);

    clear_list(&remH, &remT);

    *headR = quotH;
    return SUCCESS;
}
