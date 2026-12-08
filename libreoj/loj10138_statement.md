# LOJ #10138 「一本通 4.5 例 1」树的统计

- 来源：原题 ZJOI 2008；LibreOJ 一本通系列 4.5 例 1
- API id：`10138`（与 displayId 相同）
- 提交数：5373；AC 数：1962（AC 率 36.5%，sub ≥ 250）
- 核实：`POST https://api.loj.ac/api/submission/querySubmission {"problemId":10138,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":50}` 返回 `{"submissions":[]}` → 从未提交，确认新题
- 评测：timeLimit=1000 ms，memoryLimit=512 MiB，checker=lines，无 fileIo，无子任务
- 标签：树链剖分，ZJOI，早于 2000

## 题意

一树上有 n 个节点，编号 1..n，每个节点有权值 w。支持三种操作：

1. `CHANGE u t`：把节点 u 的权值改为 t；
2. `QMAX u v`：询问点 u 到点 v 路径上的节点的最大权值；
3. `QSUM u v`：询问点 u 到点 v 路径上的节点的权值和。

路径包括 u 和 v 本身。

## 输入格式

第一行 n。

接下来 n-1 行，每行两个整数 a,b，表示 a 与 b 之间有一条边。

接下来一行 n 个整数，第 i 个为 w_i。

接下来一行 q。

接下来 q 行，每行为 `CHANGE u t`、`QMAX u v` 或 `QSUM u v`。

## 输出格式

对每个 `QMAX` 或 `QSUM` 操作，输出一行一个整数表示结果。

## 数据范围

对 100% 的数据：1 ≤ n ≤ 3×10^4，0 ≤ q ≤ 2×10^5；中途操作保证每个节点权值在 [-30000, 30000]。

## 官方样例（1 组）

输入：

```
4
1 2
2 3
4 1
4 2 1 3
12
QMAX 3 4
QMAX 3 3
QMAX 3 2
QMAX 2 3
QSUM 3 4
QSUM 2 1
CHANGE 1 5
QMAX 3 4
CHANGE 3 6
QMAX 3 4
QMAX 2 4
QSUM 3 4
```

输出：

```
4
1
2
2
10
6
5
6
5
16
```

## 解法

树链剖分（HLD）+ 线段树维护区间最大值与区间和。路径查询按重链拆成 O(log n) 段连续 dfn 区间，每段线段树查询 O(log n)，总 O(log^2 n)。修改为单点改，O(log n)。

- 时间复杂度：O((n+q) log^2 n)
- 空间复杂度：O(n)
- 实现要点：BFS 求 par/dep 与逆序求 size/heavy，避免递归爆栈；负权值下 max 初始化为 -2^60 哨兵；不开 long long 也能过（|sum| ≤ 9×10^8），但统一用 long long 更稳。

## 自检记录（2026-12-06）

- 官方样例：1/1 通过。
- 手造边界（全部通过）：n=1 的 CHANGE/QMAX/QSUM 与 ±30000 端点；q=0；全负链（QMAX=-5、QSUM=-25）；u=v；正权最大和 30000×30000=900000000。
- 对拍：与 O(n) 暴力一致 —— 400 组随机小树（n≤40, q≤200）、6 组结构化中树（n≤220）、3 组 n=30000/q=100（链/完全二叉树/随机）。
- 性能：n=30000, q=200000 的五种形态（链/星/完全二叉树/毛毛虫/随机）实测 0.04–0.08 s（限 1 s）。
- ASan+UBSan：最大规模链与完全二叉树各跑一遍，无报错。
- 变异测试（120 组对拍 + 边界）：负对照 0 失败；M1 max 初值改 0（100 失败）、M2 漏 u 段（115）、M3 上跳 par[u]（99）、M4 用节点号更新（105）、M5 QMAX/QSUM 派发互换（120）、M6 同链顺序反（120）全部被杀死；M7 heavy 取首子为等价变异（仍是合法链划分，只破坏 O(log n) 链数上界，答案不变），0 失败符合预期。
