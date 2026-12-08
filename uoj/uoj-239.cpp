// UOJ #239 【IOI2016】messy  (function-only submission: no main)
// Interactive library: messy.h  ->  add_element / check_element / compile_set
#include <vector>
#include <string>

#include "messy.h"

namespace {

int N;  // length of every bit string == number of values == permutation length

// Idea: for a value interval [l, r] with mid = (l+r)/2, add, for every i in [l, mid],
// the string that is '1' outside [l, r] and '1' only at i inside [l, r]:
//     zeros exactly on [l, r] \ {i}
// After compile_set (bit j of every element moves to index p[j]) that element has
//     zeros exactly on {pos : p[pos] in [l,r]} \ {pos of value i}
// = (current block of positions) minus one position.
// So, given the block P of positions holding values in [l, r], the candidate string
// "all ones except P \ {pos}" is present  <=>  pos is the position of some value in [l, mid].
// One check per position per node => r = n log n total, adds = (n/2) log n.
void addRange(int l, int r) {
    if (l >= r) return;
    std::string s(N, '0');
    for (int j = 0; j < l; ++j) s[j] = '1';
    for (int j = r + 1; j < N; ++j) s[j] = '1';
    int mid = (l + r) >> 1;
    for (int i = l; i <= mid; ++i) {
        s[i] = '1';
        add_element(s);
        s[i] = '0';
    }
    addRange(l, mid);
    addRange(mid + 1, r);
}

// Invariant: ans[l..r] is exactly the set of positions whose value lies in [l, r].
void solveRange(int l, int r, std::vector<int>& ans, std::vector<int>& buf) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    std::string s(N, '0');
    for (int i = 0; i < l; ++i) s[ans[i]] = '1';
    for (int i = r + 1; i < N; ++i) s[ans[i]] = '1';
    int c1 = 0, c2 = 0;
    for (int i = l; i <= r; ++i) {
        int p = ans[i];
        s[p] = '1';
        if (check_element(s)) buf[l + c1++] = p;
        else                  buf[mid + 1 + c2++] = p;
        s[p] = '0';
    }
    for (int i = l; i <= r; ++i) ans[i] = buf[i];
    solveRange(l, mid, ans, buf);
    solveRange(mid + 1, r, ans, buf);
}

}  // namespace

std::vector<int> restore_permutation(int n, int w, int r) {
    (void)w;
    (void)r;
    N = n;
    std::vector<int> ans(n), buf(n);
    for (int i = 0; i < n; ++i) ans[i] = i;
    addRange(0, n - 1);
    compile_set();
    solveRange(0, n - 1, ans, buf);
    std::vector<int> res(n);
    for (int i = 0; i < n; ++i) res[ans[i]] = i;  // ans[i] = position of value i
    return res;
}
