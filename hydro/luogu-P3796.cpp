#include <bits/stdc++.h>

// Aho-Corasick automaton for multi-pattern occurrence counting
namespace {

const int MAX_NODE = 150 * 70 + 5;
const int SIGMA = 26;

int trie[MAX_NODE][SIGMA];
int fail_link[MAX_NODE];
int occ[MAX_NODE];
int bfs_queue[MAX_NODE];
int bfs_order[MAX_NODE];
int pattern_end[155];

// Buffered input reader
struct FastInput {
    static const int BUF_SIZE = 1 << 20;
    char buffer[BUF_SIZE];
    int length;
    int index;

    FastInput() : length(0), index(0) {}

    char read_char() {
        if (index >= length) {
            length = (int)fread(buffer, 1, BUF_SIZE, stdin);
            index = 0;
            if (length <= 0) return 0;
        }
        return buffer[index++];
    }

    int read_int() {
        char c = read_char();
        while (c != 0 && (c < '0' || c > '9')) c = read_char();
        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = read_char();
        }
        return value;
    }

    void read_word(std::string &s) {
        s.clear();
        char c = read_char();
        while (c != 0 && (c < 'a' || c > 'z')) c = read_char();
        while (c >= 'a' && c <= 'z') {
            s.push_back(c);
            c = read_char();
        }
    }
};

// Buffered output writer
struct FastOutput {
    static const int BUF_SIZE = 1 << 20;
    char buffer[BUF_SIZE];
    int length;

    FastOutput() : length(0) {}
    ~FastOutput() { flush(); }

    void flush() {
        if (length > 0) {
            fwrite(buffer, 1, length, stdout);
            length = 0;
        }
    }

    void put_char(char c) {
        if (length == BUF_SIZE) flush();
        buffer[length++] = c;
    }

    void write_int(int x) {
        char digits[16];
        int count = 0;
        if (x == 0) digits[count++] = '0';
        while (x > 0) {
            digits[count++] = (char)('0' + x % 10);
            x /= 10;
        }
        while (count > 0) put_char(digits[--count]);
    }

    void write_string(const std::string &s) {
        for (size_t i = 0; i < s.size(); ++i) put_char(s[i]);
    }
};

}  // namespace

int main() {
    FastInput in;
    FastOutput out;

    std::string text;
    std::vector<std::string> patterns(150);

    while (true) {
        int n = in.read_int();
        if (n == 0) break;

        int node_count = 1;
        memset(trie[0], 0, sizeof(trie[0]));
        fail_link[0] = 0;
        occ[0] = 0;

        for (int i = 0; i < n; ++i) {
            in.read_word(patterns[i]);
            int v = 0;
            for (size_t j = 0; j < patterns[i].size(); ++j) {
                int c = patterns[i][j] - 'a';
                if (trie[v][c] == 0) {
                    memset(trie[node_count], 0, sizeof(trie[node_count]));
                    fail_link[node_count] = 0;
                    occ[node_count] = 0;
                    trie[v][c] = node_count++;
                }
                v = trie[v][c];
            }
            pattern_end[i] = v;
        }

        // Build failure links in BFS order
        int head = 0;
        int tail = 0;
        for (int c = 0; c < SIGMA; ++c) {
            int u = trie[0][c];
            if (u != 0) {
                fail_link[u] = 0;
                bfs_queue[tail++] = u;
            }
        }

        int order_len = 0;
        while (head < tail) {
            int v = bfs_queue[head++];
            bfs_order[order_len++] = v;
            for (int c = 0; c < SIGMA; ++c) {
                int u = trie[v][c];
                if (u != 0) {
                    fail_link[u] = trie[fail_link[v]][c];
                    bfs_queue[tail++] = u;
                } else {
                    trie[v][c] = trie[fail_link[v]][c];
                }
            }
        }

        // Scan the text
        in.read_word(text);
        memset(occ, 0, (size_t)node_count * sizeof(int));
        int v = 0;
        for (size_t i = 0; i < text.size(); ++i) {
            v = trie[v][text[i] - 'a'];
            ++occ[v];
        }

        // Propagate counts from longer suffixes to their failure links
        for (int i = order_len - 1; i >= 0; --i) {
            int u = bfs_order[i];
            occ[fail_link[u]] += occ[u];
        }

        int best = 0;
        for (int i = 0; i < n; ++i) {
            if (occ[pattern_end[i]] > best) best = occ[pattern_end[i]];
        }

        out.write_int(best);
        out.put_char('\n');
        for (int i = 0; i < n; ++i) {
            if (occ[pattern_end[i]] == best) {
                out.write_string(patterns[i]);
                out.put_char('\n');
            }
        }
    }

    return 0;
}
