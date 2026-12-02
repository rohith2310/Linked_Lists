#include<stdio.h>
#include<stdlib.h>

struct Node{
	int data;
	struct Node *next;
};

struct Node *insert_at_begining(struct Node *head)
{
	struct Node *newnode = malloc(sizeof(struct Node));
	if(newnode == NULL)
	{
		printf("Memory allocation failed!");
		return head;
	}
	printf("Enter newnode data:");
	scanf("%d",&newnode->data);
	if(head == NULL)
	{
		head = newnode;
		head->next = NULL;
	}
	else
	{
		newnode->next=head;
		head = newnode;
	}
	return head;
}

struct Node *insert_at_end(struct Node *head)
{
	struct Node *newnode = malloc(sizeof(struct Node));
	if(newnode == NULL)
	{
		printf("memory allocation failed!");
		return head;
	}

	printf("Enter newnode data:");
	scanf("%d",&newnode->data);
	newnode->next=NULL;

	if(head == NULL)
	{
		head = newnode;
	}
	else
	{
		while(head!=NULL)
		{
			head = head->next;
		}
		head->next = newnode;
	}
	return head;
}
int main()
{
	int choice;
	struct Node *head=NULL;
	while(1)
	{
		printf("1.insert node at end\n");
		printf("2.insert node at beginning\n");
		printf("3.exit from menu\n");
		scanf("%d",&choice);
		switch(choice)
		{
			case 1:
				head=insert_at_end(head);
				break;
			case 2:
				head=insert_at_begining(head);
				break;
			case 3:
				exit(0);
				
		}
	}
}
