#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; }
    sort(a.begin(), a.end());
    for(int i=0;i<n;i++) printf("%d%c", a[i], i+1==n?'\n':' ');
    return 0;
}
