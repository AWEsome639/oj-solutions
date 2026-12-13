#include <bits/stdc++.h>
using namespace std;

static inline unsigned readU() {
    unsigned x = 0;
    int c = getchar_unlocked();
    while (c < '0' || c > '9') c = getchar_unlocked();
    while (c >= '0' && c <= '9') { x = x * 10u + (unsigned)(c - '0'); c = getchar_unlocked(); }
    return x;
}

vector<unsigned> val;
vector<int> nxt;

int pushStack(int top, unsigned v) {
    val.push_back(v);
    nxt.push_back(top);
    return (int)val.size() - 1;
}

int main() {
    unsigned T = readU();
    unsigned ty = readU();
    vector<int> f(T + 1), b(T + 1);
    val.push_back(0);
    nxt.push_back(0);

    unsigned hash = 0;
    for (int i = 1; i <= (int)T; i++) {
        unsigned op = readU();
        unsigned ver = readU();
        if (ty) ver ^= hash;
        if (op == 1) {
            unsigned t = readU();
            if (ty) t ^= hash;
            f[i] = f[ver];
            b[i] = pushStack(b[ver], t);
        } else {
            int ftop = f[ver], btop = b[ver];
            int nb = b[ver];
            if (ftop == 0) {
                int rev = 0;
                for (int v = btop; v != 0; v = nxt[v])
                    rev = pushStack(rev, val[v]);
                ftop = rev;
                nb = 0;
            }
            unsigned x = val[ftop];
            f[i] = nxt[ftop];
            b[i] = nb;
            hash = 31u * hash + x;
        }
    }
    printf("%u\n", hash);
    return 0;
}
// Time: O(T), Memory: O(T)
