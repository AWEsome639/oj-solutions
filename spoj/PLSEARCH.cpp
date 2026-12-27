#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

vector<Point> read_polyline() {
    int m;
    cin >> m;
    vector<Point> pts(m);
    for (int i = 0; i < m; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }
    return pts;
}

vector<pair<int,int>> get_vectors(const vector<Point>& pts) {
    vector<pair<int,int>> vec;
    for (size_t i = 0; i + 1 < pts.size(); ++i) {
        vec.push_back({pts[i+1].x - pts[i].x, pts[i+1].y - pts[i].y});
    }
    return vec;
}

vector<pair<int,int>> rotate_90(const vector<pair<int,int>>& v) {
    vector<pair<int,int>> r;
    for (auto& p : v) {
        r.push_back({p.second, -p.first}); // (dx,dy) -> (dy,-dx)
    }
    return r;
}

vector<pair<int,int>> reverse_neg(const vector<pair<int,int>>& v) {
    vector<pair<int,int>> r;
    for (int i = (int)v.size() - 1; i >= 0; --i) {
        r.push_back({-v[i].first, -v[i].second});
    }
    return r;
}

bool same_shape(const vector<pair<int,int>>& T, const vector<pair<int,int>>& V) {
    if (T.size() != V.size()) return false;
    vector<pair<int,int>> cur = V;
    for (int rot = 0; rot < 4; ++rot) {
        if (cur == T) return true;
        cur = rotate_90(cur);
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<Point> templ_pts = read_polyline();
        vector<pair<int,int>> T = get_vectors(templ_pts);

        vector<int> ans;
        for (int i = 1; i <= n; ++i) {
            vector<Point> obj_pts = read_polyline();
            vector<pair<int,int>> V = get_vectors(obj_pts);
            if (V.size() != T.size()) continue;

            vector<pair<int,int>> rev = reverse_neg(V);
            if (same_shape(T, V) || same_shape(T, rev)) {
                ans.push_back(i);
            }
        }

        for (int idx : ans) {
            cout << idx << "\n";
        }
        cout << "+++++\n";
    }

    return 0;
}
