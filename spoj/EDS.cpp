#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    int logNum = 1;
    while (getline(cin, line)) {
        if (line == "#") break;
        // strip trailing CR if any
        if (!line.empty() && line.back() == '\r') line.pop_back();

        int mask[26] = {0};

        stringstream ss(line);
        string entry;
        while (getline(ss, entry, ',')) {
            if (entry.empty()) continue;
            int pos = 0;
            int entMask = 0;
            while (pos < (int)entry.size() && isupper(entry[pos])) {
                entMask |= (1 << (entry[pos] - 'A'));
                pos++;
            }
            if (pos >= (int)entry.size()) continue;
            char op = entry[pos];
            pos++;
            int rightMask = 0;
            while (pos < (int)entry.size() && islower(entry[pos])) {
                rightMask |= (1 << (entry[pos] - 'a'));
                pos++;
            }
            for (int i = 0; i < 26; i++) {
                if (entMask & (1 << i)) {
                    if (op == '+') {
                        mask[i] |= rightMask;
                    } else if (op == '-') {
                        mask[i] &= ~rightMask;
                    } else if (op == '=') {
                        mask[i] = rightMask;
                    }
                }
            }
        }

        vector<int> entities;
        for (int i = 0; i < 26; i++) {
            if (mask[i] != 0) entities.push_back(i);
        }

        cout << logNum << ":";
        int n = (int)entities.size();
        int idx = 0;
        while (idx < n) {
            int j = idx;
            while (j + 1 < n && mask[entities[j+1]] == mask[entities[idx]]) {
                j++;
            }
            for (int k = idx; k <= j; k++) {
                cout << (char)('A' + entities[k]);
            }
            int rm = mask[entities[idx]];
            for (int b = 0; b < 26; b++) {
                if (rm & (1 << b)) {
                    cout << (char)('a' + b);
                }
            }
            idx = j + 1;
        }
        cout << "\n";
        logNum++;
    }

    return 0;
}
