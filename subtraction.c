/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"
#include<stdlib.h>

int negative_subtraction = 0;
int compare_numbers(Dlist *head1,Dlist *head2)
{
	Dlist *temp1=head1;
	Dlist *temp2=head2;
	int len1=0,len2=0;
	while(temp1!=NULL)
	{
		len1++;
		temp1=temp1->next;
	}
	while(temp2!=NULL)
	{
		len2++;
		temp2=temp2->next;
	}
	if(len1>len2)
		return 1;
	if(len1<len2)
		return -1;
	temp1=head1;
	temp2=head2;
	while(temp1!=NULL && temp2!=NULL)
	{
		if(temp1->data>temp2->data)
			return 1;
		if(temp1->data<temp2->data)
			return -1;
		temp1=temp1->next;
		temp2=temp2->next;
	}
	return 0;
}

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR)
{
	if(head1==NULL || head2==NULL || tail1==NULL || tail2==NULL || headR==NULL)
	{
		return FAILURE;
	}
	Dlist *temp1;
	Dlist *temp2;
	int borrow=0;
	int diff;
	*headR=NULL;
	negative_subtraction=0;
	/*comparision between numbers*/ 
	int cmp=compare_numbers(*head1,*head2);
	if(cmp<0)
	{
		/*first number is smaller number*/
		temp1=*tail2;
		temp2=*tail1;
		negative_subtraction=1;
	}
	else
	{
		temp1=*tail1;
		temp2=*tail2;
	}
	while(temp1!=NULL || temp2!=NULL)
	{
		int digit1 =0;
		int digit2 = 0;
		if(temp1!=NULL)
		{
			digit1=temp1->data;
		}
		if(temp2!=NULL)
		{
			digit2=temp2->data;
		}
		diff=digit1-digit2-borrow;
		if(diff<0)
		{
			diff=diff+10;
			borrow=1;
		}
		else 
		{
			borrow=0;
		}
		Dlist *new=malloc(sizeof(Dlist));
		if(new==NULL)
		{
			return FAILURE;
		}
		new->data=diff;
		new->prev=NULL;
		new->next=*headR;
		if(*headR!=NULL)
		{
			(*headR)->prev=new;
		}
		*headR=new;
		if(temp1!=NULL)
		{
			temp1=temp1->prev;
		}
		if(temp2!=NULL)
		{
			temp2=temp2->prev;
		}
	}
	while(*headR!=NULL && (*headR)->data==0 && (*headR)->next!=NULL)
	{
		Dlist *temp=*headR;
		*headR=temp->next;
		(*headR)->prev=NULL;
		free(temp);
	}
	if(((*headR)->data == 0 && (*headR)->next==NULL))
		{
			negative_subtraction=0;
		}
	return SUCCESS;
}
