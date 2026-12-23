#include <bits/stdc++.h>
using namespace std;

static const int MRO_MAX = 26 * 26 * 26 * 10;

static int encodeMro(const string& s) {
    return ((((int)(s[0] - 'A') * 26 + (s[1] - 'A')) * 26 + (s[2] - 'A')) * 10 + (s[3] - '0'));
}

static void appendMro(string& out, int code) {
    int d = code % 10;
    code /= 10;
    int c2 = code % 26;
    code /= 26;
    int c1 = code % 26;
    code /= 26;
    int c0 = code;

    out.push_back((char)('A' + c0));
    out.push_back((char)('A' + c1));
    out.push_back((char)('A' + c2));
    out.push_back((char)('0' + d));
}

static void appendPesel(string& out, unsigned long long v) {
    char buf[11];
    for (int i = 10; i >= 0; --i) {
        buf[i] = (char)('0' + (v % 10));
        v /= 10;
    }
    out.append(buf, 11);
}

static int findRoot(vector<int>& parent, int x) {
    int root = x;
    while (parent[root] != -1) {
        root = parent[root];
    }

    // Path compression.
    while (x != root) {
        int nxt = parent[x];
        parent[x] = root;
        x = nxt;
    }

    return root;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    vector<int> parent(MRO_MAX);
    string out;
    out.reserve(1 << 20);

    for (int tc = 0; tc < T; ++tc) {
        if (tc > 0) out.push_back('\n');

        fill(parent.begin(), parent.end(), -1);

        int p;
        cin >> p;

        unordered_map<unsigned long long, int> person;
        person.max_load_factor(0.7f);
        person.reserve((size_t)p * 2 + 10);

        for (int i = 0; i < p; ++i) {
            unsigned long long pesel;
            string code;
            cin >> pesel >> code;
            person[pesel] = encodeMro(code);
        }

        int z;
        cin >> z;
        for (int i = 0; i < z; ++i) {
            string oldCode, newCode;
            cin >> oldCode >> newCode;
            int a = encodeMro(oldCode);
            int b = encodeMro(newCode);
            if (a != b) {
                parent[a] = b;
            }
        }

        int r;
        cin >> r;
        for (int i = 0; i < r; ++i) {
            unsigned long long pesel;
            cin >> pesel;

            int code = person.find(pesel)->second;
            int root = findRoot(parent, code);

            appendPesel(out, pesel);
            out.push_back(' ');
            appendMro(out, root);
            out.push_back('\n');
        }
    }

    cout << out;
    return 0;
}
