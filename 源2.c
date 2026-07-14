#include"头.h"

void file_init()
{
	FILE* pf = fopen("data.txt", "r");
	if (pf == NULL)
	{
		pf = fopen("data.txt", "w");
		fclose(pf);
		pf = fopen("data.txt", "r");
	}
	int data[10] = { 0 };
	if (fscanf(pf, "%d %d %d %d %d %d %d %d %d", &data[0], &data[1], &data[2],&data[3],&data[4],&data[5],&data[6], &data[7], &data[8]) != 9)
	{
		fclose(pf);
	    pf = fopen("data.txt", "w");
		fprintf(pf, "%d %d %d %d %d %d %d %d %d", 0,0,0,0,0,0,0,0,0);
		fclose(pf);
		pf = NULL;
	}
	else
	fclose(pf);
}

void random_ready()
{
	srand((unsigned int)time(NULL));
}

void change_interface()
{
	system("mode con cols=100 lines=30");
	system("title 贪吃蛇大冒险!");
}

void cursor_hide()
{
	HANDLE hOutput = NULL;
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO CursorLnfo;
	GetConsoleCursorInfo(hOutput, &CursorLnfo);
	CursorLnfo.bVisible = false;
	SetConsoleCursorInfo(hOutput, &CursorLnfo);
}

void cursor_show()
{
	HANDLE hOutput = NULL;
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO CursorLnfo;
	GetConsoleCursorInfo(hOutput, &CursorLnfo);
	CursorLnfo.bVisible = true;
	SetConsoleCursorInfo(hOutput, &CursorLnfo);
}

void cursor_position(short x, short y)
{
	COORD pos = { x,y };
	HANDLE hOutput = NULL;
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hOutput, pos);
}

void wide_c_set()
{
	setlocale(LC_ALL, "");
}

int key_press(int VK)
{
	static int last_state[256] = { 0 };
	int current_state = ((GetAsyncKeyState(VK)) ? 1 : 0);
	if (current_state && !last_state[VK])
	{
		last_state[VK] = 1;
		return 1;
	}
	if (!current_state)
	{
		last_state[VK] = 0;
	}
	return 0;
}

void start_interface()
{
	cursor_position(40, 12);
	wprintf(L"%s", L"贪吃蛇大冒险!");
	cursor_position(38, 18);
	system("pause");
}

void rule_interface()
{
	system("cls");
	cursor_position(0, 0);
	wprintf(L"%s", L"\n->规则说明:\n\n1.可以通过通关关卡来获得金币，金币可以在皮肤商城里更换贪吃蛇的皮肤\n\n2.碰到\'■\'会扣除贪吃蛇一节长度\n\n3.碰到\'□\'死亡\n\n4.碰到\'★\'加一点长度\n\n5.碰到\'*\'关卡胜利\n\n6.碰到\'#\'传送到地图上另一个这个所在地点");
	cursor_position(42, 18);
	system("pause");
	for (int i = 0; i <= 20; i++)
	{
		cursor_position(62-i, 18);
		wprintf(L"%c", L' ');
		Sleep(3);
	}
	int arr[7] = { 6,34,16,8,11,10,21 };
	for (int i = 13; i >=0; i--,i--)
	{
		for (int q = arr[i/2] * 2; q >=0; q--)
		{
			cursor_position(q,i);
			wprintf(L"%c", L' ');
			Sleep(3);
		}
	}
}

void game_interface()
{
	printf_game_interface();
	snackad_about* aaa = (snackad_about*)malloc(sizeof(snackad_about));
	file_read(aaa);
	if (aaa == NULL)
	{
		perror("malloc failed");
		return ;
	}
	cursor_position(37, 5);
	printf("=》");
	int pos_y = 5;
	while (1)
	{
		if (key_press(VK_UP))
		{
			cursor_position(37, pos_y);
			printf("  ");
			pos_y=(pos_y == 5 ? 11 : pos_y - 2);
			cursor_position(37, pos_y);
			printf("=》");
		}
		else if (key_press(VK_DOWN))
		{
			cursor_position(37, pos_y);
			printf("  ");
			pos_y = (pos_y == 11 ? 5 : pos_y + 2);
			cursor_position(37, pos_y);
			printf("=》");
		}
		else if (key_press(VK_RETURN))
		{
			if (pos_y == 5)
			{
				level(aaa);
				printf_game_interface();
				cursor_position(37, pos_y);
				printf("=》");
			}
			else if (pos_y == 7)
			{
				my_level(aaa);
				printf_game_interface();
				cursor_position(37, pos_y);
				printf("=》");
			}
			else if (pos_y == 9)
			{
				skin_shop(aaa);
				printf_game_interface();
				cursor_position(37, pos_y);
				printf("=》");
				queue_destory(&aaa->snack.body);
			}
			else
			{
				end_game(aaa);
				cursor_position(0, 15);
				break;
			}
		}
	}
}

void printf_game_interface()
{
	system("cls");
	char arr[100] = { 0 };
	strcpy(arr, "贪吃蛇大冒险!");
	gradually_printf(40, 2, 6, 100, arr);
	strcpy(arr, "·关卡模式·");
	gradually_printf(40, 5, 4, 75, arr);
	strcpy(arr, "·自设关卡·");
	gradually_printf(40, 7, 4, 50, arr);
	strcpy(arr, "·皮肤商城·");
	gradually_printf(40, 9, 4, 50, arr);
	strcpy(arr, "·退出游戏·");
	gradually_printf(40, 11, 4, 25, arr);
	strcpy(arr, "(用上下键控制指向，Enter键进入)");
	gradually_printf(33, 14, 12, 25, arr);
}

void level(snackad_about* aaa)
{
	clear_buf_scanf();
	assert(aaa);
	level_printf(aaa);
	cursor_position(23, 15);
	wprintf(L"%c", L'↑');
	int pos_x = 23;
	while (1)
	{
		if (key_press(VK_LEFT))
		{
			cursor_position(pos_x, 15);
			printf("  ");
			pos_x = (pos_x == 23 ? 75 : pos_x - 26);
			cursor_position(pos_x, 15);
			wprintf(L"%c", L'↑');
		}
		else if (key_press(VK_RIGHT))
		{
			cursor_position(pos_x, 15);
			printf("  ");
			pos_x = (pos_x == 75 ? 23 : pos_x + 26);
			cursor_position(pos_x, 15);
			wprintf(L"%c", L'↑');
		}
		else if(key_press(VK_BACK))
		{
			break;
		}
		else if (key_press(VK_RETURN))
		{
			if (pos_x == 23)
			{
				aaa->game_state.level_num = 1;
				level_123(aaa);
				destory_stack_queue(aaa);
				level_printf(aaa);
				cursor_position(23, 15);
				wprintf(L"%c", L'↑');
			}
			else if (pos_x == 49)
			{
				aaa->game_state.level_num = 2;
				level_123(aaa);
				destory_stack_queue(aaa);
				level_printf(aaa);
				cursor_position(49, 15);
				wprintf(L"%c", L'↑');
			}
			else
			{
				aaa->game_state.level_num = 3;
				level_123(aaa);
				destory_stack_queue(aaa);
				level_printf(aaa);
				cursor_position(75, 15);
				wprintf(L"%c", L'↑');
			}
		}
	}
}

