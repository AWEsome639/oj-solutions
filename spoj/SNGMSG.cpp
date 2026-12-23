#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        char kb[64], mb[1024];
        scanf("%s %s", kb, mb);
        string key = kb, msg = mb;
        int L = (int)key.size();
        vector<int> seq;
        seq.reserve(2 * L);
        for (int i = 0; i < L; ++i) seq.push_back(key[i] - '0');
        for (int i = L - 1; i >= 0; --i) seq.push_back(key[i] - '0');
        int period = (int)seq.size();
        string dec;
        dec.reserve(msg.size());
        for (size_t i = 0; i < msg.size(); ++i) {
            int k = seq[i % period];
            int v = (msg[i] - 'a' - k) % 26;
            if (v < 0) v += 26;
            dec.push_back(char('a' + v));
        }
        out += dec;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
