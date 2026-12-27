#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    vector<int> qs;
    int n;
    while(cin>>n) qs.push_back(n);
    if(qs.empty()) return 0;
    int mx=*max_element(qs.begin(), qs.end());
    const ll MOD=1000000007LL;
    vector<ll> f(mx+1,0);
    f[1]=1;
    for(int i=2;i<=mx;i++){
        int x=i-1; ll s=0;
        for(int d=1;(ll)d*d<=x;d++){
            if(x%d==0){
                s += f[d];
                if(d!=x/d) s += f[x/d];
                s %= MOD;
            }
        }
        f[i]=s;
    }
    string out;
    out.reserve(qs.size()*18);
    for(size_t i=0;i<qs.size();i++){
        out += "Case " + to_string(i+1) + ": " + to_string(f[qs[i]]) + "\n";
    }
    cout << out;
    return 0;
}
