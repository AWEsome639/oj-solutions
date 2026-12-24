#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32;
typedef uint64_t u64;
static const u64 MOD = 1000000007ULL;
static u32 bucket[1 << 15];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        u64 a, b, X1;
        scanf("%d %llu %llu %llu", &N, &a, &b, &X1);
        vector<u32> v(N), tmp(N);
        u64 cur = X1;
        for (int i = 0; i < N; ++i) {
            v[i] = (u32)cur;
            cur = (cur * a + b) % MOD;
        }
        for (int pass = 0; pass < 2; ++pass) {
            int shift = pass * 15;
            memset(bucket, 0, sizeof(bucket));
            for (int i = 0; i < N; ++i) bucket[(v[i] >> shift) & 32767u]++;
            u32 sum = 0;
            for (int i = 0; i < (1 << 15); ++i) {
                u32 c = bucket[i];
                bucket[i] = sum;
                sum += c;
            }
            for (int i = 0; i < N; ++i) {
                u32 x = v[i];
                tmp[bucket[(x >> shift) & 32767u]++] = x;
            }
            v.swap(tmp);
        }
        u64 ans = 0;
        for (int i = 0; i < N; ++i) {
            ans = (ans + (u64)v[i] * (u64)(i + 1)) % MOD;
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
