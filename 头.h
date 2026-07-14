#pragma once

#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include<string.h>
#include<stddef.h>
#include<assert.h>
#include<stdbool.h>
#include<windows.h>
#include<locale.h>
#include<conio.h>

typedef enum direction_about { up, down, left, right }direction_about;

typedef enum state_about {normal,fit_by_myself,fit_by_wall,out,fit_by_barrier,victory}state_about;

struct snackad_about;

typedef struct game_state_about
{
	state_about state;
	int food_score;
	int score;
	int end_condition;
	int level_num;
	int level_ok[4];
	int used_skin;
	int skin_ok[2];
	int level_max_score[4];
	char level_name[100];
}game_state_about;

typedef struct food_about
{
	wchar_t looks;
	struct queue* distri;
	void(*effect)(struct snackad_about* snacked);
}food_about;

typedef struct endfood_about
{
	wchar_t looks;
	int x;
	int y;
	void(*effect)(struct snackad_about* snacked);

}endfood_about;

typedef struct barrier_about
{
	wchar_t looks;
	struct queue* distri;
	void(*effect)(struct snackad_about* snacked);
}barrier_about;

typedef struct portal_about
{
	wchar_t looks;
	struct queue* distri;
	void(*effect)(struct snackad_about* snacked);
}portal_about;

typedef struct stack
{
	int* x;
	int* y;
	int top;
	int capacity;
}stack;

typedef struct wall_about
{
	wchar_t looks;
	stack* distri;
	void(*effect)(struct snackad_about* snacked);
}wall_about;

typedef struct item_about
{
	wall_about wall;
	food_about food;
	endfood_about endfood;
	barrier_about barrier;
	portal_about portal;
}item_about;

typedef struct listnode
{
	int x;
	int y;
	struct listnode* next;
}listnode;

typedef struct queue
{
	listnode* start;
	listnode* end;
}queue;

typedef struct snack_about
{
	wchar_t looks;
	queue* body;
	direction_about direct;
	int speed;
	int next_pos_x;
	int next_pos_y;
	void(*effect)(struct snackad_about* snacked);
}snack_about;

typedef struct snackad_about
{
	snack_about snack;
	item_about item;
	game_state_about game_state;
}snackad_about;

