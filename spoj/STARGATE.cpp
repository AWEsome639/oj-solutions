#include <bits/stdc++.h>
using namespace std;
static int st[6000010];
static int Find(int x) {
    int r = x;
    while (st[r] != r) r = st[r];
    while (st[x] != r) { int nx = st[x]; st[x] = r; x = nx; }
    return r;
}
static void Connect(int a, int b) {
    int x = Find(a), y = Find(b);
    if (x > y) swap(x, y);
    st[y] = x;
}
int main() {
    // all zero-initialized like a global array; D only initializes 0..n
    string line;
    while (getline(cin, line)) {
        size_t pos = 0;
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r')) pos++;
        if (pos >= line.size()) continue;
        char cmd = (char)tolower((unsigned char)line[pos]);
        pos++;
        long long args[8]; int argc = 0;
        while (pos < line.size() && argc < 8) {
            while (pos < line.size() && (line[pos] < '0' || line[pos] > '9') && line[pos] != '-') pos++;
            if (pos >= line.size()) break;
            int sgn = 1;
            if (line[pos] == '-') { sgn = -1; pos++; }
            if (pos >= line.size() || line[pos] < '0' || line[pos] > '9') continue;
            long long v = 0;
            while (pos < line.size() && line[pos] >= '0' && line[pos] <= '9') { v = v * 10 + (line[pos] - '0'); pos++; }
            args[argc++] = v * sgn;
        }
        if (cmd == 'd') {
            if (argc >= 1) { int n = (int)args[0]; for (int i = 0; i <= n && i < 6000010; i++) st[i] = i; }
        } else if (cmd == 'c' || cmd == 'q') {
            if (argc < 2) continue;
            long long src = args[0], dst = args[1];
            long long nnn = 1, dststep = 1, srcstep = 0;
            if (argc == 3) nnn = args[2];
            else if (argc == 4) { nnn = args[2]; dststep = args[3]; }
            else if (argc >= 5) { nnn = args[2]; dststep = args[3]; srcstep = args[4]; }
            if (cmd == 'c') {
                if (dststep == srcstep && !srcstep) nnn = 1;
                for (long long i = 0; i < nnn; i++) {
                    long long a = src + i * srcstep, b = dst + i * dststep;
                    if (a >= 0 && a < 6000010 && b >= 0 && b < 6000010) Connect((int)a, (int)b);
                }
            } else {
                long long l = 0, r = 0;
                for (long long i = 0; i < nnn; i++) {
                    long long a = src + i * srcstep, b = dst + i * dststep;
                    bool ok = false;
                    if (a >= 0 && a < 6000010 && b >= 0 && b < 6000010) ok = (Find((int)a) == Find((int)b));
                    if (ok) l++; else r++;
                }
                cout << l << " " << r << "\n";
            }
        }
    }
    return 0;
}
