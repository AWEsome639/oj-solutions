#include <bits/stdc++.h>
using namespace std;

string build_max(const vector<int>& cnt, int last) {
    vector<int> work = cnt;
    if (work[last] == 0) return "";
    work[last]--;
    int total = 0;
    for (int i = 0; i < 10; ++i) total += i * work[i];
    int need = (total + last) % 3;
    
    auto remove_one = [&](int mod) -> bool {
        for (int d = 0; d < 10; ++d) {
            if (d % 3 == mod && work[d] > 0) {
                work[d]--;
                return true;
            }
        }
        return false;
    };
    
    auto remove_two = [&](int mod) -> bool {
        int cnt_rem = 0;
        for (int d = 0; d < 10; ++d) {
            if (d % 3 == mod) {
                while (work[d] > 0 && cnt_rem < 2) {
                    work[d]--;
                    cnt_rem++;
                }
                if (cnt_rem == 2) return true;
            }
        }
        return false;
    };
    
    if (need == 1) {
        if (!remove_one(1)) {
            if (!remove_two(2)) return "";
        }
    } else if (need == 2) {
        if (!remove_one(2)) {
            if (!remove_two(1)) return "";
        }
    }
    
    string s;
    for (int d = 9; d >= 0; --d) {
        s.append(work[d], char('0' + d));
    }
    s.push_back(char('0' + last));
    
    // strip leading zeros
    size_t pos = s.find_first_not_of('0');
    if (pos == string::npos) return "0";
    return s.substr(pos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        string S;
        cin >> S;
        vector<int> cnt(10, 0);
        for (char c : S) cnt[c - '0']++;
        
        string best = "";
        for (int last : {0, 5}) {
            if (cnt[last] == 0) continue;
            string cand = build_max(cnt, last);
            if (cand.empty()) continue;
            if (best.empty() || cand.size() > best.size() || 
                (cand.size() == best.size() && cand > best)) {
                best = cand;
            }
        }
        if (best.empty()) cout << "impossible\n";
        else cout << best << "\n";
    }
    return 0;
}
