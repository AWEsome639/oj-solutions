# LOJ #6384 「是男人就过8题——Pony.ai」SignLocation

> 来源: `POST https://api.loj.ac/api/problem/getProblem` body
> `{"id":6384,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
> HTTP 201, meta.id=6384, displayId=6384, type=Traditional, publicTime=2018-05-15T23:53:43.000Z
> 核对 title = 「是男人就过8题——Pony.ai」SignLocation ✔ (题号一致, 无张冠李戴)

## 题目描述

路上有 $n$ 个车站，分别位于 $x_1$ ... $x_n$ ($x_1 < x_2 <$ ... $< x_n$) 处。

你的任务是选 $k$ 个放标志的地方 (标志的位置不局限于车站，也可以在其它地方) 。 令 $c(i,j)$ 表示第 $i$ 个站与第 $i$ 个和第 $j$ 个站之间离第 $i$ 个站最近的标记的距离，如果两个站直接没有标记，则 $c(i,j) = |x_i - x_j|$ ，则你需要合理选择标志的位置以最小化 $\sum_{i \neq j} c(i,j)$ 的值。

## 输入格式

输入包含多组测试数据，每组以两个整数 $n$ 和 $k$ 开始。
接下来的一行包含 $n$ 个整数  $x_1, \dots , x_n$ 。

## 输出格式

对于每个测试数据，输出一个整数，代表 $\sum_{i \neq j} c(i,j)$ 的最小值。

## 样例 (sampleId 0)

输入:

```
4 0
1 2 3 4
4 1
1 2 3 4
```

输出:

```
20
11
```

## 数据范围与提示

对于 $100\%$ 的数据， $0 \leq k \leq 200, 2 \leq n \leq 10000 , 0 \leq x_1 < x_2 < \ldots < x_n \leq 10^7$ 。

特别鸣谢楼天城和吉如一提供试题，数据。

## 附: 无模数 (答案为整数, 无取模); 多组数据读到 EOF; k=0 合法.

原始 JSON (完整):

```json
{
 "meta": {
  "id": 6384,
  "displayId": 6384,
  "type": "Traditional",
  "publicTime": "2018-05-15T23:53:43.000Z",
  "isPublic": true,
  "ownerId": 1327,
  "locales": [
   "zh_CN"
  ]
 },
 "localizedContentsOfLocale": {
  "locale": "zh_CN",
  "title": "「是男人就过8题——Pony.ai」SignLocation",
  "contentSections": [
   {
    "sectionTitle": "题目描述",
    "type": "Text",
    "text": "路上有 $n$ 个车站，分别位于 $x_1$ ... $x_n$ ($x_1 < x_2 <$ ... $< x_n$) 处。\r\n\r\n你的任务是选 $k$ 个放标志的地方 (标志的位置不局限于车站，也可以在其它地方) 。 令 $c(i,j)$ 表示第 $i$ 个站与第 $i$ 个和第 $j$ 个站之间离第 $i$ 个站最近的标记的距离，如果两个站直接没有标记，则 $c(i,j) = |x_i - x_j|$ ，则你需要合理选择标志的位置以最小化 $\\sum_{i \\neq j} c(i,j)$ 的值。\r\n"
   },
   {
    "sectionTitle": "输入格式",
    "type": "Text",
    "text": "输入包含多组测试数据，每组以两个整数 $n$ 和 $k$ 开始。    \r\n接下来的一行包含 $n$ 个整数  $x_1, \\dots , x_n$ 。"
   },
   {
    "sectionTitle": "输出格式",
    "type": "Text",
    "text": "对于每个测试数据，输出一个整数，代表 $\\sum_{i \\neq j} c(i,j)$ 的最小值。"
   },
   {
    "sectionTitle": "样例",
    "type": "Sample",
    "sampleId": 0,
    "text": ""
   },
   {
    "sectionTitle": "数据范围与提示",
    "type": "Text",
    "text": "对于 $100\\%$ 的数据， $0 \\leq k \\leq 200, 2 \\leq n \\leq 10000 , 0 \\leq x_1 < x_2 < \\ldots < x_n \\leq 10^7$ 。 \r\n\r\n特别鸣谢楼天城和吉如一提供试题，数据。"
   }
  ]
 },
 "samples": [
  {
   "inputData": "4 0\n1 2 3 4\n4 1\n1 2 3 4",
   "outputData": "20\n11"
  }
 ],
 "tagsOfAllLocales": []
}
```