void my_level(snackad_about* aaa)
{
	assert(aaa);
	my_level_printf(aaa);
	cursor_position(35, 14);
	wprintf(L"%c", L'↑');
	int pos_x = 35;
	while (1)
	{
		if (key_press(VK_LEFT))
		{
			cursor_position(pos_x, 14);
			printf("  ");
			pos_x = (pos_x ==35 ? 66 : pos_x - 31);
			cursor_position(pos_x, 14);
			wprintf(L"%c", L'↑');
		}
		else if (key_press(VK_RIGHT))
		{
			cursor_position(pos_x, 14);
			printf("  ");
			pos_x = (pos_x == 66 ? 35 : pos_x + 31);
			cursor_position(pos_x, 14);
			wprintf(L"%c", L'↑');
		}
		else if (key_press(VK_BACK))
		{
			break;
		}
		else if (key_press(VK_RETURN))
		{
			if (pos_x == 35)
			{
				if (check_if_file_full())
				{
					made_level(aaa);
					destory_stack_queue(aaa);
					my_level_printf(aaa);
					cursor_position(35, 14);
					wprintf(L"%c", L'↑');
				}
			}
			else
			{
				play_level(aaa);
				my_level_printf(aaa);
				cursor_position(66, 14);
				wprintf(L"%c", L'↑');
			}
		}
	}
}

void skin_shop(snackad_about* aaa)
{
	assert(aaa);
	skin_printf(aaa);
	int pos_x = 23;
	aaa->game_state.level_num = 4;
	snackad_snack_init(aaa, pos_x - 6, 3);
	skin_show(aaa, pos_x);
	cursor_position(23, 15);
	wprintf(L"%c", L'↑');
	while (1)
	{
		if (key_press(VK_LEFT))
		{
			cursor_position(pos_x, 15);
			printf("  ");
			skin_show_break(aaa,pos_x);
			pos_x = (pos_x == 23 ? 75 : pos_x - 26);
			skin_show(aaa, pos_x);
			cursor_position(pos_x, 15);
			wprintf(L"%c", L'↑');
		}
		else if (key_press(VK_RIGHT))
		{
			cursor_position(pos_x, 15);
			printf("  ");
			skin_show_break(aaa, pos_x);
			pos_x = (pos_x == 75 ? 23 : pos_x + 26);
			skin_show(aaa, pos_x);
			cursor_position(pos_x, 15);
			wprintf(L"%c", L'↑');
		}
		else if (key_press(VK_BACK))
		{
			break;
		}
		else if (key_press(VK_RETURN))
		{
			if (pos_x == 23)
			{
				before_skin(aaa);
				printf("            ");
				cursor_position(pos_x-4, 11);
				printf(">当前使用<");
				aaa->game_state.used_skin = 0;
			}
			else if (pos_x == 49)
			{
				if (aaa->game_state.skin_ok[0])
				{
					before_skin(aaa);
					printf("            ");
					cursor_position(pos_x - 4, 11);
					printf(">当前使用<");
					aaa->game_state.used_skin = 1;
				}
				else
				{
					if (calculate_money(aaa) >= 4)
					{
						before_skin(aaa);
						printf("            ");
						aaa->game_state.skin_ok[0] = 1;
						cursor_position(45, 21);
						printf("(金币数:%d)", calculate_money(aaa));
						cursor_position(pos_x - 4, 11);
						printf(">当前使用<");
						aaa->game_state.used_skin = 1;
						cursor_position(47, 14);
						printf("  √   ");
					}
				}
			}
			else
			{
				if (aaa->game_state.skin_ok[1])
				{
					before_skin(aaa);
					printf("            ");
					cursor_position(pos_x - 4, 11);
					printf(">当前使用<");
					aaa->game_state.used_skin = 2;
				}
				else
				{
					if (calculate_money(aaa) >= 6)
					{
						before_skin(aaa);
						printf("            ");
						aaa->game_state.skin_ok[1] = 1;
						cursor_position(45, 21);
						printf("(金币数:%d)", calculate_money(aaa));
						cursor_position(pos_x - 4, 11);
						printf(">当前使用<");
						aaa->game_state.used_skin = 2;
						cursor_position(73, 14);
						printf("  √   ");

					}
				}
			}
		}
		skin_show_move(aaa,pos_x);
	}
}

void end_game(snackad_about* aaa)
{
	assert(aaa);
	system("cls");
	file_write(aaa);
	free(aaa);
	char aff[100] = { 0 };
	cursor_position(34, 12);
	strcpy(aff, "游戏结束，恭迎您的下次到来!");
	for (int i = 0; i < 12; i++)
	{
		printf("%.3s", aff + 3 * i);
		Sleep(150);
	}
}

void level_printf(snackad_about* aaa)
{
	assert(aaa);
	if(aaa->game_state.level_ok[0]!=0|| aaa->game_state.level_ok[1] != 0||aaa->game_state.level_ok[2] != 0)
	file_write(aaa);
	file_read(aaa);
	system("cls");
	cursor_position(20, 13);
	wprintf(L"%s", L"·FIRST·");
	cursor_position(23, 12);
	aaa->game_state.level_ok[0] == 0 ? wprintf(L"%c", L'×') : wprintf(L"%c", L'√');
	cursor_position(18, 14);
	printf("最高得分:%d", aaa->game_state.level_max_score[0]);
	cursor_position(46, 13);
	wprintf(L"%s", L"·SECOND·");
	cursor_position(49, 12);
	aaa->game_state.level_ok[1] == 0 ? wprintf(L"%c", L'×') : wprintf(L"%c", L'√');
	cursor_position(44, 14);
	printf("最高得分:%d", aaa->game_state.level_max_score[1]);
	cursor_position(72, 13);
	wprintf(L"%s", L"·THIRD·");
	cursor_position(75, 12);
	aaa->game_state.level_ok[2] == 0 ? wprintf(L"%c", L'×') : wprintf(L"%c", L'√');
	cursor_position(72, 14);
	printf("最高得分:%d", aaa->game_state.level_max_score[2]);
	cursor_position(29, 21);
	wprintf(L"%s", L"(左右键控制指向，Enter进入，Backspace退出)");
	cursor_position(29, 23);
	wprintf(L"%s", L"(每关最高分每有一万就加一金币，上限为六万)");
}

void level_123(snackad_about* aaa)
{
	assert(aaa);
	snackad_init(aaa);
	map_printf(aaa,10);
	stop_gameinterface();
	while (aaa->game_state.state==normal)
	{
		if (if_press(aaa) == -1)
			break;
		status_update(aaa);
		snack_move(aaa);
		Sleep(aaa->snack.speed);
	}
	end_game_printf(aaa);
}

void file_read(snackad_about* aaa)
{
	assert(aaa);
	FILE* pf = fopen("data.txt", "r");
	if (pf == NULL)
	{
		perror("FILE cannot open");
		return ;
	}
	fscanf(pf, "%d %d %d %d %d %d %d %d %d",&aaa->game_state.level_ok[0],&aaa->game_state.level_ok[1],&aaa->game_state.level_ok[2],&aaa->game_state.used_skin,&aaa->game_state.skin_ok[0],&aaa->game_state.skin_ok[1],&aaa->game_state.level_max_score[0], &aaa->game_state.level_max_score[1], &aaa->game_state.level_max_score[2]);
	fclose(pf);
	pf = NULL;
}

void snackad_init(snackad_about* aaa)
{
	assert(aaa);
	snackad_snack_init(aaa,42,4);
	snackad_item_init(aaa);
	snackad_game_state_init(aaa);
}

void snackad_snack_init(snackad_about* aaa,int x,int y)
{
	assert(aaa);
	aaa->snack.body = (queue*)malloc(sizeof(queue));
	queue_init(aaa->snack.body);
	if (aaa->game_state.level_num != 0)
	{
		for (int i = 0; i < 4; i++)
			queue_push(aaa->snack.body, x, y + i);
	}
	aaa->snack.direct = down;
	aaa->snack.speed = 200;
	decide_skin(aaa);
	aaa->snack.effect = &snack_effect;
}

void snackad_item_init(snackad_about* aaa)
{
	assert(aaa);
	aaa->item.wall.distri = (stack*)malloc(sizeof(stack));
	wall_init(aaa);
	aaa->item.barrier.distri = (queue*)malloc(sizeof(stack));
	barrier_init(aaa);
	aaa->item.food.distri = (queue*)malloc(sizeof(queue));
	food_init(aaa);
	aaa->item.portal.distri = (queue*)malloc(sizeof(queue));
	portal_init(aaa);
	endfood_init(aaa);
}

