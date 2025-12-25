#include <iostream>
#include <fstream>
#include <Windows.h>
#include <thread>
#include <stdio.h>
#include <conio.h>
#include <mmsystem.h>
#include <io.h>
#include <fcntl.h>
#include <string>

using namespace std;

void FixConsoleWindow() {
	HWND consoleWindow = GetConsoleWindow();
	LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
	style = style & ~(WS_MAXIMIZEBOX) & ~(WS_THICKFRAME);
	SetWindowLong(consoleWindow, GWL_STYLE, style);
}

void Color(int color) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void GotoXY(int x, int y) {
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
	CONSOLE_CURSOR_INFO cursor;
	cursor.dwSize = 100;
	cursor.bVisible = false;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
}

void GameMusic(bool music) {
	if (music == true)
		PlaySound(TEXT("game.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
	else
		PlaySound(TEXT(" "), NULL, SND_ASYNC);
}

void MenuMusic(bool music) {
	if (music == true)
		PlaySound(TEXT("music.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
	else
		PlaySound(TEXT(" "), NULL, SND_ASYNC);
}

#define MAX_SNAKE_SIZE 10
#define MAX_SIZE_FOOD 4
#define MAX_SPEED 20

POINT snake[10];
POINT food[4];
int map[19][69];
int CHAR_LOCK;
int MOVING;
int SPEED;
int HEIGHT_CONSOLE = 20, WIDTH_CONSOLE = 70, height = 4, width = 3;
int FOOD_INDEX;
int SIZE_SNAKE;
int STATE;
int DIEM = 0;
bool NEWLEVEL = false;
bool DRAWMAP = false;
bool MOVING_TO_NEW = false;
int MAP = 1;
bool WINGAME = false;
bool menuMusic = true, gameMusic = true;
string SAVEGAME_LIST = "saveGameList.txt";
string SAVESCORE_LIST = "saveScoreList.txt";

bool IsValid(int x, int y) {
	if (map[y - height - 1][x - width - 1] == 1)
		return false;
	for (int i = 0; i < SIZE_SNAKE; i++) {
		if (snake[i].x == x && snake[i].y == y)
			return false;
	}
	return true;
}

void GenerateFood() {
	int x, y;
	srand(time(NULL));
	for (int i = 0; i < MAX_SIZE_FOOD; i++) {
		do {
			x = rand() % (WIDTH_CONSOLE - 1) + (width + 1);
			y = rand() % (HEIGHT_CONSOLE - 1) + (height + 1);
		} while (IsValid(x, y) == false);
		food[i] = { x,y };
	}
}
void readMap(int number) {
	string fileName = "Map" + to_string(number) + ".txt";
	ifstream inputFile(fileName);
	while (!inputFile.eof()) {
		for (int i = 0; i < 19; i++) {
			for (int j = 0; j < 69; j++) {
				inputFile >> map[i][j];
			}
		}
	}
	inputFile.close();
}
void ResetData() {
	CHAR_LOCK = 'A', MOVING = 'D', SPEED = 7; FOOD_INDEX = 0, WIDTH_CONSOLE = 70, HEIGHT_CONSOLE = 20, SIZE_SNAKE = 6, DIEM = 0, MAP = 1;
	snake[0] = { 10,5 }; snake[1] = { 11,5 };
	snake[2] = { 12,5 }; snake[3] = { 13,5 };
	snake[4] = { 14,5 }; snake[5] = { 15,5 };
	GenerateFood();
}
void DrawCustom(int x, int y, int width, int height, const string name) {
	int drawing[20][69];
	ifstream ifs(name);
	while (!ifs.eof()) {
		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				ifs >> drawing[i][j];
			}
		}
	}
	ifs.close();
	GotoXY(x + 1, y + 1);
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (drawing[i][j] == 0)
				Color(240);
				if (drawing[i][j] == 1)
					Color(0);
				if (drawing[i][j] == 2)
					Color(192);
				if (drawing[i][j] == 3)
					Color(64);
				if (drawing[i][j] == 4)
					Color(32);
				if (drawing[i][j] == 5)
					Color(160);
				if (drawing[i][j] == 6)
					Color(96);
				GotoXY(x + 1 + j, y + 1 + i);
				cout << " ";
			
		}
	}
}

