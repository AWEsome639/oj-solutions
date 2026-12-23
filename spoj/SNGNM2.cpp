#include <bits/stdc++.h>
using namespace std;
static long long sumVals, sumDS;
static inline int digitSum(long long x) {
    int s = 0;
    while (x > 0) { s += (int)(x % 10); x /= 10; }
    while (s >= 10) {
        int t = 0;
        while (s > 0) { t += s % 10; s /= 10; }
        s = t;
    }
    return s;
}
static void processNum(const char *s, int len) {
    if (len < 3) {
        long long v = 0;
        for (int i = 0; i < len; ++i) v = v * 10 + (s[i] - '0');
        sumVals += v;
        sumDS += digitSum(v);
        return;
    }
    int sum = 0;
    for (int i = 0; i < len; ++i) sum += s[i] - '0';
    int avg = sum / len;
    char low[600], high[600], ns[605];
    int nl = 0, nh = 0;
    for (int i = 0; i < len; ++i) {
        if (s[i] - '0' > avg) high[nh++] = s[i];
        else low[nl++] = s[i];
    }
    int p = 0;
    for (int i = nl - 1; i >= 0; --i) ns[p++] = low[i];
    ns[p++] = char('0' + avg);
    for (int i = 0; i < nh; ++i) ns[p++] = high[i];
    char odd[605], even[605];
    int no = 0, ne = 0;
    for (int i = 0; i < p; ++i) {
        if ((i & 1) == 0) odd[no++] = ns[i];
        else even[ne++] = ns[i];
    }
    processNum(odd, no);
    processNum(even, ne);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int n;
        scanf("%d", &n);
        for (int qi = 0; qi < n; ++qi) {
            char buf[660];
            scanf("%s", buf);
            string orig = buf;
            sumVals = sumDS = 0;
            processNum(buf, (int)orig.size());
            int alpha = digitSum(sumVals);
            int beta = digitSum(sumDS);
            int diff = abs(alpha - beta);
            bool has[10] = {false};
            for (char ch : orig) has[ch - '0'] = true;
            bool magic = has[alpha] && has[beta] && has[diff];
            out += to_string(alpha); out.push_back(' ');
            out += to_string(beta); out.push_back(' ');
            out += (magic ? "yes\n" : "no\n");
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
