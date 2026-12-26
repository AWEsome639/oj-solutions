#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long S;
    cin >> N >> S;

    vector<long long> A(N);
    long long total = 0;
    for (int i = 0; i < N; i++) {
        cin >> A[i];
        total += A[i];
    }

    if (S % total == 0) {
        cout << "Yes\n";
        return 0;
    }

    long long target = S % total;
    vector<long long> pref(2 * N + 1, 0);
    for (int i = 0; i < 2 * N; i++) {
        pref[i + 1] = pref[i] + A[i % N];
    }

    int r = 0;
    for (int l = 0; l < N; l++) {
        if (r < l) r = l;
        while (r < 2 * N && pref[r] - pref[l] < target) r++;
        if (r < 2 * N && pref[r] - pref[l] == target) {
            cout << "Yes\n";
            return 0;
        }
    }

    cout << "No\n";
    return 0;
}
