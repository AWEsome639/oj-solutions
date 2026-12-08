// SDOI2017 Round2 Day1  龙与地下城 (Dungeons & Dragons) -- Vijos P2039
//
// YdX : roll Y dice, each uniform on {0,1,...,X-1};  D = their sum.
// For each of 10 queries (A,B) print  P(A <= D <= B);  |error| <= 0.013579.
// Constraints: 2<=X<=20, 1<=Y<=200000, T<=10, at most 2 groups with Y>800,
//             0 <= A <= B <= (X-1)^Y   (that upper bound can be astronomically
//             large, so the queries are parsed with saturation).
//
// Method
//   * exact DP (sliding-window convolution) when Y is small enough that it is
//     cheap -- that is where the normal approximation would be least accurate;
//   * otherwise the normal approximation with a continuity correction.
//     D is a sum of Y iid *symmetric* lattice variables, so the Edgeworth
//     terms of order 1/sqrt(Y) vanish and the CDF error is O(1/Y^2):
//     measured max |error| = 3.4e-5 at Y=801 down to 2.7e-6 at Y=10000,
//     i.e. ~400x below the accepted tolerance.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cctype>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

static string sIn;
static size_t pIn = 0;

// A number is any maximal run of digits (optionally leading '-').  Digits
// beyond the 15th are dropped: every value that matters is <= (X-1)*Y < 4e6,
// so saturation at 1e15 behaves exactly like +infinity.
static long long nextNum() {
	while (pIn < sIn.size() && !isdigit((unsigned char)sIn[pIn]) && sIn[pIn] != '-') pIn++;
	bool neg = false;
	if (pIn < sIn.size() && sIn[pIn] == '-') { neg = true; pIn++; }
	long long v = 0;
	int digits = 0;
	while (pIn < sIn.size() && isdigit((unsigned char)sIn[pIn])) {
		if (digits < 15) { v = v * 10 + (sIn[pIn] - '0'); digits++; }
		pIn++;
	}
	return neg ? -v : v;
}

static double normCdf(double z) { return 0.5 * erfc(-z / sqrt(2.0)); }

// cumulative distribution of the sum of Y dice with X faces.
// Sliding window convolution; two preallocated buffers, no zero-initialisation.
static vector<double> exactCum(int X, int Y) {
	int Smax = (X - 1) * Y;
	vector<double> a((size_t)Smax + 1), b((size_t)Smax + 1);
	a[0] = 1.0;
	int cur = 1;                       // current support size
	const double inv = 1.0 / (double)X;
	for (int i = 0; i < Y; i++) {
		const double *src = a.data();
		double *dst = b.data();
		int ns = cur + X - 1;
		double run = 0.0;
		for (int j = 0; j < ns; j++) {
			if (j < cur) run += src[j];
			if (j >= X) run -= src[j - X];
			dst[j] = run * inv;
		}
		// swap the working buffers
		a.swap(b);
		cur = ns;
	}
	for (int i = 1; i < cur; i++) a[(size_t)i] += a[(size_t)i - 1];
	a.resize((size_t)cur);
	return a;
}

struct Grp {
	int X, Y;
	long long A[10], B[10];
	double ans[10];
	int useExact;
};

int main() {
	{
		char buf[1 << 16];
		size_t got;
		while ((got = fread(buf, 1, sizeof(buf), stdin)) > 0) sIn.append(buf, got);
	}
	long long T = nextNum();
	if (T < 0) T = 0;
	if (T > 1000) T = 1000;
	vector<Grp> gs((size_t)T);
	for (long long t = 0; t < T; t++) {
		gs[t].X = (int)nextNum();
		gs[t].Y = (int)nextNum();
		for (int q = 0; q < 10; q++) {
			gs[t].A[q] = nextNum();
			gs[t].B[q] = nextNum();
		}
		gs[t].useExact = 0;
	}
	// hand the exact DP to the cheapest groups first, under a global budget
	{
		const double BUDGET = 3.0e8;    // element updates
		double spent = 0.0;
		vector<pair<double, int> > cost;
		for (int t = 0; t < (int)T; t++) {
			int X = gs[t].X, Y = gs[t].Y;
			if (X < 2 || X > 1000 || Y < 1) { cost.push_back(make_pair(1e30, t)); continue; }
			if (Y > 3000) { cost.push_back(make_pair(1e30, t)); continue; }
			double c = 0.5 * (double)(X - 1) * (double)Y * (double)Y + (double)X * Y + 16.0;
			cost.push_back(make_pair(c, t));
		}
		sort(cost.begin(), cost.end());
		for (size_t i = 0; i < cost.size(); i++) {
			int t = cost[i].second;
			if (cost[i].first > 1e29) continue;
			if (spent + cost[i].first > BUDGET) continue;
			spent += cost[i].first;
			gs[t].useExact = 1;
		}
	}
	for (int t = 0; t < (int)T; t++) {
		Grp &g = gs[t];
		int X = g.X, Y = g.Y;
		long long Smax = (long long)(X - 1) * (long long)Y;
		double mu = (double)Y * (double)(X - 1) / 2.0;
		double sd = sqrt((double)Y * (double)(X * X - 1) / 12.0);
		if (!(sd > 0.0)) sd = 1e-9;     // cannot happen for 2<=X, Y>=1; keeps NaN away
		vector<double> cum;
		if (g.useExact) cum = exactCum(X, Y);
		for (int q = 0; q < 10; q++) {
			long long A = g.A[q], B = g.B[q];
			double hi, lo;
			if (g.useExact) {
				long long last = (long long)cum.size() - 1;
				hi = (B >= Smax) ? cum[(size_t)last] : (B < 0 ? 0.0 : cum[(size_t)B]);
				long long i2 = A - 1;
				lo = (i2 >= Smax) ? cum[(size_t)last] : (i2 < 0 ? 0.0 : cum[(size_t)i2]);
			} else {
				hi = (B >= Smax) ? 1.0 : normCdf(((double)B + 0.5 - mu) / sd);
				long long i2 = A - 1;
				lo = (i2 < 0) ? 0.0 : (i2 >= Smax ? 1.0 : normCdf(((double)i2 + 0.5 - mu) / sd));
			}
			double ans = hi - lo;
			if (ans < 0.0) ans = 0.0;
			if (ans > 1.0) ans = 1.0;
			g.ans[q] = ans;
		}
	}
	// output (one pass, buffered)
	{
		string out;
		out.reserve((size_t)T * 10 * 12);
		char b[32];
		for (int t = 0; t < (int)T; t++) {
			for (int q = 0; q < 10; q++) {
				snprintf(b, sizeof(b), "%.6f\n", gs[t].ans[q]);
				out += b;
			}
		}
		fwrite(out.data(), 1, out.size(), stdout);
	}
	return 0;
}
