#include"头.h"
//typedef struct stack
//{
//	int* x;
//  int* y;
//	int top;
//	int capacity;
//}stack;

void stack_init(stack* mystack)
{
	assert(mystack);
	mystack->x = (int*)malloc(sizeof(int) * 5);
	if (mystack->x == NULL)
	{
		perror("malloc failed");
		return ;
	}
	mystack->y = (int*)malloc(sizeof(int) * 5);
	if (mystack->y == NULL)
	{
		perror("malloc failed");
		return ;
	}
	mystack->top = 0;
	mystack->capacity = 5;
}

void stack_push(stack* mystack,int val_x,int val_y)
{
	assert(mystack);
	mystack->x[mystack->top] = val_x;
	mystack->y[mystack->top] = val_y;
	mystack->top++;
	if (mystack->top >= mystack->capacity)
	{
		stack_allocate_space(mystack);
	}
}

void stack_allocate_space(stack* mystack)
{
	assert(mystack);
	allocate_space(&mystack->x, mystack->capacity);
	allocate_space(&mystack->y, mystack->capacity);
	mystack->capacity *= 2;
}

void allocate_space(int** parr,int cap)
{
	assert(parr && (*parr));
	int* temp = (int*)realloc(*parr, sizeof(int) * cap * 2);
	if (temp == NULL)
	{
		perror("malloc failed");
		return ;
	}
	*parr = temp;
}

void stack_destory(stack** pmystack)
{
	assert(pmystack && (*pmystack));
	free((*pmystack)->x);
	free((*pmystack)->y);
	free(*pmystack);
	*pmystack = NULL;
}

void stack_printf(stack* mystack, wchar_t c, int sleep_num)
{
	assert(mystack);
	for (int i = 0; i < mystack->top; i++)
	{
		cursor_position(mystack->x[i], mystack->y[i]);
		wprintf(L"%c",c);
		Sleep(sleep_num);
	}
}

bool stack_find(stack* mystack, int x, int y)
{
	assert(mystack);
	for (int i = 0; i < mystack->top; i++)
	{
		if (x == mystack->x[i] && y == mystack->y[i])
		{
			return true;
		}
	}
	return false;
}

void stack_write_to_file(stack* mystack, FILE* pf)
{
	assert(mystack&&pf);
	for (int i = 0; i < mystack->top; i++)
	{
		fprintf(pf, "%d %d\n", mystack->x[i], mystack->y[i]);
	}
	int a = -1;
	fprintf(pf, "%d %d\n", a, a);
}

void file_write_to_stack(stack* mystack, FILE* pf)
{
	assert(mystack && pf);
	int pos_x = 0;
	int pos_y = 0;
	int i = 0;
	while (1)
	{
		fscanf(pf, "%d %d", &pos_x, &pos_y);
		if (pos_x == -1)
			break;
		stack_push(mystack, pos_x, pos_y);
	}
}











