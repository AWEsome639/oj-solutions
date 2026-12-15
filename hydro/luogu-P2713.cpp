#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;

int scoreVal[MAXN];
int leftChild[MAXN], rightChild[MAXN];
int distRank[MAXN];
int dsuParent[MAXN];
bool isDead[MAXN];

static char inputBuffer[1 << 20];
static int inputPos = 0, inputLen = 0;

inline int readChar() {
    if (inputPos >= inputLen) {
        inputLen = (int)fread(inputBuffer, 1, sizeof(inputBuffer), stdin);
        inputPos = 0;
        if (inputLen == 0) return EOF;
    }
    return inputBuffer[inputPos++];
}

inline int nextInt() {
    int c = readChar();
    while (c != EOF && c <= ' ') c = readChar();

    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

inline int nextOp() {
    int c = readChar();
    while (c != EOF && c <= ' ') c = readChar();
    return c;
}

// Merge two leftist heaps. Nodes with smaller scores become roots.
int mergeHeap(int x, int y) {
    if (x == 0 || y == 0) return x | y;

    if (scoreVal[x] > scoreVal[y]) swap(x, y);

    rightChild[x] = mergeHeap(rightChild[x], y);

    if (distRank[leftChild[x]] < distRank[rightChild[x]]) {
        swap(leftChild[x], rightChild[x]);
    }

    distRank[x] = distRank[rightChild[x]] + 1;
    return x;
}

// DSU find with path halving.
int findRoot(int x) {
    while (dsuParent[x] != x) {
        dsuParent[x] = dsuParent[dsuParent[x]];
        x = dsuParent[x];
    }
    return x;
}

int main() {
    int n = nextInt();

    for (int i = 1; i <= n; ++i) {
        scoreVal[i] = nextInt();
        leftChild[i] = 0;
        rightChild[i] = 0;
        distRank[i] = 1;
        dsuParent[i] = i;
        isDead[i] = false;
    }

    int m = nextInt();

    for (int q = 0; q < m; ++q) {
        int op = nextOp();

        if (op == 'M') {
            int i = nextInt();
            int j = nextInt();

            // The command is ignored if either soldier is dead.
            if (isDead[i] || isDead[j]) continue;

            int ri = findRoot(i);
            int rj = findRoot(j);

            if (ri == rj) continue;

            int newRoot = mergeHeap(ri, rj);

            dsuParent[ri] = newRoot;
            dsuParent[rj] = newRoot;
            dsuParent[newRoot] = newRoot;
        } else if (op == 'K') {
            int i = nextInt();

            if (isDead[i]) {
                printf("0\n");
                continue;
            }

            int root = findRoot(i);
            int answer = scoreVal[root];

            int newRoot = mergeHeap(leftChild[root], rightChild[root]);

            isDead[root] = true;
            leftChild[root] = 0;
            rightChild[root] = 0;

            if (newRoot != 0) {
                dsuParent[newRoot] = newRoot;
                dsuParent[root] = newRoot;
            } else {
                dsuParent[root] = root;
            }

            printf("%d\n", answer);
        }
    }

    return 0;
}
