// P5740 【深基7.例9】最厉害的学生
// 结构体存姓名与三科成绩，取总分最高者；总分相同输出靠前的（严格大于才替换）
#include <cstdio>

struct Student {
    char name[16];
    int chinese, math, english;
    int sum;
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    Student best;
    best.sum = -1;
    for (int i = 0; i < n; ++i) {
        Student t;
        if (scanf("%15s %d %d %d", t.name, &t.chinese, &t.math, &t.english) != 4) return 0;
        t.sum = t.chinese + t.math + t.english;
        if (t.sum > best.sum) best = t;   // 并列时保留靠前的
    }

    printf("%s %d %d %d\n", best.name, best.chinese, best.math, best.english);
    return 0;
}
