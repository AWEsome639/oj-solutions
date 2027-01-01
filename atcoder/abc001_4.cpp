#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<pair<int,int>> iv;
    for(int i=0;i<N;i++){
        int S,E; if(scanf("%d-%d",&S,&E)!=2) return 0;
        int sh=S/100, sm=S%100, eh=E/100, em=E%100;
        int st=sh*60+sm, en=eh*60+em;
        st = st/5*5;
        en = (en+4)/5*5;
        iv.push_back({st,en});
    }
    sort(iv.begin(), iv.end());
    vector<pair<int,int>> res;
    for(auto &p: iv){
        if(!res.empty() && p.first<=res.back().second) res.back().second=max(res.back().second,p.second);
        else res.push_back(p);
    }
    for(auto &p: res) printf("%02d%02d-%02d%02d\n", p.first/60, p.first%60, p.second/60, p.second%60);
    return 0;
}
