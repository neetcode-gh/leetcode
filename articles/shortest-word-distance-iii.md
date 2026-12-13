## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Array Traversal** - Scanning a list of strings in a single pass while tracking relevant word indices
- **Two Pointers** - Advancing pointers across two sorted index lists to find the closest pair in linear time
- **Edge Case Handling** - Handling the case where `word1` and `word2` are equal without pairing an occurrence with itself

---

## 1. Brute Force

### Intuition

The most direct way to find the shortest distance is to check every pair of distinct indices $(i, j)$ where `wordsDict[i]` matches `word1` and `wordsDict[j]` matches `word2`. Requiring $j \neq i$ naturally handles the case where `word1` and `word2` are the same word so an occurrence is never paired with itself.

### Algorithm

1. Initialize `res` to `n` (the length of `wordsDict`).
2. Iterate `i` from $0$ to $n - 1$. If `wordsDict[i] == word1`:
    - Iterate `j` from $0$ to $n - 1$.
    - If `j != i` and `wordsDict[j] == word2`, update `res = min(res, abs(i - j))`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def shortestWordDistance(self, wordsDict: List[str], word1: str, word2: str) -> int:
        n = len(wordsDict)
        res = n
        for i in range(n):
            if wordsDict[i] == word1:
                for j in range(n):
                    if j != i and wordsDict[j] == word2:
                        res = min(res, abs(i - j))
        return res
