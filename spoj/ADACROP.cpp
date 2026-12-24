#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<int> A(N);
    vector<int> qIdx(Q), qVal(Q);
    vector<int> allVals;
    allVals.reserve(N + Q);
    for (int i = 0; i < N; ++i) { scanf("%d", &A[i]); allVals.push_back(A[i]); }
    for (int q = 0; q < Q; ++q) {
        scanf("%d %d", &qIdx[q], &qVal[q]);
        allVals.push_back(qVal[q]);
    }
    sort(allVals.begin(), allVals.end());
    allVals.erase(unique(allVals.begin(), allVals.end()), allVals.end());
    int V = (int)allVals.size();
    auto getId = [&](int x) { return (int)(lower_bound(allVals.begin(), allVals.end(), x) - allVals.begin()); };
    vector<vector<int>> pos(V);
    for (int i = 0; i < N; ++i) pos[getId(A[i])].push_back(i);
    for (int q = 0; q < Q; ++q) pos[getId(qVal[q])].push_back(qIdx[q]);
    for (int v = 0; v < V; ++v) {
        sort(pos[v].begin(), pos[v].end());
        pos[v].erase(unique(pos[v].begin(), pos[v].end()), pos[v].end());
    }
    vector<vector<int>> bit(V);
    for (int v = 0; v < V; ++v) bit[v].assign(pos[v].size() + 1, 0);
    auto add = [&](int v, int localIdx, int delta) {
        for (int x = localIdx + 1; x < (int)bit[v].size(); x += x & -x) bit[v][x] += delta;
    };
    auto prefixCount = [&](int v, int count) {
        int s = 0;
        for (int x = count; x > 0; x -= x & -x) s += bit[v][x];
        return s;
    };
    for (int i = 0; i < N; ++i) {
        int v = getId(A[i]);
        int li = (int)(lower_bound(pos[v].begin(), pos[v].end(), i) - pos[v].begin());
        add(v, li, 1);
    }
    string out;
    for (int q = 0; q < Q; ++q) {
        int idx = qIdx[q], val = qVal[q];
        int oldv = getId(A[idx]);
        int oldLi = (int)(lower_bound(pos[oldv].begin(), pos[oldv].end(), idx) - pos[oldv].begin());
        add(oldv, oldLi, -1);
        int newv = getId(val);
        int newLi = (int)(lower_bound(pos[newv].begin(), pos[newv].end(), idx) - pos[newv].begin());
        int cnt = prefixCount(newv, newLi);
        add(newv, newLi, 1);
        A[idx] = val;
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