void snackad_game_state_init(snackad_about* aaa)
{
	assert(aaa);
	if (aaa->game_state.level_num == 1)
		aaa->game_state.end_condition = 10000;
	else if(aaa->game_state.level_num == 2)
		aaa->game_state.end_condition = 20000;
	else
		aaa->game_state.end_condition = 40000;
	aaa->game_state.food_score = 1000;
	aaa->game_state.score = 0;
	aaa->game_state.state = normal;
}

void wall_made_x(stack* mystack, int x1, int x2, int y)
{
	for (int i = x1; i <= x2; i += 2)
	{
		stack_push(mystack, i, y);
	}
}

void wall_made_y(stack* mystack, int x, int y1, int y2)
{
	for (int i = y1; i <= y2; i += 1)
	{
		stack_push(mystack, x, i);
	}
}

void barrier_made_x(queue* myqueue, int x1, int x2, int y)
{
	for (int i = x1; i <= x2; i += 2)
	{
		queue_push(myqueue, i, y);
	}
}

void barrier_made_y(queue* myqueue, int x, int y1, int y2)
{
	for (int i = y1; i <= y2; i += 1)
	{
		queue_push(myqueue, x, i);
	}
}

void wall_init(snackad_about* aaa)
{
	assert(aaa);
	stack_init(aaa->item.wall.distri);
	aaa->item.wall.looks = L'□';
	aaa->item.wall.effect = &wall_effect;
	if (aaa->game_state.level_num != 0)
	{
		wall_made_x(aaa->item.wall.distri, 0, 58, 0);
		wall_made_x(aaa->item.wall.distri, 0, 58, 29);
		wall_made_y(aaa->item.wall.distri, 0, 0, 29);
		wall_made_y(aaa->item.wall.distri, 58, 0, 29);
		if (aaa->game_state.level_num == 1)
		{
			wall_made_y(aaa->item.wall.distri, 48, 1, 11);
		}
		else if (aaa->game_state.level_num == 2)
		{
			wall_made_y(aaa->item.wall.distri, 38, 1, 11);
			wall_made_y(aaa->item.wall.distri, 36, 22, 28);
			wall_made_x(aaa->item.wall.distri, 2, 20, 23);
			wall_made_x(aaa->item.wall.distri, 28, 56, 19);
			wall_made_x(aaa->item.wall.distri, 2, 12, 6);
		}
		else
		{
			for (int i = 6; i < 58; i += 4)
			{
				wall_made_x(aaa->item.wall.distri, i, i, 3);
				wall_made_x(aaa->item.wall.distri, i, i, 8);
				wall_made_x(aaa->item.wall.distri, i, i, 13);
				wall_made_x(aaa->item.wall.distri, i, i, 18);
				wall_made_x(aaa->item.wall.distri, i, i, 23);
			}
		}
	}
}

void barrier_init(snackad_about* aaa)
{
	assert(aaa);
	queue_init(aaa->item.barrier.distri);
	aaa->item.barrier.looks = L'■';
	aaa->item.barrier.effect = &barrier_effect;
	if (aaa->game_state.level_num == 1)
	{
		barrier_made_x(aaa->item.barrier.distri, 2, 12, 6);
		barrier_made_y(aaa->item.barrier.distri, 12, 1, 5);
	}
	else if (aaa->game_state.level_num == 2)
	{
		barrier_made_y(aaa->item.barrier.distri, 12, 7, 22);
		barrier_made_y(aaa->item.barrier.distri, 36, 20, 22);
		barrier_made_x(aaa->item.barrier.distri, 22, 34, 23);
	}
	else if(aaa->game_state.level_num == 3)
	{
		for (int i = 4; i <= 20; i += 5)
		{
			barrier_made_y(aaa->item.barrier.distri, 6, i, i+3);
			barrier_made_y(aaa->item.barrier.distri, 54, i, i + 3);
		}
	}
}

void food_init(snackad_about* aaa)
{
	assert(aaa);
	aaa->item.food.looks = L'★';
	queue_init(aaa->item.food.distri);
	if(aaa->game_state.level_num!=0)
	queue_push(aaa->item.food.distri, 24, 12);
	aaa->item.food.effect = &food_effect;
}

void portal_init(snackad_about* aaa)
{
	assert(aaa);
	queue_init(aaa->item.portal.distri);
	if (aaa->game_state.level_num != 0)
	{
		queue_push(aaa->item.portal.distri, 28, 18);
		queue_push(aaa->item.portal.distri, 22, 6);
	}
	aaa->item.portal.looks = L'#';
	aaa->item.portal.effect = &portal_effect;
}

void endfood_init(snackad_about* aaa)
{
	assert(aaa);
	aaa->item.endfood.looks = L'*';
	aaa->item.endfood.x = 100;
	aaa->item.endfood.y = 0;
	aaa->item.endfood.effect = &endfood_effect;
}

void destory_stack_queue(snackad_about* aaa)
{
	assert(aaa);
	queue_destory(&aaa->item.barrier.distri);
	queue_destory(&aaa->item.food.distri);
	queue_destory(&aaa->snack.body);
	stack_destory(&aaa->item.wall.distri);
	queue_destory(&aaa->item.portal.distri);
}

void file_write(snackad_about* aaa)
{
	assert(aaa);
	FILE* pf = fopen("data.txt", "w");
	if (pf == NULL)
	{
		perror("FILE cannot open");
		return ;
	}
	fprintf(pf, "%d %d %d %d %d %d %d %d %d", aaa->game_state.level_ok[0], aaa->game_state.level_ok[1], aaa->game_state.level_ok[2], aaa->game_state.used_skin, aaa->game_state.skin_ok[0], aaa->game_state.skin_ok[1], aaa->game_state.level_max_score[0], aaa->game_state.level_max_score[1], aaa->game_state.level_max_score[2]);
	fclose(pf);
	pf = NULL;
}

void map_printf(snackad_about* aaa, int sleep_num)
{
	assert(aaa);
	system("cls");
	stack_printf(aaa->item.wall.distri, aaa->item.wall.looks,sleep_num);
	queue_printf(aaa->item.barrier.distri, aaa->item.barrier.looks, sleep_num);
	queue_printf(aaa->item.food.distri, aaa->item.food.looks, sleep_num);
	queue_printf(aaa->item.portal.distri, aaa->item.portal.looks, sleep_num);
	listnode* temp = aaa->snack.body->start;
	while (temp != NULL)
	{
		decide_skin(aaa);
		cursor_position(temp->x, temp->y);
		wprintf(L"%c", aaa->snack.looks);
		temp = temp->next;
		Sleep(sleep_num);
	}
	char arr[100] = { 0 };
	strcpy(arr, "贪吃蛇大冒险!");
	gradually_printf(66, 6, 6, sleep_num, arr);
	strcpy(arr,"->关卡:");
	gradually_printf(66, 8, 3, sleep_num, arr);
	if (aaa->game_state.level_num != 0)
		printf("%d", aaa->game_state.level_num);
	else
		printf("%s", aaa->game_state.level_name);
	strcpy(arr,"->当前得分:");
	gradually_printf(66, 10, 4, sleep_num, arr);
	printf("%d", aaa->game_state.score);
	strcpy(arr, "->当前食物分数:");
	gradually_printf(66, 12, 7, sleep_num, arr);
	printf("%d", aaa->game_state.food_score);
	strcpy(arr, "->通关所需分数:");
	gradually_printf(66, 14, 8, sleep_num, arr);
	printf("%d", aaa->game_state.end_condition);
	strcpy(arr, "(W上 A下 D右 S下 Q加速 E减速)");
	gradually_printf(66, 16, 14, sleep_num, arr);
	strcpy(arr, "(空格暂停游戏 Backspace退出游戏)");
	gradually_printf(66, 18, 14, sleep_num, arr);
}

