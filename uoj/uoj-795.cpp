// UOJ #795 【NOI 春季测试 2023】涂色游戏
// Standard I/O (not interactive, no checker). Reverse the operations:
// walking backwards, the first (i.e. latest) paint of a row/col is the only one
// that decides cells not yet claimed by a later (in original order) column/row.
// Each line is painted at most once, so total work is O(n*m + q).
#include <cstdio>
#include <vector>

namespace {

const int BUF_SZ = 1 << 16;

struct Reader {
    FILE *in;
    char buf[BUF_SZ];
    int pos, len;
    Reader() : in(stdin), pos(0), len(0) {}

    int get() {
        if (pos == len) {
            len = static_cast<int>(fread(buf, 1, BUF_SZ, in));
            pos = 0;
            if (len <= 0) return -1;
        }
        return static_cast<unsigned char>(buf[pos++]);
    }

    bool nextInt(int &out) {
        int c = get();
        while (c != -1 && c <= ' ') c = get();
        if (c == -1) return false;
        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = get();
        }
        int v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = get();
        }
        out = sign * v;
        return true;
    }
};

struct Writer {
    FILE *out;
    std::vector<char> buf;

    Writer() : out(stdout) { buf.reserve(1 << 21); }

    void putChar(char ch) { buf.push_back(ch); }

    void putInt(int v) {
        if (v == 0) {
            buf.push_back('0');
            return;
        }
        unsigned int u = (v < 0) ? (0u - static_cast<unsigned int>(v)) : static_cast<unsigned int>(v);
        char tmp[16];
        int k = 0;
        while (u) {
            tmp[k++] = static_cast<char>('0' + (u % 10u));
            u /= 10u;
        }
        if (v < 0) buf.push_back('-');
        for (int i = k - 1; i >= 0; --i) buf.push_back(tmp[i]);
    }

    void flush() {
        if (!buf.empty()) {
            fwrite(&buf[0], 1, buf.size(), out);
            buf.clear();
        }
        fflush(out);
    }
};

}  // namespace

int main() {
    Reader rin;
    Writer wout;

    int T;
    if (!rin.nextInt(T)) return 0;

    std::vector<int> ans;
    std::vector<char> rowDone, colDone;
    std::vector<int> opt, px, pc;

    for (int tc = 0; tc < T; ++tc) {
        int n, m, q;
        if (!rin.nextInt(n)) break;
        rin.nextInt(m);
        rin.nextInt(q);

        opt.assign(static_cast<size_t>(q), 0);
        px.assign(static_cast<size_t>(q), 0);
        pc.assign(static_cast<size_t>(q), 0);
        for (int i = 0; i < q; ++i) {
            rin.nextInt(opt[i]);
            rin.nextInt(px[i]);
            rin.nextInt(pc[i]);
        }

        ans.assign(static_cast<size_t>(n) * static_cast<size_t>(m), 0);
        rowDone.assign(static_cast<size_t>(n), 0);
        colDone.assign(static_cast<size_t>(m), 0);

        for (int i = q - 1; i >= 0; --i) {
            int o = opt[i];
            int c = pc[i];
            if (o == 0) {
                int x = px[i] - 1;
                if (rowDone[x]) continue;
                rowDone[x] = 1;
                size_t base = static_cast<size_t>(x) * static_cast<size_t>(m);
                for (int j = 0; j < m; ++j) {
                    if (!colDone[j]) ans[base + static_cast<size_t>(j)] = c;
                }
            } else {
                int x = px[i] - 1;
                if (colDone[x]) continue;
                colDone[x] = 1;
                for (int i2 = 0; i2 < n; ++i2) {
                    if (!rowDone[i2]) ans[static_cast<size_t>(i2) * static_cast<size_t>(m) + static_cast<size_t>(x)] = c;
                }
            }
        }

        for (int i = 0; i < n; ++i) {
            size_t base = static_cast<size_t>(i) * static_cast<size_t>(m);
            for (int j = 0; j < m; ++j) {
                if (j) wout.putChar(' ');
                wout.putInt(ans[base + static_cast<size_t>(j)]);
            }
            wout.putChar('\n');
        }
        wout.flush();  // keep peak memory at one test case's output
    }

    wout.flush();
    return 0;
}
