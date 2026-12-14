#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    int m=n*(n-1)/2;
    vector<long long> S(m);
    map<long long,int> orig;
    for(int i=0;i<m;i++){ cin>>S[i]; orig[S[i]]++; }
    sort(S.begin(),S.end());
    if(n==1){ cout<<"1\n1\n"; return 0; }
    if(n==2){ cout<<"1\n1 "<<S[0]-1<<"\n"; return 0; }
    long long s0=S[0], s1=S[1];
    set<vector<long long>> sols;
    int lim=min(m, n+2);
    for(int k=2;k<lim;k++){
        if(k>2 && S[k]==S[k-1]) continue;
        long long sk=S[k];
        long long num=s0+s1-sk;
        if(num<=0 || num%2) continue;
        long long x1=num/2;
        long long x2=s0-x1, x3=s1-x1;
        if(!(x1>0 && x2>x1 && x3>x2)) continue;
        map<long long,int> cnt=orig;
        auto dec=[&](long long v)->bool{
            auto it=cnt.find(v);
            if(it==cnt.end()||it->second<=0) return false;
            if(--it->second==0) cnt.erase(it);
            return true;
        };
        if(!dec(x1+x2)||!dec(x1+x3)||!dec(x2+x3)) continue;
        vector<long long> x={x1,x2,x3};
        bool ok=true;
        for(int j=4;j<=n;j++){
            if(cnt.empty()){ok=false;break;}
            long long mn=cnt.begin()->first;
            long long xj=mn-x1;
            if(xj<=x.back()){ok=false;break;}
            for(int i=0;i<(int)x.size();i++){
                if(!dec(x[i]+xj)){ok=false;break;}
            }
            if(!ok) break;
            x.push_back(xj);
        }
        if(!ok || !cnt.empty()) continue;
        vector<long long> y=x;
        sort(y.begin(),y.end());
        for(int i=1;i<(int)y.size();i++) if(y[i]==y[i-1]){ok=false;break;}
        if(ok) sols.insert(y);
    }
    cout<<sols.size()<<"\n";
    for(const auto& v:sols){
        for(int i=0;i<(int)v.size();i++) cout<<v[i]<<(i+1==(int)v.size()?"\n":" ");
    }
    return 0;
}
// Time: O(n^3 log n), Memory: O(n^2)
