#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        auto trimR = [](string x) {
            while (!x.empty() && (x.back() == ' ' || x.back() == '\t' || x.back() == '\r')) x.pop_back();
            return x;
        };
        if (trimR(line) == "0") break;
        if (trimR(line).empty()) continue;
        string l1 = line, l2, l3;
        if (!getline(cin, l2)) break;
        if (!getline(cin, l3)) break;
        l1 = trimR(l1); l2 = trimR(l2); l3 = trimR(l3);
        bool valid = true;
        if (l1.size() != l2.size() || l1.size() != l3.size() || (l1.size() % 2 != 0)) valid = false;
        vector<int> codes;
        if (valid) {
            int cells = (int)l1.size() / 2;
            codes.resize(cells);
            for (int i = 0; i < cells; i++) {
                int idx = 0;
                if (l1[2*i] == '1') idx |= 1;
                if (l2[2*i] == '1') idx |= 2;
                if (l3[2*i] == '1') idx |= 4;
                if (l1[2*i+1] == '1') idx |= 8;
                if (l2[2*i+1] == '1') idx |= 16;
                if (l3[2*i+1] == '1') idx |= 32;
                codes[i] = idx;
            }
        }
        string out;
        if (valid) {
            int mode = 0; // 0 alphabetic, 1 numeric, 2 all-caps alphabetic
            bool single = false; // single capital sign pending for next code
            int cells = (int)codes.size();
            for (int i = 0; i < cells && valid; ) {
                int code = codes[i];
                // Single capital sign pending (applies only to the next single code)
                if (single) {
                    if (code >= 1 && code <= 26) {
                        out.push_back((char)('A' + code - 1));
                        single = false; i++; continue;
                    }
                    if (code == 57) {
                        out += "Th"; single = false; i++; continue;
                    }
                    if (code == 48 && i + 1 < cells && codes[i+1] == 29) {
                        out += "Tion"; single = false; i += 2; continue;
                    }
                    if (code == 0) {
                        out.push_back(' ');
                        single = false; i++; continue;
                    }
                    valid = false; break;
                }
                if (mode == 1) {
                    if (code == 48) { // letter sign reverts to normal alphabets
                        mode = 0; i++; continue;
                    }
                    if (code == 60) { // redundant number sign allowed
                        i++; continue;
                    }
                    if (code == 32) {
                        if (i + 1 >= cells) { i++; continue; } // orphan capital sign
                        if (codes[i+1] == 32) {
                            mode = 2; i += 2; continue;
                        }
                        // temporary one-code letter mode with capital, then back to numeric
                        single = true; i++; continue;
                    }
                    if (code >= 0 && code <= 9) {
                        out.push_back((char)('0' + code)); i++; continue;
                    }
                    valid = false; break;
                }
                // alphabetic mode (mode 0 or 2)
                if (code == 60) { // number sign
                    mode = 1; i++; continue;
                }
                if (code == 32) {
                    if (mode == 2) { // redundant capital sign in all-caps allowed
                        i++; continue;
                    }
                    if (i + 1 >= cells) { i++; continue; } // orphan capital sign
                    if (codes[i+1] == 32) {
                        mode = 2; i += 2; continue;
                    }
                    single = true; i++; continue;
                }
                if (code == 48) {
                    if (i + 1 < cells && codes[i+1] == 29) {
                        if (mode == 2) out += "TION"; else out += "tion";
                        i += 2; continue;
                    }
                    // lone letter sign: optional or revert from all-caps
                    if (mode == 2) mode = 0;
                    i++; continue;
                }
                if (code == 57) {
                    if (mode == 2) out += "TH"; else out += "th";
                    i++; continue;
                }
                if (code == 0) {
                    out.push_back(' '); i++; continue;
                }
                if (code >= 1 && code <= 26) {
                    char ch = (char)('a' + code - 1);
                    if (mode == 2) ch = (char)toupper((unsigned char)ch);
                    out.push_back(ch); i++; continue;
                }
                valid = false;
            }
        }
        if (!valid) cout << "?\n";
        else cout << out << '\n';
    }
    return 0;
}
