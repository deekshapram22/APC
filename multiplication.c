/*******************************************************************************************************************************************************************
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/

#include "apc.h"
#include <stdlib.h>

/* Create a new node */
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

/* Insert a node at the end */
static int append(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = new_node(data);

    if (new == NULL)
        return FAILURE;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        new->prev = *tail;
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

/* Free the complete list */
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

/* Remove leading zeros */
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL && (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

/* Add two linked lists */
static int add_lists(Dlist *h1, Dlist *t1,
                     Dlist *h2, Dlist *t2,
                     Dlist **hr, Dlist **tr)
{
    int carry = 0;

    *hr = NULL;
    *tr = NULL;

    while (t1 != NULL || t2 != NULL || carry)
    {
        int sum = carry;

        if (t1 != NULL)
        {
            sum += t1->data;
            t1 = t1->prev;
        }

        if (t2 != NULL)
        {
            sum += t2->data;
            t2 = t2->prev;
        }

        if (prepend(hr, tr, sum % 10) == FAILURE)
        {
            clear_list(hr, tr);
            return FAILURE;
        }

        carry = sum / 10;
    }

    if (*hr == NULL)
    {
        if (append(hr, tr, 0) == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR)
{
    Dlist *resultH = NULL, *resultT = NULL;
    Dlist *temp2 = *tail2;

    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    /* Initial result is zero. */
    if (append(&resultH, &resultT, 0) == FAILURE)
        return FAILURE;

    int shift = 0;

    while (temp2 != NULL)
    {
        Dlist *partH = NULL, *partT = NULL;
        Dlist *temp1 = *tail1;
        int carry = 0;

        /* Multiply each digit of operand 1. */
        while (temp1 != NULL)
        {
            int product = temp1->data * temp2->data + carry;

            if (prepend(&partH, &partT, product % 10)
                == FAILURE)
            {
                clear_list(&partH, &partT);
                clear_list(&resultH, &resultT);
                return FAILURE;
            }

            carry = product / 10;
            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            if (prepend(&partH, &partT, carry) == FAILURE)
            {
                clear_list(&partH, &partT);
                clear_list(&resultH, &resultT);
                return FAILURE;
            }
        }

        /* Add zeros for the current place value. */
        for (int i = 0; i < shift; i++)
        {
            if (append(&partH, &partT, 0) == FAILURE)
            {
                clear_list(&partH, &partT);
                clear_list(&resultH, &resultT);
                return FAILURE;
            }
        }

        /* Add partial product to the accumulated result. */
        Dlist *sumH = NULL, *sumT = NULL;

        if (add_lists(resultH, resultT, partH, partT,
                      &sumH, &sumT) == FAILURE)
        {
            clear_list(&partH, &partT);
            clear_list(&resultH, &resultT);
            clear_list(&sumH, &sumT);
            return FAILURE;
        }

        clear_list(&partH, &partT);
        clear_list(&resultH, &resultT);

        resultH = sumH;
        resultT = sumT;

        temp2 = temp2->prev;
        shift++;
    }

    remove_zeros(&resultH, &resultT);
    *headR = resultH;

    return SUCCESS;
}