void gradually_printf(int x, int y, int longth, int sleep_num, char* arr)
{
	assert(arr);
	cursor_position(x, y);
	for (int i = 0; i < longth; i++)
	{
		printf("%.3s", arr + 3 * i);
		Sleep(sleep_num);
	}
}

int if_press(snackad_about* aaa)
{
	assert(aaa);
	if (key_press(0x51) && aaa->snack.speed >= 1)
	{
		aaa->snack.speed -= 20;
		aaa->game_state.food_score += 200;
		return 0;
	}
	else if (key_press(0x57) && aaa->snack.direct != down)
	{
		aaa->snack.direct = up;
		return 0;
	}
	else if ( key_press(0x45) && aaa->snack.speed <=1000)
	{
		aaa->snack.speed += 20;
		aaa->game_state.food_score -= 200;
		return 0;
	}
	else if ( key_press(0x41) && aaa->snack.direct != right)
	{
		aaa->snack.direct = left;
		return 0;
	}
	else if ( key_press(0x53) && aaa->snack.direct != up)
	{
		aaa->snack.direct = down;
		return 0;
	}
	else if (key_press(0x44) && aaa->snack.direct != left)
	{
		aaa->snack.direct = right;
		return 0;
	}
	else if (key_press(VK_SPACE))
	{
		stop_gameinterface();
		return 0;
	}
	else if (key_press(VK_BACK))
	{
		aaa->game_state.state = out;
		return -1;
	}
	else
		return 0;
}

