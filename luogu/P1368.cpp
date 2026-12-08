#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(2*n);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; a[i+n]=a[i]; }
    // 最小表示法
    int i=0,j=1,k=0;
    while(i<n && j<n && k<n){
        int x=a[i+k], y=a[j+k];
        if(x==y){ k++; continue; }
        if(x>y){ i=i+k+1; if(i==j) i++; }
        else   { j=j+k+1; if(i==j) j++; }
        k=0;
    }
    int st = i<j? i : j;
    for(int t=0;t<n;t++) printf("%d%c", a[st+t], t==n-1?'\n':' ');
    return 0;
}
