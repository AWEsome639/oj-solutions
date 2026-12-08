# LOJ #10059「一本通 2.4 练习 2」Censoring（题面落盘）

- displayId = 10059，API id = 10059（`getProblem` 回包 `meta.id=10059=meta.displayId=10059`，判据 367 无陷阱）
- 原题出处：USACO 2015 Feb. Gold（题面明确标注）
- 来源标签：AC 自动机 / 2015 / USACO Contest
- 数据快照：`loj_problems_index.json`（2026-12-03 14:08，queryProblemSet 全库 4442 条）
  `acceptedSubmissionCount=682`，`submissionCount=1840`，AC 率 37.07%（sub=1840 ≥ 250，判据 366 满足）
- judgeInfo：`timeLimit=1000 ms`，`memoryLimit=512 MiB`，
  `checker={"type":"lines","caseSensitive":true}`，`runSamples=true`，
  **无 `inputFile` / `outputFile` 字段 ⇒ 标准输入输出，⛔ 不加 freopen**（判据 385 / 393）
- `submittable=true`；`subtasks=[]`（传统题，无子任务）；样例 1 组
- LOJ 链接：<https://loj.ac/p/10059>

## 题目描述

**原题来自：USACO 2015 Feb. Gold**

有一个长度不超过 $10^5$ 的字符串 $S$。Farmer John 希望在 $S$ 中删掉 $n$ 个屏蔽词（一个屏蔽词可能出现多次），这些词记为 $t_1\sim t_n$。

FJ 在 $S$ 中从头开始寻找屏蔽词，一旦找到一个屏蔽词，FJ 就删除它，然后又从头开始寻找（而不是接着往下找）。FJ 会重复这一过程，直到 $S$ 中没有屏蔽词为止。注意删除一个单词后可能会导致 $S$ 中出现另一个屏蔽词。这 $n$ 个屏蔽词不会出现一个单词是另一个单词子串的情况，这意味着每个屏蔽词在 $S$ 中出现的开始位置是互不相同的，请帮助 FJ 完成这些操作并输出最后的 $S$。

## 输入格式

第一行包含一个字符串 $S$；

第二行包含一个整数 $n$；

接下来的 $n$ 行，每行包含一个字符串，第 $i$ 行的字符串是 $t_i$。

## 输出格式

一行，输出操作后的 $S$。保证 $S$ 不会变成空串。

## 样例

输入：

```
begintheescapexecutionatthebreakofdawn
2
escape
execution
```

输出：

```
beginthatthebreakofdawn
```

## 数据范围与提示

对于全部数据，$1\le \sum |t_i|\le 10^5$，$1\le |S|\le 10^5$，保证所有字符串只出现小写字母。

## 样例人工核对（写码前手算，验证「跨缝匹配」）

原文：`b e g i n t h e | e s c a p e | x e c u t i o n | a t t h e b r e a k o f d a w n`

1. 最左出现是 `escape`（起点 8，终点 13）⇒ 删除，串变为
   `beginthe` + `xecutionatthebreakofdawn` = `beginthexecutionatthebreakofdawn`
2. 新串里 `execution` 恰好从 `the` 末尾的 `e`（下标 7）开始（`e`+`xecution`）⇒ 删除
   ⇒ `begint` + `atthebreakofdawn` = `beginthatthebreakofdawn` ✓ 与官方输出逐字节一致

注意第 2 步的匹配**起点落在已保留前缀内部**（不是接缝处），这正是必须用 AC 自动机
「最长可匹配后缀状态栈」而不是简单地「弹完把状态清零」的原因（见自检 M3 变异）。

## 子任务覆盖表

judgeInfo 里 `subtasks=[]`，是传统整题评测（无子任务）。按数据形态覆盖：

| 测试类别 | 覆盖要点 | 对应自检 |
|---|---|---|
| 官方样例 | 跨缝匹配、两词接力删除 | B1、C-official |
| 边界 | 词长 1、\|S\|=1、词比 S 长、词=S、无出现、同长 1 字符词 | CX8–CX13、CX16、CX20 |
| 跨缝 | 删除后在接缝处/前缀内部形成新词 | CX1–CX3 |
| 级联/重叠 | 反复删除、重叠出现、多词交替 | CX4–CX6、CX14、CX18 |
| 最左优先 | 「最左起点」而不是「最长/输入靠前」 | CX7、CX19 |
| 随机小数据 | 800 组随机对拍（2–4 字母表，G1 约束生成） | D1 |
| 满规模 | \|S\|=1e5、sum\|t\|≈1e5（单长词 / 9000 词） | E1–E5、H2 |
| 极端 | 满规模 ASan+UBSan、O2 计时与 RSS | H2、E5 |

## 自造反例（手算 / oracle 双确认）

| 编号 | S | 屏蔽词 | 答案 | 说明 |
|---|---|---|---|---|
| CX1 | `aqb` | `q`, `ab` | 空串 | 删 `q` 后 `a`+`b` 跨缝成 `ab`；状态清零会漏 |
| CX2 | `aqbc` | `q`, `ab` | `c` | 同上且答案非空 |
| CX3 | `xaqb` | `q`, `ab` | `x` | 新词起点在保留前缀内部 |
| CX4 | `abab` | `ab`, `ba` | 空串 | 重叠出现级联删空 |
| CX14 | `aaabbb` | `aa`, `bb` | `ab` | 先删左端 `aa`，再删左端 `bb` |
| CX16 | `aaaaa` | `aa` | `a` | 奇数长度剩 1 个 |
| CX19 | `abac` | `aba`, `bac` | `c` | `aba`(0) 与 `bac`(1)：取最左起点而非最长 |

## 算法与复杂度

AC 自动机 + 栈（详见源码顶部推导）：

- trie 结点 $v$ 记录 `out[v]` = fail 链上最近的模式串终止长度（无则 0）；
- 从左到右扫 $S$：推进自动机、把字符与状态分别压栈；若 `out>0`（当前前缀以某模式串结尾），
  弹掉该长度 $L$ 个字符与 $L$ 个状态，把自动机恢复到弹完后的栈顶；
- 由 G1（无词是另一词的子串）可证「任意出现的起点序 = 终点序」，故「从头找第一个」
  等价于「扫描中第一个结束的出现」；删除后剩余串是旧串前缀（无出现），不变量成立；
- 复杂度 $O(26\sum|t_i| + |S|)$ 时间、$O(26\sum|t_i|)$ 内存；$\sum|t_i|\le10^5$ ⇒ 约 11 MB。

## 三查与 API 硬证据

1. `grep -x 10059 已完成题号.txt` ⇒ rc=1（未做）；
2. `答案库状态.md` 无 `loj-10059` / `loj10059`；只有 `#10048 Censoring`（USACO 2015 Feb **Silver** 单屏蔽词版，
   判据 349 已跨号核对，是另一道题）；
3. `work/easy/loj-10059.*` / `loj10059.*` / `codes/10059.*` 均不存在；CLAIMS 全库 0 命中；
4. `querySubmission{problemId:10059, submitter:Andrew_Oscar, locale:zh_CN, takeCount:5}`
   ⇒ `submissions:[]`；同接口对 110 返回 `Accepted(2640596)`，证明接口可用、空数组不是故障；
5. 「已放弃」清单（判据 395）：台账与 CLAIMS 均无 10059 的放弃记录。
