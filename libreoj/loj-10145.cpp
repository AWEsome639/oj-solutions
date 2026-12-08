// ===========================================================================
// LOJ #10145  "Yiben Tong 4.6 Exercise 2"  Depressed Cashier
// (original problem: NOI 2004)
// displayId = 10145, API id = 10145, standard IO, checker = "lines".
//
// STATEMENT
//   n commands, every salary is compared with a fixed lower bound mn.
//     I k : hire a new employee with salary k; if k < mn he leaves at once
//           (and is NOT counted in the final "left" number).
//     A k : add k to every salary.
//     S k : subtract k from every salary; every employee whose salary becomes
//           < mn leaves and is counted in the final "left" number.
//     F k : print the k-th LARGEST current salary, or -1 if fewer than k
//           employees are present.
//   After all commands print the total number of employees who left because
//   of an S command.
//
// ---------------------------------------------------------------------------
// DERIVATION
// ---------------------------------------------------------------------------
// Let  delta  be the running net adjustment (sum of A values minus sum of S
// values) since the start of the program.
//
// (1) Fix one employee.  If he was hired with salary k at a moment when the
//     running adjustment was d0, then at any later moment his salary is
//         salary = k + (delta - d0) = (k - d0) + delta .
//     The quantity  r = k - d0  is fixed for the whole life of that employee;
//     A/S commands only move  delta  and never move  r.
//     We call r the REDUCED salary.  Two immediate consequences follow.
//
// (2) Departures.  salary < mn  <=>  r + delta < mn  <=>  r < mn - delta.
//     So after an S command the employees that must leave are exactly those
//     whose reduced salary is smaller than the threshold T = mn - delta:
//     a PREFIX of the reduced salaries, no matter how large the values are.
//
// (3) Order statistic.  All employees share the same delta, therefore
//         salary_i < salary_j  <=>  r_i < r_j .
//     Salary order and reduced-salary order coincide, hence
//         k-th largest salary = (total - k + 1)-th smallest reduced salary
//                             + delta .
//
// (4) Hiring.  If k < mn the employee leaves immediately, so he never enters
//     the structure and is not counted (the statement excludes this case from
//     the final answer).  This is handled by simply skipping such an I.
//
// (5) Offline preprocessing.  All commands are read first, so the running
//     adjustment d0 right before every I command is known in advance.  The
//     only reduced values that can ever appear are  k - d0  of the accepted I
//     commands.  Compress those values and keep their multiplicities in a
//     Fenwick tree; no balanced BST is needed and all operations become
//         - insert one employee            : point add +1
//         - delete every r < T             : prefix count + repeated extraction
//         - k-th smallest reduced salary   : Fenwick order statistic
//     The extraction loop removes a whole multiplicity bucket per iteration
//     and every employee is removed at most once, so over the whole run it
//     performs at most (#accepted I) iterations.
//
// COMPLEXITY
//   Let M = number of distinct reduced values (M <= number of I commands).
//   Time  O((n + I) log M), memory O(n + M).
//   Values fit in 64-bit: |delta| <= 100 * 10^3 = 10^5, k <= 10^5.
//
// EDGE CASES COVERED
//   * F with k > current size             -> -1
//   * S that empties the company          -> loop must stop on empty prefix
//   * I below mn                          -> skipped and NOT counted
//   * duplicate reduced values            -> per-bucket multiplicity array
//   * an A lowers the threshold and a later S raises it again; a bucket that
//     was emptied earlier may receive new employees, and the prefix test
//     re-detects it because it is recomputed from the Fenwick tree.
// ===========================================================================

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace std;

// ---------------------------------------------------------------------------
// Fenwick tree over compressed reduced salaries.
//   add(pos, v)          : point add
//   prefixCount(cnt)     : number of employees in positions [0, cnt)
//   kth(k)               : 0-based position of the k-th smallest element
// ---------------------------------------------------------------------------
struct Fenwick {
    int n;
    vector<int> tree;

    void init(int n_) {
        n = n_;
        tree.assign(n + 1, 0);
    }
    void add(int pos, int v) {
        for (int i = pos + 1; i <= n; i += i & -i) tree[i] += v;
    }
    int prefixCount(int cnt) const {
        int s = 0;
        for (int i = cnt; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
    int kth(int k) const {          // 1 <= k <= total count
        int idx = 0;
        int step = 1;
        while ((step << 1) <= n) step <<= 1;
        for (; step; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && tree[nxt] < k) {
                idx = nxt;
                k -= tree[nxt];
            }
        }
        return idx;                 // 0-based position
    }
};

int main() {
    int n;
    long long mn;
    if (scanf("%d %lld", &n, &mn) != 2) return 0;

    vector<char> op(n);
    vector<long long> val(n);
    vector<long long> deltaAt(n);   // running adjustment BEFORE command i

    long long delta = 0;
    vector<long long> reduced;      // all reduced salaries that can appear

    for (int i = 0; i < n; ++i) {
        char s[4];
        long long k;
        scanf("%s %lld", s, &k);
        op[i] = s[0];
        val[i] = k;
        deltaAt[i] = delta;
        if (op[i] == 'I' && k >= mn) reduced.push_back(k - delta);
        if (op[i] == 'A') delta += k;
        if (op[i] == 'S') delta -= k;
    }

    // Coordinate compression of the reduced salaries.
    sort(reduced.begin(), reduced.end());
    reduced.erase(unique(reduced.begin(), reduced.end()), reduced.end());
    int m = (int)reduced.size();

    Fenwick fw;
    fw.init(m);
    vector<int> cnt(m, 0);          // multiplicity of every compressed value

    long long cur = 0;              // running adjustment while replaying
    long long leftCompany = 0;      // employees that left because of an S
    int total = 0;                  // current number of employees

    for (int i = 0; i < n; ++i) {
        char c = op[i];
        long long k = val[i];

        if (c == 'I') {
            if (k < mn) continue;               // leaves immediately, not counted
            long long r = k - deltaAt[i];
            int pos = (int)(lower_bound(reduced.begin(), reduced.end(), r) -
                            reduced.begin());
            fw.add(pos, 1);
            cnt[pos] += 1;
            total += 1;
        } else if (c == 'A') {
            cur += k;
        } else if (c == 'S') {
            cur -= k;
            long long threshold = mn - cur;     // r < threshold must leave
            int pref = (int)(lower_bound(reduced.begin(), reduced.end(),
                                         threshold) - reduced.begin());
            // Remove every employee whose reduced salary is below threshold.
            while (fw.prefixCount(pref) > 0) {
                int pos = fw.kth(1);            // smallest reduced salary
                int c2 = cnt[pos];
                fw.add(pos, -c2);
                cnt[pos] = 0;
                total -= c2;
                leftCompany += c2;
            }
        } else {                                 // 'F'
            if (k > total) {
                puts("-1");
            } else {
                int pos = fw.kth(total - (int)k + 1);   // k-th largest
                printf("%lld\n", reduced[pos] + cur);
            }
        }
    }

    printf("%lld\n", leftCompany);
    return 0;
}
