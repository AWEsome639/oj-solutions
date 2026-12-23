#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<int> a(N);
        int maxValue = 0;

        for (int i = 0; i < N; ++i) {
            cin >> a[i];
            maxValue = max(maxValue, a[i]);
        }

        vector<int> bit(maxValue + 1, 0);

        auto add = [&](int index) {
            while (index <= maxValue) {
                ++bit[index];
                index += index & -index;
            }
        };

        auto query = [&](int index) {
            int result = 0;
            while (index > 0) {
                result += bit[index];
                index -= index & -index;
            }
            return result;
        };

        long long answer = 0;

        for (int i = 0; i < N; ++i) {
            int notGreater = query(a[i]);
            answer += static_cast<long long>(i - notGreater);
            add(a[i]);
        }

        cout << answer << '\n';
    }

    return 0;
}