void DrawMenu(int x, int y, int width, int height, const string name) {
	int drawing[20][69];
	ifstream ifs(name);
	while (!ifs.eof()) {
		for (int i = 0; i < height; i++) {
			for (int j = 0; j < width; j++) {
				ifs >> drawing[i][j];
			}
		}
	}
	ifs.close();
	GotoXY(x + 1, y + 1);
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (drawing[i][j] != 0) {
				
				GotoXY(x + 1 + j, y + 1 + i);
				cout << " ";
			}
		}
	}
}

void DrawGate() {
	int i = 0;
	for (int j = 0; j < 3; j++) {
		map[i][j] = 1;
	}
	i = 3;
	for (int j = 0; j < 3; j++) {
		map[i][j] = 1;
	}
	i = 15;
	for (int j = 66; j < 69; j++) {
		map[i][j] = 1;
	}
	i = 18;
	for (int j = 66; j < 69; j++) {
		map[i][j] = 1;
	}
	map[1][0] = 2; map[2][0] = 2;
	map[17][68] = 2; map[16][68] = 2;
	Color(111);
	GotoXY(4, 5); cout << "   ";
	GotoXY(4, 8); cout << "   ";
	GotoXY(70, 20); cout << "   ";
	GotoXY(70, 23); cout << "   ";
	Color(192);
	GotoXY(4, 6); cout << " ";
	GotoXY(4, 7); cout << " ";
	GotoXY(72, 21); cout << " ";
	GotoXY(72, 22); cout << " ";
}
void DrawBoard(int x, int y, int width, int height, int curPosX = 0, int curPosY = 0) {
	Color(1);
	GotoXY(x, y); cout << ' ';
	for (int i = 1; i < width; i++) cout << ' ';
	cout << ' ';
	GotoXY(x, height + y); cout << ' ';
	for (int i = 1; i < width; i++) cout << ' ';
	cout << ' ';
	for (int i = y + 1; i < height + y; i++) {
		GotoXY(x, i); cout << ' ';
		GotoXY(x + width, i); cout << ' ';
	}
	Color(111);
	GotoXY(x + 1, y + 1);
	for (int i = 0; i < 19; i++) {
		for (int j = 0; j < 69; j++) {
			if (map[i][j] == 0) {
				Color(240);
				cout << " ";
			}
			if (map[i][j] == 1) {
				Color(111);
				cout << " ";
			}
		}
		GotoXY(x + 1, y + 2 + i);
	}
	GotoXY(curPosX, curPosY);
}

void StartGame(bool load) {
	system("cls");
	system("color f0");
	GameMusic(gameMusic);
	readMap(MAP);
	if (!load) {
		ResetData();
	}
	DrawCustom(75, 1, 31, 12, "Scoreboard_headings.txt");
	DrawCustom(76, 14, 37, 14, "Scoreboard_body.txt");
	DrawCustom(106, 1, 5, 5, to_string(1) + ".txt");
	DrawCustom(106, 7, 5, 5, to_string(0) + ".txt");
	DrawBoard(width, height, WIDTH_CONSOLE, HEIGHT_CONSOLE);
	STATE = 1;
}

//void ExitGame(HANDLE t) {
	//system("cls");
	//TerminateThread(t, 0);
//}
void ExitGame(HANDLE t) {
	COORD coord = { 0, 0 };
	DWORD written;
	system("cls");
	FillConsoleOutputCharacter(GetStdHandle(STD_OUTPUT_HANDLE), ' ', 80 * 25, coord, &written);
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	CloseHandle(t);
	exit(0);
}
void PauseGame(HANDLE t) {
	SuspendThread(t);
}

