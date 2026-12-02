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

struct Node *insert_node_at_particular_position(struct Node *head,int pos)
{
	if(pos <= 0)
	{
		printf("invalid position");
		return head;
	}
	struct Node *newnode = malloc(sizeof(struct Node));
	if(newnode == NULL)
	{
		printf("Memory allocation for newnode is failed!");
		return head;
	}
	printf("Enter newnode data");
	scanf("%d",&newnode->data);
	if(pos == 1)
	{
		newnode->next=head;
		head=newnode;
	}
	else
	{
		struct Node *temp=head;
		for(int i=1;i<pos-1 && temp!=NULL ;i++)
		{
			temp = temp->next;
		}
		if(temp == NULL)
		{
			printf("invalid position");
			free(newnode);
			return head;
		}
		newnode->next=temp->next;
		temp->next=newnode;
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
	else if(head->next==NULL)
	{
		head->next=newnode;
	}
	else if(head->next!=NULL)
	{
	struct Node *temp = head;
	while(temp!=NULL)
	{
		if(temp->next==NULL)
		{
			temp->next=newnode;
			break;
		}
		temp=temp->next;
	}
	}
	return head;
}
void print(struct Node *head)
{
	while(head!=NULL)
	{
		printf("%d ",head->data);
		head = head->next;
	}
	printf("\n");
}
int main()
{
	int choice;
	struct Node *head=NULL;
	while(1)
	{
		printf("1.insert node at end\n");
		printf("2.insert node at beginning\n");
		printf("3.insert node at particular position\n");
		printf("4.print the data\n");
		printf("5.exit from menu\n");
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
				int pos;
				printf("Enter the position to insert:");
				scanf("%d",&pos);
				head=insert_node_at_particular_position(head,pos);
			case 4:
				print(head);
				break;
			case 5:
				exit(0);
		}
	}
}
