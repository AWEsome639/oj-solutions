#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5005;
const int P = 998244353;

template <typename T> void read(T &x) {
	int f = 1; x = 0;
	char c = getchar();
	for (; !isdigit(c); c = getchar()) if (c == '-') f = -1;
	for (; isdigit(c); c = getchar()) x = x * 10 + c - '0';
	x *= f;
}
struct interval {int l, r, v; };
struct point {int pos; bool disabled; };

interval a[MAXN];
int T, n, q, m;
long long ans, dp[MAXN][MAXN];

bool cmpv(interval x, interval y) { return x.v < y.v; }
bool cmpl(interval x, interval y) { return x.l < y.l; }
bool cmppos(point x, point y) {
	if (x.pos == y.pos) return (x.disabled && !y.disabled);
	else return x.pos < y.pos;
}
long long power(long long x, long long y) {
	if (y == 0) return 1;
	long long tmp = power(x, y / 2);
	if (y % 2 == 0) return tmp * tmp % P;
	else return tmp * tmp % P * x % P;
}
long long func(long long n, long long k) {
	if (n == 1) return 1;
	long long tmp = power(k, n) - power(k - 1, n) + P;
	return tmp % P;
}
void solve(int ql, int qr) {
	int oldqr = qr;
	int oldlen = 0, pos = 0;
	sort(a + ql, a + qr + 1, cmpl);
	for (int i = ql; i <= qr; i++)
		if (a[i].r > pos) {
			oldlen += a[i].r - max(pos, a[i].l - 1);
			pos = a[i].r;
		}
	for (int i = ql; i <= qr; i++)
	for (int j = ql; j <= qr; j++)
		if (i != j && a[i].l <= a[j].l && a[i].r >= a[j].r) {
			swap(a[i], a[qr]);
			qr--; i--;
			break;
		}
	int newlen = 0; pos = 0;
	sort(a + ql, a + qr + 1, cmpl);
	static point p[MAXN];
	static int l[MAXN], r[MAXN];
	int tot = 0, total = 0;
	for (int i = ql; i <= qr; i++) {
		if (a[i].l > pos) p[++tot] = (point) {a[i].l, true};
		else p[++tot] = (point) {a[i].l, false};
		p[++tot] = (point) {a[i].r, false};
		if (a[i].r > pos) {
			newlen += a[i].r - max(pos, a[i].l - 1);
			pos = a[i].r;
		}
	}
	sort(p + 1, p + tot + 1, cmppos);
	total++;
	l[total] = r[total] = p[1].pos;
	for (int i = 2; i <= tot; i++) {
		if (!p[i].disabled && p[i].pos > p[i - 1].pos + 1) {
			total++;
			l[total] = p[i - 1].pos + 1;
			r[total] = p[i].pos - 1;
		}
		if (p[i].pos > p[i - 1].pos) {
			total++;
			l[total] = r[total] = p[i].pos;
		}
	}
	for (int i = 0; i <= total; i++)
		memset(dp[i], 0, sizeof(dp[i]));
	dp[0][ql - 1] = 1;
	for (int i = 1; i <= total; i++)
	for (int j = ql - 1; j <= qr; j++) {
		if (dp[i - 1][j] == 0) continue;
		if (j != qr && l[i] > a[j + 1].r) continue;
		long long val = dp[i - 1][j], tmp, len;
		len = r[i] - l[i] + 1;
		tmp = val * power(a[ql].v - 1, len) % P;
		dp[i][j] = (dp[i][j] + tmp) % P;
		int dest = j;
		tmp = val * func(len, a[ql].v) % P;
		while (dest < qr && l[i] >= a[dest + 1].l) dest++;
		dp[i][dest] = (dp[i][dest] + tmp) % P;
	}
	ans = ans * dp[total][qr] % P;
	ans = ans * power(a[ql].v, oldlen - newlen) % P;
	sort(a + ql, a + oldqr + 1, cmpl);
	for (int i = ql; i <= oldqr; i++) {
		if (a[i].l > a[i].r) continue;
		for (int j = i + 1; j <= q; j++) {
			if (a[j].l >= a[i].l && a[j].l <= a[i].r) a[j].l = a[i].l;
			else if (a[j].l > a[i].r) a[j].l -= a[i].r - a[i].l + 1;
			if (a[j].r >= a[i].l && a[j].r <= a[i].r) a[j].r = a[i].l - 1;
			else if (a[j].r > a[i].r) a[j].r -= a[i].r - a[i].l + 1;
			if (a[j].l > a[j].r && j > oldqr) {
				ans = 0;
				return;
			}
		}
	}
}
int main() {
	read(T);
	while (T--) {
		read(n), read(q), read(m);
		for (int i = 1; i <= q; i++)
			read(a[i].l), read(a[i].r), read(a[i].v);
		sort(a + 1, a + q + 1, cmpl);
		ans = 1; int pos = 0;
		for (int i = 1; i <= q; i++) {
			if (a[i].l > pos) ans = ans * power(m, a[i].l - pos - 1) % P;
			pos = max(pos, a[i].r);
		}
		ans = ans * power(m, n - pos) % P;
		sort(a + 1, a + q + 1, cmpv);
		int last = 0; a[q + 1].v = 0;
		for (int i = 1; i <= q; i++)
			if (a[i].v != a[i + 1].v) {
				solve(last + 1, i);
				last = i;
				if (ans == 0) break;
			}
		printf("%lld\n", ans);
	}
	return 0;
}
