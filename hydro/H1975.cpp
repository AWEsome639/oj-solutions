// bzoj-P2425 [HAOI2010] Counting
// Given a digit string s (no leading zero), reuse its non-zero digits and insert
// any number of zeros; count valid numbers (no leading zero) strictly smaller than s.
// For each used-zero count z in [0, zeros]:
//   L = nz + z. If L < len(s): all valid permutations of this length are smaller.
//   If L == len(s): lexicographic rank of s among valid permutations.
// Multinomial permutation via prime-factor cancellation; decimal big integer.
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>

static const int primes[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
static const int P = 15;

struct BigInt {
    std::vector<int> d; // little-endian decimal digits
    BigInt() {}
    BigInt(long long x) {
        if (x == 0) d.push_back(0);
        while (x) { d.push_back((int)(x % 10)); x /= 10; }
    }
    void setZero() { d.assign(1, 0); }
    void mul(int x) {
        if (x == 0) { setZero(); return; }
        long long carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            long long v = (long long)d[i] * x + carry;
            d[i] = (int)(v % 10);
            carry = v / 10;
        }
        while (carry) { d.push_back((int)(carry % 10)); carry /= 10; }
    }
    void add(const BigInt& o) {
        long long carry = 0; size_t i = 0;
        while (i < d.size() || i < o.d.size() || carry) {
            long long v = carry;
            if (i < d.size()) v += d[i];
            if (i < o.d.size()) v += o.d[i];
            int dig = (int)(v % 10);
            if (i < d.size()) d[i] = dig; else d.push_back(dig);
            carry = v / 10; i++;
        }
    }
    // *this = *this - o; assumes *this >= o.
    void sub(const BigInt& o) {
        long long borrow = 0; size_t i = 0;
        while (i < d.size()) {
            long long v = d[i] - borrow - (i < o.d.size() ? o.d[i] : 0);
            if (v < 0) { v += 10; borrow = 1; } else borrow = 0;
            d[i] = (int)v;
            i++;
        }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    std::string str() const {
        std::string s;
        for (int i = (int)d.size() - 1; i >= 0; --i) s.push_back(char('0' + d[i]));
        return s;
    }
};

int facExp(int x, int p) {
    int e = 0;
    while (x) { x /= p; e += x; }
    return e;
}

// multinomial permutations L! / prod(cnt[i]!)
BigInt perm(int L, const std::vector<int>& cnt) {
    std::vector<int> e(P, 0);
    for (int k = 0; k < P; ++k) e[k] = facExp(L, primes[k]);
    for (int c : cnt) {
        for (int k = 0; k < P; ++k) e[k] -= facExp(c, primes[k]);
    }
    BigInt ans(1);
    for (int k = 0; k < P; ++k)
        for (int t = 0; t < e[k]; ++t) ans.mul(primes[k]);
    return ans;
}

int main() {
    char buf[64];
    if (scanf("%s", buf) != 1) return 0;
    std::string s = buf;
    int len = (int)s.size();
    int cnt[10] = {0};
    for (char ch : s) cnt[ch - '0']++;
    int zeros = cnt[0];
    int nz = len - zeros;

    BigInt ans(0);
    for (int z = 0; z <= zeros; ++z) {
        int L = nz + z;
        if (L < len) {
            std::vector<int> cc(10);
            for (int d = 1; d < 10; ++d) cc[d] = cnt[d];
            cc[0] = z;
            BigInt tot = perm(L, cc);
            if (z > 0) {
                std::vector<int> rem(10);
                for (int d = 1; d < 10; ++d) rem[d] = cnt[d];
                rem[0] = z - 1;
                BigInt lead0 = perm(L - 1, rem);
                tot.sub(lead0);
            }
            ans.add(tot);
            continue;
        }
        if (L > len) continue;

        // L == len: lexicographic rank of s among valid permutations
        std::vector<int> rem(10);
        for (int d = 0; d < 10; ++d) rem[d] = cnt[d];
        BigInt rank(0);
        for (int i = 0; i < len; ++i) {
            int curd = s[i] - '0';
            for (int d = 0; d < curd; ++d) {
                if (rem[d] == 0) continue;
                if (i == 0 && d == 0) continue; // no leading zero
                rem[d]--;
                BigInt ways = perm(L - i - 1, rem);
                rank.add(ways);
                rem[d]++;
            }
            rem[curd]--;
        }
        ans.add(rank);
    }

    printf("%s\n", ans.str().c_str());
    return 0;
}
