#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, m, k;
ll s;
vector<vector<int>> children, downv, filesAt;
vector<int> parentDir, dirNameLen, fileParent, fileNameLen;
vector<ll> distLen;
vector<char> answer;
vector<int> cnt;
unordered_set<ll> allDist;
void dfs(int u) {
    for (int d : downv[u]) cnt[d]++;
    for (int j : filesAt[u]) {
        ll baseLen = distLen[u] + 1 + fileNameLen[j];
        ll delta = (ll)k - baseLen;
        if (delta == 0) { answer[j] = 1; continue; }
        // Note: delta may be negative here (a single symlink jump can shorten
        // the path); such cases are handled by the once-only check below.
        bool ok = false;
        ll needMin = s + 1;
        // Case A: the path uses the symlink EXACTLY ONCE. The loop below is
        // NOT repeating symlink jumps: it merely tries each POSSIBLE TARGET
        // directory T among the ancestors of P, one candidate at a time.
        // For a fixed candidate T, the link can be placed at ANY directory D
        // (no return to D is needed), and the path is:
        //   root -> D (normal) + symlink (s+1 chars) to T + T -> P + file.
        // Its length equals base + delta, so we need
        //   delta = (s+1) + dist[D] - dist[T],
        // i.e. some ancestor T of P gives dist[D] = delta - (s+1) + dist[T]
        // equal to the depth of an existing directory D.
        for (int target = u; ; target = parentDir[target]) {
            ll wantDistD = delta - needMin + distLen[target];
            if (wantDistD >= 0 && allDist.count(wantDistD)) { ok = true; break; }
            if (target == 0) break;
        }
        // Case B: the path uses the symlink at least twice. Now the link
        // location D must lie in subtree(T) so that after jumping to T we can
        // walk down to D again for the next use. Then
        // length = base + m * (s+1 + dist[D]-dist[T]), m >= 2.
        // cnt[d] > 0 means some ancestor T of P has a descendant D with
        // dist[D]-dist[T] = d, exactly the d needed for divisor C=s+1+d.
        for (ll c = 1; !ok && delta > 0 && c * c <= delta; c++) {
            if (delta % c != 0) continue;
            ll cand[2] = {c, delta / c};
            for (ll C : cand) {
                if (C < needMin) continue;
                ll d = C - needMin;
                if (d <= k && cnt[(int)d] > 0) { ok = true; break; }
            }
        }
        answer[j] = ok ? 1 : 0;
    }
    for (int v : children[u]) dfs(v);
    for (int d : downv[u]) cnt[d]--;
}
int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    scanf("%lld", &s);
    children.assign(n + 1, {});
    downv.assign(n + 1, {});
    filesAt.assign(n + 1, {});
    parentDir.assign(n + 1, 0);
    dirNameLen.assign(n + 1, 0);
    distLen.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int p, l; scanf("%d %d", &p, &l);
        parentDir[i] = p; dirNameLen[i] = l;
        children[p].push_back(i);
        distLen[i] = distLen[p] + l + 1;
    }
    fileParent.assign(m, 0); fileNameLen.assign(m, 0);
    for (int j = 0; j < m; j++) {
        int p, l; scanf("%d %d", &p, &l);
        fileParent[j] = p; fileNameLen[j] = l;
        filesAt[p].push_back(j);
    }
    // downv[u] = distinct weighted distances from u to descendants D with distance <= k
    for (int u = 0; u <= n; u++) downv[u].push_back(0);
    for (int u = n; u >= 1; u--) {
        sort(downv[u].begin(), downv[u].end());
        downv[u].erase(unique(downv[u].begin(), downv[u].end()), downv[u].end());
        int p = parentDir[u];
        int w = dirNameLen[u] + 1;
        for (int x : downv[u]) {
            ll d = (ll)x + w;
            if (d <= k) downv[p].push_back((int)d);
        }
    }
    sort(downv[0].begin(), downv[0].end());
    downv[0].erase(unique(downv[0].begin(), downv[0].end()), downv[0].end());
    allDist.reserve(2 * (n + 1));
    allDist.max_load_factor(0.7f);
    for (int u = 0; u <= n; u++) allDist.insert(distLen[u]);
    answer.assign(m, 0);
    cnt.assign(k + 1, 0);
    dfs(0);
    for (int j = 0; j < m; j++) puts(answer[j] ? "YES" : "NO");
    return 0;
}
