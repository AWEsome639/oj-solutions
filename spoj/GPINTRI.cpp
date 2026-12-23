#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Returns sum_{i=0}^{n-1} floor((a*i + b) / m).
static ll floor_sum(ll n, ll m, ll a, ll b) {
    ll ans = 0;

    while (true) {
        if (a >= m) {
            ll q = a / m;
            ll x = n - 1;
            ll y = n;

            // Compute (n-1) * n / 2 without overflow.
            if (x & 1LL) {
                y >>= 1;
            } else {
                x >>= 1;
            }

            ans += x * y * q;
            a %= m;
        }

        if (b >= m) {
            ans += n * (b / m);
            b %= m;
        }

        ll y_max = a * n + b;
        if (y_max < m) {
            break;
        }

        n = y_max / m;
        b = y_max % m;
        swap(m, a);
    }

    return ans;
}

class FastInput {
private:
    static const int BUFSIZE = 1 << 16;
    int pos, len;
    char buf[BUFSIZE];

public:
    FastInput() : pos(0), len(0) {}

    inline char getChar() {
        if (pos == len) {
            len = (int)fread(buf, 1, BUFSIZE, stdin);
            pos = 0;
            if (len == 0) return 0;
        }
        return buf[pos++];
    }

    template <typename T>
    bool readInt(T &out) {
        char c = getChar();
        if (!c) return false;

        while (c != '-' && (c < '0' || c > '9')) {
            c = getChar();
            if (!c) return false;
        }

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }

        T value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = getChar();
        }

        out = value * sign;
        return true;
    }
};

int main() {
    FastInput in;

    int T;
    if (!in.readInt(T)) return 0;

    string output;
    output.reserve((size_t)T * 21);

    while (T--) {
        ll n, a, b;
        in.readInt(n);
        in.readInt(a);
        in.readInt(b);

        // For each x, there are floor(a*x/b) + 1 valid y values.
        ll ans = (n + 1) + floor_sum(n + 1, b, a, 0);

        output += to_string(ans);
        output.push_back('\n');
    }

    fwrite(output.c_str(), 1, output.size(), stdout);
    return 0;
}
