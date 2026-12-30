#include <cstdio>
#include <map>

static char rd[1 << 26];
static size_t rp = 0, rl = 0;
static inline int gc() {
    if (rp == rl) { rl = fread(rd, 1, sizeof(rd), stdin); rp = 0; if (!rl) return -1; }
    return (unsigned char)rd[rp++];
}
static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v * s;
}
static void readWord(char *buf, int cap) {
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    int n = 0;
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        if (n < cap - 1) buf[n++] = (char)c;
        c = gc();
    }
    buf[n] = 0;
}

int main() {
    static char s[200005];
    static char ob[1 << 25];
    size_t oi = 0;
    int T = readInt();
    for (int tc = 1; tc <= T; tc++) {
        readWord(s, 200002);
        int n = 0; while (s[n]) n++;
        /* print "Case k:" */
        const char *pfx = "Case ";
        for (const char *p = pfx; *p; p++) ob[oi++] = *p;
        char tmp[12]; int m = 0, v = tc;
        while (v > 0) { tmp[m++] = (char)('0' + v % 10); v /= 10; }
        while (m > 0) ob[oi++] = tmp[--m];
        ob[oi++] = ':'; ob[oi++] = '\n';

        std::map<int, std::pair<int, char> > blk;   /* start -> (end, char) */
        for (int i = 0; i < n; ) {
            int j = i;
            while (j + 1 < n && s[j + 1] == s[i]) j++;
            blk[i] = std::make_pair(j, s[i]);
            i = j + 1;
        }
        int Q = readInt();
        for (int qi = 0; qi < Q; qi++) {
            int type = readInt();
            int i = readInt();
            std::map<int, std::pair<int, char> >::iterator it = blk.upper_bound(i);
            if (it != blk.begin()) --it;
            if (it->first > i) continue;   /* i already destroyed ('#'), undefined per statement */
            if (type == 1) {
                int sz = it->second.first - it->first + 1;
                char t2[12]; int m2 = 0;
                if (sz == 0) t2[m2++] = '0';
                while (sz > 0) { t2[m2++] = (char)('0' + sz % 10); sz /= 10; }
                while (m2 > 0) ob[oi++] = t2[--m2];
                ob[oi++] = '\n';
            } else {
                int st = it->first, en = it->second.first;
                char c = it->second.second;
                blk.erase(it);
                if (st <= i - 1) blk[st] = std::make_pair(i - 1, c);
                if (i + 1 <= en) blk[i + 1] = std::make_pair(en, c);
            }
            if (oi > (1 << 25) - 64) { fwrite(ob, 1, oi, stdout); oi = 0; }
        }
    }
    fwrite(ob, 1, oi, stdout);
    return 0;
}
