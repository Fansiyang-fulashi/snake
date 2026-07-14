#include"头.h"
//typedef struct listnode
//{
//	int x;
//	int y;
//	struct listnode* next;
//}listnode;
//
//typedef struct queue
//{
//	listnode* start;
//	listnode* end;
//}queue;

void queue_init(queue* myqueue)
{
	assert(myqueue);
	myqueue->start = NULL;
	myqueue->end = NULL;
}

void queue_push(queue* myqueue,int val_x,int val_y)
{
	assert(myqueue);
	listnode* newnode = (listnode*)malloc(sizeof(listnode));
	if (newnode == NULL)
	{
		perror("malloc failed");
		return ;
	}
	newnode->x = val_x;
	newnode->y = val_y;
	if (myqueue->start == NULL)
	{
		myqueue->start = newnode;
		myqueue->end = newnode;
	}
	else
	{
		myqueue->end->next = newnode;
		myqueue->end = newnode;
	}
	myqueue->end->next = NULL;
}

void queue_pop(queue* myqueue)
{
	assert(myqueue);
	assert(myqueue->start != NULL);
	listnode* temp = myqueue->start;
	myqueue->start = myqueue->start->next;
	if (myqueue->start == NULL)
		myqueue->end = NULL;
	free(temp);
	temp = NULL;
}

void queue_destory(queue** pmyqueue)
{
	assert(pmyqueue && (*pmyqueue));
	if ((*pmyqueue)->start == NULL)
		return;
	listnode* temp = NULL;
	while ((*pmyqueue)->start->next)
	{
		temp = (*pmyqueue)->start->next;
		free((*pmyqueue)->start);
		(*pmyqueue)->start = temp;
	}
	free(*pmyqueue);
	*pmyqueue = NULL;
}

void queue_printf(queue* myqueue,wchar_t c, int sleep_num)
{
	assert(myqueue);
	listnode* temp = myqueue->start;
	while (temp != NULL)
	{
		cursor_position(temp->x,temp->y);
		wprintf(L"%c", c);
		temp = temp->next;
		Sleep(sleep_num);
	}
}

bool queue_find(queue* myqueue, int x, int y)
{
	assert(myqueue);
	listnode* temp = myqueue->start;
	while (temp != NULL)
	{
		if (x == temp->x && y == temp->y)
		{
			return true;
		}
		temp = temp->next;
	}
	return false;
}

listnode* queue_find_one(queue* myqueue, int x, int y)
{
	assert(myqueue);
	listnode* temp = myqueue->start;
	listnode* prev = temp;
	int i = 0;
	while (temp != NULL)
	{
		if (x == temp->x && y == temp->y)
		{
			if (i % 2 == 0)
			{
				return temp->next;
			}
			else
			{
				return prev;
			}
		}
		temp = temp->next;
		if (i != 0)
		{
			prev = prev->next;
		}
		i++;
	}
	return NULL;
}

void queue_delete_one(queue* myqueue, int x, int y)
{
	assert(myqueue);
	if (myqueue->start == NULL)
	{
		return;
	}
	listnode* temp = myqueue->start;
	if (x == temp->x && y == temp->y)
	{
		queue_pop(myqueue);
		return;
	}
	while (temp->next != NULL)
	{
		if (x == temp->next->x && y == temp->next->y)
		{
			listnode* temp2 = temp->next;
			temp->next = temp2->next;
			free(temp2);
			return;
		}
		temp = temp->next;
	}
}

bool queue_empty(queue* myqueue)
{
	assert(myqueue);
	if (myqueue->start == NULL)
		return true;
	return false;
}

void queue_change(queue* myqueue,int pos_x,int pos_y)
{
	assert(myqueue);
	listnode* temp = myqueue->start;
	while (temp->next != NULL)
	{
		temp->x = pos_x;
		temp->y = pos_y;
		temp = temp->next;
	}
}

void queue_write_to_file(queue* myqueue, FILE* pf)
{
	assert(myqueue&&pf);
	listnode* temp = myqueue->start;
	while (temp != NULL)
	{
		fprintf(pf, "%d %d\n", temp->x, temp->y);
		temp = temp->next;
	}
	int a = -1;
	fprintf(pf, "%d %d\n",a, a);
}

void file_write_to_queue(queue* myqueue, FILE* pf)
{
	assert(myqueue && pf);
	int pos_x = 0;
	int pos_y = 0;
	int i = 0;
	while (1)
	{
		fscanf(pf, "%d %d", &pos_x, &pos_y);
		if (pos_x == -1)
			break;
		queue_push(myqueue, pos_x, pos_y);
	}
}
