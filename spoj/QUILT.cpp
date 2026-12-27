#include <bits/stdc++.h>
using namespace std;

struct Quilt {
    vector<string> rows;
    bool error;
    Quilt() : error(false) {}
    Quilt(vector<string> r) : rows(r), error(false) {}
    Quilt(bool e) : error(e) {}
};

Quilt makeA() {
    return Quilt({"//", "/+"});
}

Quilt makeB() {
    return Quilt({"--", "--"});
}

char transformChar(char c) {
    if (c == '/') return '\\';
    if (c == '\\') return '/';
    if (c == '+') return '+';
    if (c == '-') return '|';
    if (c == '|') return '-';
    return c;
}

Quilt turnQuilt(const Quilt& q) {
    if (q.error) return Quilt(true);
    int h = q.rows.size();
    int w = q.rows[0].size();
    vector<string> res(w, string(h, ' '));
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            res[c][h-1-r] = transformChar(q.rows[r][c]);
        }
    }
    return Quilt(res);
}

Quilt sewQuilt(const Quilt& x, const Quilt& y) {
    if (x.error || y.error) return Quilt(true);
    if (x.rows.size() != y.rows.size()) return Quilt(true);
    int h = x.rows.size();
    vector<string> res(h);
    for (int i = 0; i < h; ++i) {
        res[i] = x.rows[i] + y.rows[i];
    }
    return Quilt(res);
}

string input;
int pos;

void skipWS() {
    while (pos < (int)input.size() && isspace((unsigned char)input[pos])) pos++;
}

Quilt parseExpr() {
    skipWS();
    if (pos >= (int)input.size()) return Quilt(true);
    char ch = input[pos];
    if (ch == 'A') {
        pos++;
        return makeA();
    }
    if (ch == 'B') {
        pos++;
        return makeB();
    }
    if (input.compare(pos, 5, "turn(") == 0) {
        pos += 5;
        Quilt inner = parseExpr();
        skipWS();
        if (pos >= (int)input.size() || input[pos] != ')') return Quilt(true);
        pos++;
        if (inner.error) return Quilt(true);
        return turnQuilt(inner);
    }
    if (input.compare(pos, 4, "sew(") == 0) {
        pos += 4;
        Quilt x = parseExpr();
        skipWS();
        if (pos >= (int)input.size() || input[pos] != ',') return Quilt(true);
        pos++;
        Quilt y = parseExpr();
        skipWS();
        if (pos >= (int)input.size() || input[pos] != ')') return Quilt(true);
        pos++;
        if (x.error || y.error) return Quilt(true);
        return sewQuilt(x, y);
    }
    return Quilt(true);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        input += line;
        input += '\n';
    }

    pos = 0;
    int qnum = 1;
    while (true) {
        skipWS();
        if (pos >= (int)input.size()) break;
        Quilt q = parseExpr();
        skipWS();
        if (pos >= (int)input.size() || input[pos] != ';') {
            cout << "Quilt " << qnum << ":\nerror\n";
            qnum++;
            // skip to next ';' or end
            while (pos < (int)input.size() && input[pos] != ';') pos++;
            if (pos < (int)input.size()) pos++;
            continue;
        }
        pos++; // consume ';'
        cout << "Quilt " << qnum << ":\n";
        if (q.error) {
            cout << "error\n";
        } else {
            for (const string& s : q.rows) {
                cout << s << "\n";
            }
        }
        qnum++;
    }
    return 0;
}
