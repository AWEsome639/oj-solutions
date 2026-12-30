#include <cstdio>
#include <vector>

static char rd[1 << 26];
static size_t rp = 0, rl = 0;
static inline int gc() {
    if (rp == rl) { rl = fread(rd, 1, sizeof(rd), stdin); rp = 0; if (!rl) return -1; }
    return (unsigned char)rd[rp++];
}
static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

static std::vector<int> par;

static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    static char ob[1 << 20];
    size_t oi = 0;
    int T = readInt();
    std::vector<int> ea, eb;
    while (T--) {
        int N = readInt(), K = readInt();
        par.resize(N + 1);
        for (int i = 1; i <= N; i++) par[i] = i;
        ea.clear(); eb.clear();
        ea.reserve(K); eb.reserve(K);
        for (int i = 0; i < K; i++) {
            int a = readInt();
            /* read relation token: '=' or "!=" */
            int c = gc();
            while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
            bool neq = false;
            if (c == '!') { neq = true; c = gc(); }
            /* consume rest of the token */
            while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') c = gc();
            int b = readInt();
            if (neq) { ea.push_back(a); eb.push_back(b); }
            else {
                int ra = find(a), rb = find(b);
                if (ra != rb) par[ra] = rb;
            }
        }
        bool ok = true;
        for (size_t i = 0; i < ea.size(); i++) {
            if (find(ea[i]) == find(eb[i])) { ok = false; break; }
        }
        if (ok) { ob[oi++] = 'Y'; ob[oi++] = 'E'; ob[oi++] = 'S'; }
        else { ob[oi++] = 'N'; ob[oi++] = 'O'; }
        ob[oi++] = '\n';
    }
    fwrite(ob, 1, oi, stdout);
    return 0;
}
