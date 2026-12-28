#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N && N != 0) {
        vector<int> X(N);
        long long S = 0;
        for (int i = 0; i < N; ++i) {
            cin >> X[i];
            S += X[i];
        }

        // positions of vertices on circle
        vector<int> pos(N);
        pos[0] = 0;
        for (int i = 1; i < N; ++i) {
            pos[i] = pos[i-1] + X[i-1];
        }

        // combined presence/visited state array (0 = not a vertex, >0 = vertex)
        vector<unsigned short> state(S, 0);
        for (int p : pos) state[p] = 1;

        // collect divisors of S that are >=3 and <=N
        vector<int> divisors;
        for (int d = 1; (long long)d * d <= S; ++d) {
            if (S % d == 0) {
                int k1 = d;
                int k2 = S / d;
                if (k1 >= 3 && k1 <= N) divisors.push_back(k1);
                if (k2 != k1 && k2 >= 3 && k2 <= N) divisors.push_back(k2);
            }
        }
        sort(divisors.rbegin(), divisors.rend()); // descending

        int bestK = -1;
        unsigned short token = 1;

        for (int k : divisors) {
            int d = S / k; // step size
            ++token;
            bool found = false;
            for (int start : pos) {
                if (state[start] == token) continue;
                int cur = start;
                int len = 0;
                while (state[cur] != 0 && state[cur] != token) {
                    state[cur] = token;
                    cur = (cur + d) % S;
                    ++len;
                    if (cur == start) break;
                }
                if (cur == start && len == k) {
                    found = true;
                    break;
                }
            }
            if (found) {
                bestK = k;
                break;
            }
        }

        if (bestK == -1) {
            cout << -1 << "\n";
        } else {
            cout << N - bestK << "\n";
        }
    }

    return 0;
}
