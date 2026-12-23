#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long A, B;
    int caseNo = 0;

    while (cin >> A >> B) {
        if (A == 0 && B == 0) break;

        map<long long, int> diff;

        long long x = A;
        for (long long p = 2; p * p <= x; ++p) {
            while (x % p == 0) {
                diff[p]++;
                x /= p;
            }
        }
        if (x > 1) diff[x]++;

        long long y = B;
        for (long long p = 2; p * p <= y; ++p) {
            while (y % p == 0) {
                diff[p]--;
                y /= p;
            }
        }
        if (y > 1) diff[y]--;

        int ordinal = 0;
        long long distance = 0;

        for (auto &entry : diff) {
            if (entry.second != 0) {
                ++ordinal;
                distance += llabs(entry.second);
            } else {
                ++ordinal;
            }
        }

        ++caseNo;
        cout << caseNo << ". " << ordinal << ":" << distance << "\n";
    }

    return 0;
}
