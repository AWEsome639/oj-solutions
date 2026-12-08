# LOJ-2255「SNOI2017」炸弹

## 选题信息

| 项 | 值 |
|---|---|
| displayId | **2255** |
| API id | **2255**（`getProblem` 回包 `meta.id == meta.displayId == 2255`；判据 408 的错位表未命中） |
| 标题 | 「SNOI2017」炸弹 |
| 统计（live 2026-12-07 12:08） | **AC 1072 / sub 2966 = 36.14%**（`queryProblemSet` keyword=SNOI2017 回包；判据 366：sub=2966 >= 250 ✓） |
| 限制 | **2800 ms / 512 MiB**，type=Traditional，`submittable=true` |
| checker | `lines`，`caseSensitive=true`（判据 388：非 SPJ，无口径问题） |
| 文件 IO | `judgeInfo` 无 `fileIo` 字段 ⇒ 标准 IO（判据 385/393 不触发） |
| 子任务 | `judgeInfo.subtasks=null`；题面给出 20% / 50% / 80% / 100% 四档 |
| 官方样例 | **1 组**（`samples:true` 回包非空） |
| 本题状态 | **未做**（`querySubmission` 三次均为空：12:05、12:10、12:11:51，见下） |

选题理由：模型极短且可完整证明——每个炸弹的引爆集合是下标连续区间，把「至多 2^k 步可达」做倍增，区间并集只取左端 min / 右端 max，19 轮即封顶；无浮点、无 SPJ、无取模陷阱（只有一个 1e9+7）。小数据 BFS 暴力是定义级独立 oracle，大数据还能用「闭包性质 + 随机源 BFS」二次核验，假 AC 风险可以压到很低。N<=5e5 时 O(N log N) 实测 0.08 s，对 2800 ms 限时有余量。

## 三查（判据 432：grep 完成表不可靠，一律以接口为准）

```text
① 旧稿：开工前 ls work/easy/loj-2255.cpp work/easy/loj2255_statement.md
   -> No such file or directory（无旧稿可查）
② 已完成表（仅粗筛）：grep 2255 已完成题号-API-1206.txt -> 未命中
③ 唯一可靠方法（判据 422 最终形态），两次：
   curl -sS --noproxy '*' -X POST https://api.loj.ac/api/submission/querySubmission \
     -H 'Content-Type: application/json' \
     -d '{"problemId":2255,"submitter":"Andrew_Oscar","locale":"zh_CN","takeCount":5}'
   12:05    -> {"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
   12:10    -> {"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}
   12:11:51 -> {"submissions":[],"progressSubscriptionKey":null,"hasSmallerId":false,"hasLargerId":false}（定稿前）
   负对照：problemId=10088 同一接口 -> 1 条 Accepted/100（接口正常，空数组不是故障）
④ getProblem 核对门槛（判据 366/388/407）：
   {"id":2255,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}
   -> checker.type="lines"、samples=1、timeLimit=2800、memoryLimit=512、submittable=true。
```

## 题面（存档，来源 getProblem 回包 contentSections，逐字）

### 题目描述

在一条直线上有 $N$ 个炸弹，每个炸弹的坐标是 $X_i$，爆炸半径是 $R_i$，当一个炸弹爆炸时，如果另一个炸弹所在位置 $X_j$ 满足：
$$
X_i-R_i\leq X_j \leq X_i+R_i
$$
那么，该炸弹也会被引爆。

现在，请你帮忙计算一下，先把第 $i$ 个炸弹引爆，将引爆多少个炸弹呢？

### 输入格式

第一行，一个数字 $N$，表示炸弹个数。
第 $2\sim N+1$ 行，每行 $2$ 个数字，表示 $X_i$，$R_i$，保证 $X_i$ 严格递增。

### 输出格式

一个数字，表示 $\sum \limits_{i=1}^n i\times $ 炸弹 $i$ 能引爆的炸弹个数 $\mod 10^9+7$。

### 样例

炸弹 $1,2,3,4$ 分别能引爆 $1,3,3,4$ 个炸弹，所以答案是 $1\times 1+2\times 3+3\times 3+4\times 4=32$。

### 数据范围与提示

$20\%$ 的数据：$N\leq 100$  
$50\%$ 的数据：$N\leq 1000$  
$80\%$ 的数据：$N\leq 100000$  
$100\%$ 的数据：$N\leq 500000$，$-10^{18}\leq X_i\leq 10^{18}$，$0\leq R_i\leq 2\times 10^{18}$

数据范围与原题相同，但测试数据由本站会员自制，并非原数据。  
时限已按照评测机速度调整，原题时限为 2000ms，省选评测时调整为 4000ms，这里按 4000ms 调整。  

原题评测环境为 Windows，栈空间 2MB。

## 官方样例（逐字，1 组）

输入（`19` 字节，`samples[0].inputData` 原文，末尾无换行）：

