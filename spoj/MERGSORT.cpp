#include <bits/stdc++.h>
using namespace std;
static long long a[200005], tmp[200005];
static void ms(int l,int r){if(r-l<=1)return;int m=(l+r)/2;ms(l,m);ms(m,r);int i=l,j=m,k=l;while(i<m&&j<r){if(a[i]<=a[j])tmp[k++]=a[i++];else tmp[k++]=a[j++];}while(i<m)tmp[k++]=a[i++];while(j<r)tmp[k++]=a[j++];for(int t=l;t<r;t++)a[t]=tmp[t];}
int main(){int n=0;long long x;while(scanf("%lld",&x)==1)a[n++]=x;ms(0,n);string out;out.reserve((size_t)n*12);char buf[24];for(int i=0;i<n;i++){int l=sprintf(buf,"%lld",a[i]);if(i)out+=' ';out.append(buf,l);}out+='\n';fwrite(out.data(),1,out.size(),stdout);return 0;}