void file_init();//文件初始化
void random_ready();//随机值使用准备
void change_interface();//改变界面
void cursor_hide();//光标隐藏
void cursor_show();//光标展示
void cursor_position(short x,short y);//定位光标
void wide_c_set();//宽字符使用准备
int key_press(int VK);//检测是否按下按键
void stack_init(stack* mystack);//栈的初始化
void stack_push(stack* mystack, int val_x, int val_y);//压栈
void stack_allocate_space(stack* mystack);//额外开辟栈空间
void allocate_space(int** parr, int cap);//开辟栈空间
void stack_printf(stack* mystack,wchar_t c, int sleep_num);//栈打印
bool stack_find(stack* mystack, int x, int y);//栈寻找
void stack_write_to_file(stack* mystack, FILE* pf);//栈元素写入文件
void file_write_to_stack(stack* mystack, FILE* pf);//将文件元素写入栈
void stack_destory(stack** pmystack);//销毁栈
void queue_init(queue* myqueue);//创建队列
void queue_push(queue* myqueue, int val_x, int val_y);//入队
void queue_pop(queue* myqueue);//出队
void queue_printf(queue* myqueue,wchar_t c, int sleep_num);//队列打印
bool queue_find(queue* myqueue, int x, int y);//队列寻找
void queue_delete_one(queue* myqueue, int x, int y);//队列删除特定元素
bool queue_empty(queue* myqueue);//判断队列是否为空
void queue_change(queue* myqueue, int pos_x, int pos_y);//改变队列中每个结点的值
void queue_write_to_file(queue* myqueue, FILE* pf);//队列元素写入文件
void file_write_to_queue(queue* myqueue, FILE* pf);//将文件元素写入队列
listnode* queue_find_one(queue* myqueue, int x, int y);//队列寻找坐标
void queue_destory(queue** pmyqueue);//销毁队列
void start_interface();//开屏界面
void rule_interface();//规则界面
void game_interface();//游戏界面
void printf_game_interface();//打印游戏界面
void level(snackad_about* aaa);//关卡模式
void my_level(snackad_about* aaa);//自设关卡
void skin_shop(snackad_about* aaa);//皮肤商城
void end_game(snackad_about* aaa);//结束游戏
void level_printf(snackad_about* aaa);//关卡打印
void level_123(snackad_about* aaa);//关卡123
void file_read(snackad_about* aaa);//文件读取
void file_write(snackad_about* aaa);//文件写入
void snackad_init(snackad_about* aaa);//贪吃蛇总初始化
void snackad_snack_init(snackad_about* aaa,int x,int y);//贪吃蛇初始化
void snackad_item_init(snackad_about* aaa);//道具初始化
void snackad_game_state_init(snackad_about* aaa);//游戏状态初始化
void wall_made_x(stack* mystack,int x1, int x2, int y);//墙的建造x
void wall_made_y(stack* mystack, int x, int y1, int y2);//墙的建造y
void wall_init(snackad_about* aaa);//墙的初始化
void barrier_init(snackad_about* aaa);//阻拦的初始化
void food_init(snackad_about* aaa);//食物初始化
void portal_init(snackad_about* aaa);//传送门的初始化
void endfood_init(snackad_about* aaa);//结束果实的初始化
void barrier_made_x(queue* myqueue, int x1, int x2, int y);//墙的建造x
void barrier_made_y(queue* myqueue, int x, int y1, int y2);//墙的建造y
void destory_stack_queue(snackad_about* aaa);//销毁栈和队列
void map_printf(snackad_about* aaa,int sleep_num);//地图打印
int if_press(snackad_about* aaa);//改变方向速度
void snack_move(snackad_about* aaa);//蛇的移动
int check(snackad_about* aaa,int pos_x,int pos_y);//检查是否撞到物品
void encounter(snackad_about* aaa, int check_num);//碰到处理
void gradually_printf(int x, int y, int longth, int sleep_num, char* arr);//逐渐打印
void end_game_printf(snackad_about* aaa);//终止游戏打印
void stop_gameinterface();//暂停游戏界面
void snack_effect(snackad_about* aaa);//蛇身处理函数
void barrier_effect(snackad_about* aaa);//阻拦处理函数
void wall_effect(snackad_about* aaa);//墙体处理函数
void endfood_effect(snackad_about* aaa);//结束果实处理函数
void portal_effect(snackad_about* aaa);///传送门处理函数
void food_effect(snackad_about* aaa);//食物处理函数
void snack_delete_tail(snackad_about* aaa);//蛇尾删
void status_update(snackad_about* aaa);//更新状态栏
wchar_t random_skin(snackad_about* aaa);//随机皮肤
void decide_skin(snackad_about* aaa);//决定皮肤
void max_score_update(snackad_about* aaa);//更新最高分数
int calculate_money(snackad_about* aaa);//计算金币
void skin_printf(snackad_about* aaa);//皮肤界面打印
void cal_snack_next_pos(snackad_about* aaa);//计算下一个蛇坐标
void before_skin(snackad_about* aaa);//之前皮肤当前使用情况
void skin_show(snackad_about*  aaa, int pos_x);//皮肤展示
void skin_show_break(snackad_about* aaa, int pos_x);//皮肤展示销毁
void skin_show_move(snackad_about* aaa, int pos);//移动皮肤展示界面蛇
void skin_decide_direction(snackad_about* aaa, int pos_x, int pos_y);//皮肤界面蛇改变方向
void my_level_printf(snackad_about* aaa);//自设关卡打印
void made_level(snackad_about* aaa);//设计关卡
void play_level(snackad_about* aaa);//游玩关卡
void made_level_printf(snackad_about* aaa);//游玩关卡打印
int check_made_if_ok(char arr[32][30]);//检查制造地图是否有效
void put_in_snackad(snackad_about* aaa, char arr[32][30]);//将自设地图属性放结构体里
void scanf_another_attribute(snackad_about* aaa);//输入其他属性
void scanf_another_printf();//打印输入其他属性界面
void clear_buf_press();//清除缓冲区_键盘
void clear_buf_scanf();//清除缓冲区_scanf
void attribute_put_in_file(snackad_about* aaa);//属性输入文件
const char* find_null_file(char name[20]);//发现空文件
char* get_file_name(char name[20],int i);//获取文件名
void another_write_to_file(snackad_about* aaa, FILE* pf, int ok_or_not, int max_num);//输入其他元素进文件
void delete_file();//删除文件
int check_if_file_full();//判断文件是否满了
int play_level_printf();//游玩自设关卡
void play_level_go(snackad_about* aaa,int file_pos);//进行自设关卡游玩
void play_level_init(snackad_about* aaa, int file_pos);//自设关卡初始化
void file_write_to_another(snackad_about* aaa, FILE* pf);//文件内容输入其他元素
void change_file(snackad_about* aaa, int file_pos);//改变文件













