#include <bits/stdc++.h>
using namespace std;

static string toStr(const vector<int>& v) { string s; for (int x : v) s.push_back(char('0' + x)); return s; }
static bool smallerNum(const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
}
static bool betterChain(const vector<string>& a, const vector<string>& b) {
    if (b.empty()) return true;
    if (a.size() != b.size()) return a.size() > b.size();
    if (a.front() != b.front()) return smallerNum(a.front(), b.front());
    return a < b;
}

// Returns true if number x could possibly have an inverse (necessary quick check on its even-position digits as frequencies).
static bool canHavePred(const string& x) {
    int k = (int)x.size() / 2;
    long long sum = 0;
    for (int i = 0; i < k; i++) {
        int f = x[2*i] - '0', d = x[2*i+1] - '0';
        if (f == 0) return false;
        sum += f;
        if (d == 0 && f > 1) return false; // zero digit can only appear as the single d-slot
    }
    if (sum < 2 || sum > 20 || (sum & 1)) return false;
    return true;
}

static vector<string> inverseCandidates(const string& s) {
    vector<string> res;
    int len = (int)s.size();
    if (len % 2 || len < 2 || len > 20) return res;
    int k = len / 2;
    vector<int> F(k), D(k);
    for (int i = 0; i < k; i++) {
        if (s[2*i] == '0') return res;
        F[i] = s[2*i] - '0';
        D[i] = s[2*i+1] - '0';
        if (i > 0 && D[i-1] >= D[i]) return res;
    }
    int mult[10] = {0};
    int L = 0;
    for (int i = 0; i < k; i++) { mult[D[i]] += F[i]; L += F[i]; }
    if (L < 2 || L > 20 || (L & 1)) return res;
    int kx = L / 2;
    if (mult[0] > 1) return res;
    vector<int> present;
    for (int d = 0; d < 10; d++) if (mult[d] > 0) present.push_back(d);
    int n = (int)present.size();
    if (kx > n) return res;
    // iterate combinations of present digits of size kx
    vector<int> choose(n, 0);
    for (int i = 0; i < kx; i++) choose[n - 1 - i] = 1;
    do {
        vector<int> dch;
        bool hasZero = false;
        for (int i = 0; i < n; i++) if (choose[i]) { dch.push_back(present[i]); if (present[i] == 0) hasZero = true; }
        if (mult[0] > 0 && !hasZero) continue;
        vector<int> rem;
        bool ok = true;
        for (int d : present) {
            int cnt = mult[d] - (hasZero && d == 0 ? 1 : 0);
            // subtract 1 for every chosen digit
            if (binary_search(dch.begin(), dch.end(), d)) cnt--;
            // Actually above subtracts twice for 0 if hasZero: fix: subtract once total
            cnt = mult[d] - (binary_search(dch.begin(), dch.end(), d) ? 1 : 0);
            if (cnt < 0) { ok = false; break; }
            if (d == 0 && cnt > 0) { ok = false; break; }
            for (int t = 0; t < cnt; t++) rem.push_back(d);
        }
        if (!ok || (int)rem.size() != kx) continue;
        sort(rem.begin(), rem.end());
        do {
            string x;
            x.reserve(2 * kx);
            for (int i = 0; i < kx; i++) { x.push_back(char('0' + rem[i])); x.push_back(char('0' + dch[i])); }
            // Quick check: if x cannot possibly have predecessor, we still might need its value,
            // but caller handles terminal shortening separately only when bulk; here just add.
            res.push_back(x);
        } while (next_permutation(rem.begin(), rem.end()));
    } while (next_permutation(choose.begin(), choose.end()));
    // remove duplicates (could happen? choices/permutations unique so no dup, but safe)
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

// Specialized: returns the smallest terminal candidate (one with no possible predecessor)
// among inverse candidates of cur, without enumerating all permutations when possible.
// Also returns non-terminal candidates (which may have predecessors) to recurse into.
static void splitCandidates(const string& cur, string& minTerminal, vector<string>& nonTerminal) {
    int len = (int)cur.size();
    if (len % 2 || len < 2 || len > 20) return;
    int k = len / 2;
    vector<int> F(k), D(k);
    for (int i = 0; i < k; i++) {
        if (cur[2*i] == '0') return;
        F[i] = cur[2*i] - '0';
        D[i] = cur[2*i+1] - '0';
        if (i > 0 && D[i-1] >= D[i]) return;
    }
    int mult[10] = {0}; int L = 0;
    for (int i = 0; i < k; i++) { mult[D[i]] += F[i]; L += F[i]; }
    if (L < 2 || L > 20 || (L & 1)) return;
    int kx = L / 2;
    if (mult[0] > 1) return;
    vector<int> present;
    for (int d = 0; d < 10; d++) if (mult[d] > 0) present.push_back(d);
    int n = (int)present.size();
    if (kx > n) return;
    vector<int> choose(n, 0);
    for (int i = 0; i < kx; i++) choose[n - 1 - i] = 1;
    do {
        vector<int> dch;
        bool hasZero = false;
        for (int i = 0; i < n; i++) if (choose[i]) { dch.push_back(present[i]); if (present[i] == 0) hasZero = true; }
        if (mult[0] > 0 && !hasZero) continue;
        vector<int> rem;
        bool ok = true;
        for (int d : present) {
            bool chosen = binary_search(dch.begin(), dch.end(), d);
            int cnt = mult[d] - (chosen ? 1 : 0);
            if (cnt < 0) { ok = false; break; }
            if (d == 0 && cnt > 0) { ok = false; break; }
            for (int t = 0; t < cnt; t++) rem.push_back(d);
        }
        if (!ok || (int)rem.size() != kx) continue;
        sort(rem.begin(), rem.end());
        // Determine whether ANY permutation can possibly have a predecessor:
        long long sumF = 0;
        for (int x : rem) sumF += x;
        bool sumOk = (sumF >= 2 && sumF <= 20 && (sumF % 2 == 0));
        bool zeroOkPossible = true;
        if (hasZero) {
            // position of digit 0 in dch:
            int pos0 = (int)(lower_bound(dch.begin(), dch.end(), 0) - dch.begin());
            // f digit at pos0 must be 1; possible iff rem contains a 1
            bool has1 = binary_search(rem.begin(), rem.end(), 1);
            if (!has1) zeroOkPossible = false;
        }
        if (!sumOk || !zeroOkPossible) {
            // all permutations are terminal (cannot have predecessor)
            // smallest x among them puts rem sorted ascending (already sorted)
            string x;
            for (int i = 0; i < kx; i++) { x.push_back(char('0' + rem[i])); x.push_back(char('0' + dch[i])); }
            if (minTerminal.empty() || smallerNum(x, minTerminal)) minTerminal = x;
            continue;
        }
        // enumerate permutations, filter zero constraint for non-terminal potential
        do {
            string x;
            x.reserve(2 * kx);
            for (int i = 0; i < kx; i++) { x.push_back(char('0' + rem[i])); x.push_back(char('0' + dch[i])); }
            if (canHavePred(x)) nonTerminal.push_back(x);
            else {
                if (minTerminal.empty() || smallerNum(x, minTerminal)) minTerminal = x;
            }
        } while (next_permutation(rem.begin(), rem.end()));
    } while (next_permutation(choose.begin(), choose.end()));
}

static vector<string> dfsBest(const string& cur, set<string>& visited) {
    string minTerminal;
    vector<string> nonTerminal;
    splitCandidates(cur, minTerminal, nonTerminal);
    vector<string> best;
    best.push_back(cur);
    if (!minTerminal.empty()) {
        vector<string> cand;
        cand.push_back(minTerminal);
        cand.push_back(cur);
        if (betterChain(cand, best)) best = cand;
    }
    // nonTerminal may contain duplicates? choices/perms unique, but across dchoices unique x? same x can't arise from different dchoices (d positions fixed), so no dupes.
    for (const string& p : nonTerminal) {
        if (p == cur || visited.count(p)) continue;
        visited.insert(p);
        vector<string> sub = dfsBest(p, visited);
        visited.erase(p);
        vector<string> cand = sub;
        cand.push_back(cur);
        if (betterChain(cand, best)) best = cand;
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string E;
    while (cin >> E) {
        if (E == "0") break;
        set<string> visited;
        visited.insert(E);
        vector<string> ans = dfsBest(E, visited);
        for (size_t i = 0; i < ans.size(); i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
