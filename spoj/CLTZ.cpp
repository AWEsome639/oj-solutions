#include <bits/stdc++.h>
using namespace std;

// Big integer in base 10^9, little-endian (d[0] is least significant)
struct BigInt {
    static const int BASE = 1000000000;
    static const int WIDTH = 9;
    vector<int> d;

    BigInt() {}
    BigInt(const string& s) { fromString(s); }

    void fromString(const string& s) {
        d.clear();
        int len = s.length();
        for (int i = len; i > 0; i -= WIDTH) {
            int start = max(0, i - WIDTH);
            int num = stoi(s.substr(start, i - start));
            d.push_back(num);
        }
        trim();
    }

    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) d.push_back(0);
    }

    bool isOne() const {
        return d.size() == 1 && d[0] == 1;
    }

    bool isOdd() const {
        return d[0] & 1;
    }

    // this = 3*this + 1
    void mul3add1() {
        int carry = 1;
        for (size_t i = 0; i < d.size(); ++i) {
            long long x = 1LL * d[i] * 3 + carry;
            d[i] = int(x % BASE);
            carry = int(x / BASE);
        }
        if (carry) d.push_back(carry);
    }

    // this = this / 2
    void div2() {
        int carry = 0;
        for (int i = int(d.size()) - 1; i >= 0; --i) {
            long long cur = 1LL * carry * BASE + d[i];
            d[i] = int(cur / 2);
            carry = int(cur % 2);
        }
        trim();
    }
};

int main() {
    string s;
    while (cin >> s) {
        BigInt n(s);
        long long steps = 1;
        if (n.isOne()) {
            cout << "1\n";
            continue;
        }
        while (!n.isOne()) {
            if (n.isOdd()) {
                n.mul3add1();
            } else {
                n.div2();
            }
            ++steps;
        }
        cout << steps << '\n';
    }
    return 0;
}
