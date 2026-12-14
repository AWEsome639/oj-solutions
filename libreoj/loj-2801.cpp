#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos, len;
    FastInput(): pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline ll readLong() {
        int c = gc();
        while (c <= ' ' && c != -1) c = gc();
        int sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        ll x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x * sign;
    }
    inline int readInt() { return (int)readLong(); }
};

int main() {
    FastInput in;
    int N = in.readInt(), M = in.readInt(), Q = in.readInt();
    vector<int> lineOf(N + 1);
    vector<vector<int>> posLine(M + 1);
    for (int i = 1; i <= N; ++i) {
        int l = in.readInt();
        lineOf[i] = l;
        posLine[l].push_back(i);
    }
    vector<ll> A(N + 1);
    for (int i = 1; i <= N; ++i) A[i] = in.readLong();

    const int B = 700;   // heavy line threshold
    const int BS = 256;  // block size for range sum over positions
    const int S = 128;   // block size for heavy prefix counts
    int NB = (N + BS - 1) / BS;
    int NPB = (N + S - 1) / S;

    vector<int> heavyIdLine(M + 1, -1);
    vector<int> heavyIdAtPos(N + 1, -1);
    vector<vector<int>> heavyPos;
    vector<int> heavySize;
    vector<vector<ll>> prefSum;
    for (int x = 1; x <= M; ++x) {
        if ((int)posLine[x].size() > B) {
            int hid = (int)heavyPos.size();
            heavyIdLine[x] = hid;
            heavyPos.push_back(posLine[x]);
            int s = (int)posLine[x].size();
            heavySize.push_back(s);
            vector<ll> pref(s + 1, 0);
            for (int i = 0; i < s; ++i) {
                pref[i + 1] = pref[i] + A[posLine[x][i]];
                heavyIdAtPos[posLine[x][i]] = hid;
            }
            prefSum.push_back(pref);
        }
    }
    int H = (int)heavyPos.size();
    vector<int> heavyOff(H, 0);
    // prefix counts of each heavy line at position-block boundaries
    vector<int> hpref((size_t)H * NPB, 0);
    {
        vector<int> tmp(NPB + 1);
        for (int h = 0; h < H; ++h) {
            for (int b = 0; b <= NPB; ++b) tmp[b] = 0;
            for (int p : heavyPos[h]) {
                int b = (p - 1) / S;
                tmp[b + 1]++;
            }
            int run = 0;
            for (int b = 0; b < NPB; ++b) {
                hpref[(size_t)h * NPB + b] = run;
                run += tmp[b + 1];
            }
        }
    }

    // light-line stations live in arr + block sums; heavy stations are stored as 0 there
    vector<ll> arr(N + 1, 0);
    vector<ll> blockSum(NB, 0);
    for (int i = 1; i <= N; ++i) {
        if (heavyIdLine[lineOf[i]] == -1) {
            arr[i] = A[i];
            blockSum[(i - 1) / BS] += A[i];
        }
    }
    auto rangeSum = [&](int l, int r) -> ll {
        int bl = (l - 1) / BS, br = (r - 1) / BS;
        ll s = 0;
        if (bl == br) {
            for (int i = l; i <= r; ++i) s += arr[i];
            return s;
        }
        int endL = (bl + 1) * BS;
        for (int i = l; i <= endL; ++i) s += arr[i];
        for (int b = bl + 1; b < br; ++b) s += blockSum[b];
        int startR = br * BS + 1;
        for (int i = startR; i <= r; ++i) s += arr[i];
        return s;
    };
    vector<int> extraL(H, 0), extraR(H, 0);
    string out;
    out.reserve((size_t)Q * 16);
    char nb[32];
    for (int qi = 0; qi < Q; ++qi) {
        int op = in.readInt();
        if (op == 1) {
            int l = in.readInt(), r = in.readInt();
            ll ans = rangeSum(l, r);
            if (H > 0) {
                for (int h = 0; h < H; ++h) { extraL[h] = 0; extraR[h] = 0; }
                int bl = (l - 1) / S, br = (r - 1) / S;
                int startL = bl * S + 1;
                for (int x = startL; x < l; ++x) {
                    int h = heavyIdAtPos[x];
                    if (h >= 0) extraL[h]++;
                }
                int startR = br * S + 1;
                for (int x = startR; x <= r; ++x) {
                    int h = heavyIdAtPos[x];
                    if (h >= 0) extraR[h]++;
                }
                for (int h = 0; h < H; ++h) {
                    int a = hpref[(size_t)h * NPB + bl] + extraL[h];
                    int b = hpref[(size_t)h * NPB + br] + extraR[h];
                    int len = b - a;
                    if (len <= 0) continue;
                    int s = heavySize[h];
                    int start = a - heavyOff[h];
                    start %= s; if (start < 0) start += s;
                    const vector<ll> &pref = prefSum[h];
                    ll add;
                    if (start + len <= s) add = pref[start + len] - pref[start];
                    else add = (pref[s] - pref[start]) + pref[start + len - s];
                    ans += add;
                }
            }
            int len = 0;
            ll x = ans < 0 ? -ans : ans;
            if (x == 0) nb[len++] = '0';
            else while (x > 0) { nb[len++] = (char)('0' + x % 10); x /= 10; }
            if (ans < 0) out += '-';
            while (len--) out += nb[len];
            out += '\n';
        } else {
            int x = in.readInt();
            const vector<int> &vp = posLine[x];
            int s = (int)vp.size();
            if (s <= B) {
                if (s > 1) {
                    ll last = arr[vp[s - 1]];
                    for (int i = s - 1; i >= 1; --i) {
                        int p = vp[i], pprev = vp[i - 1];
                        ll nv = arr[pprev];
                        if (arr[p] != nv) {
                            blockSum[(p - 1) / BS] += nv - arr[p];
                            arr[p] = nv;
                        }
                    }
                    int p0 = vp[0];
                    if (arr[p0] != last) {
                        blockSum[(p0 - 1) / BS] += last - arr[p0];
                        arr[p0] = last;
                    }
                }
            } else {
                int h = heavyIdLine[x];
                heavyOff[h]++;
                if (heavyOff[h] == heavySize[h]) heavyOff[h] = 0;
            }
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
