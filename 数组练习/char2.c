#include <stdio.h>

int main() {
    int arr[] = {12, 35, 7, 48, 91, 23};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target, found = -1;

    printf("请输入要查找的数字: ");
    scanf("%d", &target);

    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        printf("找到了！数字 %d 的下标是 %d\n", target, found);
    } else {
        printf("数组中没有数字 %d\n", target);
    }

    return 0;
}
