#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXNODE = 4500005;

int lc[MAXNODE], rc[MAXNODE], cnt[MAXNODE];
long long sum[MAXNODE];
int tot = 0;
int root[MAXN];
int values[MAXN];

int update(int prev, int l, int r, int pos, int delta, int value) {
    int cur = ++tot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    cnt[cur] = cnt[prev] + delta;
    sum[cur] = sum[prev] + 1LL * delta * value;

    if (l == r) return cur;

    int mid = (l + r) >> 1;
    if (pos <= mid) {
        lc[cur] = update(lc[prev], l, mid, pos, delta, value);
    } else {
        rc[cur] = update(rc[prev], mid + 1, r, pos, delta, value);
    }
    return cur;
}

long long query(int node, int l, int r, long long k) {
    if (k >= cnt[node]) return sum[node];
    if (l == r) return k * 1LL * values[l];

    int mid = (l + r) >> 1;
    int leftChild = lc[node];

    if (k <= cnt[leftChild]) {
        return query(leftChild, l, mid, k);
    }
    return sum[leftChild] + query(rc[node], mid + 1, r, k - cnt[leftChild]);
}

struct Task {
    int s, e, p;
};

struct Event {
    int index;
    int delta;
};

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;

    vector<Task> tasks(m);
    vector<int> allValues;
    allValues.reserve(m);

    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &tasks[i].s, &tasks[i].e, &tasks[i].p);
        allValues.push_back(tasks[i].p);
    }

    sort(allValues.begin(), allValues.end());
    allValues.erase(unique(allValues.begin(), allValues.end()), allValues.end());

    int valueCount = (int)allValues.size();
    for (int i = 0; i < valueCount; ++i) {
        values[i] = allValues[i];
    }

    vector<vector<Event>> events(n + 2);

    for (int i = 0; i < m; ++i) {
        int pos = (int)(lower_bound(allValues.begin(), allValues.end(), tasks[i].p) - allValues.begin());
        events[tasks[i].s].push_back(Event{pos, 1});

        if (tasks[i].e + 1 <= n) {
            events[tasks[i].e + 1].push_back(Event{pos, -1});
        }
    }

    for (int t = 1; t <= n; ++t) {
        root[t] = root[t - 1];

        for (size_t j = 0; j < events[t].size(); ++j) {
            int pos = events[t][j].index;
            int delta = events[t][j].delta;
            root[t] = update(root[t], 0, valueCount - 1, pos, delta, allValues[pos]);
        }
    }

    long long pre = 1;
    string output;
    output.reserve((size_t)n * 14);

    for (int i = 0; i < n; ++i) {
        int x, a, b, c;
        scanf("%d %d %d %d", &x, &a, &b, &c);

        long long k = 1 + (1LL * a * pre + b) % c;
        long long answer = query(root[x], 0, valueCount - 1, k);

        output += to_string(answer);
        output.push_back('\n');

        pre = answer;
    }

    fwrite(output.c_str(), 1, output.size(), stdout);
    return 0;
}
