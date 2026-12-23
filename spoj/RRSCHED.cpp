#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    }

    int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += bit[i];
        return res;
    }
};

struct Task {
    long long t;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<Task> tasks(N);
    vector<long long> answer(N);

    for (int i = 0; i < N; ++i) {
        cin >> tasks[i].t;
        tasks[i].id = i;
    }

    sort(tasks.begin(), tasks.end(), [](const Task &a, const Task &b) {
        if (a.t != b.t) return a.t < b.t;
        return a.id < b.id;
    });

    Fenwick fw(N);
    for (int i = 1; i <= N; ++i) fw.add(i, 1);

    long long elapsedAfterLastRound = 0;
    long long lastTime = 0;
    int remaining = N;
    int i = 0;

    while (i < N) {
        long long curTime = tasks[i].t;
        int j = i;
        while (j < N && tasks[j].t == curTime) ++j;

        // Time before the current round starts.
        long long beforeRound =
            elapsedAfterLastRound + (curTime - lastTime - 1) * 1LL * remaining;

        // Tasks with equal remaining time finish in original index order.
        for (int k = i; k < j; ++k) {
            int pos = tasks[k].id + 1;
            int rank = fw.sum(pos);
            answer[tasks[k].id] = beforeRound + rank;
        }

        // Complete the whole current round.
        elapsedAfterLastRound = beforeRound + remaining;

        for (int k = i; k < j; ++k) {
            fw.add(tasks[k].id + 1, -1);
        }

        remaining -= (j - i);
        lastTime = curTime;
        i = j;
    }

    for (int i = 0; i < N; ++i) {
        cout << answer[i] << '\n';
    }

    return 0;
}
