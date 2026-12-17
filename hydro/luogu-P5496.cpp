#include <bits/stdc++.h>
using namespace std;

namespace FastIO {
    const int BUF_SIZE = 1 << 20;
    char in_buf[BUF_SIZE], out_buf[BUF_SIZE];
    int in_pos = 0, in_len = 0, out_pos = 0;

    inline char readChar() {
        if (in_pos == in_len) {
            in_len = (int)fread(in_buf, 1, BUF_SIZE, stdin);
            in_pos = 0;
            if (in_len == 0) return 0;
        }
        return in_buf[in_pos++];
    }

    inline void writeChar(char c) {
        if (out_pos == BUF_SIZE) {
            fwrite(out_buf, 1, out_pos, stdout);
            out_pos = 0;
        }
        out_buf[out_pos++] = c;
    }

    inline void writeInt(int x) {
        char tmp[16];
        int len = 0;
        if (x == 0) tmp[len++] = '0';
        while (x > 0) {
            tmp[len++] = (char)('0' + x % 10);
            x /= 10;
        }
        while (len > 0) writeChar(tmp[--len]);
    }

    inline void flush() {
        if (out_pos > 0) {
            fwrite(out_buf, 1, out_pos, stdout);
            out_pos = 0;
        }
    }
}

const int MAXN = 500000 + 5;

int nxt[MAXN][26];
int failLink[MAXN];
int palLen[MAXN];
int palCount[MAXN];
char s[MAXN];

int main() {
    int n = 0;
    char c;
    while ((c = FastIO::readChar()) > ' ') {
        s[++n] = c;
    }

    int tot = 1;
    int last = 0;

    palLen[0] = 0;
    failLink[0] = 1;
    palLen[1] = -1;
    failLink[1] = 1;

    int previousAnswer = 0;

    for (int i = 1; i <= n; ++i) {
        int raw = s[i] - 'a';
        s[i] = (char)('a' + (raw + previousAnswer) % 26);

        int p = last;
        while (true) {
            int pos = i - palLen[p] - 1;
            if (pos >= 1 && s[pos] == s[i]) break;
            p = failLink[p];
        }

        int ch = s[i] - 'a';

        if (nxt[p][ch] == 0) {
            int now = ++tot;
            palLen[now] = palLen[p] + 2;

            int q = failLink[p];
            while (true) {
                int pos = i - palLen[q] - 1;
                if (pos >= 1 && s[pos] == s[i]) break;
                q = failLink[q];
            }

            failLink[now] = nxt[q][ch];
            palCount[now] = palCount[failLink[now]] + 1;
            nxt[p][ch] = now;
        }

        last = nxt[p][ch];
        previousAnswer = palCount[last];

        FastIO::writeInt(previousAnswer);
        FastIO::writeChar(i == n ? '\n' : ' ');
    }

    FastIO::flush();
    return 0;
}
