#include <stdio.h>

int main() {
    int arr[] = {15, 42, 8, 93, 27, 64};
    int n = sizeof(arr) / sizeof(arr[0]);
    int max = arr[0];
    int min = arr[0];
    int sum = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
        sum += arr[i];
    }

    printf("最大值: %d\n", max);
    printf("最小值: %d\n", min);
    printf("平均值: %.2f\n", (float)sum / n);

    return 0;
}
