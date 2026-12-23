#include <bits/stdc++.h>
using namespace std;

// od[x] = number of odd divisors of x
static unsigned char od[10000001];

int main() {
    vector<int> q;
    q.reserve(100005);

    int x;
    while (scanf("%d", &x) == 1 && x != 0) {
        q.push_back(x);
    }
    if (q.empty()) return 0;

    int mx = 0;
    for (size_t i = 0; i < q.size(); ++i) {
        if (q[i] > mx) mx = q[i];
    }

    // For every odd d, mark all multiples of d.
    for (int d = 1; d <= mx; d += 2) {
        for (int m = d; m <= mx; m += d) {
            ++od[m];
        }
    }

    string out;
    out.reserve(q.size() * 4);
    for (size_t i = 0; i < q.size(); ++i) {
        int ans = 2 * (int)od[q[i]];
        out += to_string(ans);
        out += '\n';
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
