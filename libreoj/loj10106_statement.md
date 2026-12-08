# LOJ-10106 「一本通 3.7 例 2」单词游戏（题面完整落盘）

- 来源：`https://loj.ac/p/10106`（匿名 `api.loj.ac/api/problem/getProblem` 取，2026-12-06）
- displayId = 10106，API id = 10106（meta.id == meta.displayId，判据 367 无陷阱）
- type=Traditional，isPublic=True，submittable=True，**fileIo = null**（标准 IO，判据 385 通过）
- timeLimit = 1000 ms，memoryLimit = 32768 KiB（32 MiB）
- checker = `{"type":"lines","caseSensitive":true}`
- subtasks = null（**无子任务**，官方只有一个数据点；样例 1 组）
- tags（zh_CN）：图论 / 欧拉回路 / 早于 2000 / ICPC
- AC 643 / 1974 = 32.57%（`loj_problems_index.json` 2026-12-03 快照）；sub = 1974 ≥ 250（判据 366）

## 题目描述（逐字）

**来自 ICPC CERC 1999/2000，有改动。**

有 $N$ 个盘子，每个盘子上写着一个仅由小写字母组成的英文单词。你需要给这些盘子安排一个合适的顺序，使得相邻两个盘子中，前一个盘子上单词的末字母等于后一个盘子上单词的首字母。请你编写一个程序，判断是否能达到这一要求。如果能，请给出一个合适的顺序。

## 输入格式（逐字）

多组数据。第一行给出数据组数 $T$，每组数据第一行给出盘子数量 $N$，接下去 $N$ 行给出小写字母字符串，一种字符串可能出现多次。

## 输出格式（逐字）

若存在一组合法解输出`Ordering is possible.`，否则输出`The door cannot be opened.`。

## 数据范围与提示（逐字）

$1 \le N \le 10^5,|S| \le 1000$

> 注：题面只写了 $1\le N\le 10^5$、$|S|\le 1000$，**没有**给 $T$ 的上界；
> 因此实现按「总输入长度」线性处理（只读首末字母，不存字符串），不对 $T$ 做任何假设。

## 官方样例（共 1 组）

### 样例 1 输入
```
3
2
acm
ibm
3
acm
malform
mouse
2
ok
ok
```

### 样例 1 输出
```
The door cannot be opened.
Ordering is possible.
The door cannot be opened.
```

## 样例逐组人工核对（自证，判据 358 落地）

| 组 | 单词（首→末字母） | 度数差 | 连通 | 判定 |
|---|---|---|---|---|
| 1 | acm: a→m；ibm: i→m | a:+1, i:+1, m:−2 ⇒ 有两个起点且 m 差 −2 | a,i 两源 | 无解 → `The door cannot be opened.` ✔ |
| 2 | acm: a→m；malform: m→m（自环）；mouse: m→e | a:+1, m:0, e:−1 ⇒ 恰一个起点一个终点 | a–m–e 连通 | 有解（a→m→m→e）→ `Ordering is possible.` ✔ |
| 3 | ok: o→k；ok: o→k | o:+2, k:−2 ⇒ 差都是 2 | o–k 连通 | 无解（两个 o→k 无法串回）→ `The door cannot be opened.` ✔ |

> 第 3 组是关键：**度数差必须落在 {−1,0,1}**，只查「起点数==终点数」会把它误判为有解
> （这正是本解的自造反例 CX1，也是变异 M01 被捕获的地方）。
