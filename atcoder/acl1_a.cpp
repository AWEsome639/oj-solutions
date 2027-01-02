#include <bits/stdc++.h>
using namespace std;

int main(){
    int N;
    if(scanf("%d", &N)!=1) return 0;
    vector<int> ord(N), y(N);
    vector<pair<int,int>> pt(N);
    for(int i = 0; i < N; i++) scanf("%d %d", &pt[i].first, &pt[i].second);
    vector<int> idx(N);
    for(int i = 0; i < N; i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b){ return pt[a].first < pt[b].first; });
    vector<int> seq(N);
    for(int i = 0; i < N; i++) seq[i] = pt[idx[i]].second;
    vector<int> prefMin(N), sufMax(N);
    prefMin[0] = seq[0];
    for(int i = 1; i < N; i++) prefMin[i] = min(prefMin[i - 1], seq[i]);
    sufMax[N - 1] = seq[N - 1];
    for(int i = N - 2; i >= 0; i--) sufMax[i] = max(sufMax[i + 1], seq[i]);
    vector<int> ans(N);
    int start = 0;
    for(int i = 0; i + 1 < N; i++){
        if(prefMin[i] > sufMax[i + 1]){
            for(int k = start; k <= i; k++) ans[idx[k]] = i - start + 1;
            start = i + 1;
        }
    }
    for(int k = start; k <= N - 1; k++) ans[idx[k]] = N - start;
    for(int i = 0; i < N; i++) printf("%d\n", ans[i]);
    return 0;
}
