// LOJ #3209 "CSP-S 2019" Bracket Tree (kuo hao shu)
// ---------------------------------------------------------------------------
// Task:
//   A rooted tree with n nodes (root = 1, fa[u] < u). Node u carries one
//   bracket br[u] in {'(', ')'}. Let s_u be the string of brackets on the
//   simple path root -> u. Let k_u be the number of substrings of s_u that are
//   valid bracket strings, where substrings are distinguished by POSITION
//   (different l or different r means different substring, even if the
//   contents look equal). Output  XOR_{u=1..n} ( u * k_u ).
//   n <= 5*10^5, time 1000 ms, memory 256 MiB, standard-ish file I/O:
//   read brackets.in / write brackets.out.
//
// Derivation (kept in the source, as required):
//   Define g[u] = number of valid substrings of s_u that END exactly at the
//   last character (position u). Then k[u] = k[fa[u]] + g[u], because every
//   valid substring of s_u either does not use position u (there are k[fa[u]]
//   of those, all inside s_fa[u]) or ends at u (g[u] of those).
//
//   Case br[u] = '(' : no valid substring can end at '(', so g[u] = 0.
//
//   Case br[u] = ')' : let p be the '(' that matches this ')' under the usual
//   stack matching of s_u (p = the deepest still-unmatched '(' on the
//   root->u path; p exists iff that stack is non-empty). Claim:
//       g[u] = g[fa[p]] + 1.
//   Proof. A valid substring ending at u starts at some q and is balanced.
//   Since it is balanced and s[u] = ')', the pair (p, u) is a balanced block
//   matched inside this substring, so q <= p. Write the substring as
//       s[q .. p-1] + s[p .. u].
//   s[p .. u] is the balanced pair "(" + balanced + ")", hence balanced;
//   removing it from the balanced substring leaves s[q .. p-1] balanced, and
//   that is a valid substring of s_{fa[p]} ending exactly at position p-1.
//   Conversely, prepending the balanced block s[p..u] to ANY valid substring
//   of s_{fa[p]} ending at p-1 yields a valid substring of s_u ending at u.
//   This is a bijection, plus the single substring s[p..u] itself (the
//   "empty prefix" element), giving g[u] = g[fa[p]] + 1.               QED
//
//   The stack matching is persistent per node, so no DFS is needed:
//     top[u] = deepest unmatched '(' on the root->u path (0 if none),
//     pre[u] = stack top just before u was pushed  (only for br[u] == '(').
//   If br[u] == '(' : top[u] = u, pre[u] = top[fa[u]].
//   If br[u] == ')' and p = top[fa[u]] != 0:
//                     g[u] = g[fa[p]] + 1, top[u] = pre[p] (this pops p).
//   If the stack is empty: g[u] = 0, top[u] = 0.
//   Every node only reads its parent's state, and fa[u] < u, so one forward
//   sweep u = 1 .. n is enough: no recursion, no explicit DFS (a 5*10^5 long
//   chain cannot overflow the call stack because there are no calls).
//
// Complexity: O(n) time, O(n) memory (seven int arrays + one long long array).
// Numeric range: g[u] <= n fits 32-bit. k[u] <= n/2*(n/2+1)/2 ~ 3.2*10^10 for
// n = 5*10^5 (attained by the chain "()()...()"), so k must be 64-bit; the
// term u*k[u] <= 1.6*10^16 < 2^63, and XOR of non-negative 64-bit values
// stays non-negative. No shifts are used anywhere, so rule "int >> b, b>=32"
// cannot be triggered. No floating point, no silent clamping.
//
// File I/O: judgeInfo.fileIo = {brackets.in, brackets.out} -> keep both
// freopen lines (the judge really runs the executable with these files).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <cmath>

static const int MAXN = 500000 + 5;

static int n;
static char br[MAXN];        // 1-based: br[u] = '(' or ')'
static int fa[MAXN];         // fa[1] = 0, fa[u] < u for u >= 2
static int top[MAXN];        // deepest unmatched '(' on root->u path, 0 = none
static int pre[MAXN];        // stack top just before u was pushed (u is '(')
static int g[MAXN];          // #valid substrings of s_u ending exactly at u
static long long karr[MAXN]; // karr[u] = #valid substrings of s_u

int main() {
    freopen("brackets.in", "r", stdin);
    freopen("brackets.out", "w", stdout);

    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", br + 1);
    for (int u = 2; u <= n; ++u) scanf("%d", &fa[u]);

    fa[1] = 0;
    top[0] = 0;
    pre[0] = 0;
    g[0] = 0;
    karr[0] = 0;

    long long ans = 0;
    for (int u = 1; u <= n; ++u) {
        const int f = fa[u];
        if (br[u] == '(') {
            g[u] = 0;
            top[u] = u;
            pre[u] = top[f];
        } else {
            const int p = top[f];
            if (p != 0) {
                g[u] = g[fa[p]] + 1;
                top[u] = pre[p];
            } else {
                g[u] = 0;
                top[u] = 0;
            }
        }
        karr[u] = karr[f] + g[u];
        ans ^= (long long)u * karr[u];
    }

    printf("%lld\n", ans);
    return 0;
}
