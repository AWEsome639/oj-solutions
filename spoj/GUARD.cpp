#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

namespace {

constexpr double EPS = 1e-9;

struct Point {
    double x, y;
    int value;
};

struct Corridor {
    vector<int> points;
    vector<double> coord;
    vector<int> items;       // Global point indices of valuable items.
    double length = 0.0;
};

class Instance {
public:
    Instance(int p, int c, int guards, vector<Point> points,
             vector<Corridor> corridors)
        : p_(p), c_(c), guards_(guards), points_(move(points)),
          corridors_(move(corridors)), vid_(p, -1) {
        for (int i = 0; i < p_; ++i) {
            if (points_[i].value > 0) {
                vid_[i] = static_cast<int>(valuables_.size());
                valuables_.push_back(i);
            }
        }

        m_ = static_cast<int>(valuables_.size());
        full_ = (1 << m_) - 1;
        visible_at_label_.assign(p_, 0);
        label_distance_.assign(p_, vector<double>(m_, 0.0));

        max_value_ = 0;
        max_length_ = 0.0;
        for (int i : valuables_) {
            max_value_ = max(max_value_, points_[i].value);
        }

        for (int k = 0; k < c_; ++k) {
            Corridor &corridor = corridors_[k];
            const Point &first = points_[corridor.points.front()];
            corridor.coord.resize(corridor.points.size());
            for (int j = 0; j < static_cast<int>(corridor.points.size()); ++j) {
                int point = corridor.points[j];
                const Point &q = points_[point];
                corridor.coord[j] = hypot(q.x - first.x, q.y - first.y);
                if (points_[point].value > 0) {
                    corridor.items.push_back(point);
                }
            }
            corridor.length = corridor.coord.back();
            max_length_ = max(max_length_, corridor.length);

            // A guard at a labeled point sees every corridor containing it.
            for (int label : corridor.points) {
                for (int item : corridor.items) {
                    visible_at_label_[label] |= 1 << vid_[item];
                }
            }
        }

        for (int label = 0; label < p_; ++label) {
            for (int j = 0; j < m_; ++j) {
                int item = valuables_[j];
                label_distance_[label][j] =
                    hypot(points_[label].x - points_[item].x,
                          points_[label].y - points_[item].y);
            }
        }
    }

    string solve() {
        if (m_ == 0) return "0.00";

        if (feasible(0.0)) return "0.00";

        // If an item is visible at all, its distance to a guard on the same
        // corridor is at most that corridor's length. Thus this is a safe
        // upper bound for every feasible instance, and an exact visibility-
        // only test for otherwise impossible instances.
        const double upper = max_value_ * max_length_;
        if (!feasible(upper)) return "too few guards";

        double low = 0.0, high = upper;
        for (int iteration = 0; iteration < 70; ++iteration) {
            double middle = (low + high) * 0.5;
            if (middle == low || middle == high) break;
            if (feasible(middle)) {
                high = middle;
            } else {
                low = middle;
            }
        }

        return format(high);
    }

private:
    int p_, c_, guards_, m_, full_;
    int max_value_ = 0;
    double max_length_ = 0.0;
    vector<Point> points_;
    vector<Corridor> corridors_;
    vector<int> vid_;
    vector<int> valuables_;
    vector<int> visible_at_label_;
    vector<vector<double>> label_distance_;

