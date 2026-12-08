// LOJ-2603 「NOIP2012」国王游戏
// 贪心：按 a*b 升序排列（交换论证），逐位用国王左手乘积除以右手取 max。
// 乘积可达 10000^1000（4000 位），手写高精度（base 1e8）乘小整数、除小整数、比较。
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const int BASE = 100000000;

struct Big {
    vector<int> d; // little-endian, base 1e8
    void setInt(int x) {
        d.clear();
        if (x == 0) { d.push_back(0); return; }
        while (x > 0) { d.push_back(x % BASE); x /= BASE; }
    }
    void mulInt(int m) {
        long long carry = 0;
        for (int i = 0; i < (int)d.size(); ++i) {
            long long cur = (long long)d[i] * m + carry;
            d[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) { d.push_back((int)(carry % BASE)); carry /= BASE; }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    Big divInt(int v) const { // 向下取整
        Big r;
        r.d.assign(d.size(), 0);
        long long rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; --i) {
            long long cur = rem * BASE + d[i];
            r.d[i] = (int)(cur / v);
            rem = cur % v;
        }
        while (r.d.size() > 1 && r.d.back() == 0) r.d.pop_back();
        return r;
    }
    bool lessThan(const Big &o) const {
        if (d.size() != o.d.size()) return d.size() < o.d.size();
        for (int i = (int)d.size() - 1; i >= 0; --i)
            if (d[i] != o.d[i]) return d[i] < o.d[i];
        return false;
    }
    void print() const {
        printf("%d", d.back());
        for (int i = (int)d.size() - 2; i >= 0; --i) printf("%08d", d[i]);
        printf("\n");
    }
};

struct Minister { int a, b; long long key; };

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int ka, kb;
    scanf("%d %d", &ka, &kb);
    vector<Minister> v(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &v[i].a, &v[i].b);
        v[i].key = (long long)v[i].a * v[i].b;
    }
    sort(v.begin(), v.end(), [](const Minister &x, const Minister &y) { return x.key < y.key; });

    Big prod, ans;
    prod.setInt(ka);
    ans.setInt(0);
    for (int i = 0; i < n; ++i) {
        Big cur = prod.divInt(v[i].b);
        if (ans.lessThan(cur)) ans = cur;
        prod.mulInt(v[i].a);
    }
    ans.print();
    return 0;
}
