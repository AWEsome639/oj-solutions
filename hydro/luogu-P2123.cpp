#include <bits/stdc++.h>
using namespace std;

struct Job {
    long long a, b;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<Job> jobs(n);
        for (int i = 0; i < n; ++i) {
            cin >> jobs[i].a >> jobs[i].b;
        }

        sort(jobs.begin(), jobs.end(), [](const Job &x, const Job &y) {
            long long left = min(x.a, y.b);
            long long right = min(y.a, x.b);
            if (left != right) return left < right;
            return x.a < y.a;
        });

        long long sum = 0;
        long long cur = 0;

        for (int i = 0; i < n; ++i) {
            sum += jobs[i].a;
            cur = max(cur, sum) + jobs[i].b;
        }

        cout << cur << '\n';
    }

    return 0;
}
