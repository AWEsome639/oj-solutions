#include <bits/stdc++.h>
using namespace std;

static long long mygcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> c(N + 1);
    int maxC = N;
    for (int i = 1; i <= N; i++) { scanf("%d", &c[i]); if (c[i] > maxC) maxC = c[i]; }

    // Online sqrt decomposition.
    // Queries are encrypted with lastans, so they must be answered in order
    // (offline Mo's algorithm is not applicable).
    int B = 64;
    if (B > N) B = N;
    if (B < 1) B = 1;
    int nb = (N + B - 1) / B;
    // pref[x][b] = occurrences of color x in the first b blocks (positions 1..b*B),
    // stored color-major so all block-boundary counts of one color share a cache line.
    int nb1 = nb + 1;
    vector<uint16_t> pref((size_t)(maxC + 1) * nb1, 0);
    for (int p = 1; p <= N; p++) pref[(size_t)c[p] * nb1 + (p - 1) / B + 1]++;
    for (int x = 0; x <= maxC; x++) {
        uint16_t* row = pref.data() + (size_t)x * nb1;
        for (int b = 1; b <= nb; b++) row[b] = (uint16_t)(row[b] + row[b - 1]);
    }

    // ansTab[i][j] = number of equal-color pairs inside the union of full
    // blocks i..j (inclusive).
    vector<long long> ansTab((size_t)nb * nb, 0);
    vector<int> cnt(maxC + 1, 0);
    for (int i = 0; i < nb; i++) {
        memset(cnt.data(), 0, ((size_t)maxC + 1) * sizeof(int));
        long long cur = 0;
        for (int j = i; j < nb; j++) {
            int lo = j * B + 1;
            int hi = min(N, (j + 1) * B);
            for (int p = lo; p <= hi; p++) {
                int x = c[p];
                cur += cnt[x];
                cnt[x]++;
            }
            ansTab[(size_t)i * nb + j] = cur;
        }
    }

    vector<int> add(maxC + 1, 0);
    vector<int> touched;
    touched.reserve(2 * B + 4);
    long long last = 0;

    for (int qi = 0; qi < M; qi++) {
        long long le, re;
        scanf("%lld %lld", &le, &re);
        long long lm = le % N, rm = re % N, am = last % N;
        int L = (int)(((lm + am - 1) % N + N) % N + 1);
        int R = (int)(((rm - am - 1) % N + N) % N + 1);
        if (L > R) swap(L, R);

        long long len = R - L + 1;
        long long total = len * (len - 1) / 2;
        long long same = 0;
        int bl = (L - 1) / B, br = (R - 1) / B;
        touched.clear();
        if (br <= bl + 1) {
            for (int p = L; p <= R; p++) {
                int x = c[p];
                if (add[x] == 0) touched.push_back(x);
                same += add[x];
                add[x]++;
            }
            for (size_t k = 0; k < touched.size(); k++) add[touched[k]] = 0;
        } else {
            int ml = bl + 1, mr = br - 1;
            same = ansTab[(size_t)ml * nb + mr];
            int leftEnd = (bl + 1) * B;
            for (int p = L; p <= leftEnd; p++) {
                int x = c[p];
                if (add[x] == 0) touched.push_back(x);
                add[x]++;
            }
            int rightStart = br * B + 1;
            for (int p = rightStart; p <= R; p++) {
                int x = c[p];
                if (add[x] == 0) touched.push_back(x);
                add[x]++;
            }
            for (size_t k = 0; k < touched.size(); k++) {
                int x = touched[k];
                long long f = add[x];
                const uint16_t* row = pref.data() + (size_t)x * nb1;
                long long mid = (long long)row[mr + 1] - row[ml];
                same += mid * f + f * (f - 1) / 2;
                add[x] = 0;
            }
        }

        if (total == 0 || same == 0) {
            printf("0/1\n");
            last = 1;
        } else {
            long long g = mygcd(same, total);
            long long a = same / g, b = total / g;
            printf("%lld/%lld\n", a, b);
            last = a + b;
        }
    }
    return 0;
}
