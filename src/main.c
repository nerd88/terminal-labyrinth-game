#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <Windows.h>

#define TICK 64

#define KEY_EXIT() GetAsyncKeyState(VK_ESCAPE)

#define KEY_LEFT()  (GetAsyncKeyState((unsigned char)'A')) || (GetAsyncKeyState(VK_LEFT) )
#define KEY_RIGHT() (GetAsyncKeyState((unsigned char)'D')) || (GetAsyncKeyState(VK_RIGHT))
#define KEY_DOWN()  (GetAsyncKeyState((unsigned char)'S')) || (GetAsyncKeyState(VK_DOWN) )
#define KEY_UP()    (GetAsyncKeyState((unsigned char)'W')) || (GetAsyncKeyState(VK_UP)   )

#define MAXSIZE 30

typedef struct {
	float x;
	float y;
} vec2;

typedef struct {
	char character;
	float speed; // pixels per tick
	vec2 position;
} plr;

typedef struct {
	char chartable[MAXSIZE][MAXSIZE];
	vec2 spawn;
	vec2 exit ;
	plr* player;
} map_t;

static bool vec2_is_valid(const vec2 pos)
{
	return pos.x < MAXSIZE && pos.y < MAXSIZE;
}

static bool vec2_are_equal(const vec2 pos1, const vec2 pos2)
{
	return pos1.x == pos2.x && pos2.y;
}

static char map_get_cell(map_t* map, const vec2 pos)
{
	return vec2_is_valid(pos) ? map->chartable[(int)pos.y][(int)pos.x] : NULL;
}

static void map_set_cell(map_t* map, const vec2 pos, char newchar)
{
	if (vec2_is_valid(pos))
		map->chartable[(int)pos.y][(int)pos.x] = newchar;
}

static bool map_cell_is_empty(map_t* map, const vec2 pos)
{
	return vec2_is_valid(pos) && map_get_cell(map, pos) == ' ';
}

static void map_init_plr(map_t* map, plr* player)
{
	map->player = player;
	if (map_cell_is_empty(map, map->spawn))
		player->position = map->spawn;
}

int main(void)
{

	/*********************************************
		BEFORE GAME PROCESS, CONFIGURE TERMINAL
		---------------------------------------
		* making cursor invisible;
		* changing terminal name ;
	*********************************************/

	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cursor_info;
	cursor_info.bVisible = FALSE;
	SetConsoleCursorInfo(h, &cursor_info);

	plr player = { '$', 6.5f };
	size_t actualH = 0, actualW = 0;
	map_t map =
	{
		{
			"#############",
			"# # ####    #",
			"# #     #   #",
			"#   # ##### #",
			"# # # #   # #",
			"# # # ### # #",
			"# #   # # # #",
			"# #     # # #",
			"#############",
		},
		{ 1,1 },
		{ 5,5 }
	};
	map_init_plr(&map, &player);

	float unit = map.player->speed / (1000 / TICK);

	// counting columns and rows of given map
	size_t rows = 0;
	size_t cols = 0;

	while (rows < MAXSIZE && map.chartable[rows][0] != '\0') 
	{
		rows++;
		cols = strlen(map.chartable[rows]) > cols ? strlen(map.chartable[rows]) : cols;
	}
			
	/*
		GAME CYCLE:
		1. input  - check all inputs from keyboard
		2. update - update data
		3. render - render the map and player
	*/
	system("cls");

	while (1 || !KEY_EXIT())
	{
		map_set_cell(&map, map.player->position, ' ');
		
		if (KEY_LEFT() && map_cell_is_empty(&map, (vec2) { map.player->position.x - unit, map.player->position.y }))
			map.player->position.x -= unit;
		if (KEY_RIGHT() && map_cell_is_empty(&map, (vec2) { map.player->position.x + unit, map.player->position.y }))
			map.player->position.x += unit;
		if (KEY_DOWN() && map_cell_is_empty(&map, (vec2) { map.player->position.x, map.player->position.y + unit }))
			map.player->position.y += unit;
		if (KEY_UP() && map_cell_is_empty(&map, (vec2) { map.player->position.x, map.player->position.y - unit}))
			map.player->position.y -= unit;

		map_set_cell(&map, map.player->position, '$');

		for (int i = 0; i < rows; i++)
			puts(map.chartable[i]);

		Sleep( 1000 / TICK ); // tickrate

		SetConsoleCursorPosition(h, (COORD) { 0, 0 });
	}

	return EXIT_SUCCESS;
}