#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<long long> a(n), b(n);
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<n;i++) cin>>b[i];
    priority_queue<pair<long long,int>> pq;
    long long inv=0;
    for(int i=0;i<n;i++){
        inv+=a[i];
        pq.push({b[i], i});
        inv-=b[i];
        while(inv<0){ inv+=pq.top().first; pq.pop(); }
    }
    vector<int> ans;
    while(!pq.empty()){ ans.push_back(pq.top().second+1); pq.pop(); }
    sort(ans.begin(),ans.end());
    cout<<ans.size()<<"\n";
    for(int i=0;i<(int)ans.size();i++) cout<<ans[i]<<(i+1==(int)ans.size()?"\n":" ");
    if(ans.empty()) cout<<"\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
