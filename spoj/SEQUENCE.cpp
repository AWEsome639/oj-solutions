#include <bits/stdc++.h>
using namespace std;

// Letter Sequence Analysis
// Reads all of standard input, considers only maximal runs of alphabetic
// characters (case is ignored, everything is upper cased).  For every run and
// for every length k = 1..5 all contiguous (overlapping) substrings of that
// length are counted.  Afterwards the five most frequent distinct frequency
// groups are reported for each k.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read the whole input, keeping the line structure (newlines are not
    // alphabetic so they simply break runs).
    string text;
    text.reserve(1 << 16);
    {
        string line;
        while (getline(cin, line)) {
            text += line;
            text += '\n';
        }
    }

    // cnt[k] maps a sequence of length k to its number of occurrences.
    map<string, int> cnt[6];

    string run;
    auto flushRun = [&]() {
        int n = static_cast<int>(run.size());
        for (int k = 1; k <= 5; ++k) {
            for (int i = 0; i + k <= n; ++i) {
                ++cnt[k][run.substr(i, k)];
            }
        }
        run.clear();
    };

    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (ch >= 'A' && ch <= 'Z') {
            run += static_cast<char>(ch);
        } else if (ch >= 'a' && ch <= 'z') {
            run += static_cast<char>(ch - 'a' + 'A');
        } else {
            if (!run.empty()) flushRun();
        }
    }
    if (!run.empty()) flushRun();

    string out;
    for (int k = 1; k <= 5; ++k) {
        if (k > 1) out += '\n';  // blank line between sections
        out += "Analysis for Letter Sequences of Length ";
        out += to_string(k);
        out += '\n';
        out += string(41, '-');
        out += '\n';

        // Group the distinct sequences by their frequency; the map is ordered
        // by decreasing frequency.
        map<int, vector<string>, greater<int> > byFreq;
        for (map<string, int>::const_iterator it = cnt[k].begin();
             it != cnt[k].end(); ++it) {
            byFreq[it->second].push_back(it->first);
        }

        int taken = 0;
        for (map<int, vector<string>, greater<int> >::const_iterator it =
                 byFreq.begin();
             it != byFreq.end(); ++it) {
            if (taken >= 5) break;
            vector<string> seqs = it->second;
            sort(seqs.begin(), seqs.end());
            out += "Frequency = ";
            out += to_string(it->first);
            out += ", Sequence(s) = (";
            for (size_t j = 0; j < seqs.size(); ++j) {
                if (j) out += ',';
                out += seqs[j];
            }
            out += ")\n";
            ++taken;
        }
    }

    cout << out;
    return 0;
}
