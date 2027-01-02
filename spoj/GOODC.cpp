#include <cstdio>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    vector<int> cnt(N + 1, 0);
    vector<char> removed(N + 1, 0);

    // easy heap: larger cnt first, tie-break smaller id.
    // store (cnt, -id); max-heap top gives largest cnt, then largest -id = smallest id.
    priority_queue<pair<int, int>> easy;
    // hard heap: smaller cnt first, tie-break larger id.
    // store (cnt, -id); greater top gives smallest cnt, then smallest -id = largest id.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> hard;

    for (int id = 1; id <= N; id++) {
        easy.push({0, -id});
        hard.push({0, -id});
    }

    int unsolved = N;
    string out;
    out.reserve(M * 16);

    for (int i = 0; i < M; i++) {
        int t, p;
        scanf("%d %d", &t, &p);

        cnt[p]++;
        easy.push({cnt[p], -p});
        hard.push({cnt[p], -p});

        if (t == 1) {
            removed[p] = 1;
            unsolved--;
        }

        if (unsolved == 0) {
            out += "Make noise\n";
            continue;
        }

        while (!easy.empty()) {
            int c = easy.top().first;
            int id = -easy.top().second;
            if (removed[id] || cnt[id] != c) easy.pop();
            else break;
        }
        while (!hard.empty()) {
            int c = hard.top().first;
            int id = -hard.top().second;
            if (removed[id] || cnt[id] != c) hard.pop();
            else break;
        }

        int eid = -easy.top().second;
        int hid = -hard.top().second;
        char buf[24];
        int len = sprintf(buf, "%d %d\n", eid, hid);
        out.append(buf, len);
    }

    fputs(out.c_str(), stdout);
    return 0;
}
