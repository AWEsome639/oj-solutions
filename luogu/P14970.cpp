// P14970 『GTOI - 2A』睡眠质量
// a_i>=12 极好(Grest)；9..11 优(Great)；5..8 良(Good)；0..4 差(Bad)。
// 输出「出现过的质量里最差的那档」以及该档天数。
#include <cstdio>
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    long long cnt[4]={0,0,0,0};   // 0:极好 1:优 2:良 3:差
    for(int i=0;i<n;i++){
        int a; scanf("%d",&a);
        int lv;
        if(a>=12) lv=0;
        else if(a>=9) lv=1;
        else if(a>=5) lv=2;
        else lv=3;
        cnt[lv]++;
    }
    const char* name[4]={"Grest","Great","Good","Bad"};
    int worst=3;
    while(worst>0 && cnt[worst]==0) worst--;
    printf("%s\n%lld\n", name[worst], cnt[worst]);
    return 0;
}
