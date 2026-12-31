#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n;
vector<int> h;
int main(){
    if(scanf("%d",&n)!=1) return 0;
    h.assign(n,0);
    for(int i=0;i<n;i++) scanf("%d",&h[i]);
    vector<int> L(n), R(n), st;
    st.reserve(n);
    for(int i=0;i<n;i++){
        while(!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        L[i] = st.empty()? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for(int i=n-1;i>=0;i--){
        while(!st.empty() && h[st.back()] < h[i]) st.pop_back();
        R[i] = st.empty()? n : st.back();
        st.push_back(i);
    }
    vector<ll> d1(n+2,0), d2(n+3,0), V(n+1,0);
    for(int i=0;i<n;i++){
        ll p = i - L[i];
        ll q = R[i] - i;
        ll v = h[i];
        ll A = min(p,q), B = max(p,q);
        ll S = p + q - 2;
        auto seg = [&](ll l, ll r, ll slope, ll fl){
            if(l > r) return;
            if(l > S) return;
            if(r > S) r = S;
            d1[l] += v*fl;
            if(l+1 <= r){ d2[l+1] += v*slope; d2[r+1] -= v*slope; }
            d1[r+1] -= v*(fl + slope*(r-l));
        };
        seg(0, A-1, 1, 1);
        seg(A, B-1, 0, A);
        seg(B, S, -1, p+q-1-B);
    }
    ll slope = 0, cur = 0;
    for(int s=0;s<n;s++){
        slope += d2[s];
        cur += d1[s] + slope;
        V[s] = cur;
    }
    for(int s=0;s<n;s++) printf("%lld\n", V[s]);
    return 0;
}
