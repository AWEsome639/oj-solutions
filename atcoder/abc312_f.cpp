#include <bits/stdc++.h>
using namespace std;
static vector<long long> makePrefix(vector<long long> v,int lim){
    sort(v.begin(),v.end(),greater<long long>());
    if((int)v.size()>lim) v.resize(lim);
    vector<long long> p(v.size()+1,0);
    for(size_t i=0;i<v.size();i++) p[i+1]=p[i]+v[i];
    return p;
}
int main(){
    int n,M; scanf("%d %d",&n,&M);
    vector<long long> t0,t1,t2;
    for(int i=0;i<n;i++){
        int t; long long x; scanf("%d %lld",&t,&x);
        if(t==0) t0.push_back(x);
        else if(t==1) t1.push_back(x);
        else t2.push_back(x);
    }
    vector<long long> p0=makePrefix(t0,M);
    vector<long long> p1=makePrefix(t1,M);
    vector<long long> cap=makePrefix(t2,min(M,(int)t2.size()));  /* cap[k] = total capacity of top k openers */
    int K=(int)cap.size()-1;   /* can take at most K openers */
    long long ans=0;
    int k=0;
    for(int t=0;t<=(int)p1.size()-1 && t<=M;t++){
        if(k>t) k=t;
        while(k<=K && k+t<=M && cap[k]<t) k++;
        if(k>K || cap[k]<t) continue;
        if(t+k>M) continue;
        int room=M-t-k;
        int take0=min(room,(int)p0.size()-1);
        long long val=p1[t]+p0[take0];
        if(val>ans) ans=val;
    }
    printf("%lld\n",ans);
    return 0;
}
