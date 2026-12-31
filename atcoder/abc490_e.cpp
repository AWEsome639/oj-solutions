#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,K; ll A[200005];
int main(){
    scanf("%d %d",&N,&K);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    deque<pair<int,ll>> dq;
    long long cnt=0;
    __int128 ans=0;
    for(int i=1;i<=N;i++){
        while(!dq.empty()&&dq.front().first<i){ cnt-=dq.front().second; dq.pop_front(); }
        if(cnt>A[i]){
            long long need=cnt-A[i];
            while(need>0){
                if(dq.empty()) break;
                if(dq.front().second<=need){ need-=dq.front().second; cnt-=dq.front().second; dq.pop_front(); }
                else { dq.front().second-=need; cnt-=need; need=0; }
            }
        } else if(cnt<A[i]){
            long long add=A[i]-cnt; ans+=add; cnt+=add;
            int e=i+K-1;
            if(!dq.empty()&&dq.back().first==e) dq.back().second+=add;
            else dq.push_back({e,add});
        }
    }
    string s; if(ans==0) s="0"; else { while(ans>0){ s+=char('0'+(int)(ans%10)); ans/=10;} reverse(s.begin(),s.end()); }
    printf("%s\n",s.c_str());
    return 0;
}
