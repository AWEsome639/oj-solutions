#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        cin >> N;
        vector<int> divisors;
        for (int i = 1; i * i <= N; ++i) {
            if (N % i == 0) {
                divisors.push_back(i);
                if (i != N / i) {
                    divisors.push_back(N / i);
                }
            }
        }
        sort(divisors.begin(), divisors.end());
        cout << "Case " << tc << ":";
        for (size_t i = 0; i < divisors.size(); ++i) {
            cout << " " << divisors[i];
        }
        cout << "\n";
    }
    return 0;
}
