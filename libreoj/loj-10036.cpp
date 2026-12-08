// LOJ 10036 「一本通 2.1 练习 2」Seek the Name, Seek the Fame（KMP fail 链）
// 所有 border 长度 = n, fail[n], fail[fail[n]], ... 倒序输出。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <climits>
#include <algorithm>
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <functional>
#include <numeric>
#include <bitset>
#include <iostream>
using namespace std;

int main() {
    string s;
    while (getline(cin, s)) {
        if (!s.empty() && s.back() == '\r') s.pop_back();
        int n = (int)s.size();
        if (n == 0) { printf("\n"); continue; }
        vector<int> fail(n + 1, 0);
        for (int i = 1, j = 0; i < n; i++) {
            while (j > 0 && s[i] != s[j]) j = fail[j];
            if (s[i] == s[j]) j++;
            fail[i + 1] = j;
        }
        vector<int> res;
        for (int k = n; k > 0; k = fail[k]) res.push_back(k);
        bool first = true;
        for (int i = (int)res.size() - 1; i >= 0; i--) {
            if (!first) printf(" ");
            printf("%d", res[i]);
            first = false;
        }
        printf("\n");
    }
    return 0;
}
