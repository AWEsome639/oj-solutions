#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

int n, m;
vector<int> A, V;
int B;
vector<vector<int>> bsA;
vector<vector<long long>> bsPref;

void rebuild(int b) {
    int l = b * B, r = min(n, (b + 1) * B);
    vector<pair<int,int>> pr;
    for (int i = l; i < r; i++) pr.push_back({A[i], V[i]});
    sort(pr.begin(), pr.end());
    bsA[b].resize(pr.size());
    bsPref[b].resize(pr.size() + 1, 0);
    for (int i = 0; i < (int)pr.size(); i++) {
        bsA[b][i] = pr[i].first;
        bsPref[b][i+1] = (bsPref[b][i] + pr[i].second) % MOD;
    }
}

// count and sumV of positions in [l,r] with a < x
pair<long long,long long> lessThan(int l, int r, int x) {
    long long cnt = 0, sum = 0;
    if (l > r) return {0, 0};
    int bl = l / B, br = r / B;
    if (bl == br) {
        for (int i = l; i <= r; i++) if (A[i] < x) { cnt++; sum = (sum + V[i]) % MOD; }
        return {cnt, sum};
    }
    for (int i = l; i < (bl+1)*B; i++) if (A[i] < x) { cnt++; sum = (sum + V[i]) % MOD; }
    for (int b = bl+1; b < br; b++) {
        int p = lower_bound(bsA[b].begin(), bsA[b].end(), x) - bsA[b].begin();
        cnt += p;
        sum = (sum + bsPref[b][p]) % MOD;
    }
    for (int i = br*B; i <= r; i++) if (A[i] < x) { cnt++; sum = (sum + V[i]) % MOD; }
    return {cnt, sum};
}

pair<long long,long long> greaterThan(int l, int r, int x) {
    long long cnt = 0, sum = 0;
    if (l > r) return {0, 0};
    int bl = l / B, br = r / B;
    if (bl == br) {
        for (int i = l; i <= r; i++) if (A[i] > x) { cnt++; sum = (sum + V[i]) % MOD; }
        return {cnt, sum};
    }
    for (int i = l; i < (bl+1)*B; i++) if (A[i] > x) { cnt++; sum = (sum + V[i]) % MOD; }
    for (int b = bl+1; b < br; b++) {
        int p = upper_bound(bsA[b].begin(), bsA[b].end(), x) - bsA[b].begin();
        cnt += (int)bsA[b].size() - p;
        sum = (sum + bsPref[b].back() - bsPref[b][p] + MOD) % MOD;
    }
    for (int i = br*B; i <= r; i++) if (A[i] > x) { cnt++; sum = (sum + V[i]) % MOD; }
    return {cnt, sum};
}

// BIT for initial annoyance
vector<long long> bitCnt, bitSum;
void add(vector<long long> &bit, int i, long long v) {
    for (++i; i <= n+1; i += i & -i) bit[i] = (bit[i] + v) % MOD;
}
long long query(vector<long long> &bit, int i) {
    long long s = 0;
    for (++i; i > 0; i -= i & -i) s = (s + bit[i]) % MOD;
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    A.resize(n); V.resize(n);
    vector<int> rawA(n), rawV(n);
    for (int i = 0; i < n; i++) cin >> rawA[i] >> rawV[i];
    // positions are 1..n in original order; book i belongs at a_i
    for (int i = 0; i < n; i++) { A[i] = rawA[i]; V[i] = rawV[i]; }

    B = max(1, (int)sqrt((double)n));
    int nb = (n + B - 1) / B;
    bsA.resize(nb); bsPref.resize(nb);
    for (int b = 0; b < nb; b++) rebuild(b);

    // initial annoyance: sweep left to right, previous greater a
    vector<int> vals = A;
    sort(vals.begin(), vals.end());
    bitCnt.assign(n+2, 0); bitSum.assign(n+2, 0);
    long long annoy = 0;
    for (int i = 0; i < n; i++) {
        int rank = lower_bound(vals.begin(), vals.end(), A[i]) - vals.begin();
        // previous greater: values > A[i]
        long long cnt = (query(bitCnt, n) - query(bitCnt, rank) + MOD) % MOD;
        long long sum = (query(bitSum, n) - query(bitSum, rank) + MOD) % MOD;
        annoy = (annoy + cnt * V[i] + sum) % MOD;
        add(bitCnt, rank, 1);
        add(bitSum, rank, V[i]);
    }

    for (int day = 0; day < m; day++) {
        int x, y; cin >> x >> y; x--; y--;
        if (x > y) swap(x, y);
        if (x != y) {
            int ax = A[x], vx = V[x], ay = A[y], vy = V[y];
            // old pair XY
            if (ax > ay) annoy = (annoy - (vx + vy) % MOD + MOD) % MOD;
            // middle books
            auto Lx = lessThan(x+1, y-1, ax);
            auto Gx = greaterThan(x+1, y-1, ax);
            auto Gy = greaterThan(x+1, y-1, ay);
            auto Ly = lessThan(x+1, y-1, ay);
            // old B1: ax > az
            annoy = (annoy - (Lx.first * vx + Lx.second) % MOD + MOD) % MOD;
            // old B2: az > ay
            annoy = (annoy - (Gy.first * vy + Gy.second) % MOD + MOD) % MOD;
            // swap
            swap(A[x], A[y]); swap(V[x], V[y]);
            rebuild(x / B); rebuild(y / B);
            // new pair XY
            if (ay > ax) annoy = (annoy + (vy + vx) % MOD) % MOD;
            // new D1: az > ax (X now at y)
            annoy = (annoy + (Gx.first * vx + Gx.second) % MOD) % MOD;
            // new D2: ay > az (Y now at x)
            annoy = (annoy + (Ly.first * vy + Ly.second) % MOD) % MOD;
        }
        cout << annoy << "\n";
    }
    return 0;
}
// Time: O((n+m) sqrt(n) log n), Memory: O(n)