    static string format(double value) {
        // Avoid ever printing a negative signed zero after future changes.
        if (value < 0.0005) value = 0.0;
        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), "%.2f", value);
        return buffer;
    }

    bool feasible(double risk) {
        vector<double> distance_limit(m_);
        for (int j = 0; j < m_; ++j) {
            distance_limit[j] = risk / points_[valuables_[j]].value;
        }

        vector<int> masks;
        masks.reserve(p_ + c_ * 2 * m_);

        // Guards at labeled points, including all corridor intersections.
        for (int label = 0; label < p_; ++label) {
            int mask = 0;
            for (int j = 0; j < m_; ++j) {
                if ((visible_at_label_[label] & (1 << j)) &&
                    label_distance_[label][j] <= distance_limit[j] + EPS) {
                    mask |= 1 << j;
                }
            }
            if (mask) masks.push_back(mask);
        }

        // For a guard in the interior of one corridor, coverage changes only
        // at an endpoint of an item's permissible placement interval.
        for (const Corridor &corridor : corridors_) {
            if (corridor.items.empty()) continue;
            vector<double> candidates;
            candidates.reserve(2 * corridor.items.size());
            for (int item : corridor.items) {
                int j = vid_[item];
                // Find this item's scalar coordinate. Corridors have at most
                // eleven points, so this tiny linear scan is fastest here.
                double coordinate = 0.0;
                for (int q = 0; q < static_cast<int>(corridor.points.size()); ++q) {
                    if (corridor.points[q] == item) {
                        coordinate = corridor.coord[q];
                        break;
                    }
                }
                double low = coordinate - distance_limit[j];
                double high = coordinate + distance_limit[j];
                if (high < 0.0 || low > corridor.length) continue;
                candidates.push_back(max(0.0, low));
                candidates.push_back(min(corridor.length, high));
            }

            for (double position : candidates) {
                int mask = 0;
                for (int item : corridor.items) {
                    int j = vid_[item];
                    double coordinate = 0.0;
                    for (int q = 0; q < static_cast<int>(corridor.points.size()); ++q) {
                        if (corridor.points[q] == item) {
                            coordinate = corridor.coord[q];
                            break;
                        }
                    }
                    if (fabs(coordinate - position) <= distance_limit[j] + EPS) {
                        mask |= 1 << j;
                    }
                }
                if (mask) masks.push_back(mask);
            }
        }

        sort(masks.begin(), masks.end());
        masks.erase(unique(masks.begin(), masks.end()), masks.end());

        // A subset mask is never preferable to its superset: guards have no
        // other constraints once their coverage masks have been computed.
        sort(masks.begin(), masks.end(), [](int a, int b) {
            int ca = __builtin_popcount(static_cast<unsigned>(a));
            int cb = __builtin_popcount(static_cast<unsigned>(b));
            if (ca != cb) return ca > cb;
            return a < b;
        });
        vector<int> kept;
        for (int mask : masks) {
            bool dominated = false;
            for (int superset : kept) {
                if ((mask & ~superset) == 0) {
                    dominated = true;
                    break;
                }
            }
            if (!dominated) kept.push_back(mask);
        }
        masks.swap(kept);

        vector<vector<int>> containing(m_);
        for (int index = 0; index < static_cast<int>(masks.size()); ++index) {
            for (int j = 0; j < m_; ++j) {
                if (masks[index] & (1 << j)) containing[j].push_back(index);
            }
        }

        vector<int> popcount(1 << m_);
        for (int state = 1; state <= full_; ++state) {
            popcount[state] = popcount[state >> 1] + (state & 1);
        }
        // 0 = unknown, 1 = failure, 2 = success.
        vector<unsigned char> memo((full_ + 1) * (guards_ + 1), 0);

        function<bool(int, int)> dfs = [&](int covered, int used) -> bool {
            if (covered == full_) return true;
            if (used == guards_) return false;
            unsigned char &cached = memo[covered * (guards_ + 1) + used];
            if (cached) return cached == 2;

            int remaining = full_ ^ covered;
            int largest_addition = 0;
            for (int mask : masks) {
                largest_addition = max(largest_addition,
                                       popcount[mask & remaining]);
            }
            if (largest_addition == 0 ||
                (popcount[remaining] + largest_addition - 1) /
                        largest_addition > guards_ - used) {
                cached = 1;
                return false;
            }

            // Branch on the currently hardest uncovered item. Any solution
            // can be reordered so that a guard covering this item comes next.
            int chosen = -1;
            int fewest = numeric_limits<int>::max();
            for (int j = 0; j < m_; ++j) {
                if ((remaining & (1 << j)) &&
                    static_cast<int>(containing[j].size()) < fewest) {
                    chosen = j;
                    fewest = static_cast<int>(containing[j].size());
                }
            }

            for (int index : containing[chosen]) {
                if (dfs(covered | masks[index], used + 1)) {
                    cached = 2;
                    return true;
                }
            }
            cached = 1;
            return false;
        };

        return dfs(0, 0);
    }
};

} // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int p;
    while (cin >> p) {
        if (p == 0) break;
        int c, guards;
        cin >> c >> guards;

        vector<Point> points(p);
        for (int i = 0; i < p; ++i) {
            string label;
            int x, y, value;
            cin >> label >> x >> y >> value;
            int index = label[0] - 'A';
            points[index] = {static_cast<double>(x), static_cast<double>(y), value};
        }

        vector<Corridor> corridors(c);
        for (int k = 0; k < c; ++k) {
            string description;
            cin >> description;
            for (char label : description) {
                corridors[k].points.push_back(label - 'A');
            }
        }

        Instance instance(p, c, guards, move(points), move(corridors));
        cout << instance.solve() << '\n';
    }
    return 0;
}
