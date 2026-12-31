#include <bits/stdc++.h>
using namespace std;

int L;
long long swapsNeeded(const vector<int>& p, const vector<int>& q){
    vector<int> pos(L);
    for(int i=0;i<L;i++) pos[q[i]] = i;
    long long inv = 0;
    for(int i=0;i<L;i++)
        for(int j=i+1;j<L;j++)
            if(pos[p[i]] > pos[p[j]]) inv++;
    return inv;
}

int main(){
    int N;
    if(!(cin>>N>>L)) return 0;
    vector<long long> C(N);
    vector<vector<int>> P(N, vector<int>(L));
    for(int i=0;i<N;i++){
        cin >> C[i];
        for(int j=0;j<L;j++){ cin >> P[i][j]; P[i][j]--; }
    }
    vector<int> id(L);
    for(int i=0;i<L;i++) id[i] = i;
    long long MAXD = (long long)L * (L - 1) / 2;
    const long long NEG = LLONG_MIN / 4;
    vector<long long> dp(N, NEG);
    long long bestAll = NEG; // max dp[j] for j <= i - MAXD - 1
    long long answer = 0;
    for(int i=0;i<N;i++){
        if((long long)i - MAXD - 1 >= 0) bestAll = max(bestAll, dp[i - MAXD - 1]);
        long long cur = NEG;
        if(swapsNeeded(id, P[i]) <= (long long)i + 1) cur = C[i];
        if(bestAll > NEG / 2) cur = max(cur, bestAll + C[i]);
        int lo = (int)max(0LL, (long long)i - MAXD);
        for(int j=lo; j<i; j++){
            if(dp[j] <= NEG / 2) continue;
            if(swapsNeeded(P[j], P[i]) <= (long long)(i - j)) cur = max(cur, dp[j] + C[i]);
        }
        dp[i] = cur;
        if(cur > answer) answer = cur;
    }
    cout << answer << "\n";
    return 0;
}
