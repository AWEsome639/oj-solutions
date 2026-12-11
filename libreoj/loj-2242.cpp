#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace std;

static bool eqc(char p, char t) { return p == '?' || p == t; }

static bool matchWhole(const string &p, const string &s) {
    if (p.size() != s.size()) return false;
    for (size_t i = 0; i < p.size(); ++i)
        if (!eqc(p[i], s[i])) return false;
    return true;
}

static bool matchPrefix(const string &seg, const string &s) {
    if (seg.size() > s.size()) return false;
    for (size_t i = 0; i < seg.size(); ++i)
        if (!eqc(seg[i], s[i])) return false;
    return true;
}

static bool matchSuffix(const string &seg, const string &s) {
    if (seg.size() > s.size()) return false;
    size_t off = s.size() - seg.size();
    for (size_t i = 0; i < seg.size(); ++i)
        if (!eqc(seg[i], s[off + i])) return false;
    return true;
}

static bool matchMiddle(const string &seg, const string &s, size_t start, size_t &endp) {
    size_t pos = start;
    size_t i = 0, m = seg.size();
    while (i < m) {
        if (seg[i] == '?') {
            if (pos >= s.size()) return false;
            ++pos;
            ++i;
            continue;
        }
        size_t j = i;
        while (j < m && seg[j] != '?') ++j;
        string run = seg.substr(i, j - i);
        size_t found = s.find(run, pos);
        if (found == string::npos) return false;
        pos = found + run.size();
        i = j;
    }
    endp = pos;
    return true;
}

int main() {
    char buf[200005];
    if (scanf("%s", buf) != 1) return 0;
    string pat(buf);
    vector<string> segs;
    bool hasStar = false;
    string cur;
    for (size_t i = 0; i < pat.size(); ++i) {
        if (pat[i] == '*') {
            hasStar = true;
            segs.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(pat[i]);
        }
    }
    segs.push_back(cur);
    int n;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        scanf("%s", buf);
        string s(buf);
        bool ok;
        if (!hasStar) {
            ok = matchWhole(pat, s);
        } else {
            ok = true;
            size_t pos = 0;
            size_t last = segs.size() - 1;
            if (segs[0].size() > 0) {
                if (!matchPrefix(segs[0], s)) ok = false;
                else pos = segs[0].size();
            }
            size_t limit = s.size();
            if (ok && segs[last].size() > 0) {
                if (segs[last].size() > s.size()) ok = false;
                else limit = s.size() - segs[last].size();
            }
            if (ok) {
                for (size_t k = 1; k < last && ok; ++k) {
                    if (segs[k].empty()) continue;
                    size_t endp;
                    if (!matchMiddle(segs[k], s, pos, endp) || endp > limit) ok = false;
                    else pos = endp;
                }
            }
            if (ok && segs[last].size() > 0) {
                if (pos > limit) ok = false;
                else if (!matchSuffix(segs[last], s)) ok = false;
            }
        }
        puts(ok ? "YES" : "NO");
    }
    return 0;
}
