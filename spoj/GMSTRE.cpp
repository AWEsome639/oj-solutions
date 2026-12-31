#include <cstdio>
struct Lv { int h, e, a, id; };
int main(){
    int n;
    if (scanf("%d", &n) != 1) return 0;
    Lv v[105];
    for (int i = 0; i < n; i++){
        scanf("%d %d %d", &v[i].h, &v[i].e, &v[i].a);
        v[i].id = i + 1;
    }
    // easier: more health, then fewer enemies, then more ammo
    int best = 0, worst = 0;
    for (int i = 1; i < n; i++){
        // is v[i] easier than v[best]?
        if (v[i].h != v[best].h){ if (v[i].h > v[best].h) best = i; }
        else if (v[i].e != v[best].e){ if (v[i].e < v[best].e) best = i; }
        else if (v[i].a > v[best].a) best = i;

        if (v[i].h != v[worst].h){ if (v[i].h < v[worst].h) worst = i; }
        else if (v[i].e != v[worst].e){ if (v[i].e > v[worst].e) worst = i; }
        else if (v[i].a < v[worst].a) worst = i;
    }
    if (n == 1) printf("Easiest and Hardest is level %d\n", v[0].id);
    else {
        printf("Easiest is level %d\n", v[best].id);
        printf("Hardest is level %d\n", v[worst].id);
    }
    return 0;
}
