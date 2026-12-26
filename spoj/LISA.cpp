#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
static const uint32_t BASE = 1000000000u;

struct Big {
    vector<uint32_t> d;
    Big(ull v = 0) {
        if (v == 0) d.push_back(0);
        while (v > 0) { d.push_back((uint32_t)(v % BASE)); v /= BASE; }
    }
    bool isZero() const { return d.size() == 1 && d[0] == 0; }
};
static Big fromString(const string& s) {
    Big r(0);
    for (size_t i = 0; i < s.size(); i++) {
        int dig = s[i] - '0';
        uint64_t carry = (uint64_t)dig;
        for (size_t j = 0; j < r.d.size(); j++) {
            uint64_t cur = (uint64_t)r.d[j] * 10ULL + carry;
            r.d[j] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry > 0) { r.d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
    }
    while (r.d.size() > 1 && r.d.back() == 0) r.d.pop_back();
    return r;
}
static Big addBig(const Big& A, const Big& B) {
    Big C(0);
    size_t n = max(A.d.size(), B.d.size());
    C.d.assign(n + 1, 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < n; i++) {
        uint64_t cur = carry;
        if (i < A.d.size()) cur += A.d[i];
        if (i < B.d.size()) cur += B.d[i];
        C.d[i] = (uint32_t)(cur % BASE);
        carry = cur / BASE;
    }
    C.d[n] = (uint32_t)carry;
    while (C.d.size() > 1 && C.d.back() == 0) C.d.pop_back();
    return C;
}
static Big mulBig(const Big& A, const Big& B) {
    if (A.isZero() || B.isZero()) return Big(0);
    vector<uint64_t> res(A.d.size() + B.d.size(), 0);
    for (size_t i = 0; i < A.d.size(); i++)
        for (size_t j = 0; j < B.d.size(); j++)
            res[i + j] += (uint64_t)A.d[i] * B.d[j];
    Big C(0);
    C.d.assign(res.size(), 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < res.size(); i++) {
        uint64_t cur = res[i] + carry;
        C.d[i] = (uint32_t)(cur % BASE);
        carry = cur / BASE;
    }
    while (carry > 0) { C.d.push_back((uint32_t)(carry % BASE)); carry /= BASE; }
    while (C.d.size() > 1 && C.d.back() == 0) C.d.pop_back();
    return C;
}
static int cmpBig(const Big& A, const Big& B) {
    if (A.d.size() != B.d.size()) return A.d.size() < B.d.size() ? -1 : 1;
    for (int i = (int)A.d.size() - 1; i >= 0; i--)
        if (A.d[i] != B.d[i]) return A.d[i] < B.d[i] ? -1 : 1;
    return 0;
}
static string toString(const Big& A) {
    string s = to_string(A.d.back());
    char buf[16];
    for (int i = (int)A.d.size() - 2; i >= 0; i--) {
        snprintf(buf, sizeof(buf), "%09u", A.d[i]);
        s += buf;
    }
    return s;
}

int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    string line;
    getline(cin, line);
    string out;
    while (k--) {
        string e;
        while (getline(cin, line)) {
            e.clear();
            for (size_t z = 0; z < line.size(); z++) {
                char c = line[z];
                if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
                e.push_back(c);
            }
            if (!e.empty()) break;
        }
        if (e.empty()) continue;
        vector<Big> nums;
        vector<char> ops;
        size_t i = 0;
        while (i < e.size()) {
            if (e[i] >= '0' && e[i] <= '9') {
                string tok;
                while (i < e.size() && e[i] >= '0' && e[i] <= '9') { tok.push_back(e[i]); i++; }
                nums.push_back(fromString(tok));
            } else {
                ops.push_back(e[i]);
                i++;
            }
        }
        int n = (int)nums.size();
        int m = (int)ops.size();
        vector<vector<Big> > dpMax(n, vector<Big>(n, Big(0)));
        vector<vector<Big> > dpMin(n, vector<Big>(n, Big(0)));
        for (int j = 0; j < n; j++) { dpMax[j][j] = nums[j]; dpMin[j][j] = nums[j]; }
        for (int len = 2; len <= n; len++) {
            for (int l = 0; l + len - 1 < n; l++) {
                int r = l + len - 1;
                Big bestMax(0);
                bool firstMin = true;
                Big bestMin(0);
                for (int mid = l; mid < r; mid++) {
                    Big candMax, candMin;
                    if (ops[mid] == '+') {
                        candMax = addBig(dpMax[l][mid], dpMax[mid + 1][r]);
                        candMin = addBig(dpMin[l][mid], dpMin[mid + 1][r]);
                    } else {
                        candMax = mulBig(dpMax[l][mid], dpMax[mid + 1][r]);
                        candMin = mulBig(dpMin[l][mid], dpMin[mid + 1][r]);
                    }
                    if (cmpBig(candMax, bestMax) > 0) bestMax = candMax;
                    if (firstMin || cmpBig(candMin, bestMin) < 0) { bestMin = candMin; firstMin = false; }
                }
                dpMax[l][r] = bestMax;
                dpMin[l][r] = bestMin;
            }
        }
        out += toString(dpMax[0][n - 1]);
        out.push_back(' ');
        out += toString(dpMin[0][n - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
