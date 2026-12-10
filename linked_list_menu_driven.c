#include<stdio.h>
#include<stdlib.h>

struct Node{
	int data;
	struct Node *next;
};

struct Node *getKthNode(struct Node *current_Node,int k)
{
	while(current_Node !=NULL && k>0)
	{
		current_Node = current_Node->next;
		k--;
	}

	return current_Node;
}

void reverseSegment(struct Node	*start_node)
{
	struct Node *previous = NULL;
	struct Node *current_node = start_node;
	struct Node *next_node = NULL;

	while(current_node != NULL)
	{
		next_node = current_node->next;
		current_node->next = previous;
		previous = current_node;
		current_node = next_node;
	}
}

struct Node *reverseBetween(struct Node *head, int m, int n)
{
	if(head == NULL || m<=0 || m>=n)
	{
		return head;
	}

	//stack allocated dummy node

	struct Node dummy;
	dummy.data = 0;
	dummy.next = head;

	struct Node *before_m = &dummy;

	//move 'before_m' to position M-1
	
	for(int i=1;i<=m-1 && before_m!=NULL;i++)
	{
		before_m = before_m->next;
	}

	if(before_m == NULL || before_m->next == NULL)
	{
		return head;
	}

	struct Node *node_m = before_m->next;

	struct Node *node_n = before_m;

	//locate Nth node by moving before_m to N-M+1 positions
	
	for(int i=1;i<=n-m+1 && node_n!=NULL;i++)
	{
		node_n = node_n->next;
	}

	if(node_n == NULL)
	{
		return head;
	}

	struct Node *after_n = node_n->next;

	node_n->next = NULL;

	reverseSegment(node_m);

	before_m->next = node_n;
	node_m->next = after_n;

	return dummy.next;
}

struct Node *reverseKGroup(struct Node *head,int k)
{
	//validation
	
	if(head == NULL || head->next == NULL || k<=1)
	{
		return head;
	}

    //create stack allocated dummy node
	struct Node dummy;
	dummy.data = 0;
	dummy.next = head;

	struct Node *prev_group_tail =&dummy;
    
	while(1)
	{
		//Find Kth Node of current group
		struct Node *group_end = getKthNode(prev_group_tail,k);

		//If fewer than K nodes remain, stop and leave them unchanged
		if(group_end == NULL)
		{
			break;
		}
		//Mark key boundaries before breaking links
		struct Node *group_start = prev_group_tail->next;
		struct Node *next_group_start = group_end->next;

		//temporarily isolate the current group and reverse it
		group_end->next = NULL;
		reverseSegment(group_start);

		//Reconnect the reveresed group

		prev_group_tail->next = group_end;
		group_start->next = next_group_start;

		//move previous group to the next
		prev_group_tail = group_start;
	}
	return dummy.next;
}

struct Node *delete_at_end(struct Node *head)
{
	if(head == NULL)
	{
		printf("the list is empty");
		return head;
	}
	if(head->next==NULL)
	{
		free(head);
		return NULL;
	}
	struct Node *temp = head;
	while(temp->next->next!=NULL)
	{
		temp=temp->next;
	}
	free(temp->next);
	temp->next= NULL;
	return head;
}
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
		printf("5.Reverse Between\n");
		printf("6.exit from menu\n");
		printf("7.Reverse K Group\n");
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
				int m,n;
				printf("Enter M:");
				scanf("%d",&m);
				printf("Enter N:");
				scanf("%d",&n);
				head = reverseBetween(head,m,n);
				break;
			case 6:
				exit(0);
			case 7:
				int k;
				printf("Enter K:");
				scanf("%d",&k);
				head = reverseKGroup(head,k);
				break;
		}
	}
}
