#include <bits/stdc++.h>
using namespace std;

struct State {
    long long cost;
    long long dep;
    bool valid;
};

static const long long INF = (long long)4e18;

bool better(const State &a, const State &b) {
    if (!b.valid) return true;
    if (!a.valid) return false;
    if (a.cost != b.cost) return a.cost < b.cost;
    return a.dep < b.dep;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long T;
    cin >> N >> T;
    vector<long long> A, B;
    for (int i = 0; i < N; i++) {
        char s; long long t;
        cin >> s >> t;
        if (s == 'A') A.push_back(t);
        else B.push_back(t);
    }
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    int p = A.size(), q = B.size();

    vector<State> prevA(q + 1), prevB(q + 1), curA(q + 1), curB(q + 1);
    for (int j = 0; j <= q; j++) {
        prevA[j] = {INF, 0, false};
        prevB[j] = {INF, 0, false};
    }
    prevA[0] = {0, -INF, true};
    prevB[0] = {0, -INF, true};
    for (int j = 1; j <= q; j++) {
        long long dep = max(B[j - 1], prevB[j - 1].dep);
        prevB[j] = {prevB[j - 1].cost + dep - B[j - 1], dep, true};
    }

    for (int i = 1; i <= p; i++) {
        for (int j = 0; j <= q; j++) {
            curA[j] = {INF, 0, false};
            curB[j] = {INF, 0, false};
        }
        // first A train, no B
        {
            long long dep = max(A[i - 1], prevA[0].dep);
            curA[0] = {prevA[0].cost + dep - A[i - 1], dep, true};
        }
        for (int j = 1; j <= q; j++) {
            // add A to state (i-1, j)
            State best = {INF, 0, false};
            if (prevA[j].valid) {
                long long dep = max(A[i - 1], prevA[j].dep);
                State cand = {prevA[j].cost + dep - A[i - 1], dep, true};
                if (better(cand, best)) best = cand;
            }
            if (prevB[j].valid) {
                long long dep = max(A[i - 1], prevB[j].dep + T);
                State cand = {prevB[j].cost + dep - A[i - 1], dep, true};
                if (better(cand, best)) best = cand;
            }
            curA[j] = best;

            // add B to state (i, j-1)
            best = {INF, 0, false};
            if (curB[j - 1].valid) {
                long long dep = max(B[j - 1], curB[j - 1].dep);
                State cand = {curB[j - 1].cost + dep - B[j - 1], dep, true};
                if (better(cand, best)) best = cand;
            }
            if (curA[j - 1].valid) {
                long long dep = max(B[j - 1], curA[j - 1].dep + T);
                State cand = {curA[j - 1].cost + dep - B[j - 1], dep, true};
                if (better(cand, best)) best = cand;
            }
            curB[j] = best;
        }
        prevA.swap(curA);
        prevB.swap(curB);
    }

    State ans = {INF, 0, false};
    if (better(prevA[q], ans)) ans = prevA[q];
    if (better(prevB[q], ans)) ans = prevB[q];
    cout << ans.cost << "\n";
    return 0;
}
// Time: O(p q), Memory: O(q)