void Eat() {
	snake[SIZE_SNAKE] = food[FOOD_INDEX];
	if (FOOD_INDEX == MAX_SIZE_FOOD - 1) {
		NEWLEVEL = true;
		DrawGate();
		POINT* newSnake = new POINT[6];
		for (int i = 0; i < 6; i++) {
			newSnake[i] = snake[SIZE_SNAKE - 6 + i];
		}
		FOOD_INDEX = 0;
		food[0] = { (0,0) };
		SIZE_SNAKE = 6;
		for (int i = 0; i < SIZE_SNAKE; i++) {
			snake[i] = newSnake[i];
		}
		delete[] newSnake;
		if (SPEED == MAX_SPEED) SPEED = 1;
		else SPEED++;
	}
	else {
		FOOD_INDEX++;
		SIZE_SNAKE++;
	}
	DIEM++;
	DrawCustom(106, 7, 5, 5, "clear.txt");
	if (DIEM < 10) DrawCustom(106, 7, 5, 5, to_string(DIEM) + ".txt");
	else {
		int a = DIEM / 10;
		int b = DIEM % 10;
		DrawCustom(106, 7, 5, 5, "clear.txt");
		DrawCustom(111, 7, 5, 5, "clear.txt");
		DrawCustom(106, 7, 5, 5, to_string(a) + ".txt");
		DrawCustom(111, 7, 5, 5, to_string(b) + ".txt");
	}
}

void ProcessDead() {
	STATE = 0;
	PlaySound(TEXT("fail.wav"), NULL, SND_FILENAME | SND_ASYNC);
	Color(64);
	GotoXY(snake[SIZE_SNAKE - 1].x, snake[SIZE_SNAKE - 1].y);
	cout << " ";
	Sleep(300);
	GotoXY(snake[SIZE_SNAKE - 1].x + 1, snake[SIZE_SNAKE - 1].y + 1);
	cout << " ";
	GotoXY(snake[SIZE_SNAKE - 1].x - 1, snake[SIZE_SNAKE - 1].y + 1);
	cout << " ";
	GotoXY(snake[SIZE_SNAKE - 1].x + 1, snake[SIZE_SNAKE - 1].y - 1);
	cout << " ";
	GotoXY(snake[SIZE_SNAKE - 1].x - 1, snake[SIZE_SNAKE - 1].y - 1);
	cout << " ";
}
void EraseBoard(int x, int y) {
	Color(240);
	int i = 0, j = 0;
	GotoXY(x + 5, y + 1);
	for (i = 0; i < 4; i++) {
		for (j = 4; j < 69; j++) {
			cout << " ";
		}
		GotoXY(x + 5, y + 2 + i);
	}
	GotoXY(x + 1, y + 2 + 3);
	for (i = 4; i < 15; i++) {
		for (j = 0; j < 69; j++) {
			cout << " ";
		}
		GotoXY(x + 1, y + 2 + i);
	}
	for (i = 15; i < 19; i++) {
		for (j = 0; j < 60; j++) {
			cout << " ";
		}
		GotoXY(x + 1, y + 2 + i);
	}
	DrawCustom(4 + width, 6 + height, 50, 7, "Level.txt");
	DrawCustom(60, 10, 7, 7, "Num" + to_string(MAP) + ".txt");
}

void DrawSnakeAndFood(int color, const char* str) {
	if (NEWLEVEL == false) {
		GotoXY(food[FOOD_INDEX].x, food[FOOD_INDEX].y);
		int val;
		Color(252);
		val = _setmode(_fileno(stdout), _O_U16TEXT);
		wcout << L"■";
		val = _setmode(_fileno(stdout), _O_TEXT);
	}
	int j = SIZE_SNAKE - 1;
	Color(color);
	for (int i = 0; i < SIZE_SNAKE; i++) {
		GotoXY(snake[i].x, snake[i].y);
		cout << str[j];
		if (j >= 0) j--;
		if (j > strlen(str)) j = 0;
	}
	Color(240);
	//DrawCustom(75, 12, 31, 20, "Scoreboard_body.txt");
	//GotoXY(83, 10);
	//cout << "SCORE: ";
	//GotoXY(90, 10);
	//cout << "    ";
	//GotoXY(90, 10);
	//cout << DIEM;
}

