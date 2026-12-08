// P1808 单词分类：两个单词同类 ⇔ 字母频次相同
// ⇒ 把每个单词的字母排序，统计不同的排序结果个数
#include <cstdio>
#include <cstring>
#include <string>
#include <algorithm>
#include <set>
using namespace std;
static char w[105];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    set<string> s;
    for (int i = 0; i < n; ++i) {
        if (scanf("%s", w) != 1) break;
        string t(w);
        sort(t.begin(), t.end());
        s.insert(t);
    }
    printf("%d\n", (int)s.size());
    return 0;
}
