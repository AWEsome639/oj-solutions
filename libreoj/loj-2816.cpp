// LOJ #2816 「eJOI2018」元素周期表 (Chemical table)
//
// 建模：把「行」和「列」看成二部图的两侧顶点，共 n + m 个顶点。
//       已有的样品 (r, c) 看成一条连接「行 r」与「列 c」的无向边。
//
// 核聚变规则：若有 (r1,c1), (r1,c2), (r2,c1) 三种样品（r1!=r2, c1!=c2），
//             则 (r2,c2) 可得。此时 r2-c1-r1-c2 连通，即新样品 (r2,c2)
//             的两端本来就落在同一个连通块里。
//
//     推论 1（下界）：任何聚变产物 (r,c) 都满足 r 与 c 在同一连通块，
//                     所以不同连通块之间的格子永远造不出来，必须靠购买
//                     把它们连通；一次购买只加一条边，最多让连通块数减 1。
//                     故答案 >= 连通块数 - 1。
//     推论 2（上界）：同一连通块内任取一棵生成树，反复套用规则即可填满
//                     该块对应的全部交叉格子。于是若整张二部图本就连通，
//                     一件都不用买；否则每买一件（连一个行块与一个列块）
//                     使连通块数减 1，直到只剩 1 块，恰用 (块数 - 1) 次。
//
// 结论：答案 = (n + m 个顶点的连通块个数) - 1。
//       孤立顶点（从未出现在任何样品里的行或列）也算一个连通块。
//
// 复杂度：O((n + m + q) * alpha)，空间 O(n + m)。
// 本题无模数，答案精确输出（最大 n + m - 1 = 399999），全程只有加法/比较。

#include <cstdio>
#include <cstddef>

namespace {

const int kMaxVertices = 400000 + 5;  // n, m <= 2e5，故顶点数 <= 4e5

int g_parent[kMaxVertices];
int g_rank[kMaxVertices];

// 迭代版查找 + 路径压缩（不递归，避免深链爆栈）
int Find(int x) {
  int root = x;
  while (g_parent[root] != root) {
    root = g_parent[root];
  }
  while (g_parent[x] != root) {
    int next = g_parent[x];
    g_parent[x] = root;
    x = next;
  }
  return root;
}

void Union(int a, int b) {
  int ra = Find(a);
  int rb = Find(b);
  if (ra == rb) return;  // 重复样品：题目保证互不相同，这里仍然安全
  if (g_rank[ra] < g_rank[rb]) {
    g_parent[ra] = rb;
  } else if (g_rank[ra] > g_rank[rb]) {
    g_parent[rb] = ra;
  } else {
    g_parent[rb] = ra;
    ++g_rank[ra];
  }
}

const std::size_t kBufSize = 1u << 16;
char g_buf[kBufSize];
std::size_t g_pos = 0;
std::size_t g_len = 0;
bool g_eof = false;

// 取下一个字符；到达真正的 EOF 返回 false
bool NextChar(char* ch) {
  if (g_pos == g_len) {
    if (g_eof) return false;
    g_len = std::fread(g_buf, 1, kBufSize, stdin);
    g_pos = 0;
    if (g_len == 0) {
      g_eof = true;
      return false;
    }
  }
  *ch = g_buf[g_pos++];
  return true;
}

// 读一个非负整数，跳过任意空白字符与 '\r'
bool ReadInt(int* out) {
  char ch = 0;
  // 跳过分隔符，直到遇到数字（或真正的 EOF）
  while (true) {
    if (!NextChar(&ch)) return false;
    if (ch >= '0' && ch <= '9') break;
  }
  int value = ch - '0';
  // 数字段结束（非数字字符已被吃掉，或到 EOF）即完成
  while (NextChar(&ch)) {
    if (ch < '0' || ch > '9') break;
    value = value * 10 + (ch - '0');
  }
  *out = value;
  return true;
}

}  // namespace

int main() {
  int n = 0, m = 0, q = 0;
  if (!ReadInt(&n)) return 0;
  if (!ReadInt(&m)) return 0;
  if (!ReadInt(&q)) return 0;

  const int vertices = n + m;
  for (int i = 0; i < vertices; ++i) {
    g_parent[i] = i;
    g_rank[i] = 0;
  }

  for (int i = 0; i < q; ++i) {
    int r = 0, c = 0;
    if (!ReadInt(&r)) break;
    if (!ReadInt(&c)) break;
    --r;                // 转 0-based 行号
    --c;                // 转 0-based 列号
    Union(r, n + c);    // 行 r 与 列 c 连边
  }

  int components = 0;
  for (int i = 0; i < vertices; ++i) {
    if (Find(i) == i) ++components;
  }

  std::printf("%d\n", components - 1);
  return 0;
}
