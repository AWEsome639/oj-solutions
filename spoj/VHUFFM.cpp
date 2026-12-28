#include <bits/stdc++.h>
using namespace std;

struct Group {
    vector<int> members;
    long long total_freq;
    int earliest;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R;
    int set_no = 1;
    while (cin >> R && R != 0) {
        int N;
        cin >> N;
        vector<long long> freq(N);
        long long sum_all = 0;
        for (int i = 0; i < N; ++i) {
            cin >> freq[i];
            sum_all += freq[i];
        }
        int origN = N;
        int pad = 0;
        if ((N - 1) % (R - 1) != 0) {
            pad = (R - 1) - ((N - 1) % (R - 1));
            N += pad;
        }
        vector<Group> groups;
        for (int i = 0; i < origN; ++i) {
            Group g;
            g.members.push_back(i);
            g.total_freq = freq[i];
            g.earliest = i;
            groups.push_back(g);
        }
        for (int i = origN; i < N; ++i) {
            Group g;
            g.members.clear();
            g.total_freq = 0;
            g.earliest = i;
            groups.push_back(g);
        }
        vector<string> enc(origN);
        while (groups.size() > 1) {
            sort(groups.begin(), groups.end(), [](const Group& a, const Group& b) {
                if (a.total_freq != b.total_freq) return a.total_freq < b.total_freq;
                return a.earliest < b.earliest;
            });
            vector<Group> taken(groups.begin(), groups.begin() + R);
            groups.erase(groups.begin(), groups.begin() + R);
            for (int i = 0; i < R; ++i) {
                char ch = char('0' + i);
                for (int m : taken[i].members) {
                    if (m < origN) enc[m].push_back(ch);
                }
            }
            Group ng;
            ng.total_freq = 0;
            ng.earliest = INT_MAX;
            for (int i = 0; i < R; ++i) {
                ng.total_freq += taken[i].total_freq;
                ng.earliest = min(ng.earliest, taken[i].earliest);
                for (int m : taken[i].members) ng.members.push_back(m);
            }
            groups.push_back(ng);
        }
        for (int i = 0; i < origN; ++i) {
            reverse(enc[i].begin(), enc[i].end());
        }
        long long total_len = 0;
        for (int i = 0; i < origN; ++i) {
            total_len += freq[i] * (long long)enc[i].size();
        }
        double avg = (double)total_len / (double)sum_all;
        cout << "Set " << set_no << "; average length " << fixed << setprecision(2) << avg << "\n";
        for (int i = 0; i < origN; ++i) {
            cout << "    " << char('A' + i) << ": " << enc[i] << "\n";
        }
        cout << "\n";
        set_no++;
    }
    return 0;
}
