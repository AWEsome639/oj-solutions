#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<int> parent;

int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}
void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) parent[a] = b;
}

int lisLen(vector<int>& seq) {
    vector<int> tails;
    for (int x : seq) {
        int lo = 0, hi = (int)tails.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (tails[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        if (lo == (int)tails.size()) tails.push_back(x);
        else tails[lo] = x;
    }
    return (int)tails.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    int maxB = N * M + 5;
    vector<vector<int>> A(N, vector<int>(M)), B(N, vector<int>(M));
    vector<int> s0(maxB, -1), p0(maxB, -1), s1(maxB, -1), p1(maxB, -1);
    int K = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> A[i][j];
            if (A[i][j] > 0) {
                s0[A[i][j]] = i; p0[A[i][j]] = j; K++;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> B[i][j];
            if (B[i][j] > 0) {
                s1[B[i][j]] = i; p1[B[i][j]] = j;
            }
        }
    }
    if (K == N * M) {
        bool same = true;
        for (int i = 0; i < N && same; i++)
            for (int j = 0; j < M && same; j++)
                if (A[i][j] != B[i][j]) same = false;
        cout << (same ? 0 : -1) << "\n";
        return 0;
    }
    parent.resize(N);
    for (int i = 0; i < N; i++) parent[i] = i;
    vector<char> full(N, 0), hasEdge(N, 0);
    vector<vector<int>> sameList(N);
    vector<int> bookCount(N, 0);
    for (int v = 1; v < maxB; v++) {
        if (s0[v] < 0) continue;
        bookCount[s0[v]]++;
        if (s1[v] != s0[v]) {
            unite(s0[v], s1[v]);
            hasEdge[s0[v]] = 1; hasEdge[s1[v]] = 1;
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int v = A[i][j];
            if (v > 0 && s1[v] == i) sameList[i].push_back(p1[v]);
        }
    }
    for (int i = 0; i < N; i++) full[i] = (bookCount[i] == M);
    vector<int> rootK(N, 0), rootLis(N, 0);
    vector<char> rootEdge(N, 0), rootAllFull(N, 1);
    for (int i = 0; i < N; i++) {
        int r = find(i);
        rootK[r] += bookCount[i];
        rootLis[r] += lisLen(sameList[i]);
        if (hasEdge[i]) rootEdge[r] = 1;
        if (!full[i]) rootAllFull[r] = 0;
    }
    long long ans = 0;
    for (int i = 0; i < N; i++) {
        if (find(i) != i) continue;
        if (rootEdge[i]) {
            ans += rootK[i] - rootLis[i] + (rootAllFull[i] ? 1 : 0);
        } else {
            if (full[i]) {
                ans += (rootLis[i] == rootK[i]) ? 0 : rootK[i] - rootLis[i] + 1;
            } else {
                ans += rootK[i] - rootLis[i];
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(N*M log M), Memory: O(N*M)