```text
4
1 1
5 1
6 5
15 15
```

输出（`3` 字节，`samples[0].outputData` + 行尾 `\n`）：

```text
32
```

逐字节核对：输入 `4\n1 1\n5 1\n6 5\n15 15`（19 字节）；输出 `32\n`（`od -c` 回读 `3 2 \n`，3 字节）。

## 子任务覆盖表

| 档位 | 规模 | 覆盖测试 | 验证方式 |
|---|---|---|---|
| 20% | N<=100 | 组 A 600 组 + 组 D 10 组边界 + 第二轮 460 组，n=1..120 | 与定义级 BFS 暴力逐组比对（1600 组随机全 0 失配） |
| 50% | N<=1000 | 组 A/B/C 中 n<=500 的全部用例；med n=2000 独立核验 | 暴力比对 + `checker`（闭包性质 + 40 个随机源 DSU-BFS） |
| 80% | N<=100000 | n=20000 独立核验；组 C 链状/全零/全通 | `checker` 定义级 BFS 抽样 + 解析式期望 |
| 100% | N<=500000 | `big_chain`（19 轮倍增最坏）、`big_rand`、`big_zero`、`big_all` | 解析式期望（链/全零/全通）+ `checker`（闭包全量 + 60 源 BFS）+ ASan/UBSan + 计时 |

## 算法与复杂度

1. 炸弹 i 的直接引爆集合是下标区间 `[A[i],B[i]]`：`A[i]=lower_bound(X, X[i]-R[i])`、`B[i]=upper_bound(X, X[i]+R[i])-1`（两端都含等号，边界必须闭区间）。
2. 引理 1：任一炸弹的完整引爆集合是连续下标区间。每个直接区间都含自身下标，连续下标区间的并仍连续；对递归轮数归纳即得。
3. 引理 2（倍增）：令 `S_k(i)` 为「从 i 出发至多 2^k 步可引爆的炸弹」，则 `S_0(i)=[A[i],B[i]]`，且 `S_{k+1}(i)=∪_{p∈S_k(i)} S_k(p)`（把 2^{k+1} 步路径从中间劈开）。每个 `S_k(i)` 都是区间，故只需维护 `L_{k+1}(i)=min_{p∈S_k(i)} L_k(p)`、`R_{k+1}(i)=max_{p∈S_k(i)} R_k(p)`。
4. 最短路是简单路，步数 <= N-1；取最小的 K 使 2^K >= N，`S_K(i)` 即完整集合。若某一轮全表不变，则已到不动点（同一转移再作用结果不变），可提前结束。
5. 每轮的区间 min/max 用 32 分块 sqrt-block RMQ（块内前后缀 + 块间稀疏表），O(1) 查询；每轮 O(N)，至多 K=ceil(log2 N)<=19 轮。
6. 答案 `sum_{i=1..N} i * (R[i]-L[i]+1) mod 1e9+7`；61 位中间量（最大约 1.25e17）不溢出。

复杂度：**O(N log N)** 时间（二分 O(N log N) + 倍增 O(N log N)），**O(N)** 内存。实测 N=5e5 链状最坏 0.08 s（限 2800 ms），峰值 RSS 约 34 MiB < 512 MiB。

## 验证记录

### 编译与样例
```text
g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj2255 work/easy/loj-2255.cpp   # OK
printf '4\n1 1\n5 1\n6 5\n15 15\n' | /tmp/loj2255 -> 32（与官方样例逐字节一致）
```
### 对拍（定义级 BFS 暴力 oracle）
- 组 A：600 组均匀随机（n=1..60，坐标跨度 10..500，R 含 0/1/3/10/50/300）
- 组 B：300 组 1e18 级坐标（R 取 0/1/1e18/2e18/随机）
- 组 C：240 组链状/聚簇/全零半径/全通半径
- 组 D：10 组手造边界（n=1、左右端点恰好相等、1e18 边界、左跳再右跳、非对称链…）
- 第二轮：460 组换随机种子（n=1..120），全 0 失配 ⇒ 合计 **1600 组随机 + 10 组手造，0 失配**

