#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<pair<int,int>> ev;
    for(int i=0;i<N;i++){
        int team; char ts[10];
        scanf("%d %s",&team,ts);
        int mm,ss;
        sscanf(ts,"%d:%d",&mm,&ss);
        ev.push_back({mm*60+ss, team});
    }
    sort(ev.begin(), ev.end());
    int s1=0,s2=0,prev=0;
    long long lead1=0, lead2=0;
    for(auto &e: ev){
        int t=e.first, team=e.second;
        if(s1>s2) lead1 += t-prev;
        else if(s2>s1) lead2 += t-prev;
        if(team==1) s1++; else s2++;
        prev=t;
    }
    int endT=48*60;
    if(s1>s2) lead1 += endT-prev;
    else if(s2>s1) lead2 += endT-prev;
    printf("%02lld:%02lld\n", lead1/60, lead1%60);
    printf("%02lld:%02lld\n", lead2/60, lead2%60);
    return 0;
}
