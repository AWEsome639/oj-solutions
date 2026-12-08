// P5742 【深基7.例11】评等级
// 结构体：学号 + 学业成绩 + 素质拓展成绩，成员函数返回两科总分
// 优秀 = 总分 > 140 且 综合分 >= 80；用 a*7 + b*3 >= 800 避免浮点误差
#include <cstdio>

struct Student {
    int id;
    int academic;    // 学业成绩
    int quality;     // 素质拓展成绩

    int total() const { return academic + quality; }
};

bool isExcellent(const Student &s) {
    return s.total() > 140 && s.academic * 7 + s.quality * 3 >= 800;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        Student s;
        if (scanf("%d %d %d", &s.id, &s.academic, &s.quality) != 3) return 0;
        printf("%s\n", isExcellent(s) ? "Excellent" : "Not excellent");
    }
    return 0;
}