void MoveRight() {
	int nextX = snake[SIZE_SNAKE - 1].x + 1;
	int nextY = snake[SIZE_SNAKE - 1].y;
	if (snake[SIZE_SNAKE - 1].x + 1 == WIDTH_CONSOLE + width || IsValid(nextX, nextY) == false) {
		ProcessDead();
	}
	else {
		if (snake[SIZE_SNAKE - 1].x + 1 == food[FOOD_INDEX].x && snake[SIZE_SNAKE - 1].y == food[FOOD_INDEX].y) {
			Eat();
		}
		for (int i = 0; i < SIZE_SNAKE - 1; i++) {
			snake[i].x = snake[i + 1].x;
			snake[i].y = snake[i + 1].y;
		}
		if (map[nextY - height - 1][nextX - width - 1] == 2) {
			if (MAP == 3) {
				PlaySound(TEXT("win.wav"), NULL, SND_FILENAME | SND_ASYNC);
				DrawCustom(width, height, 69, 19, "You won.txt");
				Sleep(3000);
				STATE = 0;
				WINGAME = true;
				system("cls");
				exit(0);
			}
			PlaySound(TEXT("finishlevel.wav"), NULL, SND_FILENAME | SND_ASYNC);
			DRAWMAP = true;
			snake[SIZE_SNAKE - 1].x = 6;
			snake[SIZE_SNAKE - 1].y = 6;
		}
		else snake[SIZE_SNAKE - 1].x++;
	}
}

void MoveLeft() {
	int nextX = snake[SIZE_SNAKE - 1].x - 1;
	int nextY = snake[SIZE_SNAKE - 1].y;
	if (snake[SIZE_SNAKE - 1].x - 1 == width || IsValid(nextX, nextY) == false) {
		ProcessDead();
	}
	else {
		if (snake[SIZE_SNAKE - 1].x - 1 == food[FOOD_INDEX].x && snake[SIZE_SNAKE - 1].y == food[FOOD_INDEX].y) {
			Eat();
		}
		for (int i = 0; i < SIZE_SNAKE - 1; i++) {
			snake[i].x = snake[i + 1].x;
			snake[i].y = snake[i + 1].y;
		}
		snake[SIZE_SNAKE - 1].x--;
	}
}

void MoveDown() {
	int nextX = snake[SIZE_SNAKE - 1].x;
	int nextY = snake[SIZE_SNAKE - 1].y + 1;
	if (snake[SIZE_SNAKE - 1].y + 1 == HEIGHT_CONSOLE + height || IsValid(nextX, nextY) == false) {
		ProcessDead();
	}
	else {
		if (snake[SIZE_SNAKE - 1].x == food[FOOD_INDEX].x && snake[SIZE_SNAKE - 1].y + 1 == food[FOOD_INDEX].y) {
			Eat();
		}
		for (int i = 0; i < SIZE_SNAKE - 1; i++) {
			snake[i].x = snake[i + 1].x;
			snake[i].y = snake[i + 1].y;
		}
		snake[SIZE_SNAKE - 1].y++;
	}
}

void MoveUp() {
	int nextX = snake[SIZE_SNAKE - 1].x;
	int nextY = snake[SIZE_SNAKE - 1].y - 1;
	if (snake[SIZE_SNAKE - 1].y - 1 == height || IsValid(nextX, nextY) == false) {
		ProcessDead();
	}
	else {
		if (snake[SIZE_SNAKE - 1].x == food[FOOD_INDEX].x && snake[SIZE_SNAKE - 1].y - 1 == food[FOOD_INDEX].y) {
			Eat();
		}
		for (int i = 0; i < SIZE_SNAKE - 1; i++) {
			snake[i].x = snake[i + 1].x;
			snake[i].y = snake[i + 1].y;
		}
		snake[SIZE_SNAKE - 1].y--;
	}
}

void ThreadFunc() {
	int count = 0;
	while (1) {
		if (STATE == 1) {
			Color(255);
			DrawSnakeAndFood(255, "                ");
			switch (MOVING) {
			case 'A':
				MoveLeft();
				break;
			case 'D':
				MoveRight();
				break;
			case 'W':
				MoveUp();
				break;
			case 'S':
				MoveDown();
				break;
			}
			DrawSnakeAndFood(32, "2112718121127619");
			Sleep(1000 / SPEED);
			if (MOVING_TO_NEW == true) {
				count++;
			}
			if (count == 5) {
				Sleep(2000);
				GameMusic(gameMusic);
				DrawBoard(width, height, WIDTH_CONSOLE, HEIGHT_CONSOLE);
				MOVING_TO_NEW = false;
				NEWLEVEL = false;
				count = 0;
			}
			if (DRAWMAP == true) {
				if (MAP < 3) MAP++;
				DrawCustom(106, 1, 5, 5, to_string(MAP) + ".txt");
				readMap(MAP);
				GenerateFood();
				MOVING_TO_NEW = true;
				EraseBoard(width, height);
				DRAWMAP = false;
			}
		}
	}
}

