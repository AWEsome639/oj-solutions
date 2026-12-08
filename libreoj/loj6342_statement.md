# LOJ-6342 「跳一跳」 题面（完整落盘）

- displayId = 6342，API id = 6342（同号）
- 时间限制 1000 ms，内存限制 64 MiB
- checker = {"type": "lines", "caseSensitive": true}
- 类型 Traditional，公开 True，locales ['zh_CN']
- 实时统计（2026-12-05 23:2x queryProblemSet）：AC 154 / 提交 365 = 42.19%
- 标签：数论, DP, 概率与期望
- 子任务：1 个 Sum 100 分，共 10 个测试点

## 原始 JSON 全文（题面区）

```json
{
 "locale": "zh_CN",
 "title": "跳一跳",
 "contentSections": [
  {
   "sectionTitle": "题目描述",
   "type": "Text",
   "text": "现有一排方块，依次编号为 $1\\ldots n$。  \r\n方块 $1$ 上有一个小人，已知当小人在方块 $i$ 上时，下一秒它会等概率地到方块 $i$（即不动），方块 $i+1$，方块 $i+2$……方块 $n$ 上。  \r\n求小人到达方块 $n$ 所需要的期望时间（单位：秒）。"
  },
  {
   "sectionTitle": "输入格式",
   "type": "Text",
   "text": "一个数字 $n$。"
  },
  {
   "sectionTitle": "输出格式",
   "type": "Text",
   "text": "若答案 $ans=\\frac{A}{B}$ 输出 $A \\times B^{-1} \\bmod (10^9+7)$。其中 $B^{-1}$ 表示 $B \\bmod (10^9+7)$ 下的逆元。"
  },
  {
   "sectionTitle": "样例 1",
   "type": "Sample",
   "sampleId": 0,
   "text": ""
  },
  {
   "sectionTitle": "样例 2",
   "type": "Sample",
   "sampleId": 1,
   "text": ""
  },
  {
   "sectionTitle": "数据范围与提示",
   "type": "Text",
   "text": "对于 $50\\%$ 的数据，$n \\leqslant 10^6$。  \r\n对于 $100\\%$ 的数据，$1 \\leqslant n \\leqslant 10^7$。"
  }
 ]
}
```

## 官方样例（2 组）

### 样例 1 输入
```
1
```

### 样例 1 输出
```
0
```

### 样例 2 输入
```
10000000
```

### 样例 2 输出
```
406018741
```


## judgeInfo（测试点与评测配置）

```json
{
 "timeLimit": 1000,
 "memoryLimit": 64,
 "runSamples": true,
 "subtasks": null,
 "checker": {
  "type": "lines",
  "caseSensitive": true
 }
}
```
