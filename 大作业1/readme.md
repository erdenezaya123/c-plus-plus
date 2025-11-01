# 问题1：字符串环本质不同子串计数问题

## 问题描述

给定多个字符串环（每个字符串形成环形结构），计算每个字符串环中**本质不同子串**的数量。

### 输入格式
- 第一行：测试用例数 `n` (n ≤ 10)
- 接下来 `n` 行：每行一个仅含小写字母的字符串 (长度 m ≤ 500)

### 输出格式
- 对于每个测试用例，输出该字符串环中本质不同的子串总数

### 示例
```
输入：
2
aaa
abc

输出：
3
9
```

## 字符串环概念

字符串环是一种环形结构的字符串，最后一个字符后面跟着第一个字符。例如：
- 字符串 "abc" 形成环：a→b→c→a→b→c...
- 子串包括：a, b, c, ab, bc, ca, abc, bca, cab 等

## 解决方案

**核心思路**：
1. 将原字符串复制一份拼接（模拟环形结构）
2. 枚举所有可能的起始位置和长度
3. 使用哈希集合自动去重
4. 返回集合大小即为本质不同子串数量

```cpp
// 关键代码段
string double_s = s + s;  // 模拟环形结构
unordered_set<string> substring_set;

for (int start = 0; start < m; start++) {
    for (int len = 1; len <= m; len++) {
        string substring = double_s.substr(start, len);
        substring_set.insert(substring);
    }
}
```