```

```java
public class Solution {
    public int shortestWordDistance(String[] wordsDict, String word1, String word2) {
        int n = wordsDict.length;
        int res = n;
        for (int i = 0; i < n; i++) {
            if (wordsDict[i].equals(word1)) {
                for (int j = 0; j < n; j++) {
                    if (j != i && wordsDict[j].equals(word2)) {
                        res = Math.min(res, Math.abs(i - j));
                    }
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int shortestWordDistance(vector<string>& wordsDict, string word1, string word2) {
        int n = wordsDict.size();
        int res = n;
        for (int i = 0; i < n; i++) {
            if (wordsDict[i] == word1) {
                for (int j = 0; j < n; j++) {
                    if (j != i && wordsDict[j] == word2) {
                        res = min(res, abs(i - j));
                    }
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict, word1, word2) {
        const n = wordsDict.length;
        let res = n;
        for (let i = 0; i < n; i++) {
            if (wordsDict[i] === word1) {
                for (let j = 0; j < n; j++) {
                    if (j !== i && wordsDict[j] === word2) {
                        res = Math.min(res, Math.abs(i - j));
                    }
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int ShortestWordDistance(string[] wordsDict, string word1, string word2) {
        int n = wordsDict.Length;
        int res = n;
        for (int i = 0; i < n; i++) {
            if (wordsDict[i] == word1) {
                for (int j = 0; j < n; j++) {
                    if (j != i && wordsDict[j] == word2) {
                        res = Math.Min(res, Math.Abs(i - j));
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func shortestWordDistance(wordsDict []string, word1 string, word2 string) int {
    n := len(wordsDict)
    res := n
    for i := 0; i < n; i++ {
        if wordsDict[i] == word1 {
            for j := 0; j < n; j++ {
                if j != i && wordsDict[j] == word2 {
                    d := i - j
                    if d < 0 {
                        d = -d
                    }
                    if d < res {
                        res = d
                    }
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun shortestWordDistance(wordsDict: Array<String>, word1: String, word2: String): Int {
        val n = wordsDict.size
        var res = n
        for (i in 0 until n) {
            if (wordsDict[i] == word1) {
                for (j in 0 until n) {
                    if (j != i && wordsDict[j] == word2) {
                        res = minOf(res, Math.abs(i - j))
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func shortestWordDistance(_ wordsDict: [String], _ word1: String, _ word2: String) -> Int {
        let n = wordsDict.count
        var res = n
        for i in 0..<n {
            if wordsDict[i] == word1 {
                for j in 0..<n {
                    if j != i && wordsDict[j] == word2 {
                        res = min(res, abs(i - j))
                    }
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_word_distance(words_dict: Vec<String>, word1: String, word2: String) -> i32 {
        let n = words_dict.len();
        let mut res = n as i32;
        for i in 0..n {
            if words_dict[i] == word1 {
                for j in 0..n {
                    if j != i && words_dict[j] == word2 {
                        res = res.min((i as i32 - j as i32).abs());
                    }
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict: string[], word1: string, word2: string): number {
        const n = wordsDict.length;
        let res = n;
        for (let i = 0; i < n; i++) {
            if (wordsDict[i] === word1) {
                for (let j = 0; j < n; j++) {
                    if (j !== i && wordsDict[j] === word2) {
                        res = Math.min(res, Math.abs(i - j));
                    }
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $wordsDict$.

---

## 2. Two Pointers

### Intuition

Scanning `wordsDict` from left to right gives us the occurrence indices of `word1` and `word2` in sorted order. If `word1 == word2`, the closest two distinct occurrences must be adjacent in that single sorted index list. Otherwise, finding the minimum distance between two sorted lists is a classic two-pointer problem: at each step, moving the pointer with the smaller index is the only way to potentially shrink the gap.

### Algorithm

1. Iterate through `wordsDict`: append index `i` to `idx1` if `wordsDict[i] == word1`, else append `i` to `idx2` if `wordsDict[i] == word2`.
2. Initialize `res` to the length of `wordsDict`.
3. If `word1 == word2`, iterate through consecutive pairs in `idx1`, update `res = min(res, idx1[i] - idx1[i - 1])`, and return `res`.
4. Otherwise, initialize pointers `i = 0` and `j = 0`. While both pointers are in bounds:
    - Update `res = min(res, abs(idx1[i] - idx2[j]))`.
    - Advance `i` if `idx1[i] < idx2[j]`; otherwise advance `j`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def shortestWordDistance(self, wordsDict: List[str], word1: str, word2: str) -> int:
        idx1, idx2 = [], []
        for i, word in enumerate(wordsDict):
            if word == word1:
                idx1.append(i)
            elif word == word2:
                idx2.append(i)

        res = len(wordsDict)
        if word1 == word2:
            for i in range(1, len(idx1)):
                res = min(res, idx1[i] - idx1[i - 1])
            return res

        i = j = 0
        while i < len(idx1) and j < len(idx2):
            res = min(res, abs(idx1[i] - idx2[j]))
            if idx1[i] < idx2[j]:
                i += 1
            else:
                j += 1
        return res
```

```java
public class Solution {
    public int shortestWordDistance(String[] wordsDict, String word1, String word2) {
        List<Integer> idx1 = new ArrayList<>();
        List<Integer> idx2 = new ArrayList<>();
        for (int i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i].equals(word1)) {
                idx1.add(i);
            } else if (wordsDict[i].equals(word2)) {
                idx2.add(i);
            }
        }

        int res = wordsDict.length;
        if (word1.equals(word2)) {
            for (int i = 1; i < idx1.size(); i++) {
                res = Math.min(res, idx1.get(i) - idx1.get(i - 1));
            }
            return res;
        }

        int i = 0, j = 0;
        while (i < idx1.size() && j < idx2.size()) {
            int a = idx1.get(i), b = idx2.get(j);
            res = Math.min(res, Math.abs(a - b));
            if (a < b) {
                i++;
            } else {
                j++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int shortestWordDistance(vector<string>& wordsDict, string word1, string word2) {
        vector<int> idx1, idx2;
        for (int i = 0; i < wordsDict.size(); i++) {
            if (wordsDict[i] == word1) {
                idx1.push_back(i);
            } else if (wordsDict[i] == word2) {
                idx2.push_back(i);
            }
        }

        int res = wordsDict.size();
        if (word1 == word2) {
            for (int i = 1; i < idx1.size(); i++) {
                res = min(res, idx1[i] - idx1[i - 1]);
            }
            return res;
        }

        int i = 0, j = 0;
        while (i < idx1.size() && j < idx2.size()) {
            res = min(res, abs(idx1[i] - idx2[j]));
            if (idx1[i] < idx2[j]) {
                i++;
            } else {
                j++;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict, word1, word2) {
        const idx1 = [];
        const idx2 = [];
        for (let i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i] === word1) {
                idx1.push(i);
            } else if (wordsDict[i] === word2) {
                idx2.push(i);
            }
        }

        let res = wordsDict.length;
        if (word1 === word2) {
            for (let i = 1; i < idx1.length; i++) {
                res = Math.min(res, idx1[i] - idx1[i - 1]);
            }
            return res;
        }

        let i = 0;
        let j = 0;
        while (i < idx1.length && j < idx2.length) {
            res = Math.min(res, Math.abs(idx1[i] - idx2[j]));
            if (idx1[i] < idx2[j]) {
                i++;
            } else {
                j++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int ShortestWordDistance(string[] wordsDict, string word1, string word2) {
        List<int> idx1 = new List<int>();
        List<int> idx2 = new List<int>();
        for (int k = 0; k < wordsDict.Length; k++) {
            if (wordsDict[k] == word1) {
                idx1.Add(k);
            } else if (wordsDict[k] == word2) {
                idx2.Add(k);
            }
        }

        int res = wordsDict.Length;
        if (word1 == word2) {
            for (int k = 1; k < idx1.Count; k++) {
                res = Math.Min(res, idx1[k] - idx1[k - 1]);
            }
            return res;
        }

        int i = 0, j = 0;
        while (i < idx1.Count && j < idx2.Count) {
            res = Math.Min(res, Math.Abs(idx1[i] - idx2[j]));
            if (idx1[i] < idx2[j]) {
                i++;
            } else {
                j++;
            }
        }
        return res;
    }
}
```

```go
func shortestWordDistance(wordsDict []string, word1 string, word2 string) int {
    idx1, idx2 := []int{}, []int{}
    for i, word := range wordsDict {
        if word == word1 {
            idx1 = append(idx1, i)
        } else if word == word2 {
            idx2 = append(idx2, i)
        }
    }

    res := len(wordsDict)
    if word1 == word2 {
        for i := 1; i < len(idx1); i++ {
            if idx1[i]-idx1[i-1] < res {
                res = idx1[i] - idx1[i-1]
            }
        }
        return res
    }

    i, j := 0, 0
    for i < len(idx1) && j < len(idx2) {
        d := idx1[i] - idx2[j]
        if d < 0 {
            d = -d
        }
        if d < res {
            res = d
        }
        if idx1[i] < idx2[j] {
            i++
        } else {
            j++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun shortestWordDistance(wordsDict: Array<String>, word1: String, word2: String): Int {
        val idx1 = mutableListOf<Int>()
        val idx2 = mutableListOf<Int>()
        for (k in wordsDict.indices) {
            if (wordsDict[k] == word1) {
                idx1.add(k)
            } else if (wordsDict[k] == word2) {
                idx2.add(k)
            }
        }

        var res = wordsDict.size
        if (word1 == word2) {
            for (k in 1 until idx1.size) {
                res = minOf(res, idx1[k] - idx1[k - 1])
            }
            return res
        }

        var i = 0
        var j = 0
        while (i < idx1.size && j < idx2.size) {
            res = minOf(res, Math.abs(idx1[i] - idx2[j]))
            if (idx1[i] < idx2[j]) {
                i++
            } else {
                j++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func shortestWordDistance(_ wordsDict: [String], _ word1: String, _ word2: String) -> Int {
        var idx1 = [Int]()
        var idx2 = [Int]()
        for (k, word) in wordsDict.enumerated() {
            if word == word1 {
                idx1.append(k)
            } else if word == word2 {
                idx2.append(k)
            }
        }

        var res = wordsDict.count
        if word1 == word2 {
            for k in 1..<idx1.count {
                res = min(res, idx1[k] - idx1[k - 1])
            }
            return res
        }

        var i = 0
        var j = 0
        while i < idx1.count && j < idx2.count {
            res = min(res, abs(idx1[i] - idx2[j]))
            if idx1[i] < idx2[j] {
                i += 1
            } else {
                j += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_word_distance(words_dict: Vec<String>, word1: String, word2: String) -> i32 {
        let mut idx1: Vec<i32> = Vec::new();
        let mut idx2: Vec<i32> = Vec::new();
        for (k, word) in words_dict.iter().enumerate() {
            if *word == word1 {
                idx1.push(k as i32);
            } else if *word == word2 {
                idx2.push(k as i32);
            }
        }

        let mut res = words_dict.len() as i32;
        if word1 == word2 {
            for k in 1..idx1.len() {
                res = res.min(idx1[k] - idx1[k - 1]);
            }
            return res;
        }

        let (mut i, mut j) = (0, 0);
        while i < idx1.len() && j < idx2.len() {
            res = res.min((idx1[i] - idx2[j]).abs());
            if idx1[i] < idx2[j] {
                i += 1;
            } else {
                j += 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict: string[], word1: string, word2: string): number {
        const idx1: number[] = [];
        const idx2: number[] = [];
        for (let i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i] === word1) {
                idx1.push(i);
            } else if (wordsDict[i] === word2) {
                idx2.push(i);
            }
        }

        let res = wordsDict.length;
        if (word1 === word2) {
            for (let i = 1; i < idx1.length; i++) {
                res = Math.min(res, idx1[i] - idx1[i - 1]);
            }
            return res;
        }

        let i = 0;
        let j = 0;
        while (i < idx1.length && j < idx2.length) {
            res = Math.min(res, Math.abs(idx1[i] - idx2[j]));
            if (idx1[i] < idx2[j]) {
                i++;
            } else {
                j++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $wordsDict$.

---

## 3. Iteration - I

### Intuition

We do not need to store every index of `word1` and `word2`; at any position during a left-to-right scan, the closest match for a newly encountered target word is always the most recent occurrence of the other target word. By keeping just the latest indices `i1` and `i2`, we can handle `word1 == word2` cleanly by shifting `i2 = i1` right before updating `i1 = i`, ensuring `i1` and `i2` always hold the two most recent distinct occurrences.

### Algorithm

1. Initialize `i1 = -1`, `i2 = -1`, `same = (word1 == word2)`, and `res = len(wordsDict)`.
2. For each index `i` and `word` in `wordsDict`:
    - If `word == word1`: if `same` is true, set `i2 = i1`; then set `i1 = i`.
    - Else if `word == word2`: set `i2 = i`.
    - If both `i1 != -1` and `i2 != -1`, update `res = min(res, abs(i1 - i2))`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def shortestWordDistance(self, wordsDict: List[str], word1: str, word2: str) -> int:
        i1 = i2 = -1
        res = len(wordsDict)
        for i, word in enumerate(wordsDict):
            if word == word1:
                if word1 == word2:
                    i2 = i1
                i1 = i
            elif word == word2:
                i2 = i

            if i1 != -1 and i2 != -1:
                res = min(res, abs(i1 - i2))
        return res
```

```java
public class Solution {
    public int shortestWordDistance(String[] wordsDict, String word1, String word2) {
        boolean same = word1.equals(word2);
        int i1 = -1, i2 = -1;
        int res = wordsDict.length;
        for (int i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i].equals(word1)) {
                if (same) {
                    i2 = i1;
                }
                i1 = i;
            } else if (wordsDict[i].equals(word2)) {
                i2 = i;
            }

            if (i1 != -1 && i2 != -1) {
                res = Math.min(res, Math.abs(i1 - i2));
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int shortestWordDistance(vector<string>& wordsDict, string word1, string word2) {
        bool same = word1 == word2;
        int i1 = -1, i2 = -1;
        int res = wordsDict.size();
        for (int i = 0; i < wordsDict.size(); i++) {
            if (wordsDict[i] == word1) {
                if (same) {
                    i2 = i1;
                }
                i1 = i;
            } else if (wordsDict[i] == word2) {
                i2 = i;
            }

            if (i1 != -1 && i2 != -1) {
                res = min(res, abs(i1 - i2));
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict, word1, word2) {
        const same = word1 === word2;
        let i1 = -1;
        let i2 = -1;
        let res = wordsDict.length;
        for (let i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i] === word1) {
                if (same) {
                    i2 = i1;
                }
                i1 = i;
            } else if (wordsDict[i] === word2) {
                i2 = i;
            }

            if (i1 !== -1 && i2 !== -1) {
                res = Math.min(res, Math.abs(i1 - i2));
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int ShortestWordDistance(string[] wordsDict, string word1, string word2) {
        bool same = word1 == word2;
        int i1 = -1, i2 = -1;
        int res = wordsDict.Length;
        for (int i = 0; i < wordsDict.Length; i++) {
            if (wordsDict[i] == word1) {
                if (same) {
                    i2 = i1;
                }
                i1 = i;
            } else if (wordsDict[i] == word2) {
                i2 = i;
            }

            if (i1 != -1 && i2 != -1) {
                res = Math.Min(res, Math.Abs(i1 - i2));
            }
        }
        return res;
    }
}
```

```go
func shortestWordDistance(wordsDict []string, word1 string, word2 string) int {
    same := word1 == word2
    i1, i2 := -1, -1
    res := len(wordsDict)
    for i, word := range wordsDict {
        if word == word1 {
            if same {
                i2 = i1
            }
            i1 = i
        } else if word == word2 {
            i2 = i
        }

        if i1 != -1 && i2 != -1 {
            d := i1 - i2
            if d < 0 {
                d = -d
            }
            if d < res {
                res = d
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun shortestWordDistance(wordsDict: Array<String>, word1: String, word2: String): Int {
        val same = word1 == word2
        var i1 = -1
        var i2 = -1
        var res = wordsDict.size
        for (i in wordsDict.indices) {
            if (wordsDict[i] == word1) {
                if (same) {
                    i2 = i1
                }
                i1 = i
            } else if (wordsDict[i] == word2) {
                i2 = i
            }

            if (i1 != -1 && i2 != -1) {
                res = minOf(res, Math.abs(i1 - i2))
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func shortestWordDistance(_ wordsDict: [String], _ word1: String, _ word2: String) -> Int {
        let same = word1 == word2
        var i1 = -1
        var i2 = -1
        var res = wordsDict.count
        for (i, word) in wordsDict.enumerated() {
            if word == word1 {
                if same {
                    i2 = i1
                }
                i1 = i
            } else if word == word2 {
                i2 = i
            }

            if i1 != -1 && i2 != -1 {
                res = min(res, abs(i1 - i2))
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_word_distance(words_dict: Vec<String>, word1: String, word2: String) -> i32 {
        let same = word1 == word2;
        let (mut i1, mut i2) = (-1i32, -1i32);
        let mut res = words_dict.len() as i32;
        for (k, word) in words_dict.iter().enumerate() {
            let i = k as i32;
            if *word == word1 {
                if same {
                    i2 = i1;
                }
                i1 = i;
            } else if *word == word2 {
                i2 = i;
            }

            if i1 != -1 && i2 != -1 {
                res = res.min((i1 - i2).abs());
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict: string[], word1: string, word2: string): number {
        const same = word1 === word2;
        let i1 = -1;
        let i2 = -1;
        let res = wordsDict.length;
        for (let i = 0; i < wordsDict.length; i++) {
            if (wordsDict[i] === word1) {
                if (same) {
                    i2 = i1;
                }
                i1 = i;
            } else if (wordsDict[i] === word2) {
                i2 = i;
            }

            if (i1 !== -1 && i2 !== -1) {
                res = Math.min(res, Math.abs(i1 - i2));
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $wordsDict$.

---

## 4. Iteration - II

### Intuition

We can simplify single-pass tracking even further to a single variable `prev` storing the index of the most recent occurrence of either `word1` or `word2`. Whenever we encounter another occurrence at index `i`, it forms a valid candidate pair with `prev` if `word1 == word2` or if `wordsDict[prev]` is the other target word. Because we scan left to right, `i - prev` is always positive and represents the closest prior occurrence of the matching word.

### Algorithm

1. Initialize `same = (word1 == word2)`, `prev = -1`, and `res = len(wordsDict)`.
2. For each index `i` and `word` in `wordsDict`:
    - If `word == word1` or `word == word2`:
        - If `prev != -1` and (`same` or `wordsDict[prev] != word`), update `res = min(res, i - prev)`.
        - Set `prev = i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def shortestWordDistance(self, wordsDict: List[str], word1: str, word2: str) -> int:
        same = word1 == word2
        prev = -1
        res = len(wordsDict)
        for i, word in enumerate(wordsDict):
            if word == word1 or word == word2:
                if prev != -1 and (same or wordsDict[prev] != word):
                    res = min(res, i - prev)
                prev = i
        return res
```

```java
public class Solution {
    public int shortestWordDistance(String[] wordsDict, String word1, String word2) {
        boolean same = word1.equals(word2);
        int prev = -1;
        int res = wordsDict.length;
        for (int i = 0; i < wordsDict.length; i++) {
            String word = wordsDict[i];
            if (word.equals(word1) || word.equals(word2)) {
                if (prev != -1 && (same || !wordsDict[prev].equals(word))) {
                    res = Math.min(res, i - prev);
                }
                prev = i;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int shortestWordDistance(vector<string>& wordsDict, string word1, string word2) {
        bool same = word1 == word2;
        int prev = -1;
        int res = wordsDict.size();
        for (int i = 0; i < wordsDict.size(); i++) {
            const string& word = wordsDict[i];
            if (word == word1 || word == word2) {
                if (prev != -1 && (same || wordsDict[prev] != word)) {
                    res = min(res, i - prev);
                }
                prev = i;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict, word1, word2) {
        const same = word1 === word2;
        let prev = -1;
        let res = wordsDict.length;
        for (let i = 0; i < wordsDict.length; i++) {
            const word = wordsDict[i];
            if (word === word1 || word === word2) {
                if (prev !== -1 && (same || wordsDict[prev] !== word)) {
                    res = Math.min(res, i - prev);
                }
                prev = i;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int ShortestWordDistance(string[] wordsDict, string word1, string word2) {
        bool same = word1 == word2;
        int prev = -1;
        int res = wordsDict.Length;
        for (int i = 0; i < wordsDict.Length; i++) {
            string word = wordsDict[i];
            if (word == word1 || word == word2) {
                if (prev != -1 && (same || wordsDict[prev] != word)) {
                    res = Math.Min(res, i - prev);
                }
                prev = i;
            }
        }
        return res;
    }
}
```

```go
func shortestWordDistance(wordsDict []string, word1 string, word2 string) int {
    same := word1 == word2
    prev := -1
    res := len(wordsDict)
    for i, word := range wordsDict {
        if word == word1 || word == word2 {
            if prev != -1 && (same || wordsDict[prev] != word) && i-prev < res {
                res = i - prev
            }
            prev = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun shortestWordDistance(wordsDict: Array<String>, word1: String, word2: String): Int {
        val same = word1 == word2
        var prev = -1
        var res = wordsDict.size
        for (i in wordsDict.indices) {
            val word = wordsDict[i]
            if (word == word1 || word == word2) {
                if (prev != -1 && (same || wordsDict[prev] != word)) {
                    res = minOf(res, i - prev)
                }
                prev = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func shortestWordDistance(_ wordsDict: [String], _ word1: String, _ word2: String) -> Int {
        let same = word1 == word2
        var prev = -1
        var res = wordsDict.count
        for (i, word) in wordsDict.enumerated() {
            if word == word1 || word == word2 {
                if prev != -1 && (same || wordsDict[prev] != word) {
                    res = min(res, i - prev)
                }
                prev = i
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn shortest_word_distance(words_dict: Vec<String>, word1: String, word2: String) -> i32 {
        let same = word1 == word2;
        let mut prev: Option<usize> = None;
        let mut res = words_dict.len();
        for (i, word) in words_dict.iter().enumerate() {
            if *word == word1 || *word == word2 {
                if let Some(p) = prev {
                    if same || words_dict[p] != *word {
                        res = res.min(i - p);
                    }
                }
                prev = Some(i);
            }
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} wordsDict
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortestWordDistance(wordsDict: string[], word1: string, word2: string): number {
        const same = word1 === word2;
        let prev = -1;
        let res = wordsDict.length;
        for (let i = 0; i < wordsDict.length; i++) {
            const word = wordsDict[i];
            if (word === word1 || word === word2) {
                if (prev !== -1 && (same || wordsDict[prev] !== word)) {
                    res = Math.min(res, i - prev);
                }
                prev = i;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $wordsDict$.

---

## Common Pitfalls

### Pairing a Word with Itself When `word1 == word2`

When `word1` and `word2` are identical, updating both `i1 = i` and `i2 = i` on the same index (or omitting `j != i` in brute force) yields a false distance of `0`. Always preserve the previous index (`i2 = i1` before `i1 = i`) or use `if / elif` with an explicit `word1 == word2` check so two distinct indices are compared.

### Computing Distance Before Two Valid Indices Exist

If `i1` and `i2` (or `prev`) start at `-1`, computing `abs(i1 - i2)` before both have been assigned treats `-1` as a real index and can corrupt `res`. Always guard the distance update with `i1 != -1 && i2 != -1` (or `prev != -1`).

### Using Separate `if` Branches Without Guarding Equal Words

Writing two independent `if (word == word1)` and `if (word == word2)` statements causes the same index to overwrite both `i1` and `i2` (or be appended to both index lists) when `word1 == word2`. Use `if / elif` together with a `same` flag so equal target words are handled deliberately.
