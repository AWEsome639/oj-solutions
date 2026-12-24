#include <bits/stdc++.h>
using namespace std;
static int hexVal(int c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}
static int readHexNibble() {
    int c;
    while ((c = getchar()) != EOF) {
        int v = hexVal(c);
        if (v >= 0) return v;
    }
    return 0;
}
int main() {
    int P;
    if (scanf("%d", &P) != 1) return 0;
    string out;
    for (int ds = 0; ds < P; ++ds) {
        int num, B;
        scanf("%d %d", &num, &B);
        vector<unsigned char> data(B);
        for (int i = 0; i < B; ++i) {
            int hi = readHexNibble();
            int lo = readHexNibble();
            data[i] = (unsigned char)((hi << 4) | lo);
        }
        vector<unsigned char> enc;
        vector<unsigned char> lit;
        auto flushLit = [&]() {
            if (lit.empty()) return;
            enc.push_back((unsigned char)(lit.size() - 1));
            for (unsigned char x : lit) enc.push_back(x);
            lit.clear();
        };
        auto addLit = [&](unsigned char x) {
            lit.push_back(x);
            if (lit.size() == 128) flushLit();
        };
        int i = 0;
        while (i < B) {
            int j = i + 1;
            while (j < B && data[j] == data[i]) ++j;
            int len = j - i;
            unsigned char v = data[i];
            while (len >= 3) {
                flushLit();
                int take = min(len, 130);
                enc.push_back((unsigned char)(0x80 | (take - 3)));
                enc.push_back(v);
                len -= take;
            }
            while (len-- > 0) addLit(v);
            i = j;
        }
        flushLit();
        out += to_string(num) + " " + to_string(enc.size()) + "\n";
        char buf[3];
        for (size_t k = 0; k < enc.size(); ++k) {
            sprintf(buf, "%02X", (int)enc[k]);
            out += buf[0]; out += buf[1];
            if ((k + 1) % 40 == 0 || k + 1 == enc.size()) out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
