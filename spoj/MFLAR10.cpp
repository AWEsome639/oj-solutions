#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    string out;
    while (getline(cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
        // trim leading spaces
        size_t st = 0;
        while (st < line.size() && line[st] == ' ') st++;
        if (st >= line.size()) continue; // skip blank lines
        if (line[st] == '*' && st + 1 == line.size()) break;
        char target = (char)tolower((unsigned char)line[st]);
        bool ok = true;
        bool prevSpace = true;
        for (size_t i = st; i < line.size(); i++) {
            char c = line[i];
            if (c == ' ') { prevSpace = true; continue; }
            if (prevSpace) {
                if ((char)tolower((unsigned char)c) != target) { ok = false; break; }
                prevSpace = false;
            }
        }
        out += ok ? 'Y' : 'N';
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
