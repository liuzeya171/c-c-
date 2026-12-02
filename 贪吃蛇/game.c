#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

// 地图尺寸
#define WIDTH  100
#define HEIGHT 40

// 游戏状态
int game_over = 0;
int score = 0;
int dir = 1; // 1:上, -1:下, 2:右, -2:左
int snake_x[100], snake_y[100];
int snake_len = 3;
int food_x, food_y;


struct termios orig_termios;

// 恢复终端原始状态
void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    printf("\x1b[?25h"); // 显示光标
    printf("\x1b[0m");   // 重置颜色
}

// 设置终端为非规范模式（无需按回车，且不显示输入的字符）
void set_raw_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &orig_termios);
    raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

// 检测是否有按键按下（非阻塞）
int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// 生成食物
void generate_food() {
    int valid = 0;
    while (!valid) {
        food_x = rand() % (WIDTH - 2) + 1;
        food_y = rand() % (HEIGHT - 2) + 1;
        valid = 1;
        // 防止食物刷在蛇身上
        for (int i = 0; i < snake_len; i++) {
            if (snake_x[i] == food_x && snake_y[i] == food_y) {
                valid = 0;
                break;
            }
        }
    }
}

// 绘制画面
void draw() {
    printf("\x1b[H"); // 光标移回左上角
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                printf("\033[90m#\033[0m"); // 墙壁（灰色）
            } else if (x == food_x && y == food_y) {
                printf("\033[91m@\033[0m"); // 食物（红色）
            } else {
                int is_snake = 0;
                for (int i = 0; i < snake_len; i++) {
                    if (snake_x[i] == x && snake_y[i] == y) {
                        if (i == 0) printf("\033[92mO\033[0m"); // 蛇头（亮绿）
                        else printf("\033[32mo\033[0m");       // 蛇身（暗绿）
                        is_snake = 1;
                        break;
                    }
                }
                if (!is_snake) printf(" ");
            }
        }
        printf("\n");
    }
    printf("得分: %d  |  操作: W A S D 控制方向, 按 Q 退出\n", score);
}


void update() {
    
    if (kbhit()) {
        char c = getchar();
        if ((c == 'w' || c == 'W') && dir != -1) dir = 1;
        else if ((c == 's' || c == 'S') && dir != 1) dir = -1;
        else if ((c == 'a' || c == 'A') && dir != 2) dir = -2;
        else if ((c == 'd' || c == 'D') && dir != -2) dir = 2;
        else if (c == 'q' || c == 'Q') game_over = 1;
    }

    
    for (int i = snake_len - 1; i > 0; i--) {
        snake_x[i] = snake_x[i - 1];
        snake_y[i] = snake_y[i - 1];
    }
    
    if (dir == 1) snake_y[0]--;
    if (dir == -1) snake_y[0]++;
    if (dir == 2) snake_x[0]++;
    if (dir == -2) snake_x[0]--;

    
    if (snake_x[0] <= 0 || snake_x[0] >= WIDTH - 1 || snake_y[0] <= 0 || snake_y[0] >= HEIGHT - 1) {
        game_over = 1;
    }

    
    for (int i = 1; i < snake_len; i++) {
        if (snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i]) {
            game_over = 1;
        }
    }

    
    if (snake_x[0] == food_x && snake_y[0] == food_y) {
        snake_len++;
        score += 10;
        generate_food();
    }
}

int main() {
    srand(time(NULL));
    
    
    snake_x[0] = WIDTH / 2; snake_y[0] = HEIGHT / 2;
    snake_x[1] = WIDTH / 2 - 1; snake_y[1] = HEIGHT / 2;
    snake_x[2] = WIDTH / 2 - 2; snake_y[2] = HEIGHT / 2;
    generate_food();

    set_raw_mode();
    printf("\x1b[?25l"); 
    printf("\x1b[2J");   

    
    while (!game_over) {
        draw();
        update();
        usleep(280000); 
    }

    
    reset_terminal();
    printf("\x1b[2J\x1b[H"); 
    printf("\n\n\n\033[91m=================================\n");
    printf("           GAME OVER!            \n");
    printf("         最终得分: %d            \n", score);
    printf("=================================\033[0m\n\n\n");
    return 0;
}
