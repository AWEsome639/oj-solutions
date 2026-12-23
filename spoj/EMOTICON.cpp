#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, M;
        if (!(cin >> N >> M)) break;
        if (N == 0 && M == 0) break;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        vector<string> emoticons(N);
        for (int i = 0; i < N; ++i) {
            getline(cin, emoticons[i]);
            if (!emoticons[i].empty() && emoticons[i].back() == '\r') {
                emoticons[i].pop_back();
            }
        }

        int answer = 0;

        for (int i = 0; i < M; ++i) {
            string line;
            getline(cin, line);
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            vector<pair<int, int>> intervals;
            int len = (int)line.size();

            for (const string &emoticon : emoticons) {
                int plen = (int)emoticon.size();
                if (plen > len) continue;

                for (int start = 0; start + plen <= len; ++start) {
                    if (line.compare(start, plen, emoticon) == 0) {
                        intervals.push_back({start, start + plen - 1});
                    }
                }
            }

            sort(intervals.begin(), intervals.end(),
                 [](const pair<int, int> &a, const pair<int, int> &b) {
                     if (a.second != b.second) return a.second < b.second;
                     return a.first < b.first;
                 });

            int lastChosen = -1;

            for (const auto &interval : intervals) {
                int left = interval.first;
                int right = interval.second;

                if (lastChosen < left) {
                    ++answer;
                    lastChosen = right;
                }
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
