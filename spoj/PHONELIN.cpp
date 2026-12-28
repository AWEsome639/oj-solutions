#include <bits/stdc++.h>
using namespace std;

struct Tower {
    int loc, cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    while (true) {
        int D, C, T;
        cin >> D >> C >> T;
        if (D == -1 && C == -1 && T == -1) break;
        
        vector<int> city(C);
        for (int i = 0; i < C; ++i) cin >> city[i];
        
        vector<Tower> towers(T);
        for (int i = 0; i < T; ++i) {
            cin >> towers[i].loc >> towers[i].cost;
        }
        sort(towers.begin(), towers.end(), [](const Tower& a, const Tower& b) {
            return a.loc < b.loc;
        });
        
        // For each city, find start tower index (nearest left within D)
        vector<int> startIdx(C, -1);
        for (int c = 0; c < C; ++c) {
            int x = city[c];
            // binary search for last tower with loc < x
            int lo = 0, hi = T - 1, ans = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (towers[mid].loc < x) {
                    ans = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
            if (ans != -1 && x - towers[ans].loc <= D) {
                startIdx[c] = ans;
            }
        }
        
        // Split into 4 residue classes
        vector<int> classTowers[4]; // each class: tower indices in DESCENDING order (right to left)
        for (int r = 0; r < 4; ++r) {
            int mx = -1;
            for (int i = T - 1; i >= 0; --i) if (i % 4 == r) { mx = i; break; }
            for (int i = mx; i >= 0; i -= 4) classTowers[r].push_back(i);
        }
        
        // For each class, build city contributions
        // For each class, we have list of tower indices (in order)
        // For each city, if startIdx belongs to this class, compute start position in class list
        // and for each position j >= start, if distance <= D, add profit D - (cityX - loc[j])
        
        long long totalProfit = 0;
        
        for (int r = 0; r < 4; ++r) {
            int L = (int)classTowers[r].size();
            if (L == 0) continue;
            
            // For each city that starts in this class, store start pos and cityX
            vector<pair<int,int>> cityInfo; // (startPos, cityX)
            for (int c = 0; c < C; ++c) {
                int idx = startIdx[c];
                if (idx == -1) continue;
                if (idx % 4 != r) continue;
                int ascPos = (idx - r) / 4;
                int pos = L - 1 - ascPos;
                cityInfo.push_back({pos, city[c]});
            }
            
            // DP: dp[j+1][lastFail] = max profit after processing first j+1 towers (0..j)
            // lastFail = -1..j-1, we store offset +1 => 0..j
            // Use vector of vectors, size L+1, each row size L+1 (lastFail+1)
            vector<vector<long long>> dp(L+1, vector<long long>(L+1, LLONG_MIN));
            dp[0][0] = 0; // lastFail = -1 represented as 0
            
            for (int j = 0; j < L; ++j) {
                int towerIdx = classTowers[r][j];
                int towerLoc = towers[towerIdx].loc;
                int towerCost = towers[towerIdx].cost;
                
                for (int lf = 0; lf <= j; ++lf) { // lf = lastFail+1, so lastFail = lf-1
                    if (dp[j][lf] == LLONG_MIN) continue;
                    long long cur = dp[j][lf];
                    
                    // Option 1: not accept tower j
                    // new lastFail = j, so new lf = j+1
                    dp[j+1][j+1] = max(dp[j+1][j+1], cur);
                    
                    // Option 2: accept tower j
                    // new lastFail unchanged (lf)
                    // gain from cities with start s > lastFail, s <= j, and distance <= D
                    long long gain = 0;
                    int lastFail = lf - 1;
                    for (auto &ci : cityInfo) {
                        int s = ci.first;
                        int cityX = ci.second;
                        if (s > lastFail && s <= j) {
                            // check distance: cityX - towerLoc <= D (since towerLoc increasing, if s..j all within D? Actually need check for this tower j)
                            if (cityX - towerLoc <= D && cityX - towerLoc >= 0) {
                                gain += (D - (cityX - towerLoc));
                            }
                        }
                    }
                    long long newVal = cur + gain - towerCost;
                    dp[j+1][lf] = max(dp[j+1][lf], newVal);
                }
            }
            
            // Answer for this class: max over dp[L][lf] for lf=0..L
            long long best = 0; // can choose none
            for (int lf = 0; lf <= L; ++lf) {
                if (dp[L][lf] != LLONG_MIN) best = max(best, dp[L][lf]);
            }
            totalProfit += best;
        }
        
        cout << totalProfit << "\n";
    }
    
    return 0;
}
