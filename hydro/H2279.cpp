// bzoj-P2729 [HNOI2012] Queue
// n boys, m girls, 2 teachers in a line; no two girls adjacent, teachers not adjacent; all distinct.
// Case A: teachers in different gaps around the boys: n! * P(n+1,2) * P(n+3,m)
// Case B: teachers in same gap separated by one girl (T-G-T block): n!*(n+1)*m*2*P(n+2,m-1)
#include <cstdio>
#include <vector>
#include <string>

struct BigInt {
    std::vector<int> d; // little-endian decimal digits
    BigInt() {}
    BigInt(long long x) {
        if (x == 0) d.push_back(0);
        while (x) { d.push_back(x % 10); x /= 10; }
    }
    void setZero() { d.assign(1, 0); }
    void mul(int x) {
        if (x == 0) { setZero(); return; }
        int carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            long long v = (long long)d[i] * x + carry;
            d[i] = (int)(v % 10);
            carry = (int)(v / 10);
        }
        while (carry) { d.push_back(carry % 10); carry /= 10; }
    }
    void add(const BigInt& o) {
        int carry = 0; size_t i = 0;
        while (i < d.size() || i < o.d.size() || carry) {
            long long v = carry;
            if (i < d.size()) v += d[i];
            if (i < o.d.size()) v += o.d[i];
            int dig = (int)(v % 10);
            if (i < d.size()) d[i] = dig; else d.push_back(dig);
            carry = (int)(v / 10); i++;
        }
    }
    std::string str() const {
        std::string s;
        for (int i = (int)d.size() - 1; i >= 0; --i) s.push_back(char('0' + d[i]));
        return s;
    }
};

// multiply ans by P(a,b)=a*(a-1)*...*(a-b+1); set ans to 0 if b out of range.
void mulP(BigInt& ans, int a, int b) {
    if (b < 0 || b > a) { ans.setZero(); return; }
    for (int i = 0; i < b; ++i) ans.mul(a - i);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    BigInt A(1);
    for (int i = 2; i <= n; ++i) A.mul(i);   // n!
    mulP(A, n + 1, 2);                        // P(n+1,2)
    mulP(A, n + 3, m);                        // P(n+3,m)
    BigInt B(1);
    for (int i = 2; i <= n; ++i) B.mul(i);   // n!
    B.mul(n + 1); B.mul(m); B.mul(2);
    mulP(B, n + 2, m - 1);                     // P(n+2,m-1)
    A.add(B);
    printf("%s\n", A.str().c_str());
    return 0;
}
