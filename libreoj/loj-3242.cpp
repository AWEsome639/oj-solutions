#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; cin>>n>>m;
    int i=n-1, lst=m, j=m;
    while(i>=0){
        while((i&j)!=i) ++j;
        for(int k=j; k>=lst; --k){
            cout<<i<<" "<<k<<"\n";
            --i;
        }
        lst=j+1; ++j;
    }
    return 0;
}
// Time: O(N+M), Memory: O(1)
