#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    map<long long,long long> rowSum, colSum;
    vector<long long> R(n),C(n),X(n);
    for(int i=0;i<n;i++){
        long long r,c,x; scanf("%lld %lld %lld",&r,&c,&x);
        R[i]=r;C[i]=c;X[i]=x;
        rowSum[r]+=x; colSum[c]+=x;
    }
    vector<pair<long long,long long>> rows(rowSum.begin(),rowSum.end()), cols(colSum.begin(),colSum.end());
    sort(rows.begin(),rows.end(),[](const pair<long long,long long>&a,const pair<long long,long long>&b){ return a.second>b.second; });
    sort(cols.begin(),cols.end(),[](const pair<long long,long long>&a,const pair<long long,long long>&b){ return a.second>b.second; });
    set<pair<long long,long long>> occ;
    for(int i=0;i<n;i++) occ.insert({R[i],C[i]});
    long long ans=0;
    // occupied pairs
    for(int i=0;i<n;i++){
        long long v=rowSum[R[i]]+colSum[C[i]]-X[i];
        if(v>ans) ans=v;
    }
    // empty pairs: for each row scan cols desc, break after first empty (that's best for this row)
    for(size_t i=0;i<rows.size();i++){
        long long r=rows[i].first, rs=rows[i].second;
        for(size_t j=0;j<cols.size();j++){
            long long c=cols[j].first, cs=cols[j].second;
            if(rs+cs<=ans) break;
            if(!occ.count({r,c})){ if(rs+cs>ans) ans=rs+cs; break; }
        }
    }
    printf("%lld\n",ans);
    return 0;
}
