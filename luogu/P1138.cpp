#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,k;
    if(scanf("%d %d",&n,&k)!=2)return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(),a.end()), a.end());
    if(k<1 || k>(int)a.size()) printf("NO RESULT\n");
    else printf("%d\n", a[k-1]);
    return 0;
}
