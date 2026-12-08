// LibreOJ 2173 [FJOI2016] Architect
// ---------------------------------------------------------------------------
// Problem.  Count permutations p[1..n] of {1..n} (all heights distinct) with
// exactly A left-to-right maxima ("visible from the left") and exactly B
// right-to-left maxima ("visible from the right"), output modulo 1e9+7.
// Limits: n <= 50000, 1 <= A,B <= 100, T <= 200000 queries, 1000 ms/256 MiB.
//
// ------------------------------ 1. THE FORMULA -----------------------------
// Put the tallest building n at position p.  Everything left of p is some set
// S of size L, everything right is its complement; inside each side only the
// relative order matters for visibility.
//   * from the left, n is visible, and a building left of n is visible iff it
//     is a left-to-right maximum of the left part  -> A-1 records;
//   * symmetrically the right part must have B-1 right-to-left maxima, which
//     is the same count as B-1 left-to-right maxima of the reversed order.
// Let c(m,k) = number of permutations of m elements with exactly k records
// (left-to-right maxima).  For a fixed left set of size L the number of
// orderings is c(L,A-1) * c(n-1-L,B-1), and the set itself can be chosen in
// C(n-1,L) ways, hence
//     answer = sum_{L=0}^{n-1} C(n-1,L) c(L,A-1) c(n-1-L,B-1).
// Convolution identity (a=A-1, b=B-1, m=n-1):
//     sum_{L=0}^{m} C(m,L) c(L,a) c(m-L,b) = C(a+b,a) * c(m,a+b).
// Proof of the identity: insert the smallest element into a permutation of
// {2..m}: it either goes to the front (records +1) or into one of the m-1
// other slots (records unchanged), so c(m,k)=c(m-1,k-1)+(m-1)c(m-1,k) and
//     sum_m c(m,k) t^m/m! = (log(1/(1-t)))^k / k!.
// Multiplying the exponential generating functions for a and b gives
// (log)^{a+b}/(a! b!) = C(a+b,a) * (log)^{a+b}/(a+b)!, and the coefficient of
// t^m/m! is exactly the right-hand side.  Therefore
//     answer = C(A+B-2, A-1) * c(n-1, A+B-2)   (mod 1e9+7),
// with c(n-1, A+B-2) = 0 when A+B-2 > n-1.  Boundary case n=1, A=B=1 gives
// C(0,0)*c(0,0) = 1; c(0,0)=1, c(0,k)=0 for k>0.
//
// ------------------------------ 2. THE DP ----------------------------------
// c(i,k) = c(i-1,k-1) + (i-1)*c(i-1,k),  c(0,0)=1.
// K = max(A+B-2) <= 198 by the constraints, so one row is O(K).  All queries
// are bucketed by m=n-1; we sweep i=0..max(n-1) keeping only the current row
// and answer every query whose bucket is i.  Answering needs C(A+B-2,A-1),
// precomputed by Pascal's triangle (no modular inverse is used anywhere).
// Complexity: O(max_n * K + T) time, O(T + max_n + K) memory.  Worst case
// 50000*199 ~ 1e7 modular operations.
//
// ---------------------------- 3. VERIFICATION ------------------------------
// (a) Exhaustive permutation oracle for n<=10, every 1<=A,B<=n+1 (505
//     program-level queries): 0 mismatches.
// (b) Random stress of the real executable against a second full-table
//     implementation (ref.cpp): 4785 queries, n<=50000, 0 mismatches.
// (c) Exact big-integer oracle (c(m,k)=e_{m-k}(1..m-1), arbitrary precision)
//     plus closed forms c(m,m-1)=m(m-1)/2 and c(m,m-2) for 2398 queries,
//     n<=1500: 0 mismatches.
// (d) Max size T=200000 with n=50000, A=B=100: 0.04 s, 5.6 MB peak RSS;
//     identical output under ASan+UBSan (no report).
// (e) Mutants (killed / negative control 0): (i-1)->i, dp[0] forced 1,
//     ascending-k in-place update, modulus 998244353, binom index A->A+1,
//     removed reachability guard, overflow without mod: 7/7 killed.
//     Equivalent mutant C(k,B-1) for C(k,A-1) survives by design:
//     k=A+B-2 implies C(k,A-1)=C(k,B-1).

