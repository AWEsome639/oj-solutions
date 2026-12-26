#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;
static ll sumSub(const vector<ll>& a, bool isMax){
    vector<pll> st;
    st.reserve(a.size());
    ll cur=0,total=0;
    for(ll x: a){
        ll cnt=1;
        while(!st.empty() && (isMax ? st.back().first<=x : st.back().first>=x)){
            cur -= st.back().first*st.back().second;
            cnt += st.back().second;
            st.pop_back();
        }
        st.push_back({x,cnt});
        cur += x*cnt;
        total += cur;
    }
    return total;
}
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<ll> a(N);
    for(int i=0;i<N;i++) scanf("%lld",&a[i]);
    ll mx=sumSub(a,true), mn=sumSub(a,false);
    printf("%lld\n", mx-mn);
    return 0;
}
