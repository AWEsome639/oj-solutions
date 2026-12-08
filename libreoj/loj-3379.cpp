#include <cstdio>

// LOJ-3379 「CSP-S 2020」儒略日
// r 就是（正午为整数的）Julian Day Number：JD 0 = 公元前 4713-01-01 正午。
// 分界点：JD 2299160 = 1582-10-04（儒略历最后一天），JD 2299161 = 1582-10-15（格里高利历第一天）。
// 两种历法各用标准反算公式（年份为天文学年份，含 0 年），输出时 year<=0 转成公元前 1-year。
// 公式全部用 long long：年份最大约 1e9，中间量 ~1e12 量级，安全。

typedef long long ll;

int main(){
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    while (Q--) {
        ll r;
        scanf("%lld", &r);
        ll day, mon, year;
        if (r <= 2299160LL) {
            // 儒略历
            ll c = r + 32082;
            ll d = (4 * c + 3) / 1461;
            ll e = c - (1461 * d) / 4;
            ll mth = (5 * e + 2) / 153;
            day = e - (153 * mth + 2) / 5 + 1;
            mon = mth + 3 - 12 * (mth / 10);
            year = d - 4800 + mth / 10;
        } else {
            // 格里高利历
            ll a = r + 32044;
            ll b = (4 * a + 3) / 146097;
            ll c = a - (146097 * b) / 4;
            ll d = (4 * c + 3) / 1461;
            ll e = c - (1461 * d) / 4;
            ll mth = (5 * e + 2) / 153;
            day = e - (153 * mth + 2) / 5 + 1;
            mon = mth + 3 - 12 * (mth / 10);
            year = 100 * b + d - 4800 + mth / 10;
        }
        if (year <= 0) printf("%lld %lld %lld BC\n", day, mon, 1 - year);
        else printf("%lld %lld %lld\n", day, mon, year);
    }
    return 0;
}