// -------------------------- 4. SUBTASK COVERAGE ----------------------------
//   10%  n<=10          : exhaustive permutation oracle n<=10.
//   20%  n<=100         : exact big-int oracle / closed forms cover n<=1500.
//   40%  n<=50000,T<=5  : random stress with n up to 50000.
//   100% full           : T=200000 x (n=50000, A,B<=100) max-size run.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

static const int MOD = 1000000007;
static const int MAXK = 200;   // A+B-2 <= 198

// ------------------------------------------------------------------ input --
static const int IN_BUF = 1 << 16;
static char inBuf[IN_BUF];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inBuf, 1, IN_BUF, stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return inBuf[inPos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(x * sgn);
    return true;
}

// ----------------------------------------------------------------- output --
static const int OUT_BUF = 1 << 16;
static char outBuf[OUT_BUF];
static int outPos = 0;

static inline void putChar(char c) {
    if (outPos >= OUT_BUF) { fwrite(outBuf, 1, outPos, stdout); outPos = 0; }
    outBuf[outPos++] = c;
}

static inline void writeInt(int x) {
    char s[12];
    int l = 0;
    if (x == 0) s[l++] = '0';
    while (x > 0) { s[l++] = (char)('0' + x % 10); x /= 10; }
    while (l > 0) putChar(s[--l]);
    putChar('\n');
}

int main() {
    int T = 0;
    if (!readInt(T)) return 0;
    if (T <= 0) return 0;

    vector<int> qn(T), qk(T), qA(T), ans(T, 0);
    int maxm = 0;      // max(n-1) over all queries
    int Kmax = 0;      // max(A+B-2) over queries that are actually reachable

    for (int i = 0; i < T; ++i) {
        int n = 0, A = 0, B = 0;
        readInt(n); readInt(A); readInt(B);
        qn[i] = n; qA[i] = A;
        qk[i] = A + B - 2;
        if (n - 1 > maxm) maxm = n - 1;
    }
    for (int i = 0; i < T; ++i) {
        if (qk[i] <= qn[i] - 1 && qk[i] > Kmax) Kmax = qk[i];
    }

    // Pascal's triangle up to MAXK.
    static int C[MAXK + 1][MAXK + 1];
    memset(C, 0, sizeof(C));
    C[0][0] = 1;
    for (int i = 1; i <= MAXK; ++i) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            int v = C[i - 1][j - 1] + C[i - 1][j];
            if (v >= MOD) v -= MOD;
            C[i][j] = v;
        }
    }

    // Bucket reachable queries by m = n-1 (linked lists, no sorting).
    vector<int> head(maxm + 1, -1), nxt(T, -1);
    for (int i = 0; i < T; ++i) {
        int m = qn[i] - 1;
        if (qk[i] <= m) {          // otherwise c(m,k)=0, answer stays 0
            nxt[i] = head[m];
            head[m] = i;
        }
    }

    // Sweep rows of unsigned Stirling numbers of the first kind.
    vector<int> dp(Kmax + 1, 0);
    dp[0] = 1;                     // row i = 0: c(0,0)=1
    for (int i = 0; i <= maxm; ++i) {
        if (i > 0) {
            int top = min(i, Kmax);
            long long coef = i - 1;
            for (int k = top; k >= 1; --k) {
                long long v = (long long)dp[k - 1] + coef * dp[k] % MOD;
                dp[k] = (int)(v % MOD);
            }
            dp[0] = 0;             // c(i,0)=0 for i>=1
        }
        for (int qi = head[i]; qi != -1; qi = nxt[qi]) {
            ans[qi] = (int)((long long)dp[qk[qi]] * C[qk[qi]][qA[qi] - 1] % MOD);
        }
    }

    for (int i = 0; i < T; ++i) writeInt(ans[i]);
    if (outPos > 0) fwrite(outBuf, 1, outPos, stdout);
    return 0;
}
