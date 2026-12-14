#include <bits/stdc++.h>
using namespace std;

int N;
vector<int> a;
deque<int> dL, dR;
vector<int> ans;

void update(int i, int op1, int op2) {
    ans[i] = op1;
    ans[N - i + 1] = op2;
}

bool check() {
    for (int i = 2; i <= N / 2; i++) {
        if (!dL.empty()) {
            if (dL.size() > 1 && dL.front() == dL.back()) {
                update(i, 0, 0);
                dL.pop_front(); dL.pop_back();
                continue;
            }
            if (!dR.empty() && dL.front() == dR.front()) {
                update(i, 0, 1);
                dL.pop_front(); dR.pop_front();
                continue;
            }
        }
        if (!dR.empty()) {
            if (!dL.empty() && dR.back() == dL.back()) {
                update(i, 1, 0);
                dR.pop_back(); dL.pop_back();
                continue;
            }
            if (dR.size() > 1 && dR.back() == dR.front()) {
                update(i, 1, 1);
                dR.pop_back(); dR.pop_front();
                continue;
            }
        }
        return false;
    }
    return true;
}

bool solveFirst(int side) {
    dL.clear(); dR.clear();
    if (side == 0) {
        int idx = 1;
        update(1, 0, 0);
        for (int i = 2; i <= N; i++) {
            if (a[i] == a[1]) idx = i;
            else if (idx == 1) dL.push_back(a[i]);
            else dR.push_back(a[i]);
        }
    } else {
        int idx = N;
        update(1, 1, 0);
        for (int i = 1; i < N; i++) {
            if (a[i] == a[N]) idx = i;
            else if (idx == N) dL.push_back(a[i]);
            else dR.push_back(a[i]);
        }
    }
    return check();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        N = 2 * n;
        a.assign(N + 1, 0);
        ans.assign(N + 1, 0);
        for (int i = 1; i <= N; i++) cin >> a[i];
        if (solveFirst(0)) {
            for (int i = 1; i <= N; i++) cout << "LR"[ans[i]];
            cout << '\n';
        } else if (solveFirst(1)) {
            for (int i = 1; i <= N; i++) cout << "LR"[ans[i]];
            cout << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
    return 0;
}
// Time: O(sum n), Memory: O(n)
