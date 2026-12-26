#include <bits/stdc++.h>
using namespace std;

// Directions for rotation: 0, 90, 180, 270 degrees
// No flip allowed

// Polyomino representation: set of (x, y) relative positions
typedef vector<pair<int, int>> Shape;

// Normalize shape: shift to (0,0) top-left
Shape normalize(const Shape& s) {
    int minx = INT_MAX, miny = INT_MAX;
    for (auto& p : s) {
        minx = min(minx, p.first);
        miny = min(miny, p.second);
    }
    Shape res;
    for (auto& p : s) {
        res.emplace_back(p.first - minx, p.second - miny);
    }
    sort(res.begin(), res.end());
    return res;
}

// Rotate shape 90 degrees clockwise
Shape rotate(const Shape& s) {
    Shape res;
    for (auto& p : s) {
        res.emplace_back(p.second, -p.first);
    }
    return normalize(res);
}

// Generate all unique rotations (no flip)
vector<Shape> generate_rotations(const Shape& s) {
    vector<Shape> res;
    Shape cur = normalize(s);
    set<vector<pair<int, int>>> seen;
    for (int i = 0; i < 4; ++i) {
        if (!seen.count(cur)) {
            res.push_back(cur);
            seen.insert(cur);
        }
        cur = rotate(cur);
    }
    return res;
}

// Try to place all polyominoes on the 4x4 grid
bool solve(const vector<vector<string>>& poly) {
    // For each polyomino, get all unique rotations
    vector<vector<Shape>> all_rotations(3);
    vector<int> cell_count(3, 0);
    for (int i = 0; i < 3; ++i) {
        Shape s;
        for (int y = 0; y < 4; ++y) {
            for (int x = 0; x < 4; ++x) {
                if (poly[i][y][x] == '#') {
                    s.emplace_back(x, y);
                    cell_count[i]++;
                }
            }
        }
        all_rotations[i] = generate_rotations(s);
    }
    // Early check: total cells must be 16
    if (cell_count[0] + cell_count[1] + cell_count[2] != 16) return false;

    // For each polyomino, for each rotation, for each possible position
    // Try all combinations (brute-force, but feasible since 4x4 grid)
    // For each, try to place all three, check if they cover the grid exactly

    // For each rotation and position, precompute all possible placements
    vector<vector<vector<vector<pair<int, int>>>>> placements(3);
    for (int i = 0; i < 3; ++i) {
        for (auto& shape : all_rotations[i]) {
            // Find bounding box
            int maxx = 0, maxy = 0;
            for (auto& p : shape) {
                maxx = max(maxx, p.first);
                maxy = max(maxy, p.second);
            }
            vector<vector<pair<int, int>>> this_rot;
            for (int oy = 0; oy + maxy < 4; ++oy) {
                for (int ox = 0; ox + maxx < 4; ++ox) {
                    vector<pair<int, int>> pos;
                    for (auto& p : shape) {
                        pos.emplace_back(ox + p.first, oy + p.second);
                    }
                    this_rot.push_back(pos);
                }
            }
            placements[i].push_back(this_rot);
        }
    }

    // Try all combinations
    // For each: poly0: [rot0][pos0], poly1: [rot1][pos1], poly2: [rot2][pos2]
    for (int r0 = 0; r0 < (int)placements[0].size(); ++r0) {
        for (int p0 = 0; p0 < (int)placements[0][r0].size(); ++p0) {
            // Mark grid for poly0
            vector<vector<int>> grid(4, vector<int>(4, -1));
            bool ok0 = true;
            for (auto& cell : placements[0][r0][p0]) {
                int x = cell.first, y = cell.second;
                if (grid[y][x] != -1) { ok0 = false; break; }
                grid[y][x] = 0;
            }
            if (!ok0) continue;
            for (int r1 = 0; r1 < (int)placements[1].size(); ++r1) {
                for (int p1 = 0; p1 < (int)placements[1][r1].size(); ++p1) {
                    // Mark grid for poly1
                    bool ok1 = true;
                    vector<vector<int>> grid1 = grid;
                    for (auto& cell : placements[1][r1][p1]) {
                        int x = cell.first, y = cell.second;
                        if (grid1[y][x] != -1) { ok1 = false; break; }
                        grid1[y][x] = 1;
                    }
                    if (!ok1) continue;
                    for (int r2 = 0; r2 < (int)placements[2].size(); ++r2) {
                        for (int p2 = 0; p2 < (int)placements[2][r2].size(); ++p2) {
                            // Mark grid for poly2
                            bool ok2 = true;
                            vector<vector<int>> grid2 = grid1;
                            for (auto& cell : placements[2][r2][p2]) {
                                int x = cell.first, y = cell.second;
                                if (grid2[y][x] != -1) { ok2 = false; break; }
                                grid2[y][x] = 2;
                            }
                            if (!ok2) continue;
                            // Check if all cells are covered
                            bool full = true;
                            for (int y = 0; y < 4; ++y) {
                                for (int x = 0; x < 4; ++x) {
                                    if (grid2[y][x] == -1) full = false;
                                }
                            }
                            if (full) return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    // Read input
    vector<vector<string>> poly(3, vector<string>(4));
    for (int i = 0; i < 12; ++i) {
        string s;
        cin >> s;
        poly[i / 4][i % 4] = s;
    }
    if (solve(poly)) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}
