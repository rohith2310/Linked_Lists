#include<stdio.h>
#include<stdlib.h>

struct Node{
	int data;
	struct Node *next;
};

void printlist(struct Node *head)
{
	struct Node *temp = head;
	while(temp!=NULL)
	{
		printf("%d ",temp->data);
		temp = temp->next;
	}
}

int detectAndRemoveLoop(struct Node *head)
{

	if(head == NULL || head->next == NULL)
	{
		printf("No Loop Detected in the list:");
		printlist(head);
		return 0;
	}

	//DETECT THE LOOP
	
	struct Node *slow_ptr = head;
	struct Node *fast_ptr = head;
	int loop_found = 0;

	while(fast_ptr!=NULL && fast_ptr->next->next!=NULL)
	{
		slow_ptr = slow_ptr->next;
		fast_ptr = fast_ptr->next->next;
		if(slow_ptr == fast_ptr)
		{
			loop_found = 1;
			break;
		}
	}

	if(!loop_found)
	{
		printf("loop not detected list = ");
		printlist(head);
		return 0;
	}

	//DETECT THE LOOP ENTRY POINT
	
	slow_ptr = head;

	struct Node *loop_entry;

	while(slow_ptr!=fast_ptr)
	{
		slow_ptr = slow_ptr->next;
		fast_ptr = fast_ptr->next;
	}

	loop_entry = slow_ptr;

	struct Node *last_loop_node;

	while((fast_ptr->next)!=loop_entry)
	{
		fast_ptr = fast_ptr->next;
	}

	last_loop_node = fast_ptr;

	last_loop_node->next = NULL;

	printf("loop DETECTED at node %d and repaired list is:",loop_entry->data);
	printlist(head);

	return 1;
}

struct Node *createNode(int value)
{
	struct Node *newnode = malloc(sizeof(struct Node));
	if(newnode == NULL)
	{
		printf("Memory Allocation failed!");
		exit(1);
	}

	newnode->data = value;
	newnode->next = NULL;

	return newnode;
}

//freeing the list

void freelist(struct Node *head)
{
	while(head!=NULL)
	{
		struct Node *temp = head;
		head = head->next;
		free(temp);
	}
}

int main()
{
	struct Node *n1 = createNode(10);
	struct Node *n2 = createNode(20);
	struct Node *n3 = createNode(30);
	struct Node *n4 = createNode(40);
	struct Node *n5 = createNode(50);

	//Linking the Nodes

	n1->next = n2;
	n2->next = n3;
	n3->next = n4;
	n4->next = n5;

	//loop created (50->30)

	n5->next = n3;

	detectAndRemoveLoop(n1);

	freelist(n1);

	return 0;
}
