#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int target, guess, attempts = 0;

    srand((unsigned int)time(NULL));
    target = rand() % 100 + 1;

    printf("=== 猜数字游戏 ===\n");
    printf("我已经想好了一个 1 到 100 之间的整数，请你来猜猜看！\n\n");

    while (1) {
        printf("请输入你猜的数字: ");

        if (scanf("%d", &guess) != 1) {
            printf("输入无效，请输入一个整数！\n");
            while (getchar() != '\n');
            continue;
        }

        attempts++;

        if (guess > target) {
            printf("猜大了！再往小了猜。\n\n");
        } else if (guess < target) {
            printf("猜小了！再往大了猜。\n\n");
        } else {
            printf("\n恭喜你猜对了！答案就是 %d。\n", target);
            printf("你总共猜了 %d 次。\n", attempts);
            break;
        }
    }

    return 0;
}
