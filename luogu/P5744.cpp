// P5744 【深基7.习9】培训
// 结构体存姓名/年龄/去年成绩；培训函数返回同类型结构体：
// 年龄 +1，成绩提升 20%（即 *6/5），且不超过满分 600
#include <cstdio>

struct Student {
    char name[16];
    int age;
    int score;
};

Student train(const Student &s) {
    Student r = s;
    r.age = s.age + 1;
    int nxt = s.score * 6 / 5;   // 成绩保证是 5 的倍数，整除无误差
    if (nxt > 600) nxt = 600;    // NOIP 满分 600
    r.score = nxt;
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        Student s;
        if (scanf("%15s %d %d", s.name, &s.age, &s.score) != 3) return 0;
        Student t = train(s);
        printf("%s %d %d\n", t.name, t.age, t.score);
    }
    return 0;
}
