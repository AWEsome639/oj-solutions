#include <bits/stdc++.h>
using namespace std;

// Big integer stored in base 1e9, little endian (least significant limb first).
typedef vector<long long> Big;
static const long long BIGBASE = 1000000000LL;

static bool isWs(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

// Remove leading and trailing whitespace characters.
static void trimLine(string &s) {
    size_t b = 0, e = s.size();
    while (b < e && isWs(s[b])) ++b;
    while (e > b && isWs(s[e - 1])) --e;
    s = s.substr(b, e - b);
}

// Multiply big number by a small non negative value.
static void mulSmall(Big &a, long long m) {
    long long carry = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        long long cur = a[i] * m + carry;
        a[i] = cur % BIGBASE;
        carry = cur / BIGBASE;
    }
    while (carry > 0) {
        a.push_back(carry % BIGBASE);
        carry /= BIGBASE;
    }
}

// Add a small non negative value to a big number.
static void addSmall(Big &a, long long v) {
    size_t i = 0;
    long long carry = v;
    while (carry > 0) {
        if (i == a.size()) a.push_back(0);
        long long cur = a[i] + carry;
        a[i] = cur % BIGBASE;
        carry = cur / BIGBASE;
        ++i;
    }
}

// Sum of two big numbers.
static Big addBig(const Big &a, const Big &b) {
    Big r;
    size_t n = a.size() > b.size() ? a.size() : b.size();
    long long carry = 0;
    for (size_t i = 0; i < n; ++i) {
        long long cur = carry;
        if (i < a.size()) cur += a[i];
        if (i < b.size()) cur += b[i];
        r.push_back(cur % BIGBASE);
        carry = cur / BIGBASE;
    }
    if (carry > 0) r.push_back(carry);
    return r;
}

// Decimal representation of a big number.
static string toStr(const Big &a) {
    if (a.empty()) return string("0");
    int i = (int)a.size() - 1;
    while (i > 0 && a[i] == 0) --i;
    string s = to_string(a[i]);
    for (int j = i - 1; j >= 0; --j) {
        string t = to_string(a[j]);
        s.append(string(9 - t.size(), '0'));
        s += t;
    }
    return s;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string line;
    bool inDataset = false;
    string alphabet;
    vector<string> results;   // answers of the current dataset
    vector<string> allOut;    // all output lines, blank lines separate datasets
    bool firstDataset = true;

    while (getline(cin, line)) {
        trimLine(line);

        if (line.empty()) {
            // A blank line terminates the current dataset (if any).
            if (inDataset) {
                if (!results.empty()) {
                    if (!firstDataset) allOut.push_back(string(""));
                    firstDataset = false;
                    for (size_t i = 0; i < results.size(); ++i)
                        allOut.push_back(results[i]);
                }
                results.clear();
                alphabet.clear();
                inDataset = false;
            }
            continue;
        }

        if (!inDataset) {
            // First line of a dataset: the digit ordering.
            alphabet = line;
            results.clear();
            inDataset = true;
            continue;
        }

        // Otherwise this line is one encoded number.
        string num;
        for (size_t i = 0; i < line.size(); ++i)
            if (!isWs(line[i])) num += line[i];
        if (num.empty()) continue;

        vector<int> digits;
        int md = -1;
        for (size_t i = 0; i < num.size(); ++i) {
            size_t p = alphabet.find(num[i]);
            if (p == string::npos) continue;  // ignore unknown characters
            digits.push_back((int)p);
            if ((int)p > md) md = (int)p;
        }

        int K = (int)alphabet.size();
        int lo = md + 1;
        if (lo < 2) lo = 2;  // base must be at least two

        Big total;  // empty vector represents zero
        for (int B = lo; B <= K; ++B) {
            Big val;  // zero
            for (size_t i = 0; i < digits.size(); ++i) {
                mulSmall(val, (long long)B);
                addSmall(val, (long long)digits[i]);
            }
            total = addBig(total, val);
        }

        results.push_back(toStr(total));
    }

    // Flush a dataset that was not terminated by a blank line.
    if (inDataset && !results.empty()) {
        if (!firstDataset) allOut.push_back(string(""));
        firstDataset = false;
        for (size_t i = 0; i < results.size(); ++i)
            allOut.push_back(results[i]);
    }

    for (size_t i = 0; i < allOut.size(); ++i)
        cout << allOut[i] << "\n";

    return 0;
}