void ConTro(int x_cu, int y_cu, int choose, int last_choose) {
	//GotoXY(x_cu - 5, y_cu + last_choose * 5 + 1); Color(255); cout << "   ";
	//GotoXY(x_cu + 15, y_cu + last_choose * 5 + 1); cout << "   ";
	GotoXY(x_cu - 5, y_cu + choose * 5 + 1); Color(244);  cout << ">>>";
	//GotoXY(x_cu + 15, y_cu + choose * 5 + 1); cout << "-<<";
}
void deleteBox() {
	int x = 65, y = 7;
	for (int i = 0; i < 20; i++) {
		Color(255);
		GotoXY(x - 5, y + i); 
		cout << "                                                                  ";
	}
}
void createBox(int x, int y, int width, int length, const string str) {
	int val;
	val = _setmode(_fileno(stdout), _O_U16TEXT);
	for (int i = 0; i < width; i++) {
		for (int j = 0; j < length; j++) {
			GotoXY(x + j, y + i);
			if (i == 0 && j == 0)
				wcout << L"╔";
			else if (i == 0 && j == length - 1)
				wcout << L"╗";
			else if (i == width - 1 && j == 0)
				wcout << L"╚";
			else if (i == width - 1 && j == length - 1)
				wcout << L"╝";
			else if (j == 0 || j == length - 1)
				wcout << L"║";
			else if (i == 0 || i == width - 1)
				wcout << L"═";
			else wcout << L" ";
		}
	}
	val = _setmode(_fileno(stdout), _O_TEXT);
	int x_middle = width / 2;
	int y_middle = ((length - 2) - str.length()) / 2 + 1;
	GotoXY(x + y_middle, y + x_middle); cout << str;
}
void saveGame(string file) {
	ofstream ofs(file + ".txt");
	ofs << DIEM << endl;
	ofs << MAP << endl;
	ofs << FOOD_INDEX << endl;
	ofs << NEWLEVEL << endl;
	ofs << SIZE_SNAKE << endl;
	ofs << SPEED << endl;
	ofs << CHAR_LOCK << endl;
	ofs << MOVING << endl;
	for (int i = 0; i < SIZE_SNAKE; i++) {
		ofs << snake[i].x << " " << snake[i].y << endl;
	}
	for (int i = 0; i < MAX_SIZE_FOOD; i++) {
		ofs << food[i].x << " " << food[i].y << endl;
	}
	ofs.close();
	ifstream ifs(SAVEGAME_LIST);
	if (!ifs) {
		ofstream ofs(SAVEGAME_LIST);
		ofs << 1 << endl;
		ofs << file;
		ofs.close();
		return;
	}
	int n;
	bool exist = false;
	ifs >> n;
	string* s = new string[n];
	getline(ifs, s[0]);
	for (int i = 0; i < n; i++) {
		getline(ifs, s[i]);
	}
	ifs.close();
	for (int i = 0; i < n; i++) {
		if (s[i] == file) {
			exist = true;
			break;
		}
	}
	if (!exist) {
		ofs.open(SAVEGAME_LIST);
		ofs << n + 1 << endl;
		for (int i = 0; i < n; i++) {
			ofs << s[i] << endl;
		}
		ofs << file;
		ofs.close();
	}
	delete[] s;
}
void loadGame(string file) {
	ifstream ifs(file + ".txt");
	ifs >> DIEM >> MAP >> FOOD_INDEX >> NEWLEVEL >> SIZE_SNAKE >> SPEED >> CHAR_LOCK >> MOVING;
	for (int i = 0; i < SIZE_SNAKE; i++) {
		ifs >> snake[i].x >> snake[i].y;
	}
	for (int i = 0; i < MAX_SIZE_FOOD; i++) {
		ifs >> food[i].x >> food[i].y;
	}
	ifs.close();
}
void run(bool load) {
	int temp;
	StartGame(load);
	GameMusic(gameMusic);
	thread t1(ThreadFunc);
	HANDLE handle_t1 = t1.native_handle();
	while (1) {
		temp = toupper(_getch());
		if (STATE == 1) {
			if (temp == 'P') {
				PauseGame(handle_t1);
			}
			else if (temp == 27) {
				ExitGame(handle_t1);
				return;
			}
			else if (temp == 'M') {
				if (gameMusic == true)
					gameMusic = false;
				else gameMusic = true;
				GameMusic(gameMusic);
			}
			else if (temp == 'L') {
				PauseGame(handle_t1);
				string s;
				createBox(24, 12, 4, 31, "");
				GotoXY(25, 13);
				cout << "FILE NAME: ";
				cin >> s;
				for (int i = 0; i < 4; i++) {
					GotoXY(30, 10 + i);
					cout << "                               ";
				}
				saveGame(s);
				GameMusic(gameMusic);
				DrawBoard(width, height, WIDTH_CONSOLE, HEIGHT_CONSOLE);
				ResumeThread(handle_t1);
			}
			else {
				ResumeThread(handle_t1);
				if ((temp != CHAR_LOCK) && (temp == 'D' || temp == 'A' || temp == 'W' || temp == 'S')) {
					if (temp == 'D') CHAR_LOCK = 'A';
					else if (temp == 'W') CHAR_LOCK = 'S';
					else if (temp == 'S') CHAR_LOCK = 'W';
					else CHAR_LOCK = 'D';
					MOVING = temp;
				}
			}
		}
		else {
			createBox(24, 10, 7, 31, "");
			GotoXY(26, 11);
			cout << "Do you want to play again ?" << endl;
			int move = 0, cursor = 0;
			while (move != 13) {
				GotoXY(31, 14);
				if (cursor == 0) {
					Color(160);
				}
				createBox(31, 13, 3, 5, "YES");
				Color(241);
				GotoXY(46, 14);
				if (cursor == 1) {
					Color(64);
				}
				createBox(43, 13, 3, 5, "NO");
				Color(241);
				move = _getch();
				switch (move) {
				case 'a': case 75: cursor > 0 ? cursor-- : cursor = 1; break;
				case 'd': case 77: cursor < 1 ? cursor++ : cursor = 0; break;
				}
			}
			if (cursor == 0) {
				MAP = 1;
				StartGame(false);
			}
			else if (cursor == 1) {
				ExitGame(handle_t1);
				return;
			}
			/*if (temp == 'Y') StartGame(false);
			else {
				ExitGame(handle_t1);
				return;
			}*/
		}
	}
}

