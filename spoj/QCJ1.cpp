#include <bits/stdc++.h>
// Mountain Walking Solution
// Reads terrain, extracts path, compresses runs, outputs as specified

using namespace std;

int main() {
    int N;
    cin >> N;
    cin.ignore(); // skip to next line

    vector<string> terrain;
    string line;
    while ((int)terrain.size() < N && getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        terrain.push_back(line);
    }

    // Find max width
    size_t maxw = 0;
    for (const auto& s : terrain) maxw = max(maxw, s.size());

    // For each column, find the non-space character (the path)
    vector<char> path;
    for (size_t col = 0; col < maxw; ++col) {
        for (int row = 0; row < N; ++row) {
            if (col < terrain[row].size() && terrain[row][col] != ' ') {
                path.push_back(terrain[row][col]);
                break;
            }
        }
    }

    // Output total walk distance
    cout << "Total Walk Distance = " << path.size() << endl;

    // Compress runs and output
    if (!path.empty()) {
        char prev = path[0];
        int cnt = 1;
        for (size_t i = 1; i < path.size(); ++i) {
            if (path[i] == prev) {
                ++cnt;
            } else {
                if (prev == '/') cout << "Up " << cnt << " steps" << endl;
                else if (prev == '\\') cout << "Down " << cnt << " steps" << endl;
                else if (prev == '_') cout << "Walk " << cnt << " steps" << endl;
                prev = path[i];
                cnt = 1;
            }
        }
        // Output last run
        if (prev == '/') cout << "Up " << cnt << " steps" << endl;
        else if (prev == '\\') cout << "Down " << cnt << " steps" << endl;
        else if (prev == '_') cout << "Walk " << cnt << " steps" << endl;
    }

    return 0;
}
