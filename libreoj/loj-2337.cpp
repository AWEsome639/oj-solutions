#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> jp;
bool recv(int k){
    vector<int> num(n+1,0);
    for(int i=0;i<k-1;i++) num[jp[i]]++;
    int total=0;
    for(int i=1;i<=n;i++){
        total+=num[i];
        if(total>=i) return false;
    }
    return true;
}
int main(){
    scanf("%d",&n);
    jp.resize(n);
    for(int i=0;i<n;i++){
        int c; scanf("%d",&c);
        jp[i]=n-c;
    }
    int lo=1, hi=n+1;
    while(hi>lo+1){
        int mid=(lo+hi)/2;
        if(recv(mid)) lo=mid; else hi=mid;
    }
    printf("%d\n", n-lo);
    return 0;
}
// Time: O(n log n), Memory: O(n)
