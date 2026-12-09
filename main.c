
#include "apc.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 4096

static int append_digit(Dlist **head, Dlist **tail, int digit)
{
    Dlist *node = malloc(sizeof(Dlist));

    if (node == NULL)
        return FAILURE;

    node->data = digit;
    node->prev = *tail;
    node->next = NULL;

    if (*tail != NULL)
        (*tail)->next = node;
    else
        *head = node;

    *tail = node;

    return SUCCESS;
}

static void free_list(Dlist **head)
{
    while (*head != NULL)
    {
        Dlist *next = (*head)->next;
        free(*head);
        *head = next;
    }
}

/* Read a signed number and store only its digits. */
static int read_number(char **p, Dlist **head,
                       Dlist **tail, int *sign)
{
    int digits = 0;

    while (isspace((unsigned char)**p))
        (*p)++;

    *sign = 1;

    if (**p == '+' || **p == '-')
    {
        if (**p == '-')
            *sign = -1;

        (*p)++;
    }

    while (isdigit((unsigned char)**p))
    {
        if (append_digit(head, tail, **p - '0') == FAILURE)
            return FAILURE;

        (*p)++;
        digits++;
    }

    return digits > 0 ? SUCCESS : FAILURE;
}

static void print_number(Dlist *head, int sign)
{
    while (head != NULL && head->data == 0 && head->next != NULL)
        head = head->next;

    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    if (sign == -1 && !(head->data == 0 && head->next == NULL))
        printf("-");

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

int main()
{
    char expression[INPUT_SIZE];

    while (1)
    {
        Dlist *head1 = NULL, *tail1 = NULL;
        Dlist *head2 = NULL, *tail2 = NULL;
        Dlist *headR = NULL;

        char *p;
        char operator;

        int sign1, sign2;
        int result_sign = 1;
        int effective_sign2;
        int cmp;
        int valid = 1;
        int status = FAILURE;

        printf("Enter an expression: ");

        if (fgets(expression, sizeof(expression), stdin) == NULL)
            break;

        p = expression;

        /* Read first operand. */
        if (read_number(&p, &head1, &tail1, &sign1) == FAILURE)
            valid = 0;

        while (isspace((unsigned char)*p))
            p++;

        /* Read operator. */
        if (valid)
        {
            operator = *p++;

            if (operator != '+' && operator != '-' &&
                operator != '*' && operator != 'x' &&
                operator != 'X' && operator != '/')
                valid = 0;
        }

        /* Read second operand. */
        if (valid)
        {
            if (read_number(&p, &head2, &tail2, &sign2) == FAILURE)
                valid = 0;
        }

        while (isspace((unsigned char)*p))
            p++;

        if (*p != '\0')
            valid = 0;

        if (!valid)
        {
            printf("Invalid expression.\n");
        }
        else
        {
            effective_sign2 = sign2;

            if (operator == '-')
                effective_sign2 = -sign2;

            switch (operator)
            {
                case '+':
                case '-':

                    cmp = compare_numbers(head1, head2);

                    if (sign1 == effective_sign2)
                    {
                        status = addition(&head1, &tail1,
                                          &head2, &tail2, &headR);

                        result_sign = sign1;
                    }
                    else
                    {
                        status = subtraction(&head1, &tail1,
                                             &head2, &tail2, &headR);

                        if (cmp == 0)
                            result_sign = 1;
                        else if (cmp > 0)
                            result_sign = sign1;
                        else
                            result_sign = effective_sign2;
                    }

                    break;

                case '*':
                case 'x':
                case 'X':

                    status = multiplication(&head1, &tail1,
                                            &head2, &tail2, &headR);

                    result_sign = sign1 * sign2;
                    break;

                case '/':\

                    status = division(&head1, &tail1,
                                      &head2, &tail2, &headR);

                    result_sign = sign1 * sign2;
                    break;
            }

            if (status == SUCCESS)
            {
                printf("Result: ");
                print_number(headR, result_sign);
            }
            else
            {
                if (operator == '/')
                    printf("Division failed. Check divisor.\n");
                else
                    printf("Operation failed.\n");
            }
        }

        /* Free all allocated nodes. */
        free_list(&head1);
        free_list(&head2);
        free_list(&headR);

        printf("\n");
    }

    return 0;
}