void snack_move(snackad_about* aaa)
{
	assert(aaa);
	cal_snack_next_pos(aaa);
	encounter(aaa, check(aaa, aaa->snack.next_pos_x, aaa->snack.next_pos_y));
	cursor_position(aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	decide_skin(aaa);
	wprintf(L"%c", aaa->snack.looks);
	queue_push(aaa->snack.body, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
}

int check(snackad_about* aaa,int pos_x,int pos_y)
{
	assert(aaa);
	if (stack_find(aaa->item.wall.distri, pos_x, pos_y))
		return 1;
	else if (queue_find(aaa->item.food.distri, pos_x, pos_y))
		return 2;
	else if (queue_find(aaa->item.barrier.distri, pos_x, pos_y))
		return 3;
	else if (queue_find(aaa->item.portal.distri, pos_x, pos_y))
		return 4;
	else if (queue_find(aaa->snack.body, pos_x, pos_y))
		return 5;
	else if (pos_x == aaa->item.endfood.x && pos_y == aaa->item.endfood.y&& aaa->game_state.score >= aaa->game_state.end_condition)
		return 6;
	else
		return 0;
}

void end_game_printf(snackad_about* aaa)
{
	assert(aaa);
	cursor_position(26, 13);
	printf("---------------------");
	cursor_position(26, 16);
	printf("---------------------");
	cursor_position(26, 14);
	printf("|");
	cursor_position(26, 15);
	printf("|");
	cursor_position(47, 14);
	printf("|");
	cursor_position(47, 15);
	printf("|");

	if (aaa->game_state.state == fit_by_myself)
	{
		cursor_position(28, 14);
		printf("游戏失败!");
		cursor_position(28, 15);
		printf("失败原因:自身相撞");
	}
	else if (aaa->game_state.state == fit_by_wall)
	{
		cursor_position(28, 14);
		printf("游戏失败!");
		cursor_position(28, 15);
		printf("失败原因:与墙相撞");
	}
	else if (aaa->game_state.state == out)
	{
		cursor_position(28, 14);
		printf("游戏失败!");
		cursor_position(28, 15);
		printf("失败原因:退出游戏");

	}
	else if (aaa->game_state.state == fit_by_barrier)
	{
		cursor_position(28, 14);
		printf("游戏失败!");
		cursor_position(28, 15);
		printf("失败原因:与阻拦相撞");

	}
	else if (aaa->game_state.state == victory)
	{
		cursor_position(28, 14);
		printf("!游戏成功!");
		if(aaa->game_state.level_num!=0)
		aaa->game_state.level_ok[aaa->game_state.level_num-1] = 1;
		else
			aaa->game_state.level_ok[3] = 1;
		max_score_update(aaa);
	}
	stop_gameinterface();
}

void stop_gameinterface()
{
	cursor_position(66, 20);
	printf("-》");
	system("pause");
	cursor_position(66, 20);
	printf("                             ");
}

void food_effect(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.score += aaa->game_state.food_score*1;
	if (aaa->game_state.level_num == 0)
	{
		queue_delete_one(aaa->item.food.distri, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
		if (aaa->game_state.score >= aaa->game_state.end_condition)
		{
			cursor_position(aaa->item.endfood.x, aaa->item.endfood.y);
			wprintf(L"%c", aaa->item.endfood.looks);
		}
		return;
	}
	while (1)
	{
		int pos_x = rand() % 30 * 2;
		int pos_y = rand() % 30;
		if (check(aaa, pos_x, pos_y) == 0)
		{
			queue_push(aaa->item.food.distri, pos_x, pos_y);
			queue_delete_one(aaa->item.food.distri,aaa->snack.next_pos_x,aaa->snack.next_pos_y);
			cursor_position(pos_x, pos_y);
			wprintf(L"%c", aaa->item.food.looks);
			break;
		}
		else
			continue;
	}
	while(aaa->game_state.score >= aaa->game_state.end_condition)
	{
		cursor_position(aaa->item.endfood.x, aaa->item.endfood.y);
		printf("  ");
		int pos_x = rand() % 30 * 2;
		int pos_y = rand() % 30;
		if (check(aaa, pos_x, pos_y) == 0)
		{
			aaa->item.endfood.x = pos_x;
			aaa->item.endfood.y = pos_y;
			cursor_position(pos_x, pos_y);
			wprintf(L"%c", aaa->item.endfood.looks);
			break;
		}
		else
			continue;
	}
}

void barrier_effect(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.score -= aaa->game_state.food_score;
	queue_delete_one(aaa->item.barrier.distri, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	snack_delete_tail(aaa);
	if (queue_empty(aaa->snack.body))
	{
		aaa->game_state.state = fit_by_barrier;
		return;
	}
	snack_delete_tail(aaa);
}

void wall_effect(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.state = fit_by_wall;
}

void endfood_effect(snackad_about* aaa)
{
	assert(aaa);
	if (aaa->game_state.level_num != 0)
		aaa->game_state.level_ok[aaa->game_state.level_num - 1] = 1;
	else
		aaa->game_state.level_ok[3] = 1;
	aaa->game_state.state = victory;
}

void portal_effect(snackad_about* aaa)
{
	assert(aaa);
	cursor_position(aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	printf("  ");
	if (aaa->game_state.level_num == 0)
	{
		int x = 0;
		int y = 0;
		listnode* temp = queue_find_one(aaa->item.portal.distri, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
		if (temp != NULL)
		{
			x = temp->x;
			y = temp->y;
			queue_delete_one(aaa->item.portal.distri, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
			aaa->snack.next_pos_x = x;
			aaa->snack.next_pos_y = y;
			queue_delete_one(aaa->item.portal.distri, x, y);
			snack_delete_tail(aaa);
		}
		return;
	}
	queue_delete_one(aaa->item.portal.distri, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	aaa->snack.next_pos_x = aaa->item.portal.distri->start->x;
	aaa->snack.next_pos_y = aaa->item.portal.distri->start->y;
	queue_delete_one(aaa->item.portal.distri, aaa->item.portal.distri->start->x, aaa->item.portal.distri->start->y);
	snack_delete_tail(aaa);
}

void snack_effect(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.state = fit_by_myself;
}

void snack_delete_tail(snackad_about* aaa)
{
	assert(aaa);
	cursor_position(aaa->snack.body->start->x, aaa->snack.body->start->y);
	printf("  ");
	queue_pop(aaa->snack.body);
}

void encounter(snackad_about* aaa, int check_num)
{
	assert(aaa);
	if (check_num==1)
		aaa->item.wall.effect(aaa);
	else if (check_num == 2)
		aaa->item.food.effect(aaa);
	else if (check_num == 3)
		aaa->item.barrier.effect(aaa);
	else if (check_num == 4)
		aaa->item.portal.effect(aaa);
	else if (check_num == 5)
		aaa->snack.effect(aaa);
	else if (check_num == 6)
		aaa->item.endfood.effect(aaa);
	else
		snack_delete_tail(aaa);
}

void status_update(snackad_about* aaa)
{
	assert(aaa);
	cursor_position(77, 10);
	printf("                ");
	cursor_position(77, 10);
	printf("%d", aaa->game_state.score);
	cursor_position(81, 12);
	printf("                ");
	cursor_position(81, 12);
	printf("%d", aaa->game_state.food_score);
}

wchar_t random_skin(snackad_about* aaa)
{
	assert(aaa);
	int i = rand() % 300;
	const wchar_t common_chars[] = {L'一', L'二', L'三', L'四', L'五', L'六', L'七', L'八', L'九', L'十',L'人', L'口', L'手', L'足', L'头', L'耳', L'目', L'心', L'牙', L'舌',L'大', L'小', L'多', L'少', L'高', L'低', L'上', L'下', L'左', L'右',L'前', L'后', L'里', L'外', L'中', L'间', L'旁', L'边', L'东', L'西',L'南', L'北', L'日', L'月', L'星', L'天', L'地', L'山', L'水', L'火',		L'风', L'云', L'雨', L'雪', L'雷', L'电', L'春', L'夏', L'秋', L'冬',		L'白', L'黑', L'红', L'绿', L'黄', L'蓝', L'金', L'木', L'土', L'生',L'死', L'老', L'少', L'长', L'男', L'女', L'父', L'母', L'儿', L'子',L'兄', L'弟', L'姐', L'妹', L'我', L'你', L'他', L'她', L'们', L'这',L'那', L'哪', L'谁', L'有', L'无', L'是', L'非', L'好', L'坏', L'对',L'错', L'真', L'假', L'美', L'丑', L'善', L'恶', L'爱', L'恨', L'情',L'工', L'农', L'商', L'学', L'兵', L'医', L'法', L'政', L'文', L'武',L'吃', L'喝', L'穿', L'戴', L'住', L'行', L'走', L'跑', L'跳', L'飞',L'看', L'听', L'说', L'读', L'写', L'画', L'唱', L'笑', L'哭', L'叫',L'开', L'关', L'出', L'入', L'进', L'退', L'来', L'去', L'起', L'落',L'升', L'降', L'动', L'静', L'快', L'慢', L'强', L'弱', L'硬', L'软',L'轻', L'重', L'松', L'紧', L'冷', L'热', L'温', L'凉', L'干', L'湿',L'新', L'旧', L'古', L'今', L'长', L'短', L'宽', L'窄', L'厚', L'薄',L'方', L'圆', L'直', L'曲', L'正', L'反', L'早', L'晚', L'朝', L'夕',L'夜', L'晨', L'年', L'月', L'时', L'分', L'秒', L'家', L'门', L'窗',L'墙', L'房', L'屋', L'楼', L'台', L'路', L'桥', L'车', L'船', L'机',L'笔', L'墨', L'纸', L'砚', L'书', L'画', L'诗', L'词', L'歌', L'舞',L'花', L'草', L'树', L'木', L'虫', L'鱼', L'鸟', L'兽', L'马', L'牛',L'羊', L'鸡', L'狗', L'猪', L'猫', L'鼠', L'龙', L'虎', L'蛇', L'兔',L'国', L'民', L'城', L'乡', L'市', L'村', L'校', L'师', L'课', L'本',L'知', L'识', L'理', L'想', L'意', L'志', L'信', L'念', L'精', L'神',L'勇', L'气', L'智', L'慧', L'工', L'作', L'劳', L'动', L'生', L'活',L'幸', L'福', L'安', L'康', L'平', L'吉', L'祥', L'喜', L'庆', L'欢',L'乐', L'友', L'好', L'和', L'团', L'结', L'谦', L'诚', L'宽', L'容',L'尊', L'敬', L'孝', L'顺', L'礼', L'貌', L'文', L'明', L'干', L'净'};
	aaa->snack.looks = common_chars[i];
	return common_chars[i];
}

void decide_skin(snackad_about* aaa)
{
	assert(aaa);
	if (aaa->game_state.used_skin == 0)
	{
		aaa->snack.looks = L'●';
	}
	else if (aaa->game_state.used_skin == 2)
	{
		random_skin(aaa);
	}
	else if (aaa->game_state.used_skin == 1)
	{
		if (aaa->snack.direct == up)
		{
			aaa->snack.looks = L'^';
		}
		else if (aaa->snack.direct == down)
		{
			aaa->snack.looks = L'V';
		}
		else if (aaa->snack.direct == left)
		{
			aaa->snack.looks = L'<';
		}
		else if (aaa->snack.direct == right)
		{
			aaa->snack.looks = L'>';
		}
	}
}

void max_score_update(snackad_about* aaa)
{
	assert(aaa);
	if (aaa->game_state.level_num == 0)
	{
		if (aaa->game_state.score > aaa->game_state.level_max_score[3])
			aaa->game_state.level_max_score[3] = aaa->game_state.score;
		return;
	}
	if (aaa->game_state.score > aaa->game_state.level_max_score[aaa->game_state.level_num - 1])
		aaa->game_state.level_max_score[aaa->game_state.level_num - 1] = aaa->game_state.score;
}

int calculate_money(snackad_about* aaa)
{
	assert(aaa);
	int money = { 0 };
	int all = 0;
	for (int i = 0; i < 3; i++)
	{
		money += (aaa->game_state.level_max_score[i] > 60000 ? 60000 : aaa->game_state.level_max_score[i]);
	}
	money /= 10000;
	money -= aaa->game_state.skin_ok[0] * 4 + aaa->game_state.skin_ok[1] * 6;
	return money;
}

void skin_printf(snackad_about* aaa)
{
	assert(aaa);
	system("cls");
	cursor_position(45, 21);
	printf("(金币数:%d)", calculate_money(aaa));
	cursor_position(20, 13);
	printf("经典皮肤");
	cursor_position(46, 13);
	printf("棱角向行");
	cursor_position(72, 13);
	printf("汉文博考");
	cursor_position(21, 14);
	printf("  √");
	cursor_position(47, 14);
	if (aaa->game_state.skin_ok[0] == 0)
	{
		wprintf(L" (4币)");
	}
	else
		printf("  √");
	cursor_position(73, 14);
	if (aaa->game_state.skin_ok[1] == 0)
	{
		wprintf(L" (6币)");
	}
	else
		printf("  √");
	before_skin(aaa);
	printf(">当前使用<");
	cursor_position(29, 23);
	wprintf(L"%s", L"(左右键控制指向，Enter使用/购买，Backspace退出)");

}

void cal_snack_next_pos(snackad_about* aaa)
{
	assert(aaa);
	aaa->snack.next_pos_x = aaa->snack.body->end->x;
	aaa->snack.next_pos_y = aaa->snack.body->end->y;
	if (aaa->snack.direct == up)
		aaa->snack.next_pos_y -= 1;
	else if (aaa->snack.direct == down)
		aaa->snack.next_pos_y += 1;
	else if (aaa->snack.direct == left)
		aaa->snack.next_pos_x -= 2;
	else if (aaa->snack.direct == right)
		aaa->snack.next_pos_x += 2;
}

void before_skin(snackad_about* aaa)
{
	assert(aaa);
	if (aaa->game_state.used_skin == 0)
		cursor_position(19, 11);
	else if (aaa->game_state.used_skin == 1)
		cursor_position(45, 11);
	else
		cursor_position(71, 11);
}

void skin_show(snackad_about* aaa, int pos)
{
	assert(aaa);
	snackad_snack_init(aaa, pos - 6, 3);
	if(pos==23)
	queue_printf(aaa->snack.body, L'●', 0);
	else if (pos == 49)
	queue_printf(aaa->snack.body, L'V', 0);
	else if(pos==75)
	{
		listnode* temp = aaa->snack.body->start;
		while (temp != NULL)
		{
			random_skin(aaa);
			cursor_position(temp->x, temp->y);
			wprintf(L"%c", aaa->snack.looks);
			temp = temp->next;
		}
	}
}

void skin_show_break(snackad_about* aaa, int pos_x)
{
	assert(aaa);
	queue_printf(aaa->snack.body,L' ', 0);
	queue_destory(&aaa->snack.body);
}

void skin_show_move(snackad_about* aaa,int pos_x)
{
	assert(aaa);
	cal_snack_next_pos(aaa);
	snack_delete_tail(aaa);
	cursor_position(aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	skin_decide_direction(aaa, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	if (pos_x == 23)
	{
		aaa->snack.looks = L'●';
	}
	else if (pos_x == 49)
	{
		if (aaa->snack.direct == up)
		{
			aaa->snack.looks = L'^';
		}
		else if (aaa->snack.direct == down)
		{
			aaa->snack.looks = L'V';
		}
		else if (aaa->snack.direct == left)
		{
			aaa->snack.looks = L'<';
		}
		else if (aaa->snack.direct == right)
		{
			aaa->snack.looks = L'>';
		}
	}
	else
	{
		random_skin(aaa);
	}
	wprintf(L"%c", aaa->snack.looks);
	queue_push(aaa->snack.body, aaa->snack.next_pos_x, aaa->snack.next_pos_y);
	Sleep(aaa->snack.speed);
}

void skin_decide_direction(snackad_about* aaa, int pos_x, int pos_y)
{
	assert(aaa);
	if ((pos_x == 17 || pos_x == 69 || pos_x == 43 )&& pos_y == 9)
	{
		aaa->snack.direct = right;
	}
	else if ((pos_x == 17 || pos_x == 69 || pos_x == 43) && pos_y == 3)
	{
		aaa->snack.direct = down;
	}
	else if ((pos_x == 29 || pos_x == 81 || pos_x == 55 )&& pos_y == 3)
	{
		aaa->snack.direct = left;
	}
	else if ((pos_x == 29 || pos_x == 81 || pos_x == 55 )&& pos_y == 9)
	{
		aaa->snack.direct = up;
	}
}

void my_level_printf(snackad_about* aaa)
{
	assert(aaa);
	system("cls");
	cursor_position(30, 13);
	printf("·设计关卡·");
	cursor_position(61, 13);
	printf("·试炼关卡·");
	cursor_position(30, 22);
	wprintf(L"%s", L"(左右键控制指向，Enter进入，Backspace退出)");
}

void play_level(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.level_num = 0;
	int end=play_level_printf();
	cursor_position(0, 4);
	printf(" >");
	int pos_y = 4;
	while (1)
	{
		if (key_press(VK_UP))
		{
			cursor_position(0, pos_y);
			printf("  ");
			pos_y = (pos_y == 4 ? end : pos_y - 1);
			cursor_position(0, pos_y);
			printf(" >");
		}
		else if (key_press(VK_DOWN))
		{
			cursor_position(0, pos_y);
			printf("  ");
			pos_y = (pos_y == end ? 4 : pos_y + 1);
			cursor_position(0, pos_y);
			printf(" >");
		}
		else if (key_press(0x44))
		{
			if (pos_y != end)
			{
				char old_name[20];
				char new_name[20];
				remove(get_file_name(old_name, pos_y-4));
				int y = pos_y;
				while (y != end-1)
				{
					rename(get_file_name(old_name, y - 3), get_file_name(new_name, y - 4));
					y++;
				}
				system("cls");
				end = play_level_printf();
				cursor_position(0, pos_y);
				printf(" >");
			}
		}
		else if (key_press(VK_RETURN))
		{
			if (pos_y != end)
			{
				play_level_go(aaa, pos_y - 4);
				destory_stack_queue(aaa);
				play_level_printf();
				cursor_position(0, pos_y);
				printf(" >");
			}
		}
		else if (key_press(VK_BACK))
		{
			break;
		}
	}
}

void made_level(snackad_about* aaa)
{
	assert(aaa);
	aaa->game_state.level_num = 0;
	snackad_init(aaa);
	made_level_printf(aaa);
	int x = 2;
	int y = 1;
	int a = 0;
	char arr[32][30] = { 0 };
	for (int i = 0; i < 32; i++)
	{
		for (int q = 0; q < 30; q++)
		{
			arr[i][q] = ' ';
		}
	}
	while (1)
	{
		if (key_press(VK_UP))
		{
			if (arr[x / 2][y] == ' ')
			{
				cursor_position(x, y);
				printf("  ");
			}
			y = (y == 1 ? 1 : y - 1);
			if (arr[x / 2][y] == ' ')
			{
				cursor_position(x, y);
				wprintf(L"×");
			}
		}
		else if (key_press(VK_LEFT))
		{
			if (arr[x/2][y] == ' ')
			{
				cursor_position(x, y);
				printf("  ");
			}
			x = (x == 2 ? 2 : x - 2);
			if (arr[x / 2][y] == ' ')
			{
				cursor_position(x, y);
				wprintf(L"×");
			}
		}
		else if (key_press(VK_RIGHT))
		{
			if (arr[x/2][y] == ' ')
			{
				cursor_position(x, y);
				printf("  ");
			}
			x = (x == 62 ? 62 : x + 2);
			if (arr[x / 2][y] == ' ')
			{
				cursor_position(x, y);
				wprintf(L"×");
			}
		}
		else if (key_press(VK_DOWN))
		{
			if (arr[x/2][y] == ' ')
			{
				cursor_position(x, y);
				printf("  ");
			}
			y = (y == 28 ? 28 : y + 1);
			if (arr[x / 2][y] == ' ')
			{
				cursor_position(x, y);
				wprintf(L"×");
			}
		}
		else if (key_press(0x57))
		{
			cursor_position(x, y);
			wprintf(L"%c",aaa->item.wall.looks);
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = 'w';
		}
		else if (key_press(0x42))
		{
			cursor_position(x, y);
			wprintf(L"%c", aaa->item.barrier.looks);
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = 'b';
		}
		else if (key_press(0x46))
		{
			cursor_position(x, y);
			wprintf(L"%c", aaa->item.food.looks);
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = 'f';
		}
		else if (key_press(0x53))
		{
			cursor_position(x, y);
			decide_skin(aaa);
			wprintf(L"%c", aaa->snack.looks);
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = 's';
		}
		else if (key_press(0x50))
		{
			cursor_position(x, y);
			wprintf(L"%c", aaa->item.portal.looks);
			if(arr[x / 2][y] != 'p')
			queue_push(aaa->item.portal.distri, x, y);
			arr[x / 2][y] = 'p';
		}
		else if (key_press(0x44))
		{
			cursor_position(x, y);
			wprintf(L" ");
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = ' ';
		}
		else if (key_press(0x45))
		{
			cursor_position(x, y);
			wprintf(L"%c", aaa->item.endfood.looks);
			if (arr[x / 2][y] == 'p')
			{
				queue_delete_one(aaa->item.portal.distri, x, y);
			}
			arr[x / 2][y] = 'e';
		}
		else if (key_press(VK_BACK))
		{
			break;
		}
		else if (key_press(VK_RETURN))
		{
			a=check_made_if_ok(arr);
			if (a == 0)
			{
				put_in_snackad(aaa, arr);
				scanf_another_attribute(aaa);
				attribute_put_in_file(aaa);
				break;
			}
		}
	}
}

void made_level_printf(snackad_about* aaa)
{
	assert(aaa);
	system("cls");
	for (int i = 0; i <= 64; i += 2)
	{
		for (int j = 0;j<=29; j += 29)
		{
			cursor_position(i, j);
			wprintf(L"%c", aaa->item.wall.looks);
		}
	}
	for (int i = 0; i <= 64; i += 64)
	{
		for (int j = 0; j < 30; j += 1)
		{
			cursor_position(i, j);
			wprintf(L"%c", aaa->item.wall.looks);
		}
	}
	cursor_position(2,1);
	wprintf(L"×");
	cursor_position(66, 4);
	printf("×所指向的地方可以放置");
	cursor_position(66, 6);
	printf("可以通过上下左右键控制×的指向");
	cursor_position(66, 8);
	printf("W:放置墙    B:放置阻拦");
	cursor_position(66, 9);
	printf("F:放置食物  P:放置传送阵");
	cursor_position(66, 10);
	printf("S:放置蛇    D:删除放置的东西");
	cursor_position(66, 11);
	printf("E:放置终止食物");
	cursor_position(66, 12);
	printf("Backspace:退出  Enter:结束放置");
	cursor_position(66,14);
	printf("->相邻放置的传送阵会互相传送");
	cursor_position(66, 16);
	printf("->放食物多少代表场上每刻存在的数目");
	cursor_position(66, 18);
	printf("->吃一个食物就会随机出现一个");
	cursor_position(66, 20);
	printf("->自设关卡 蛇初始长均为一");
}

int check_made_if_ok(char arr[32][30])
{
	assert(arr);
	int a = 0;
	int portal_num = 0;
	int snack_num = 0;
	int end_food_num = 0;
	for (int i = 0; i < 32; i++)
	{
		for (int q = 0; q < 30; q++)
		{
			if (arr[i][q] == 'p')
				portal_num++;
			if (arr[i][q] == 's')
				snack_num++;
			if (arr[i][q] == 'e')
				end_food_num++;
		}
	}
	if (snack_num == 0)
	{
		a=1;
	}
	else if (portal_num % 2 != 0)
	{
		a=2;
	}
	else if (snack_num > 1)
	{
		a = 3;
	}
	else if (end_food_num != 1)
	{
		a = 4;
	}
	else
		return 0;
	if (a != 0)
	{
		if (a == 1)
		{
			cursor_position(66, 23);
			printf("生成地图错误!");
			cursor_position(66, 24);
			printf("错误原因:未放置蛇");
		}
		else if (a == 2)
		{
			cursor_position(66, 23);
			printf("生成地图错误!");
			cursor_position(66, 24);
			printf("错误原因:传送阵放置奇数个");
		}
		else if (a == 3)
		{
			cursor_position(66, 23);
			printf("生成地图错误!");
			cursor_position(66, 24);
			printf("错误原因:放置多个蛇");
		}
		else if (a ==4)
		{
			cursor_position(66, 23);
			printf("生成地图错误!");
			cursor_position(66, 24);
			printf("错误原因:未放置终止食物或放置多个");
		}
		cursor_position(66, 25);
		system("pause");
		cursor_position(66, 23);
		printf("                          ");
		cursor_position(66, 24);
		printf("                                ");
		cursor_position(66, 25);
		printf("                          ");
	}
	return -1;
}

void put_in_snackad(snackad_about* aaa, char arr[32][30])
{
	assert(aaa && arr);
	for (int i = 0; i < 32; i++)
	{
		for (int q = 0; q < 30; q++)
		{
			if (arr[i][q] == 'w')
				stack_push(aaa->item.wall.distri, i * 2, q);
			else if (arr[i][q] == 'b')
				queue_push(aaa->item.barrier.distri, i * 2, q);
			else if (arr[i][q] == 'f')
				queue_push(aaa->item.food.distri, i * 2, q);
			else if (arr[i][q] == 's')
				queue_push(aaa->snack.body, i * 2, q);
			else if (arr[i][q] == 'e')
			{
				aaa->item.endfood.x = i * 2;
				aaa->item.endfood.y = q;
			}
		}
	}
}

void scanf_another_attribute(snackad_about* aaa)
{
	assert(aaa);
	scanf_another_printf();
	int y = 2;
	int arr[5] = { 0 };
	while (1)
	{
		if (key_press(VK_SPACE))
		{
			if (y == 2)
			{
				cursor_position(8, 12);
				clear_buf_press();
				cursor_show();
				scanf("%d", &aaa->snack.speed);
				clear_buf_scanf();
				cursor_hide();
				cursor_position(8, 12);
				printf("                   ");
				cursor_position(58, 2);
				printf("                  ");
				cursor_position(58, 2);
				printf("=》%d", aaa->snack.speed);
				arr[0] = -1;
			}
			else if (y == 4)
			{
				cursor_position(8, 12);
				clear_buf_press();
				cursor_show();
				int direct = 0;
				scanf("%d",&direct);
				aaa->snack.direct = direct % 4;
				clear_buf_scanf();
				cursor_hide();
				cursor_position(8, 12);
				printf("                ");
				cursor_position(39, 4);
				printf("                   ");
				cursor_position(39, 4);
				printf("=》%d", aaa->snack.direct);
				arr[1] = -1;
			}
			else if (y == 6)
			{
				cursor_position(8, 12);
				clear_buf_press();
				cursor_show();
				scanf("%d", &aaa->game_state.end_condition);
				clear_buf_scanf();
				cursor_hide();
				cursor_position(8, 12);
				printf("               ");
				cursor_position(16, 6);
				printf("              ");
				cursor_position(16, 6);
				printf("=》%d", aaa->game_state.end_condition);
				arr[2] = -1;
			}
			else if (y == 8)
			{
				cursor_position(8, 12);
				clear_buf_press();
				cursor_show();
				scanf("%d", &aaa->game_state.food_score);
				clear_buf_scanf();
				cursor_hide();
				cursor_position(8, 12);
				printf("               ");
				cursor_position(40, 8);
				printf("                  ");
				cursor_position(40, 8);
				printf("=》%d", aaa->game_state.food_score);
				arr[3] = -1;
			}
			else if (y == 10)
			{
				cursor_position(8, 12);
				clear_buf_press();
				cursor_show();
				scanf("%s", aaa->game_state.level_name);
				clear_buf_scanf();
				cursor_hide();
				cursor_position(8, 12);
				printf("                        ");
				cursor_position(16, 10);
				printf("                  ");
				cursor_position(16, 10);
				printf("=》%s", aaa->game_state.level_name);
				arr[4] = -1;
			}
		}
		else if (key_press(0x44))
		{
			int i = 0;
			for (i = 0; i < 5; i++)
			{
				if (arr[i] != -1)
				{
					cursor_position(0, 16);
					printf("存在有未输入的对象，请检查!");
					cursor_position(0, 17);
					system("pause");
					break;
				}
			}
			if (i == 5)
			{
				break;
			}
			else
			{
				cursor_position(0, 16);
				printf("                            ");
				cursor_position(0, 17);
				printf("                      ");
			}
		}
		else if (key_press(VK_UP))
		{
			cursor_position(0, y);
			printf("  ");
			y = (y == 2 ? 10 : y - 2);
			cursor_position(0, y);
			printf("->");
		}
		else if (key_press(VK_DOWN))
		{
			cursor_position(0, y);
			printf("  ");
			y = (y == 10 ? 2 : y + 2);
			cursor_position(0, y);
			printf("->");
		}
	}
}

void scanf_another_printf()
{
	system("cls");
	cursor_position(0, 0);
	printf("属性输入界面:");
	cursor_position(0, 2);
	printf("->");
	cursor_position(3, 2);
	printf("输入蛇速度(可以通过加速减速+-100 越小越快 参考值:200)");
	cursor_position(3, 4);
	printf("输入蛇初始方向(0.上 1.下 2.左 3.右)");
	cursor_position(3, 6);
	printf("输入终止分数");
	cursor_position(3, 8);
	printf("输入食物分数(可以通过加速减速+-1000)");
	cursor_position(3, 10);
	printf("输入关卡名字");
	cursor_position(0, 12);
	printf("输入台:");
	cursor_position(0, 14);
	printf("(空格键开始输入 Enter结束输入 D结束全部输入)");
}

void clear_buf_press()
{
	while (_kbhit())
	{
		_getch();
	}
}

void clear_buf_scanf()
{
	char ch;
	while ((ch = getchar()) != EOF&&ch!='\n');
}

void attribute_put_in_file(snackad_about* aaa)
{
	char name[20];
	FILE* pf = fopen(find_null_file(name), "w");
	another_write_to_file(aaa,pf,0,0);
	stack_write_to_file(aaa->item.wall.distri, pf);
	queue_write_to_file(aaa->item.barrier.distri, pf);
	queue_write_to_file(aaa->item.food.distri, pf);
	queue_write_to_file(aaa->item.portal.distri, pf);
	queue_write_to_file(aaa->snack.body, pf);
	fclose(pf);
}

const char* find_null_file(char name[20])
{
	FILE* pf;
	for (int i = 0; i < 18; i++)
	{
		pf = fopen(get_file_name(name,i), "r");
		if (pf == NULL)
		{
			return get_file_name(name,i);
		}
		fclose(pf);
	}
	return NULL;
}

char* get_file_name(char name[20],int i)
{
	sprintf(name, "mylevel%d.txt", i);
	return name;
}

void another_write_to_file(snackad_about* aaa, FILE* pf,int ok_or_not,int max_num)
{
	fprintf(pf, "%s\n",aaa->game_state.level_name);
	fprintf(pf, "%d\n", aaa->snack.speed);
	fprintf(pf, "%d\n", aaa->game_state.end_condition);
	fprintf(pf, "%d\n", ok_or_not);
	fprintf(pf, "%d\n", max_num);
	fprintf(pf, "%d\n", aaa->game_state.food_score);
	fprintf(pf, "%d\n", aaa->snack.direct);
	fprintf(pf, "%d %d\n", aaa->item.endfood.x, aaa->item.endfood.y);
}

void delete_file()
{
	char name[20];
	for (int i = 0; i < 18; i++)
	{
		if (!remove(get_file_name(name, i)));
	}
}

int check_if_file_full()
{
	char name[20];
	if (find_null_file(name))
	{
		return 1;
	}
	else
	{
		cursor_position(32, 18);
		printf(">能存储的关卡数已满，请去试炼关卡内删除<");
		cursor_position(43,20);
		system("pause");
		cursor_position(32, 18);
		printf("                                           ");
		cursor_position(40, 20);
		printf("                       ");
		return 0;
	}
}

int play_level_printf()
{
	system("cls");
	cursor_position(0, 0);
	printf("自设关卡列表>>");
	cursor_position(0, 1);
	printf("----------------------------------------------------------------------------------------------------");
	cursor_position(7, 2);
	printf("<关卡名字>");
	cursor_position(24, 2);
	printf("<难度>");
	cursor_position(40, 2);
	printf("<终止分数>");
	cursor_position(59, 2);
	printf("<是否通关>");
	cursor_position(77, 2);
	printf("<最高分数>");
	cursor_position(0, 4);
	char name[20];
	char level_name[100];
	int attibute[5] = { 0 };
	FILE* pf;
	int i;
	double hard_or_easy;
	for (i = 0; i <= 18; i++)
	{
		pf = fopen(get_file_name(name, i), "r");
		if (pf == NULL)
		{
			printf("   <%d>    ", i + 1);
			printf("NULL");
			break;
		}
		else
		{
			printf("   <%d>", i + 1);
			fscanf(pf, "%s", level_name);
			for (int j = 0; j < 5; j++)
			{
				fscanf(pf, "%d", &attibute[j]);
			}
			cursor_position(9, i+4);
			printf("%s", level_name);
			cursor_position(26, i + 4);
			hard_or_easy = ((400-attibute[0]) / 200.0) + (attibute[1]/(double)attibute[4]) / 20.0;
			if (hard_or_easy < 1.8)
				printf("易");
			else if (hard_or_easy >=1.8&& hard_or_easy <=2.2)
				printf("中");
			else
				printf("难");
			cursor_position(42, i + 4);
			printf("%d", attibute[1]);
			cursor_position(63, i + 4);
			attibute[2] == 0 ? wprintf(L"%c", L'×') : wprintf(L"%c", L'√');
			cursor_position(81, i + 4);
			printf("%d\n", attibute[3]);
			fclose(pf);
		}
	}
	if(pf!=NULL)
	fclose(pf);
	cursor_position(0, 24);
	printf("=》Enter:进入关卡 D:删除当前自设关卡 Backspace:退出当前界面");
	return i+4;
}

void play_level_go(snackad_about* aaa,int file_pos)
{
	assert(aaa);
	snackad_init(aaa);
	play_level_init(aaa,file_pos);
	map_printf(aaa, 10);
	stop_gameinterface();
	while (aaa->game_state.state == normal)
	{
		if (if_press(aaa) == -1)
			break;
		status_update(aaa);
		snack_move(aaa);
		Sleep(aaa->snack.speed);
	}
	end_game_printf(aaa);
	change_file(aaa,file_pos);
}

void play_level_init(snackad_about* aaa, int file_pos)
{
	char name[20];
	FILE* pf = fopen(get_file_name(name, file_pos), "r");
	if (pf == NULL)
		return;
	file_write_to_another(aaa, pf);
	file_write_to_stack(aaa->item.wall.distri, pf);
	file_write_to_queue(aaa->item.barrier.distri, pf);
	file_write_to_queue(aaa->item.food.distri, pf);
	file_write_to_queue(aaa->item.portal.distri, pf);
	file_write_to_queue(aaa->snack.body, pf);
	wall_made_y(aaa->item.wall.distri, 64, 0, 29);
	wall_made_x(aaa->item.wall.distri, 0, 62, 0);
	wall_made_y(aaa->item.wall.distri, 0, 1, 29);
	wall_made_x(aaa->item.wall.distri, 2, 62, 29);
	fclose(pf);
}

void file_write_to_another(snackad_about* aaa, FILE* pf)
{
	fscanf(pf, "%s", aaa->game_state.level_name);
	fscanf(pf, "%d", &aaa->snack.speed);
	fscanf(pf, "%d", &aaa->game_state.end_condition);
	fscanf(pf, "%d", &aaa->game_state.level_ok[3]);
	fscanf(pf, "%d", &aaa->game_state.level_max_score[3]);
	fscanf(pf, "%d", &aaa->game_state.food_score);
	fscanf(pf, "%d", &aaa->snack.direct);
	fscanf(pf, "%d %d", &aaa->item.endfood.x, &aaa->item.endfood.y);
}

void change_file(snackad_about* aaa, int file_pos)
{
	int ok_or_not = aaa->game_state.level_ok[3];
	int max_score = aaa->game_state.level_max_score[3];
	destory_stack_queue(aaa);
	snackad_init(aaa);
	char name[20];
	FILE* pf = fopen(get_file_name(name, file_pos), "r");
	if (pf == NULL)
		return;
	file_write_to_another(aaa, pf);
	file_write_to_stack(aaa->item.wall.distri, pf);
	file_write_to_queue(aaa->item.barrier.distri, pf);
	file_write_to_queue(aaa->item.food.distri, pf);
	file_write_to_queue(aaa->item.portal.distri, pf);
	file_write_to_queue(aaa->snack.body, pf);
	fclose(pf);
	pf = fopen(get_file_name(name, file_pos), "w");
	another_write_to_file(aaa, pf,ok_or_not , max_score);
	stack_write_to_file(aaa->item.wall.distri, pf);
	queue_write_to_file(aaa->item.barrier.distri, pf);
	queue_write_to_file(aaa->item.food.distri, pf);
	queue_write_to_file(aaa->item.portal.distri, pf);
	queue_write_to_file(aaa->snack.body, pf);
	fclose(pf);
}