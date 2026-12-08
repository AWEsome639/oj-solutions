// P1628 合并序列：输出所有以 T 为前缀的单词，按字典序升序
#include <cstdio>
#include <algorithm>
#include <string>
#include <vector>
#include <iostream>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> v;
    v.reserve(n);
    char buf[128];
    for (int i = 0; i < n; ++i) { scanf("%s", buf); v.push_back(string(buf)); }
    scanf("%s", buf);
    string T(buf);
    sort(v.begin(), v.end());
    // 二分找第一个 >= T 的位置，再往下扫（已排序 ⇒ 同前缀的一定连续）
    size_t p = lower_bound(v.begin(), v.end(), T) - v.begin();
    string out;
    out.reserve(1 << 20);
    for (size_t i = p; i < v.size(); ++i) {
        if (v[i].compare(0, T.size(), T) != 0) break;
        out += v[i]; out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