void setting() {
	int cursor = 0, move = 0;
	GotoXY(0, 0);
	deleteBox();
	while (1) {
		for (int i = 0; i < 3; i++) {

			switch (i) {
			case 0:
				if (cursor == i) Color(160); else Color(240);
				if (menuMusic == true)
					createBox(80, 10, 3, 19, "Menu music: On");
				else
					createBox(80, 10, 3, 19, "Menu music: Off");
				break;
			case 1:
				if (cursor == i) Color(160); else Color(240);
				if (gameMusic == true)
					createBox(80, 13, 3, 19, "Game music: On");
				else
					createBox(80, 13, 3, 19, "Game music: Off");
				break;
			case 2:
				if (cursor == i) Color(160); else Color(240);
				createBox(80, 16, 3, 19, "Back");
			}
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
		}
		move = _getch();
		switch (move) {
		case 'w': case 72: cursor > 0 ? cursor-- : cursor = 2; break;
		case 's': case 80: cursor < 2 ? cursor++ : cursor = 0; break;
		case 'q': case 27: return;
		}
		if (cursor == 0 && move == 13) {
			if (menuMusic == true)
				menuMusic = false;
			else menuMusic = true;
			MenuMusic(menuMusic);
		}
		if (cursor == 1 && move == 13) {
			if (gameMusic == true)
				gameMusic = false;
			else gameMusic = true;
		}
		if (cursor == 2 && move == 13) {
			int x = 80, y = 10;
			for (int i = 0; i < 15; i++) {
				Color(255);
				GotoXY(x - 3, y + i); cout << "                           ";
			}
			return;
		}
	}
}

