#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    // read the first line which contains T
    if (!getline(cin, line)) {
        return 0;
    }
    int T = 0;
    {
        stringstream head(line);
        head >> T;
    }
    if (T < 0) T = 0;

    for (int i = 0; i < T; ++i) {
        if (!getline(cin, line)) {
            line.clear();
        }
        // strip possible carriage return / trailing newline characters
        while (!line.empty() && (line[line.size() - 1] == '\r' || line[line.size() - 1] == '\n')) {
            line.erase(line.size() - 1);
        }

        istringstream ss(line);
        vector<string> words;
        string tok;
        while (ss >> tok) {
            words.push_back(tok);
        }

        string out;
        for (int j = (int)words.size() - 1; j >= 0; --j) {
            if (j != (int)words.size() - 1) out += ' ';
            out += words[j];
        }
        cout << out << "\n";
    }

    return 0;
}
