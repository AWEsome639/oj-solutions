# LibreOJ #2417 题面落盘（displayId=2417，API id=2417）

- 标题：「USACO 2016 US Open, Platinum」262144
- 链接：https://loj.ac/p/2417
- 索引 AC/提交：192/306 = 0.6275；tags: 2016、USACO Contest
- 时间/内存：1000 ms / 256 MiB；checker: lines；subtasks: None
- 拉取方式：POST https://api.loj.ac/api/problem/getProblem，body 含 id=2417、samples=true、judgeInfo=true（返回 title 已核对）

## 题目描述

**题目译自 [USACO 2016 US Open Contest, Platinum](http://usaco.org/index.php?page=open16results) Problem 1. [262144](http://usaco.org/index.php?page=viewproblem2&cpid=648)**

Bessie 正在玩一个游戏，规则如下。  
开始时有一个 $N$ 个正整数的数列，每个数在 $1$ 到 $40$ 之间。  
每次操作，Bessie 可以把两个**相邻且相同**的数替换成比他们值大 $1$ 的数，例如两个相邻的 $7$ 替换成 $8$。当无法再合并时，游戏结束。游戏目标是使游戏结束时数列中的最大值尽可能大。  
请帮助 Bessie 找出最大值。

## 输入格式

第一行一个数 $N$。  
接下来 $N$ 行每行一个数，表示初始值。

## 输出格式

输出最大值。

## 样例

合并第二、第三个 $1$，数列变为 $1\:\:2\:\:2$；再合并两个 $2$ 就可以得到 $3$。
注意，合并前两个 $1$ 并非最优解。

## 数据范围与提示

$2 \le N \le 262144, $ 数列中每个数在 $1$ 到 $40$ 之间。

## 样例 1

输入：

```
4
1
1
1
2
```

输出：

```
3
```
