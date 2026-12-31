#include <bits/stdc++.h>
using namespace std;
int ch[300005][26]; int cnt[300005]; int sz=1;
int main(){
    int n; scanf("%d",&n);
    long long ans=0;
    for(int i=0;i<n;i++){
        char s[300005]; scanf("%s",s);
        int cur=0;
        for(int k=0;s[k];k++){
            if(ch[cur][s[k]-'a']==0){ ch[cur][s[k]-'a']=sz++; }
            cur=ch[cur][s[k]-'a'];
            ans+=cnt[cur]; cnt[cur]++;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
