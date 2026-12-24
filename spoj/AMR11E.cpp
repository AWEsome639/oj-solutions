#include <bits/stdc++.h>
using namespace std;
int main() {
    const int LIM = 200000;
    vector<int> omega(LIM + 1, 0);
    for (int p = 2; p <= LIM; ++p) {
        if (omega[p] == 0) { // prime
            for (int m = p; m <= LIM; m += p) omega[m]++;
        }
    }
    vector<int> lucky;
    for (int x = 1; x <= LIM; ++x) if (omega[x] >= 3) lucky.push_back(x);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        out += to_string(lucky[n - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
