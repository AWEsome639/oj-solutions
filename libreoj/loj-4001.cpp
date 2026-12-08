// LOJ 4001 「NOIP2023」词典
// 单词内字符可任意交换：让 w_i 最小 = 升序排列，其余每个单词最大 = 降序排列。
// 于是 w_i 能成为唯一最小 <=> asc(w_i) < min_{j!=i} desc(w_j)。
// 求 desc 的最小值与次小值，逐词比较即可。O(n*m)。
#include <cstdio>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

int main() {
    if (FILE *f = fopen("dict.in", "r")) {  // LOJ 文件 IO 题：有输入文件则走文件
        fclose(f);
        freopen("dict.in", "r", stdin);
        freopen("dict.out", "w", stdout);
    }
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<string> asc(n), desc(n);
    static char buf[4005];
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        asc[i] = buf;
        desc[i] = buf;
        sort(asc[i].begin(), asc[i].end());
        sort(desc[i].begin(), desc[i].end(), greater<char>());
    }
    if (n == 1) {
        printf("1\n");
        return 0;
    }
    int mnI = 0;
    for (int i = 1; i < n; i++)
        if (desc[i] < desc[mnI]) mnI = i;
    int mn2I = -1;
    for (int i = 0; i < n; i++)
        if (i != mnI && (mn2I < 0 || desc[i] < desc[mn2I])) mn2I = i;
    string out(n, '0');
    for (int i = 0; i < n; i++) {
        const string &thr = (i == mnI ? desc[mn2I] : desc[mnI]);
        if (asc[i] < thr) out[i] = '1';
    }
    printf("%s\n", out.c_str());
    return 0;
}
