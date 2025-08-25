#include <iostream>
#include <conio.h> // for asynchronous keyboard presses
#include <windows.h> // for sleep function
using namespace std;

// will need 4 simple functions: setup, input, draw and logic

bool gameOver;
const int width = 20;
const int height = 20;

// variables to track
int x, y, fruitX, fruitY, score;

// variables to track snake direction
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

// arrays to keep track of coordinates of the tail
int tailX[100];
int tailY[100];

int nTail; // length of tail

void setup() {
	gameOver = false;
	dir = STOP;
	x = width / 2;
	y = height / 2;
	fruitX = rand() % width;
	fruitY = rand() % height;
	score = 0;
}

void input() {
	// making use of a standard library that provides asynchronous functions for detecting which keys have been hit
	if (_kbhit()) { // returns positive or truthy int if keyboard key hit
		switch (_getch()) { // switch statement on the type of key hit, to tell directions
		case 'a':
			dir = LEFT;
			break;
		case 'd' :
			dir = RIGHT;
			break;
		case 'w':
			dir = UP;
			break;
		case 's':
			dir = DOWN;
			break;
		case 'x':
			gameOver = true;
			break;
		}
	}
}

void draw() {
	system("cls"); //system("clear") on a linux system
	// top wall
	for (int i = 0; i < width + 1; i++)
		cout << "#";
	cout << endl;

	// printing out the game map matrix
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			if (j == 0) // if it's the wall
				cout << "#";
			if (i == y && j == x)
				cout << "O";
			else if (i == fruitY && j == fruitX)
				cout << "F";
			else {
				bool print = false;
				for (int k = 0; k < nTail; k++) {
					if (tailX[k] == j && tailY[k] == i) {
						cout << "o";
						print = true;
					}
				}
				if (!print)
					cout << " ";
			}
			if (j == width - 1) // if it's the other wall
				cout << "#";
		}
		cout << endl;
	}

	// bottom wall
	for (int i = 0; i < width + 1; i++)
		cout << "#";
	cout << endl;
	cout << "Score: " << score << endl;
}

void logic() {
	int prevX = tailX[0]; // 'previous' coords take on the first segment of the tail
	int prevY = tailY[0];

	int prev2X, prev2Y; // temp containers for switching the coordinates around
	tailX[0] = x; // tail takes on the location of the head - starts at the head
	tailY[0] = y;

	for (int i = 1; i < nTail; i++) {
		prev2X = tailX[i]; // put coords of next tail segment in container coords
		prev2Y = tailY[i];
		tailX[i] = prevX; // next item takes on the initial 'previous' coords - becomes the place of the head
		tailY[i] = prevY;
		prevX = prev2X; // original 'previous' now takes on the saved container coords - those of the next item in the tail
		prevY = prev2Y;
	}

	switch (dir) {
	case LEFT:
		x--;
		break;
	case RIGHT:
		x++;
		break;
	case UP:
		y--;
		break;
	case DOWN:
		y++;
		break;
	default:
		break;
	}
	if (x > width || x < 0 || y > height || y < 0) {
		gameOver = true;
	}
	for (int i = 0; i < nTail; i++) {
		if (tailX[i] == x && tailY[i] == y) {
			gameOver = true;
		}
	}
	if (x == fruitX && y == fruitY) {
		score += 10;
		fruitX = rand() % width;
		fruitY = rand() % height;
		nTail++;
	}
}
int main()
{
	setup();
	while (!gameOver) {
		draw();
		input();
		logic();
		Sleep(100);
	}

	return 0;
}
