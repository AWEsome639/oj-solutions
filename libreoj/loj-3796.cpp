#include <bits/stdc++.h>
using namespace std;

struct Ant {
    int id, level;
    long long hp, birthHp;
    int x, y, px, py, age;
    bool carrying, stuck;
};

int n, m, s, d, r, t;
vector<pair<int,int>> towers;
bool tower[9][9];
int ph[9][9];
vector<Ant> ants;
int nextId = 1;
bool cakeCarried = false;

int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

Ant* antAt(int x, int y) {
    for (auto &a : ants)
        if (a.x == x && a.y == y) return &a;
    return nullptr;
}

bool inside(int x, int y) { return x >= 0 && x <= n && y >= 0 && y <= m; }

bool validDir(Ant &a, int dir) {
    int nx = a.x + dx[dir], ny = a.y + dy[dir];
    if (!inside(nx, ny)) return false;
    if (tower[nx][ny]) return false;
    if (antAt(nx, ny)) return false;
    if (!a.stuck && nx == a.px && ny == a.py) return false;
    return true;
}

long long birthHp(int level) {
    double v = 4.0 * pow(1.1, (double)level);
    if (!(v <= 4.0e18)) v = 4.0e18;
    return (long long)floor(v);
}

void spawn() {
    if ((int)ants.size() >= 6) return;
    if (antAt(0, 0)) return;
    Ant a;
    a.id = nextId++;
    a.level = (a.id - 1) / 6 + 1;
    a.birthHp = birthHp(a.level);
    a.hp = a.birthHp;
    a.x = 0; a.y = 0; a.px = 0; a.py = 0;
    a.age = 0;
    a.carrying = false;
    a.stuck = false;
    ants.push_back(a);
}

int main() {
    scanf("%d %d", &n, &m);
    scanf("%d %d %d", &s, &d, &r);
    towers.resize(s);
    for (int i = 0; i < s; i++) {
        scanf("%d %d", &towers[i].first, &towers[i].second);
        tower[towers[i].first][towers[i].second] = true;
    }
    scanf("%d", &t);

    bool gameOver = false;
    int overSec = 0;

    for (int sec = 1; sec <= t && !gameOver; sec++) {
        spawn();

        for (auto &a : ants) {
            ph[a.x][a.y] += a.carrying ? 5 : 2;

            int chosen = -1;
            int bestPh = -1;
            for (int dir = 0; dir < 4; dir++) {
                if (!validDir(a, dir)) continue;
                int nx = a.x + dx[dir], ny = a.y + dy[dir];
                if (ph[nx][ny] > bestPh) {
                    bestPh = ph[nx][ny];
                    chosen = dir;
                }
            }

            if (chosen == -1) {
                a.px = a.x; a.py = a.y;
                a.stuck = true;
                continue;
            }
            a.stuck = false;

            if ((a.age + 1) % 5 == 0) {
                int c = (chosen + 3) % 4;
                while (!validDir(a, c)) c = (c + 3) % 4;
                chosen = c;
            }

            a.px = a.x; a.py = a.y;
            a.x += dx[chosen];
            a.y += dy[chosen];
        }

        for (auto &a : ants) {
            if (!cakeCarried && a.x == n && a.y == m) {
                a.carrying = true;
                cakeCarried = true;
                a.hp = min(a.birthHp, a.hp + a.birthHp / 2);
            }
        }

        vector<int> hit(ants.size(), 0);  // number of towers hitting each ant
        for (auto &tw : towers) {
            long long tx = tw.first, ty = tw.second;
            long long R2 = 1LL * r * r;
            // target: carrying ant if within range; otherwise nearest ant
            // (which must also be within range, all ants are considered).
            Ant *target = nullptr;
            long long bestD2 = -1;
            if (cakeCarried) {
                for (auto &a : ants) if (a.carrying) {
                    long long ex = a.x - tx, ey = a.y - ty;
                    if (ex * ex + ey * ey <= R2) target = &a;
                    break;
                }
            }
            if (!target) {
                for (auto &a : ants) {
                    long long ex = a.x - tx, ey = a.y - ty;
                    long long dd = ex * ex + ey * ey;
                    if (dd > R2) continue;
                    if (bestD2 < 0 || dd < bestD2) { bestD2 = dd; target = &a; }
                }
            }
            if (!target) continue;
            long long ax = tx, ay = ty, bx = target->x, by = target->y;
            long long vx = bx - ax, vy = by - ay;
            long long len2 = vx * vx + vy * vy;
            for (int i = 0; i < (int)ants.size(); i++) {
                Ant &a = ants[i];
                long long wx = a.x - ax, wy = a.y - ay;
                if (wx == 0 && wy == 0) continue;
                if (a.x == bx && a.y == by) { hit[i]++; continue; }
                if (len2 == 0) continue;
                long long dot = wx * vx + wy * vy;
                if (dot <= 0 || dot >= len2) continue;
                long long cr = wx * vy - wy * vx;
                if (4 * cr * cr <= len2) hit[i]++;
            }
        }
        for (int i = 0; i < (int)ants.size(); i++)
            if (hit[i]) ants[i].hp -= 1LL * d * hit[i];

        vector<Ant> alive;
        for (auto &a : ants) {
            if (a.hp < 0) {
                if (a.carrying) cakeCarried = false;
            } else alive.push_back(a);
        }
        ants.swap(alive);

        for (auto &a : ants) {
            if (a.carrying && a.x == 0 && a.y == 0) {
                gameOver = true;
                overSec = sec;
            }
        }

        if (gameOver) break;  // game-over second does not age ants

        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= m; j++)
                ph[i][j] = max(0, ph[i][j] - 1);
        for (auto &a : ants) a.age++;
    }

    if (gameOver) printf("Game over after %d seconds\n", overSec);
    else printf("The game is going on\n");

    printf("%d\n", (int)ants.size());
    sort(ants.begin(), ants.end(), [](const Ant &a, const Ant &b) {
        return a.age > b.age;
    });
    for (auto &a : ants)
        printf("%d %d %lld %d %d\n", a.age, a.level, a.hp, a.x, a.y);
    return 0;
}
