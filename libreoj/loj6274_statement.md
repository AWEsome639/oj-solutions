# LibreOJ #6274 数字

- 来源：`POST https://api.loj.ac/api/problem/getProblem` body `{"id":6274,"localizedContentsOfLocale":"zh_CN","tagsOfAllLocales":true,"samples":true}`
- 核对：返回 `title = "数字"`，`meta.id = 6274`，`displayId = 6274`，`type = Traditional`，`isPublic = true`，`ownerId = 3237`，locales = ["zh_CN"]
- AC 率核对：本地索引 `loj_problems_index.json` → `6274 数字 ac=395 sub=649` ⇒ 395/649 = 0.60863… ≈ **0.609** ✓（与题面给出的判据一致，题号未张冠李戴）
- 标签（tagsOfAllLocales）：原创（id 47, blue）、数位 DP（id 104, olive）

## 题目描述

NiroBC 姐姐脑洞了两个数字 $x$ 和 $y$ ，它们满足 $x \lor y = T$ ，且 $L_x \le x \le R_x, L_y \le y \le R_y$ ， NiroBC 姐姐想知道 $x \land y$ 有多少种不同的取值，若有多组 $(x, y)$ 的 $x \land y$ 值相同，则只算一次。

（其中 $\lor$ 表示按位取或，`C/C++` 中写作 `|`，`Pascal` 中写作 `or`）

（其中 $\land$ 表示按位取与，`C/C++` 中写作 `&`，`Pascal` 中写作 `and`）

## 输入格式

一行，五个非负整数 $T, L_x, R_x, L_y, R_y$。

## 输出格式

一行，一个整数，答案。

## 样例

### 样例 1（sampleId 0）

输入：

```
11 3 10 8 13
```

输出：

```
7
```

样例说明（原文）：符合条件的 $(x, y)$ 有：（二进制表示）

| $x$ | $y$ | $x\land y$ |
| :--: | :--: | :--: |
|0011| 1000| 0000|
|0011| 1001| 0001|
|0011| 1010| 0010|
|0011| 1011| 0011|
|1000| 1011| 1000|
|1001| 1010| 1000|
|1001| 1011| 1001|
|1010| 1001| 1000|
|1010| 1011| 1010|

$x \land y$ 不重复的有 $7$ 种。

## 数据范围与提示

对于所有数据， $0 \le T, L_x, R_x, L_y, R_y < 2^{60}$ ， $L_x \le R_x$，$L_y \le R_y$ 。

本题采用打包测试。

各个 Subtask 的特殊限制如下，不填代表该项无特殊限制。

| Subtask 编号 | $T$ | $L_x$ | $L_y$ | $R_x$ | $R_y$ | 其他限制 | 该 Subtask 分值 |
| :---------: | :---: | :---: | :---: | :---: | :---: | :------: | :-----------: |
| 0 | $< 2^{10}$ | $< 2^{10}$ | $< 2^{10}$ | $< 2^{10}$ | $< 2^{10}$ | | 13 |
| 1 | | $=0$ | $=0$ | | | | 15 |
| 2 | $T$ 的二进制表示下 $1$ 的个数不超过 $15$ | | | | | | 25 |
| 3 | | | | | | | 47 |

## API 原始 JSON（存档）

```json
{
  "meta": {"id": 6274, "displayId": 6274, "type": "Traditional", "publicTime": null, "isPublic": true, "ownerId": 3237, "locales": ["zh_CN"]},
  "localizedContentsOfLocale": {"locale": "zh_CN", "title": "数字", "contentSections": [
    {"sectionTitle": "题目描述", "type": "Text", "text": "NiroBC 姐姐脑洞了两个数字 $x$ 和 $y$ ，它们满足 $x \\lor y = T$ ，且 $L_x \\le x \\le R_x, L_y \\le y \\le R_y$ ， NiroBC 姐姐想知道 $x \\land y$ 有多少种不同的取值，若有多组 $(x, y)$ 的 $x \\land y$ 值相同，则只算一次。"},
    {"sectionTitle": "输入格式", "type": "Text", "text": "一行，五个非负整数 $T, L_x, R_x, L_y, R_y$ 。"},
    {"sectionTitle": "输出格式", "type": "Text", "text": "一行，一个整数，答案。"},
    {"sectionTitle": "样例", "type": "Sample", "sampleId": 0, "text": "符合条件的 $(x, y)$ 有：… $x \\land y$ 不重复的有 $7$ 种。"},
    {"sectionTitle": "数据范围与提示", "type": "Text", "text": "对于所有数据， $0 \\le T, L_x, R_x, L_y, R_y < 2^{60}$ ， $L_x \\le R_x$，$L_y \\le R_y$ 。本题采用打包测试。…"}
  ]},
  "samples": [{"inputData": "11 3 10 8 13", "outputData": "7"}],
  "tagsOfAllLocales": [{"id": 47, "color": "blue", "localizedNames": [{"locale": "en_US", "name": "Original"}, {"locale": "zh_CN", "name": "原创"}]}, {"id": 104, "color": "olive", "localizedNames": [{"locale": "en_US", "name": "Digit DP"}, {"locale": "zh_CN", "name": "数位 DP"}]}]
}
```

（注：JSON 中的 `text` 字段为节选转录；完整正文见上方各章节。）
