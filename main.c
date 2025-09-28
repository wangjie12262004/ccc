#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

// 1. 定义结构体：蛇的身体节点（存储每个 segment 的坐标）
struct SnakeNode {
	int x; // 横坐标
	int y; // 纵坐标
};

// 2. 全局变量（简化逻辑，适合小游戏）
struct SnakeNode snake[100]; // 蛇的身体（最多100节）
int snakeLen = 3;            // 初始蛇长（3节）
int foodX, foodY;            // 食物坐标
char dir = 'R';              // 初始方向（右）
int score = 0;               // 当前分数
int highestScore = 0;        // 历史最高分

// 函数声明
void initGame();            // 初始化游戏（蛇、食物、读最高分）
void drawGame();            // 绘制游戏界面
void controlDir();          // 控制蛇的方向
void moveSnake();           // 移动蛇的身体
int checkCollision();       // 检测碰撞（边界/自身）
void generateFood();        // 生成食物
void saveHighestScore();    // 保存最高分到文件
void readHighestScore();    // 从文件读取最高分

// 主函数：游戏主循环
int main() {
	readHighestScore(); // 先读取历史最高分
	initGame();         // 初始化游戏
	
	while (1) {
		if (_kbhit()) { // 检测键盘输入（无输入不阻塞）
			controlDir();
		}
		
		moveSnake();          // 移动蛇
		if (checkCollision()) // 检测碰撞，撞了就结束
		{
			printf("\n===== 游戏结束！=====\n");
			printf("当前得分：%d\n", score);
			if (score > highestScore) {
				highestScore = score;
				saveHighestScore();
				printf("恭喜！刷新历史最高分：%d\n", highestScore);
			} else {
				printf("历史最高分：%d\n", highestScore);
			}
			system("pause");
			return 0;
		}
		
		drawGame();           // 绘制界面
		Sleep(200);           // 控制游戏速度（200毫秒/帧）
		system("cls");        // 清屏（Windows用，Linux/mac换"clear"）
	}
}

// 初始化游戏：设置蛇初始位置、生成首份食物
void initGame() {
	// 初始蛇位置（屏幕中间偏左）
	snake[0].x = 10; snake[0].y = 5; // 蛇头
	snake[1].x = 9;  snake[1].y = 5; // 第一节身体
	snake[2].x = 8;  snake[2].y = 5; // 第二节身体
	
	generateFood(); // 生成第一份食物
}

// 绘制游戏界面（边框、蛇、食物、分数）
void drawGame() {
	// 1. 绘制上边框
	for (int i = 0; i < 30; i++) {
		printf("■");
	}
	printf("\n");
	
	// 2. 绘制中间游戏区（20行，30列）
	for (int y = 0; y < 20; y++) {
		for (int x = 0; x < 30; x++) {
			if (x == 0 || x == 29) { // 左右边框
				printf("■");
			} else {
				int isSnake = 0;
				// 绘制蛇（蛇头用●，身体用○）
				for (int i = 0; i < snakeLen; i++) {
					if (snake[i].x == x && snake[i].y == y) {
						if (i == 0) printf("●"); // 蛇头
						else printf("○");        // 蛇身
						isSnake = 1;
						break;
					}
				}
				// 绘制食物（用★）
				if (!isSnake && x == foodX && y == foodY) {
					printf("★");
				} else if (!isSnake) { // 空白区域
					printf(" ");
				}
			}
		}
		printf("\n");
	}
	
	// 3. 绘制下边框
	for (int i = 0; i < 30; i++) {
		printf("■");
	}
	
	// 4. 显示分数和最高分
	printf("\n当前得分：%d | 历史最高分：%d\n", score, highestScore);
	printf("操作说明：W(上) S(下) A(左) D(右) | 撞边界/自身即结束\n");
}

// 控制蛇的方向（W/S/A/D，防止反向）
void controlDir() {
	char key = _getch(); // 读取键盘输入（无回显）
	// 比如当前向右（R），不能直接向左（L）
	if (key == 'w' && dir != 'S') dir = 'W';
	else if (key == 's' && dir != 'W') dir = 'S';
	else if (key == 'a' && dir != 'R') dir = 'L';
	else if (key == 'd' && dir != 'L') dir = 'R';
}

// 移动蛇的身体（先移头，再让身体跟着前一节走）
void moveSnake() {
	// 1. 移动身体（从尾到头，每节跟着前一节走）
	for (int i = snakeLen - 1; i > 0; i--) {
		snake[i].x = snake[i - 1].x;
		snake[i].y = snake[i - 1].y;
	}
	
	// 2. 移动蛇头（按当前方向）
	switch (dir) {
		case 'W': snake[0].y--; break; // 上（y减小）
		case 'S': snake[0].y++; break; // 下（y增大）
		case 'L': snake[0].x--; break; // 左（x减小）
		case 'R': snake[0].x++; break; // 右（x增大）
	}
	
	// 3. 检测是否吃到食物（蛇头坐标=食物坐标）
	if (snake[0].x == foodX && snake[0].y == foodY) {
		snakeLen++;  // 蛇长+1
		score += 10; // 得分+10
		generateFood(); // 重新生成食物
	}
}

// 检测碰撞：1=碰撞（游戏结束），0=安全
int checkCollision() {
	// 1. 撞边界（x<1或x>28，y<0或y>19）
	if (snake[0].x < 1 || snake[0].x > 28 || snake[0].y < 0 || snake[0].y > 19) {
		return 1;
	}
	
	// 2. 撞自身（蛇头碰到身体任何一节）
	for (int i = 1; i < snakeLen; i++) {
		if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
			return 1;
		}
	}
	
	return 0;
}

// 生成食物（在空白区域，不与蛇身重叠）
void generateFood() {
	srand((unsigned int)time(NULL)); // 随机数种子（确保每次食物位置不同）
	while (1) {
		// 食物坐标范围：x(1-28)，y(0-19)（避开边框）
		foodX = rand() % 28 + 1;
		foodY = rand() % 20;
		
		// 检查食物是否和蛇身重叠，不重叠则跳出循环
		int overlap = 0;
		for (int i = 0; i < snakeLen; i++) {
			if (snake[i].x == foodX && snake[i].y == foodY) {
				overlap = 1;
				break;
			}
		}
		if (!overlap) break;
	}
}

// 从文件读取历史最高分（无文件则初始为0）
void readHighestScore() {
	FILE *fp = fopen("snakeScore.dat", "rb");
	if (fp != NULL) {
		fread(&highestScore, sizeof(int), 1, fp);
		fclose(fp);
	} else {
		highestScore = 0; // 首次玩，无历史记录
	}
}

// 保存历史最高分到文件
void saveHighestScore() {
	FILE *fp = fopen("snakeScore.dat", "wb");
	if (fp != NULL) {
		fwrite(&highestScore, sizeof(int), 1, fp);
		fclose(fp);
	}
}
