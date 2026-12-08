#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n);
    int mx=0;
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; mx=max(mx,a[i]); }
    vector<int> freq(mx+1,0);
    for(int i=0;i<n;i++) freq[a[i]]++;
    // cnt[d]：a 中能被 d 整除的个数
    vector<int> cnt(mx+1,0);
    for(int d=1;d<=mx;d++){
        int c=0;
        for(int m=d;m<=mx;m+=d) c+=freq[m];
        cnt[d]=c;
    }
    // ex[k] = max{ d : cnt[d] >= k }
    vector<int> ex(n+2, 0);
    for(int d=1;d<=mx;d++) ex[cnt[d]] = max(ex[cnt[d]], d);
    for(int k=n-1;k>=1;k--) ex[k] = max(ex[k], ex[k+1]);
    for(int k=1;k<=n;k++) printf("%d\n", ex[k]);
    return 0;
}
