#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const char* nm[5]={"Asad","Foyj","Juwel","Mijan","Tanmay"};
int main(){
    ll N;
    while(scanf("%lld",&N)==1){
        if(N<=0) continue;
        // blocks: person id + block size (pending chances), contiguous per person
        vector<pair<int,ll> > b;
        for(int i=0;i<5;i++) b.push_back(make_pair(i,1LL));
        ll rem=N;
        int ans=-1;
        while(true){
            int pid=b[0].first; ll s=b[0].second;
            b.erase(b.begin());
            if(rem<=s){ ans=pid; break; }
            rem-=s;
            ll add=2*s;
            if(!b.empty() && b.back().first==pid) b.back().second+=add;
            else b.push_back(make_pair(pid,add));
        }
        printf("%s\n", nm[ans]);
    }
    return 0;
}
