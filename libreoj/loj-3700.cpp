#include <bits/stdc++.h>
using namespace std;

static map<string, string> macros;

static inline bool idc(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

string expandText(const string &s, set<string> &busy) {
    string out;
    int n = (int)s.size();
    int i = 0;
    while (i < n) {
        if (idc(s[i])) {
            int j = i;
            while (j < n && idc(s[j])) j++;
            string id = s.substr(i, j - i);
            map<string, string>::iterator it = macros.find(id);
            if (it != macros.end() && !busy.count(id)) {
                busy.insert(id);
                out += expandText(it->second, busy);
                busy.erase(id);
            } else {
                out += id;
            }
            i = j;
        } else {
            out += s[i];
            i++;
        }
    }
    return out;
}

int main() {
    freopen("preprocessor.in", "r", stdin);
    freopen("preprocessor.out", "w", stdout);
    string line;
    int n;
    if (!(cin >> n)) return 0;
    getline(cin, line);
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        if (!line.empty() && line[0] == '#') {
            if (line.compare(0, 8, "#define ") == 0) {
                // "#define <name> <content>"
                int p = 8;
                int q = p;
                while (q < (int)line.size() && line[q] != ' ') q++;
                string name = line.substr(p, q - p);
                string content = "";
                if (q < (int)line.size() && line[q] == ' ') {
                    if (q + 1 <= (int)line.size()) content = line.substr(q + 1);
                }
                macros[name] = content;
            } else if (line.compare(0, 7, "#undef ") == 0) {
                string name = line.substr(7);
                macros.erase(name);
            }
            cout << "\n";
        } else {
            set<string> busy;
            string res = expandText(line, busy);
            cout << res << "\n";
        }
    }
    return 0;
}
