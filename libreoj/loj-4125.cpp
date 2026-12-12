#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    scanf("%d",&n);
    vector<int> f(n+1,0);
    for(int i=0;i<n;i++){int a;scanf("%d",&a);f[a]++;}
    vector<int> v;
    for(int i=1;i<=n;i++) if(f[i]) v.push_back(f[i]);
    sort(v.begin(),v.end(),greater<int>());
    long long sum=0;
    for(int k=1;k<=(int)v.size();k++){
        sum+=v[k-1];
        if(2*sum>=n+k){printf("%d\n",k);return 0;}
    }
    printf("%d\n",(int)v.size());
    return 0;
}
// Time: O(n log n), Memory: O(n)