void saveMenu()
{
	int cursor = 0, move = 0;
	deleteBox();
	Color(240);
	//createBox(75, 7, 3, 15, "LOAD GAME");
	DrawCustom(80, 7, 19, 5, "Save.txt");
	ifstream ifs(SAVEGAME_LIST);
	if (ifs) {
		int nFileList;
		ifs >> nFileList;
		string* fileList = new string[nFileList];
		getline(ifs, fileList[0]);
		for (int i = 0; i < nFileList; i++) {
			getline(ifs, fileList[i]);
		}
		ifs.close();
		cursor = 0, move = 0;
		while (move != 13) {
			for (int i = 0; i < nFileList; i++) {
				if (cursor == i) {
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 160);
				}
				GotoXY(80, 13 + i);
				cout << fileList[i];
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 240);
			}
			move = _getch();
			switch (move) {
			case 'w': case 72: cursor > 0 ? cursor-- : cursor = nFileList - 1; break;
			case 's': case 80: cursor < nFileList - 1 ? cursor++ : cursor = 0; break;
			case 'q': case 27: deleteBox(); return;
			}
		}
		loadGame(fileList[cursor]);
		run(true);
	}
	else {
		do {
			move = _getch();
			if (move == 'q' || move == 27) {
				return;
			}
		} while (1);
	}
}

void mainMenu() {
	int cursor = 0, move = 0;
	system("color f0");
	MenuMusic(menuMusic);
	GotoXY(0, 0);
	int x_save = 72, y_save = 8, cursor_save = cursor;
	DrawCustom(40, 0, 39, 5, "Snake.txt");
	DrawCustom(5, 7, 69, 19, "Snakemenu.txt");
	while (cursor != 3) {
		while (move != 13) {
			deleteBox();
			for (int i = 0; i < 4; i++) {
				switch (i) {
				//case 0: if (cursor == i) Color(160); else Color(240); createBox(60, 10, 3, 15, "NEW GAME"); break;
				//case 1: if (cursor == i) Color(160); else Color(240); createBox(60, 13, 3, 15, "LOAD GAME"); break;
				//case 2: if (cursor == i) Color(96); else Color(240); createBox(60, 16, 3, 15, "LEADERBOARD"); break;
				//case 3: if (cursor == i) Color(96); else Color(240); createBox(60, 19, 3, 15, "SETTINGS"); break;
				//case 4: if (cursor == i) Color(64); else Color(240); createBox(60, 22, 3, 15, "EXIT"); break;
				case 0: if (cursor == i) Color(160); else Color(0); DrawMenu(70, 7, 19, 5, "NEW GAME.txt"); break;
				case 1: if (cursor == i) Color(160); else Color(0); DrawMenu(70, 12, 19, 5, "LOAD GAME.txt"); break;
				case 2: if (cursor == i) Color(160); else Color(0); DrawMenu(70, 17, 39, 5, "SETTINGS.txt"); break;
				case 3: if (cursor == i) Color(160); else Color(0); DrawMenu(70, 22, 19, 5, "EXIT.txt"); break;
				}
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
			}
			ConTro(x_save, y_save, cursor, cursor_save);
			move = _getch();
			switch (move) {
			case 'w': case 72: cursor > 0 ? cursor-- : cursor = 3; ConTro(x_save, y_save, cursor, cursor_save); cursor_save = cursor; break;
			case 's': case 80: cursor < 3 ? cursor++ : cursor = 0; ConTro(x_save, y_save, cursor, cursor_save); cursor_save = cursor; break;
			}
		}
		if (cursor == 0) {
			run(false);
			move = 17;
		}
		else if (cursor == 1) {
			saveMenu();
			move = 17;
		}
		else if (cursor == 2) {
			setting();
			move = 17;
		}
	}
	Color(240);
	system("cls");
}
int main() {
	FixConsoleWindow();
	hideCursor();
	mainMenu();
	return 0;
}