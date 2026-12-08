#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t e = line.size();
        while (e > 0 && (line[e - 1] == ' ' || line[e - 1] == '\t')) --e;
        if (e == 1 && line[0] == '#') break;
        istringstream iss(line);
        string s, t;
        if (!(iss >> s)) continue;
        if (!(iss >> t)) continue;
        int n = (int)s.size(), m = (int)t.size();
        vector<int> pi(m, 0);
        for (int i = 1; i < m; ++i) {
            int j = pi[i - 1];
            while (j > 0 && t[i] != t[j]) j = pi[j - 1];
            if (t[i] == t[j]) ++j;
            pi[i] = j;
        }
        int cnt = 0, j = 0;
        for (int i = 0; i < n; ++i) {
            while (j > 0 && s[i] != t[j]) j = pi[j - 1];
            if (s[i] == t[j]) ++j;
            if (j == m) { ++cnt; j = 0; }
        }
        printf("%d\n", cnt);
    }
    return 0;
}
