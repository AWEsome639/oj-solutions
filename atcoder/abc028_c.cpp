#include <cstdio>
#include <algorithm>
#include <functional>
using namespace std;
int main(){
    int a[5]; for(int i=0;i<5;i++) scanf("%d",&a[i]);
    int s[10], k=0;
    for(int i=0;i<5;i++) for(int j=i+1;j<5;j++) for(int l=j+1;l<5;l++) s[k++]=a[i]+a[j]+a[l];
    sort(s,s+k,greater<int>());
    printf("%d\n", s[2]);
    return 0;
}
