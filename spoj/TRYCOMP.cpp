#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if(!(cin>>n)) return 0;
    vector<string> w(n);
    for(int i=0;i<n;i++) cin>>w[i];
    sort(w.begin(), w.end());
    vector<string> uniq;
    vector<int> freq;
    uniq.reserve(n); freq.reserve(n);
    for(int i=0;i<n;){
        int j=i+1;
        while(j<n && w[j]==w[i]) j++;
        uniq.push_back(w[i]);
        freq.push_back(j-i);
        i=j;
    }
    int m=(int)uniq.size();
    // iterative segtree storing best index (max freq, tie smaller index)
    int sz=1; while(sz<m) sz<<=1;
    vector<int> seg(2*sz, -1);
    auto better=[&](int a,int b)->int{
        if(a<0) return b;
        if(b<0) return a;
        if(freq[a]!=freq[b]) return freq[a]>freq[b]?a:b;
        return a<b?a:b;
    };
    for(int i=0;i<m;i++) seg[sz+i]=i;
    for(int i=sz-1;i>=1;i--) seg[i]=better(seg[2*i],seg[2*i+1]);
    int q; cin>>q;
    string out;
    while(q--){
        string s; cin>>s;
        int lo=(int)(lower_bound(uniq.begin(), uniq.end(), s) - uniq.begin());
        string ub=s; ub.push_back('{');
        int hi=(int)(lower_bound(uniq.begin(), uniq.end(), ub) - uniq.begin());
        if(lo>=hi){ out += "-1\n"; continue; }
        // query [lo,hi)
        int l=lo+sz, r=hi+sz;
        int best=-1;
        while(l<r){
            if(l&1) best=better(best, seg[l++]);
            if(r&1) best=better(best, seg[--r]);
            l>>=1; r>>=1;
        }
        out += uniq[best]; out += ' '; out += to_string(freq[best]); out += '\n';
    }
    cout<<out;
    return 0;
}
