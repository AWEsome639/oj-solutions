#include <bits/stdc++.h>
using namespace std;
struct Expr { int type; long long num; string name; char op; int l, r; };
vector<Expr> pool;
map<string, long long> vars;
struct Token { int kind; string s; long long num; char op; };
// kinds: 0 LP,1 RP,2 COMMA,3 EQ,4 VAR,5 NUM,6 OP,7 WORD
string normVar(const string& s) {
    string out;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (isspace(c)) {
            if (out.empty() || out.back() != '_') out.push_back('_');
        } else out.push_back((char)tolower(c));
    }
    return out;
}
vector<Token> tokenize(const string& line) {
    vector<Token> ts;
    size_t i = 0, n = line.size();
    while (i < n) {
        unsigned char c = (unsigned char)line[i];
        if (isspace(c)) { i++; continue; }
        if (c == '$') {
            size_t j = line.find('$', i + 1);
            if (j == string::npos) j = n;
            Token t; t.kind = 4; t.s = normVar(line.substr(i + 1, j - i - 1)); t.num = 0; t.op = 0;
            ts.push_back(t);
            i = j + 1;
        } else if (isdigit(c)) {
            long long v = 0;
            while (i < n && isdigit((unsigned char)line[i])) { v = v * 10 + (line[i] - '0'); i++; }
            Token t; t.kind = 5; t.num = v; t.op = 0; t.s = "";
            ts.push_back(t);
        } else if (isalpha(c)) {
            size_t j = i;
            while (j < n && isalpha((unsigned char)line[j])) j++;
            string w = line.substr(i, j - i);
            for (size_t k = 0; k < w.size(); k++) w[k] = (char)tolower((unsigned char)w[k]);
            Token t; t.kind = 7; t.s = w; t.num = 0; t.op = 0;
            ts.push_back(t);
            i = j;
        } else {
            Token t; t.kind = 0; t.s = ""; t.num = 0; t.op = 0;
            if (c == '(') t.kind = 0;
            else if (c == ')') t.kind = 1;
            else if (c == ',') t.kind = 2;
            else if (c == '=') t.kind = 3;
            else if (c == '<' || c == '+' || c == '-') { t.kind = 6; t.op = (char)c; }
            else { i++; continue; }
            ts.push_back(t);
            i++;
        }
    }
    return ts;
}
int parseExpr(const vector<Token>& ts, size_t& p) {
    Token t = ts[p];
    if (t.kind == 5) {
        p++;
        Expr e; e.type = 0; e.num = t.num; e.op = 0; e.l = e.r = -1; e.name = "";
        pool.push_back(e); return (int)pool.size() - 1;
    }
    if (t.kind == 4) {
        p++;
        Expr e; e.type = 1; e.num = 0; e.name = t.s; e.op = 0; e.l = e.r = -1;
        pool.push_back(e); return (int)pool.size() - 1;
    }
    // must be '('
    if (t.kind != 0) { // error handling
        Expr e; e.type = 0; e.num = 0; e.op = 0; e.l = e.r = -1; e.name = "";
        pool.push_back(e); return (int)pool.size() - 1;
    }
    p++;
    int l = parseExpr(ts, p);
    char op = 0;
    Token ot = ts[p];
    if (ot.kind == 6) { op = ot.op; p++; }
    else if (ot.kind == 7) {
        if (ot.s == "and") op = '&';
        else if (ot.s == "or") op = '|';
        else if (ot.s == "xor") op = '^';
        p++;
    }
    int r = parseExpr(ts, p);
    if (p < ts.size() && ts[p].kind == 1) p++;
    Expr e; e.type = 2; e.num = 0; e.name = ""; e.op = op; e.l = l; e.r = r;
    pool.push_back(e); return (int)pool.size() - 1;
}
long long evalExpr(int idx) {
    Expr& e = pool[idx];
    if (e.type == 0) return e.num;
    if (e.type == 1) {
        map<string, long long>::iterator it = vars.find(e.name);
        return it == vars.end() ? 0LL : it->second;
    }
    long long a = evalExpr(e.l), b = evalExpr(e.r);
    switch (e.op) {
        case '+': return a + b;
        case '-': return a - b;
        case '<': return a < b ? 1 : 0;
        case '&': return (a != 0 && b != 0) ? 1 : 0;
        case '|': return (a != 0 || b != 0) ? 1 : 0;
        case '^': return ((a != 0) != (b != 0)) ? 1 : 0;
    }
    return 0;
}
struct Stmt {
    int kind; // 0 set, 1 print
    vector<pair<string,int> > assigns;
    vector<int> prints;
};
struct Clause {
    int cond;
    vector<Stmt> stmts;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    vector<Clause> clauses;
    string line;
    int curClause = -1;
    while (getline(cin, line)) {
        vector<Token> ts = tokenize(line);
        if (ts.empty()) continue;
        if (ts[0].kind == 7 && ts[0].s == "when") {
            size_t p = 1;
            int cond = parseExpr(ts, p);
            Clause c; c.cond = cond;
            clauses.push_back(c);
            curClause = (int)clauses.size() - 1;
        } else if (ts[0].kind == 7 && ts[0].s == "end") {
            curClause = -1;
        } else if (ts[0].kind == 7 && ts[0].s == "set") {
            if (curClause < 0) continue;
            Stmt st; st.kind = 0;
            size_t p = 1;
            while (p < ts.size()) {
                string name = ts[p].s; p++; // VAR
                if (p < ts.size() && ts[p].kind == 3) p++; // '='
                int e = parseExpr(ts, p);
                st.assigns.push_back(make_pair(name, e));
                if (p < ts.size() && ts[p].kind == 2) { p++; continue; }
                break;
            }
            clauses[curClause].stmts.push_back(st);
        } else if (ts[0].kind == 7 && ts[0].s == "print") {
            if (curClause < 0) continue;
            Stmt st; st.kind = 1;
            size_t p = 1;
            while (p < ts.size()) {
                int e = parseExpr(ts, p);
                st.prints.push_back(e);
                if (p < ts.size() && ts[p].kind == 2) { p++; continue; }
                break;
            }
            clauses[curClause].stmts.push_back(st);
        }
    }
    int C = (int)clauses.size();
    vector<char> activeFlag(C, 0);
    struct Act { int cid; int idx; };
    vector<Act> active;
    size_t cur = 0;
    while (true) {
        for (int i = 0; i < C; i++) {
            if (!activeFlag[i] && evalExpr(clauses[i].cond) != 0) {
                if (active.empty()) cur = 0;
                activeFlag[i] = 1;
                Act a; a.cid = i; a.idx = 0; active.push_back(a);
            }
        }
        if (active.empty()) break;
        Act& a = active[cur];
        Clause& cl = clauses[a.cid];
        Stmt& st = cl.stmts[a.idx];
        if (st.kind == 0) {
            vector<pair<string,long long> > vals;
            vals.reserve(st.assigns.size());
            for (size_t k = 0; k < st.assigns.size(); k++) {
                long long v = evalExpr(st.assigns[k].second);
                vals.push_back(make_pair(st.assigns[k].first, v));
            }
            for (size_t k = 0; k < vals.size(); k++) vars[vals[k].first] = vals[k].second;
        } else {
            for (size_t k = 0; k < st.prints.size(); k++) {
                if (k) cout << ',';
                cout << evalExpr(st.prints[k]);
            }
            cout << '\n';
        }
        a.idx++;
        bool removed = false;
        if (a.idx >= (int)cl.stmts.size()) {
            activeFlag[a.cid] = 0;
            active.erase(active.begin() + cur);
            removed = true;
        }
        if (active.empty()) cur = 0;
        else if (removed) { if (cur >= active.size()) cur = 0; }
        else { cur = (cur + 1) % active.size(); }
    }
    return 0;
}
