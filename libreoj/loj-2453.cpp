#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; cin>>n>>m;
    vector<long long> a(n+1);
    for(int i=1;i<=n;i++) cin>>a[i];
    vector<long long> p(n+1,0);
    vector<int> ans(m);
    for(int q=0;q<m;q++){
        long long k; cin>>k;
        for(int i=1;i<=n;i++) p[i]=p[i-1]+a[i]-k;
        vector<int> st;
        for(int s=0;s<=n;s++){
            if(st.empty() || p[s] < p[st.back()]) st.push_back(s);
        }
        int res=0;
        for(int r=n;r>=0;r--){
            while(!st.empty() && p[st.back()] <= p[r]){
                res=max(res, r-st.back());
                st.pop_back();
            }
        }
        ans[q]=res;
    }
    for(int q=0;q<m;q++) cout<<ans[q]<<(q+1==m?"\n":" ");
    return 0;
}
// Time: O(mn), Memory: O(n)
