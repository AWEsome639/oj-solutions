#include <bits/stdc++.h>
using namespace std;

struct Block {
    string s;
    vector<int> fail;
};

static bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

// Split the pattern into literal blocks, wildcard gaps,
// and optional leading/trailing wildcard runs.
static void buildPattern(const string &pat, vector<Block> &blocks,
                         vector<int> &gap, bool &hasLead, int &leadMin,
                         bool &hasTrail, int &trailMin) {
    blocks.clear();
    gap.clear();
    hasLead = false;
    hasTrail = false;
    leadMin = 0;
    trailMin = 0;

    int m = (int)pat.size();
    int i = 0;

    if (i < m && !isDigitChar(pat[i])) {
        hasLead = true;
        int hashes = 0;
        while (i < m && !isDigitChar(pat[i])) {
            if (pat[i] == '#') ++hashes;
            ++i;
        }
        leadMin = hashes;
    }

    while (i < m) {
        int st = i;
        while (i < m && isDigitChar(pat[i])) ++i;

        Block b;
        b.s = pat.substr(st, i - st);
        b.fail.assign(b.s.size(), 0);
        for (int j = 1; j < (int)b.s.size(); ++j) {
            int k = b.fail[j - 1];
            while (k > 0 && b.s[j] != b.s[k]) k = b.fail[k - 1];
            if (b.s[j] == b.s[k]) ++k;
            b.fail[j] = k;
        }
        blocks.push_back(std::move(b));

        if (i < m) {
            int hashes = 0;
            while (i < m && !isDigitChar(pat[i])) {
                if (pat[i] == '#') ++hashes;
                ++i;
            }
            if (i < m) {
                gap.push_back(hashes);
            } else {
                hasTrail = true;
                trailMin = hashes;
            }
        }
    }
}

// KMP search: earliest occurrence of b.s at or after `from`
// whose starting index has the required parity.
static int findOccurrence(const string &text, const Block &b,
                          int from, int neededParity) {
    int n = (int)text.size();
    int m = (int)b.s.size();
    if (from < 0) from = 0;
    if (from > n || m > n - from) return -1;

    int j = 0;
    for (int i = from; i < n; ++i) {
        char c = text[i];
        while (j > 0 && c != b.s[j]) j = b.fail[j - 1];
        if (c == b.s[j]) ++j;

        if (j == m) {
            int start = i - m + 1;
            if ((start & 1) == neededParity) return start;
            j = b.fail[j - 1];
        }
    }
    return -1;
}

static bool matchesSequence(const string &seq, const vector<Block> &blocks,
                            const vector<int> &gap, bool hasLead, int leadMin,
                            bool hasTrail, int trailMin) {
    int n = (int)seq.size();
    int k = (int)blocks.size();

    // The whole pattern is one merged wildcard run.
    if (k == 0) {
        return n >= leadMin && ((n - leadMin) % 2 == 0);
    }

    int len0 = (int)blocks[0].s.size();
    int curEnd = -1;

    if (!hasLead) {
        if (n < len0 || seq.compare(0, len0, blocks[0].s) != 0) return false;
        curEnd = len0 - 1;
    } else {
        int s = findOccurrence(seq, blocks[0], leadMin, leadMin & 1);
        if (s < 0) return false;
        curEnd = s + len0 - 1;
    }

    if (k == 1) {
        if (hasTrail) {
            int rem = n - 1 - curEnd;
            return rem >= trailMin && ((rem - trailMin) % 2 == 0);
        }

        int s = n - len0;
        if (s < 0 || seq.compare(s, len0, blocks[0].s) != 0) return false;
        if (!hasLead) return s == 0;
        return s >= leadMin && ((s & 1) == (leadMin & 1));
    }

    // Match all blocks except the last one.
    for (int idx = 1; idx <= k - 2; ++idx) {
        int gm = gap[idx - 1];
        int threshold = curEnd + 1 + gm;
        int s = findOccurrence(seq, blocks[idx], threshold, threshold & 1);
        if (s < 0) return false;
        curEnd = s + (int)blocks[idx].s.size() - 1;
    }

    int last = k - 1;
    int lenLast = (int)blocks[last].s.size();
    int gm = gap[last - 1];

    if (hasTrail) {
        int threshold = curEnd + 1 + gm;
        int s = findOccurrence(seq, blocks[last], threshold, threshold & 1);
        if (s < 0) return false;

        int end = s + lenLast - 1;
        int rem = n - 1 - end;
        return rem >= trailMin && ((rem - trailMin) % 2 == 0);
    }

    // The last literal block must be exactly at the end of the sequence.
    int s = n - lenLast;
    if (s < 0 || seq.compare(s, lenLast, blocks[last].s) != 0) return false;

    int threshold = curEnd + 1 + gm;
    return s >= threshold && ((s & 1) == (threshold & 1));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string pat;
    int caseNo = 0;

    while (cin >> pat) {
        if (pat == "QUIT") break;
        ++caseNo;

        vector<Block> blocks;
        vector<int> gap;
        bool hasLead = false, hasTrail = false;
        int leadMin = 0, trailMin = 0;
        buildPattern(pat, blocks, gap, hasLead, leadMin, hasTrail, trailMin);

        int seqNo = 0;
        bool quit = false;
        string seq;

        while (cin >> seq) {
            if (seq == "END") break;
            if (seq == "QUIT") {
                quit = true;
                break;
            }

            ++seqNo;
            bool ok = matchesSequence(seq, blocks, gap, hasLead, leadMin,
                                      hasTrail, trailMin);
            cout << caseNo << "." << seqNo << ". "
                 << (ok ? "match" : "not") << "\n";
        }

        if (quit) break;
    }

    return 0;
}
