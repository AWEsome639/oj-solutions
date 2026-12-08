# LOJ #10048 「一本通 2.2 练习 4」Censoring

> 题面来源：`POST https://api.loj.ac/api/problem/getProblem`（`{"id":10048,"localizedContentsOfLocale":"zh_CN","samples":true,"judgeInfo":true}`，2026-12-05 抓取，完整保留）
>
> 核对：`displayId = 10048`，API `meta.id = 10048`（二者相同）。
> 统计：提交 **2940** / 通过 **1049**，AC 率 **35.68%**（≥250，非小样本噪声）。
> 标签：KMP、2015、USACO Contest。类型 Traditional，可提交。
> 原题：[USACO 2015 Feb. Silver](http://usaco.org/index.php?page=viewproblem2&cpid=529)。

## 题目描述

**原题来自：[USACO 2015 Feb. Silver](http://usaco.org/index.php?page=viewproblem2&cpid=529)**

给出两个字符串 $S$ 和 $T$，每次从前往后找到 $S$ 的一个子串 $A=T$ 并将其删除，空缺位依次向前补齐，重复上述操作多次，直到 $S$ 串中不含 $T$ 串。输出最终的 $S$ 串。

## 输入格式

第一行包含一个字符串 $S$，第二行包含一个字符串 $T$。

## 输出格式

输出处理后的 $S$ 串。

## 样例

### 样例 1 输入

```
whatthemomooofun
moo
```

### 样例 1 输出

```
whatthefun
```

## 数据范围与提示

对于全部数据，$1\le |T|\le |S|\le 10^6$，保证字符串中只出现小写字母。

## 评测信息（judgeInfo）

- 时间限制：**1000 ms**
- 空间限制：**512 MiB**
- checker：`lines`，`caseSensitive = true`（逐行精确比较）
- 子任务：`subtasks = null`（无子任务，全部数据一组判分）
- `runSamples = true`

## 选题理由（10 分钟读懂 / 10 分钟想清）

- 题面两句话，无隐藏约定；样例 1 直接展示「删除后拼接又出现新匹配」的级联现象。
- 解法唯一自然：KMP 前缀函数 + 字符栈，边扫边消；无数据结构、无精度、无构造。
- 与 367/377 的坑无关：无浮点、无位运算、无数学函数；纯 ASCII 提交无风险。
- 本地 `grep -x 10048 已完成题号.txt` 未命中（新题），也不在本批已选 9 道之列。

## 关键坑（写题时已处理）

1. **不能只做一遍 `find` 删除**：删除后左右拼接可能产生新匹配（样例里 `whatthemomooofun` 删 `moo` 后 `moo` 再出现），必须栈式级联。
2. **删除后必须恢复 KMP 状态**：弹掉栈顶 $m$ 个字符后，当前匹配长度要回到新栈顶记录的状态，不能清零（否则跨删除边界的匹配会漏）。
3. **答案可能为空串**：如 `S = T`，此时输出一行空行（行式 checker）。
4. 边界：$|T|=1$（每次弹 1 个）、$|S|=|T|$、$S$ 中完全不含 $T$（原样输出）。
