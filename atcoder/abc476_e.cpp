#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> p(N);
    for (int i = 0; i < N; i++) cin >> p[i];
    int sz = 1;
    while (sz < N) sz *= 2;
    const int BIG = 1000000000;
    vector<int> mn(2 * sz, BIG), mxi(2 * sz, -1), mx(2 * sz, -1), mni(2 * sz, -1);
    for (int i = 0; i < N; i++) {
        mn[sz + i] = p[i]; mni[sz + i] = i;
        mx[sz + i] = p[i]; mxi[sz + i] = i;
    }
    // build min
    {
        vector<int> a(2 * sz, BIG), b(2 * sz, -1);
        for (int i = 0; i < N; i++) { a[sz + i] = p[i]; b[sz + i] = i; }
        for (int i = sz - 1; i >= 1; i--) {
            if (a[2 * i] <= a[2 * i + 1]) { a[i] = a[2 * i]; b[i] = b[2 * i]; }
            else { a[i] = a[2 * i + 1]; b[i] = b[2 * i + 1]; }
        }
        mn = a; mni = b;
    }
    {
        vector<int> a(2 * sz, -1), b(2 * sz, -1);
        for (int i = 0; i < N; i++) { a[sz + i] = p[i]; b[sz + i] = i; }
        for (int i = sz - 1; i >= 1; i--) {
            if (a[2 * i] >= a[2 * i + 1]) { a[i] = a[2 * i]; b[i] = b[2 * i]; }
            else { a[i] = a[2 * i + 1]; b[i] = b[2 * i + 1]; }
        }
        mx = a; mxi = b;
    }
    // range min query [l, r] inclusive
    for (int qi = 0; qi < M; qi++) {
        int L, R; cin >> L >> R;
        --L; --R;
        // min
        int bestMinVal = BIG, bestMinPos = -1;
        int l = L + sz, r = R + sz;
        while (l <= r) {
            if (l & 1) { if (mn[l] < bestMinVal) { bestMinVal = mn[l]; bestMinPos = mni[l]; } l++; }
            if (!(r & 1)) { if (mn[r] < bestMinVal) { bestMinVal = mn[r]; bestMinPos = mni[r]; } r--; }
            l >>= 1; r >>= 1;
        }
        int bestMaxVal = -1, bestMaxPos = -1;
        l = L + sz; r = R + sz;
        while (l <= r) {
            if (l & 1) { if (mx[l] > bestMaxVal) { bestMaxVal = mx[l]; bestMaxPos = mxi[l]; } l++; }
            if (!(r & 1)) { if (mx[r] > bestMaxVal) { bestMaxVal = mx[r]; bestMaxPos = mxi[r]; } r--; }
            l >>= 1; r >>= 1;
        }
        int a = bestMinPos, b = bestMaxPos;
        if (a != b) {
            int va = p[a], vb = p[b];
            p[a] = vb; p[b] = va;
            int i = a + sz; mn[i] = vb; mx[i] = vb;
            i >>= 1;
            while (i >= 1) {
                if (mn[2 * i] <= mn[2 * i + 1]) { mn[i] = mn[2 * i]; mni[i] = mni[2 * i]; }
                else { mn[i] = mn[2 * i + 1]; mni[i] = mni[2 * i + 1]; }
                if (mx[2 * i] >= mx[2 * i + 1]) { mx[i] = mx[2 * i]; mxi[i] = mxi[2 * i]; }
                else { mx[i] = mx[2 * i + 1]; mxi[i] = mxi[2 * i + 1]; }
                i >>= 1;
            }
            i = b + sz; mn[i] = va; mx[i] = va;
            i >>= 1;
            while (i >= 1) {
                if (mn[2 * i] <= mn[2 * i + 1]) { mn[i] = mn[2 * i]; mni[i] = mni[2 * i]; }
                else { mn[i] = mn[2 * i + 1]; mni[i] = mni[2 * i + 1]; }
                if (mx[2 * i] >= mx[2 * i + 1]) { mx[i] = mx[2 * i]; mxi[i] = mxi[2 * i]; }
                else { mx[i] = mx[2 * i + 1]; mxi[i] = mxi[2 * i + 1]; }
                i >>= 1;
            }
        }
    }
    for (int i = 0; i < N; i++) cout << p[i] << (i + 1 == N ? '\n' : ' ');
    return 0;
}
