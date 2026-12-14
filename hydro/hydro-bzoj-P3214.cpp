#include <bits/stdc++.h>
using namespace std;

// bzoj-P3214 [Zjoi2013] Li Jie style (A * B * C)
//
// Given word sequence T (n words), and short phrases A, B, C, delete the
// fewest words so that the remaining sequence is exactly
//        A + (any words) + B + (any words) + C
// where every one of A, B, C must be contiguous in the RESULT (so words
// sitting inside a phrase in T have to be deleted).
//
// Model: let eA = end index of the leftmost (greedy) subsequence match of A
//        in T, sC = start index of the rightmost (greedy from the end) match
//        of C, and span = minimal number of T-slots needed by a match of B
//        that fits strictly inside (eA, sC).
// Then  deletions = n - |A| - |B| - |C| + eA - sC + span + 1
// (every T-word between the three blocks is kept verbatim; words before A,
//  after C, and inside the phrases are the deleted ones).
// Taking A leftmost, C rightmost and B with minimum span is optimal because
// the cost is monotone in eA (-), in sC (+) and in span (+), and the feasible
// window for B only grows when eA shrinks / sC grows.
//
// Complexity O(|T| + |A| + |C| + occ(B[0]) * |B|), memory O(|T|).

static vector<int> splitIds(const string &line, unordered_map<string, int> &id) {
    vector<int> out;
    size_t i = 0, n = line.size();
    while (i < n) {
        while (i < n && (unsigned char)line[i] <= ' ') ++i;
        if (i >= n) break;
        size_t j = i;
        while (j < n && (unsigned char)line[j] > ' ') ++j;
        string w = line.substr(i, j - i);
        auto it = id.find(w);
        int v;
        if (it == id.end()) { v = (int)id.size(); id.emplace(w, v); }
        else v = it->second;
        out.push_back(v);
        i = j;
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string lT, lA, lB, lC;
    if (!getline(cin, lT)) return 0;
    if (!getline(cin, lA)) return 0;
    if (!getline(cin, lB)) return 0;
    if (!getline(cin, lC)) return 0;

    unordered_map<string, int> id;
    id.reserve(1 << 16);
    vector<int> T = splitIds(lT, id);
    vector<int> A = splitIds(lA, id);
    vector<int> B = splitIds(lB, id);
    vector<int> C = splitIds(lC, id);

    int n = (int)T.size();
    int la = (int)A.size(), lb = (int)B.size(), lc = (int)C.size();
    if (n == 0 || la == 0 || lb == 0 || lc == 0) { printf("-1\n"); return 0; }

    // leftmost subsequence match of A  -> minimal end position
    int eA = -1, i = 0;
    for (int k = 0; k < la; ++k) {
        while (i < n && T[i] != A[k]) ++i;
        if (i >= n) { printf("-1\n"); return 0; }
        eA = i++;
    }

    // rightmost subsequence match of C -> maximal start position
    int sC = -1, j = n - 1;
    for (int k = lc - 1; k >= 0; --k) {
        while (j >= 0 && T[j] != C[k]) --j;
        if (j < 0) { printf("-1\n"); return 0; }
        sC = j--;
    }

    // minimal span of a match of B strictly inside (eA, sC)
    int best = INT_MAX;
    if (lb == 1) {
        for (int p = eA + 1; p < sC; ++p)
            if (T[p] == B[0]) { best = 1; break; }
    } else {
        for (int p = eA + 1; p < sC; ++p) {
            if (T[p] != B[0]) continue;
            int q = p + 1, k = 1, eB = -1;
            bool ok = true;
            for (; k < lb; ++k) {
                while (q < sC && T[q] != B[k]) ++q;
                if (q >= sC) { ok = false; break; }
                ++q;
            }
            if (!ok) continue;
            eB = q - 1;
            if (eB - p + 1 < best) {
                best = eB - p + 1;
                if (best == lb) break;  // cannot get any tighter
            }
        }
    }
    if (best == INT_MAX) { printf("-1\n"); return 0; }

    long long ans = (long long)n - la - lb - lc + eA - sC + best + 1;
    printf("%lld\n", ans);
    return 0;
}
