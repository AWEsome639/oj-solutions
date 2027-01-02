#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> H(N);
    for(auto &v:H) scanf("%lld",&v);
    vector<pair<long long,long long>> st;
    long long s=0;
    string out; out.reserve((size_t)N*18);
    for(int i=0;i<N;i++){
        long long h=H[i], c=1;
        while(!st.empty() && st.back().first<h){
            long long hh=st.back().first, cc=st.back().second; st.pop_back();
            s-=hh*cc; c+=cc;
        }
        st.push_back({h,c}); s+=h*c;
        out += to_string(s+1);
        out += (i+1==N?'\n':' ');
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
