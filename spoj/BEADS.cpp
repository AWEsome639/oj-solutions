#include <bits/stdc++.h>
using namespace std;

static int booth(const string& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    string ss = s + s;
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = ss[i + k], b = ss[j + k];
        if (a == b) { k++; continue; }
        if (a > b) {
            i = i + k + 1;
            if (i <= j) i = j + 1;
        } else {
            j = j + k + 1;
            if (j <= i) j = i + 1;
        }
        k = 0;
    }
    return min(i, j);
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    char buf[10005];
    string out;
    while (N--) {
        scanf("%s", buf);
        string s(buf);
        int idx = booth(s);
        out += to_string(idx + 1);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
