#include <bits/stdc++.h>
using namespace std;

static string outbuf;

static void emit(int x) {
    char buf[12];
    int len = 0;
    if (x == 0) {
        buf[len++] = '0';
    } else {
        char tmp[12];
        int k = 0;
        while (x > 0) {
            tmp[k++] = (char)('0' + x % 10);
            x /= 10;
        }
        while (k > 0) buf[len++] = tmp[--k];
    }
    for (int i = 0; i < len; ++i) outbuf.push_back(buf[i]);
    outbuf.push_back('\n');
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    outbuf.reserve((size_t)n * 8 + 16);

    if (n == 1) {
        emit(1);
    } else if (n <= 3) {
        // no placement exists for n = 2,3; the statement guarantees n > 3
    } else {
        int r = n % 6;
        if (r == 2) {
            // evens, then odd list 1,3,5,7,... with 1 and 3 swapped
            // and 5 moved to the end: 3,1,7,9,...,5
            for (int i = 2; i <= n; i += 2) emit(i);
            emit(3);
            emit(1);
            for (int i = 7; i <= n; i += 2) emit(i);
            emit(5);
        } else if (r == 3) {
            // even list with 2 moved to the end: 4,6,...,2
            // odd list with 1,3 moved to the end: 5,7,...,1,3
            for (int i = 4; i <= n; i += 2) emit(i);
            emit(2);
            for (int i = 5; i <= n; i += 2) emit(i);
            emit(1);
            emit(3);
        } else {
            for (int i = 2; i <= n; i += 2) emit(i);
            for (int i = 1; i <= n; i += 2) emit(i);
        }
    }

    if (!outbuf.empty()) fwrite(outbuf.data(), 1, outbuf.size(), stdout);
    return 0;
}
