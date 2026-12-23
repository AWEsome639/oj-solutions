#include <bits/stdc++.h>
using namespace std;

static const int LIMIT = 1000000;
static int divisorCount[LIMIT + 1];

static inline int gcdValue(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

class FastScanner {
private:
    static const int BUFFER_SIZE = 1 << 20;
    char buffer[BUFFER_SIZE];
    int pos;
    int length;

public:
    FastScanner() : pos(0), length(0) {}

    inline int readByte() {
        if (pos >= length) {
            length = (int)fread(buffer, 1, BUFFER_SIZE, stdin);
            pos = 0;
            if (length == 0) return -1;
        }
        return buffer[pos++];
    }

    bool readInt(int &value) {
        int c = readByte();
        while (c != -1 && (c < '0' || c > '9') && c != '-') {
            c = readByte();
        }
        if (c == -1) return false;

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readByte();
        }

        int number = 0;
        while (c >= '0' && c <= '9') {
            number = number * 10 + (c - '0');
            c = readByte();
        }

        value = number * sign;
        return true;
    }
};

int main() {
    // Precompute the number of divisors of every integer up to LIMIT.
    for (int i = 1; i <= LIMIT; ++i) {
        for (int j = i; j <= LIMIT; j += i) {
            ++divisorCount[j];
        }
    }

    FastScanner scanner;
    int t;
    if (!scanner.readInt(t)) return 0;

    string output;
    output.reserve((size_t)t * 5);

    for (int i = 0; i < t; ++i) {
        int a, b;
        scanner.readInt(a);
        scanner.readInt(b);

        int g = gcdValue(a, b);
        output += to_string(divisorCount[g]);
        output.push_back('\n');
    }

    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
