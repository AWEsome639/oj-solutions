// P5741 【深基7.例10】旗鼓相当的对手 - 加强版
// 每科分差 <=5 且总分分差 <=10 => 输出这一对
// 输入姓名已按字典序给出；这里再按姓名排序一次保证稳健，
// 之后按 i<j 双层枚举，天然满足"第一个名字小的先输出、相同时第二个名字小的先输出"
#include <cstdio>
#include <cstring>
#include <algorithm>

struct Student {
    char name[16];
    int score[3];
    int sum;
};

bool cmpName(const Student &a, const Student &b) {
    return strcmp(a.name, b.name) < 0;
}

int absInt(int v) { return v < 0 ? -v : v; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    static Student s[1005];
    for (int i = 0; i < n; ++i) {
        if (scanf("%15s %d %d %d", s[i].name, &s[i].score[0], &s[i].score[1], &s[i].score[2]) != 4) return 0;
        s[i].sum = s[i].score[0] + s[i].score[1] + s[i].score[2];
    }
    std::sort(s, s + n, cmpName);

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool ok = true;
            for (int k = 0; k < 3; ++k) {
                if (absInt(s[i].score[k] - s[j].score[k]) > 5) { ok = false; break; }
            }
            if (ok && absInt(s[i].sum - s[j].sum) > 10) ok = false;
            if (ok) printf("%s %s\n", s[i].name, s[j].name);
        }
    }
    return 0;
}
