#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string output;
    while (T--) {
        int n;
        scanf("%d", &n);
        if (n == 1) { output += "1\n"; continue; }
        int R = n; // remainders 0..n-1
        int totalStates = (n + 1) * R;
        vector<int> parent(totalStates, -1);
        vector<unsigned char> pdigit(totalStates, 0);
        vector<int> q;
        q.reserve(totalStates);
        int target = n * R + 0;
        bool found = false;
        for (int d = 1; d <= 9 && d <= n; ++d) {
            int rem = d % R;
            int st = d * R + rem;
            if (parent[st] == -1) {
                parent[st] = -2; // root marker
                pdigit[st] = (unsigned char)d;
                q.push_back(st);
                if (st == target) { found = true; break; }
            }
        }
        size_t head = 0;
        while (!found && head < q.size()) {
            int st = q[head++];
            int sum = st / R, rem = st % R;
            int r10 = (int)(((long long)rem * 10) % R);
            int maxd = min(9, n - sum);
            for (int d = 0; d <= maxd; ++d) {
                int nr = r10 + d;
                if (nr >= R) nr -= R;
                int ns = (sum + d) * R + nr;
                if (parent[ns] == -1) {
                    parent[ns] = st;
                    pdigit[ns] = (unsigned char)d;
                    q.push_back(ns);
                    if (ns == target) { found = true; break; }
                }
            }
        }
        if (!found) {
            output += "0\n"; // should not happen for n<=1000 (n,0 reachable via digit sum)
            continue;
        }
        string res;
        int st = target;
        while (st != -2 && st >= 0) {
            res.push_back(char('0' + pdigit[st]));
            st = parent[st];
        }
        reverse(res.begin(), res.end());
        output += res;
        output.push_back('\n');
    }
    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
