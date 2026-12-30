#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
char s[4005];
int d1[4005],d2[4005];
int main(){
    int t; if(scanf("%d",&t)!=1) return 0;
    while(t--){
        scanf("%s",s);
        int n=(int)strlen(s);
        int l=0,r=-1;
        for(int i=0;i<n;i++){
            int k=(i>r)?1:min(d1[l+r-i],r-i+1);
            while(i-k>=0 && i+k<n && s[i-k]==s[i+k]) k++;
            d1[i]=k;
            if(i+k-1>r){ l=i-k+1; r=i+k-1; }
        }
        l=0; r=-1;
        for(int i=0;i<n;i++){
            int k=(i>r)?0:min(d2[l+r-i+1],r-i+1);
            while(i-k-1>=0 && i+k<n && s[i-k-1]==s[i+k]) k++;
            d2[i]=k;
            if(i+k-1>r){ l=i-k; r=i+k-1; }
        }
        int best=1;
        for(int i=0;i<n;i++) best=max(best,2*d1[i]-1);
        for(int i=0;i<n;i++) best=max(best,2*d2[i]);
        long long cnt=0;
        for(int i=0;i<n;i++) if(2*d1[i]-1==best) cnt++;
        for(int i=0;i<n;i++) if(2*d2[i]==best && best>0) cnt++;
        printf("%d %lld\n",best,cnt);
    }
    return 0;
}
