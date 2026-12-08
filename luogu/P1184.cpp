// P1184 高手之在一起
// n 个「方便去的地点」（n ≤ 20，地名可含空格），m 天她所在的地点，问有几天在交集里
// 用 set<string> + getline；m ≤ 1e6 需关同步
#include <cstdio>
#include <iostream>
#include <string>
#include <set>
#include <algorithm>
using namespace std;
static void stripCR(string &s) { while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back(); }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    string line;
    getline(cin, line);                 // 吃掉第一行行尾
    set<string> ok;
    for (int i = 0; i < n; ++i) { getline(cin, line); stripCR(line); ok.insert(line); }
    int cnt = 0;
    for (int i = 0; i < m; ++i) {
        getline(cin, line);
        stripCR(line);
        if (ok.count(line)) ++cnt;
    }
    printf("%d\n", cnt);
    return 0;
}
