#include <bits/stdc++.h>
using namespace std;

struct FastScanner {
    static const int BUFSIZE = 1 << 16;
    int idx, size;
    char buf[BUFSIZE];

    FastScanner() : idx(0), size(0) {}

    inline char readChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }

    bool nextInt(int &out) {
        char c = readChar();
        if (!c) return false;

        while (c != '-' && (c < '0' || c > '9')) {
            c = readChar();
            if (!c) return false;
        }

        int sign = 1;
        if (c == '-') {
            sign = -1;
            c = readChar();
        }

        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            c = readChar();
        }

        out = value * sign;
        return true;
    }

    char nextNonSpace() {
        char c = readChar();
        while (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            c = readChar();
        }
        return c;
    }
};

struct Node {
    int first;
    int second;
};

Node combineNodes(const Node &a, const Node &b) {
    int values[4] = {a.first, a.second, b.first, b.second};
    int best = -1;
    int secondBest = -1;

    for (int i = 0; i < 4; ++i) {
        int v = values[i];
        if (v > best) {
            secondBest = best;
            best = v;
        } else if (v > secondBest) {
            secondBest = v;
        }
    }

    return Node{best, secondBest};
}

vector<Node> tree;
vector<int> arr;
int n;

void build(int node, int left, int right) {
    if (left == right) {
        tree[node] = Node{arr[left], -1};
        return;
    }

    int mid = (left + right) >> 1;
    build(node << 1, left, mid);
    build(node << 1 | 1, mid + 1, right);
    tree[node] = combineNodes(tree[node << 1], tree[node << 1 | 1]);
}

void update(int node, int left, int right, int pos, int value) {
    if (left == right) {
        tree[node] = Node{value, -1};
        return;
    }

    int mid = (left + right) >> 1;
    if (pos <= mid) {
        update(node << 1, left, mid, pos, value);
    } else {
        update(node << 1 | 1, mid + 1, right, pos, value);
    }

    tree[node] = combineNodes(tree[node << 1], tree[node << 1 | 1]);
}

Node query(int node, int left, int right, int ql, int qr) {
    if (qr < left || right < ql) {
        return Node{-1, -1};
    }

    if (ql <= left && right <= qr) {
        return tree[node];
    }

    int mid = (left + right) >> 1;
    Node leftResult = query(node << 1, left, mid, ql, qr);
    Node rightResult = query(node << 1 | 1, mid + 1, right, ql, qr);
    return combineNodes(leftResult, rightResult);
}

int main() {
    FastScanner fs;

    if (!fs.nextInt(n)) return 0;

    arr.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        fs.nextInt(arr[i]);
    }

    tree.assign(4 * n + 5, Node{-1, -1});
    build(1, 1, n);

    int q;
    fs.nextInt(q);

    string output;
    output.reserve(q * 12);

    for (int k = 0; k < q; ++k) {
        char op = fs.nextNonSpace();

        if (op == 'U') {
            int index, value;
            fs.nextInt(index);
            fs.nextInt(value);
            update(1, 1, n, index, value);
        } else if (op == 'Q') {
            int left, right;
            fs.nextInt(left);
            fs.nextInt(right);

            Node result = query(1, 1, n, left, right);
            output += to_string(result.first + result.second);
            output.push_back('\n');
        }
    }

    fwrite(output.c_str(), 1, output.size(), stdout);

    return 0;
}
