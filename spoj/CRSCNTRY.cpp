#include <bits/stdc++.h>
using namespace std;

static bool readNonEmptyLine(string& line) {
    while (getline(cin, line)) {
        bool allSpace = true;
        for (size_t i = 0; i < line.size(); i++)
            if (line[i] != ' ' && line[i] != '\r' && line[i] != '\t') { allSpace = false; break; }
        if (!allSpace) return true;
    }
    return false;
}
static vector<int> parseRoute(const string& line) {
    stringstream ss(line);
    vector<int> v;
    int x;
    while (ss >> x) {
        if (x == 0) break;
        v.push_back(x);
    }
    return v;
}
static int lcsLen(const vector<int>& A, const vector<int>& B) {
    int m = (int)A.size(), n = (int)B.size();
    vector<int> prev(m + 1, 0), cur(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        int bi = B[i - 1];
        cur[0] = 0;
        for (int j = 1; j <= m; j++) {
            if (bi == A[j - 1]) cur[j] = prev[j - 1] + 1;
            else cur[j] = max(prev[j], cur[j - 1]);
        }
        swap(prev, cur);
    }
    return prev[m];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string line;
    int d;
    if (!(cin >> d)) return 0;
    getline(cin, line);
    for (int tc = 0; tc < d; tc++) {
        vector<int> agnes;
        while (readNonEmptyLine(line)) {
            // check first token
            stringstream ss(line);
            int first;
            if (!(ss >> first)) continue;
            if (first == 0) break;
            agnes = parseRoute(line);
            break;
        }
        int best = 0;
        while (readNonEmptyLine(line)) {
            stringstream ss(line);
            int first;
            if (!(ss >> first)) continue;
            if (first == 0) break;
            vector<int> tom = parseRoute(line);
            int got = lcsLen(agnes, tom);
            if (got > best) best = got;
        }
        printf("%d\n", best);
    }
    return 0;
}
