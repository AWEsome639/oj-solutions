#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    vector<int> a(N);
    for(int i=0;i<N;++i) cin>>a[i];
    int mn=*min_element(a.begin(),a.end()), mx=*max_element(a.begin(),a.end());
    bool ok=false;
    if(mn==mx){
        int v=mn;
        ok = (v==N-1) || (2*v<=N);
    } else if(mx==mn+1){
        int c=mx;              // number of colors
        int cnt1=0,cnt2=0;
        for(int i=0;i<N;++i){ if(a[i]==mn) ++cnt1; else ++cnt2; }
        // cnt1 singleton classes (value c-1), remaining c-cnt1 classes each size >=2 (value c)
        if(cnt1>=1 && c-cnt1>=1 && cnt2 >= 2*(c-cnt1)) ok=true;
    }
    cout << (ok? "Yes\n":"No\n");
    return 0;
}
