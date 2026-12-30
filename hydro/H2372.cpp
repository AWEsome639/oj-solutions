// bzoj-P2822 [AHOI2012] Tree House Stairs
// Number of ways = Catalan number C_N = 1/(N+1) * C(2N,N)
// Recurrence: C_0=1, C_i = C_{i-1}*(4i-2)/(i+1); decimal big integer.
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
    void mul(int x) {
        int carry = 0;
        for (size_t i = 0; i < d.size(); ++i) {
            long long v = (long long)d[i] * x + carry;
            d[i] = (int)(v % 10);
            carry = (int)(v / 10);
        }
        while (carry) { d.push_back(carry % 10); carry /= 10; }
    }
    void div(int x) {
        int rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            rem = rem * 10 + d[i];
            d[i] = rem / x;
            rem %= x;
        }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    std::string str() const {
        std::string s;
        for (int i = (int)d.size() - 1; i >= 0; --i) s.push_back(char('0' + d[i]));
        return s;
    }
};

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    BigInt c(1); // C_0 = 1
    for (int i = 1; i <= N; ++i) {
        c.mul(4 * i - 2);
        c.div(i + 1);
    }
    printf("%s\n", c.str().c_str());
    return 0;
}
