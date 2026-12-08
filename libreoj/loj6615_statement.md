# LOJ #6615 「THUPC 2019」鸽鸽的分割 / divide

> 落盘于 2026-12-05；来源：POST https://api.loj.ac/api/problem/getProblem (id=6615, samples=true, judgeInfo=true)

| 项 | 值 |
|---|---|
| displayId / API id | 6615 / 6615（meta.id = meta.displayId） |
| 类型 | Traditional（非交互、非提交答案） |
| 时限 / 内存 | 1000 ms / 512 MiB |
| checker | {"type": "lines", "caseSensitive": true} |
| 子任务 | [{"scoringType": "GroupMin", "points": 100, "testcases": [{"inputFile": "1.in", "outputFile": "1.ans"}]}] |
| 公开 | True |
| 标签 | 数学, THUPC, 2019 |
| 提交数 / 通过数 | 452 / 210 |

## 题目描述

牛牛有一块蛋糕，他想把蛋糕分给小朋友们。蛋糕一开始是圆形的，牛牛会在圆周上选择 $n$ 个不重合的点，将这几个点两两用线段连接。这些线段将会把蛋糕分成若干块。

现在，牛牛想知道，蛋糕**最多**会被分成多少块，请你告诉他答案。

## 输入格式

输入包含至多 $20$ 行，每行一个整数 $n$，含义见「题目描述」。保证 $0\le n \le 64$。

## 输出格式

依次回答牛牛的每个问题，对于每个问题，输出一行，包含一个整数表示答案。

## 样例

![sample.png](https://img.loj.ac.cn/2019/05/13/5cd97cacdcc2f.png)

## 数据范围与提示

来自 THUPC（THU Programming Contest，清华大学程序设计竞赛）2019。

题解等资源可在 https://github.com/wangyurzee7/THUPC2019 查看。

## 官方样例（共 1 组）

### 样例 1 输入
```
2
3
4
```

### 样例 1 输出
```
2
4
8
```