### 大数据独立核验（不依赖倍增实现）
`checker` 只按定义重算 `A/B`：① 全量检查 `L[i]<=i<=R[i]`；② 全量闭包性质 `min A[L..R] >= L`、`max B[L..R] <= R`；③ 对若干随机源用 DSU「下一个未访问」做定义级 BFS，精确比对计数。
```text
big_rand  n=500000 -> closure_bad=0 bfs_bad=0 (60 源)
big_chain n=500000 -> closure_bad=0 bfs_bad=0 (20 源)
big_zero  n=500000 -> closure_bad=0 bfs_bad=0 (20 源)
big_all   n=500000 -> closure_bad=0 bfs_bad=0 (20 源)
med n=2000/5000/20000 -> closure_bad=0 bfs_bad=0 (各 40 源)
```
### 变异测试（按组报，负对照 0）
| 变异 | 语义 | 击杀组（A/B/C/D/E） | 首个反例 |
|---|---|---|---|
| M1 | 右端点改严格 `<` | 442/270/180/9/3 | A 组 82 vs 67 |
| M2 | 左端点改严格 `>` | 411/250/176/8/3 | A 组 82 vs 72 |
| M3 | 只做 1 轮扩展 | 232/55/99/2/2 | A 组 19874 vs 12518 |
| M4 | K 少一倍（2^K 不足） | 0/0/54/2/1 | C 组 40 vs 35 |
| M5 | 坐标改 32 位整数 | 0/277/0/1/1 | B 组 1752 vs 2755 |
| M6 | 模数改 1e9+9 | 0/0/0/0/4 | big_chain 562499132 vs 437498884 |
| M7 | 计数少 +1 | 600/300/240/10/4 | A 组 550 vs 495 |
| M8 | min/max 互换 | 376/232/141/8/3 | A 组 19874 vs -8 |
| M9 | 块内后缀漏左端 | 1/6/0/0/0 | A 组 54714 vs 54315 |
| M10 | 去掉提前终止 | 0/0/0/0/0 | **等价变异**：不动点后转移是恒等映射，去掉只多跑几轮，语义不变 |

负对照 M0（原程序）：1154 组全过，0 失配。

### 自造反例（判据 11；均含在组 D，逐个与暴力核对）
```text
n=1                            0 0                      -> 1
右端恰好相等                   0 5 / 5 0                 -> 4（改严格 < 会得 3）
左端恰好相等                   0 5 / 0 5                 -> 5（改严格 > 会得 3）
1e18 坐标                      -1e18..1e18, R=2e18      -> 8（32 位会溢出）
全零半径                       5 个点                    -> 15
全通半径                       5 个点                    -> 75
链状 n=10                      X=0..9, R=1               -> 550（1 轮或 K 偏小都错）
左跳再右跳                     0 10 20 / 25 9 0          -> 8
非对称链                       0 10 20 30 / 0 19 0 0     -> 14
隔着恰好一步的链               0 10 20 30 / 10 10 10 0   -> 28
```
### ASan + UBSan（判据 12：max n 跑）
```text
g++ -std=c++14 -O1 -g -fsanitize=address,undefined ... -> 0 warnings
big_chain / big_zero / big_all / big_rand (N=500000)：rc=0，stderr 0 字节，输出与普通编译逐字节一致
```
### 性能
```text
N=500000 链状（倍增最坏，19 轮） 0.08 s   限 2800 ms
N=500000 全零半径                0.03 s
N=500000 全通半径                0.04 s
N=500000 随机 1e18 坐标          0.05 s
```
### 文件
```text
work/easy/loj-2255.cpp            6930 bytes == 6930 chars（纯 ASCII，判据 377/17）
work/easy/loj2255_statement.md    （本文件）
```
## 自检（19 条硬规矩对照）

- [x] 1 题面落盘（本文件，来源 getProblem 逐字）
- [x] 2 查旧稿：开工前 `ls` 两项均不存在
- [x] 3 子任务覆盖表：见上（20/50/80/100 四档逐档给测试）
- [x] 4 推导证明进注释：`.cpp` 文件头含引理 1/2、倍增语义、提前终止理由、溢出边界
- [x] 5 构造题下界：非构造题，不适用
- [x] 6 闭合公式验端点：答案为定式求和；端点 n=1 / 全零 / 全通均与解析式核对
- [x] 7 禁静默 clamp：无 clamp；区间边界一律闭区间，边界用例专项验证
- [x] 8 对拍 + 变异按组报 + 负对照 0：1600 组随机 + 10 手造 0 失配；变异表按组；M0=0
- [x] 9 等价变异写原理：M10 已在表中说明
- [x] 10 `int>>b` b>=32：无此类写法；`1LL<<K` 的 K<=19
- [x] 11 自造反例：组 D 共 10 条（含左右端点恰好相等、1e18、链状最坏轮数）
- [x] 12 ASan+UBSan 在 max n 跑：4 个 N=500000 用例，0 报错
- [x] 13 方向纠错：无方向性前置结论
- [x] 14 变异 <=10min：编译+1154 组*11 个程序约 3 分钟内跑完
- [x] 15 禁 sed BRE `\+`：未用 sed 做替换（Python 字面量替换）
- [x] 16 对拍失败先疑 oracle：无失败；额外用定义级 BFS 独立复核大数据
- [x] 17 纯 ASCII + `<cmath>`：全字节 < 128，未用 `<cmath>`
- [x] 18 浮点多打印：无浮点
- [x] 19 模数非质数不求逆：1e9+7 为质数，只做加乘，不涉及求逆

## 提交
⛔ 按要求 **不提交**。
