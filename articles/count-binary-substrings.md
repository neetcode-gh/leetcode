## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Iterating over characters and comparing each one with its neighbor
- **Run-Length Grouping** - Splitting a string into blocks of equal consecutive characters

---

## 1. Group Lengths in an Array

### Intuition

A valid substring has all its `0`s together and all its `1`s together, with equal counts. That means it sits across exactly one boundary between two neighboring blocks of equal characters: some `k` characters from the end of one block and `k` characters from the start of the next.

If we split the string into blocks and record their lengths, then for two adjacent blocks of lengths `a` and `b`, we can pick any `k` from `1` to `min(a, b)`, which gives `min(a, b)` valid substrings. Summing over every pair of adjacent blocks gives the answer. For `"0011100"` the block lengths are `[2, 3, 2]`, so the answer is `min(2, 3) + min(3, 2) = 4`.

### Algorithm

1. Build an array `groups`. Walk through `s`, and whenever `s[i]` equals `s[i - 1]` increase the last entry by `1`, otherwise append a new entry `1`.
2. Initialize `res = 0`.
3. For each index `i` from `1` to `len(groups) - 1`, add `min(groups[i - 1], groups[i])` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countBinarySubstrings(self, s: str) -> int:
        groups = [1]

        for i in range(1, len(s)):
            if s[i] == s[i - 1]:
                groups[-1] += 1
            else:
                groups.append(1)

        res = 0
        for i in range(1, len(groups)):
            res += min(groups[i - 1], groups[i])

        return res
```

```java
public class Solution {
    public int countBinarySubstrings(String s) {
        List<Integer> groups = new ArrayList<>();
        groups.add(1);

        for (int i = 1; i < s.length(); i++) {
            if (s.charAt(i) == s.charAt(i - 1)) {
                groups.set(groups.size() - 1, groups.get(groups.size() - 1) + 1);
            } else {
                groups.add(1);
            }
        }

        int res = 0;
        for (int i = 1; i < groups.size(); i++) {
            res += Math.min(groups.get(i - 1), groups.get(i));
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countBinarySubstrings(string s) {
        vector<int> groups = {1};

        for (int i = 1; i < (int)s.size(); i++) {
            if (s[i] == s[i - 1]) {
                groups.back()++;
            } else {
                groups.push_back(1);
            }
        }

        int res = 0;
        for (int i = 1; i < (int)groups.size(); i++) {
            res += min(groups[i - 1], groups[i]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countBinarySubstrings(s) {
        const groups = [1];

        for (let i = 1; i < s.length; i++) {
            if (s[i] === s[i - 1]) {
                groups[groups.length - 1]++;
            } else {
                groups.push(1);
            }
        }

        let res = 0;
        for (let i = 1; i < groups.length; i++) {
            res += Math.min(groups[i - 1], groups[i]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountBinarySubstrings(string s) {
        List<int> groups = new List<int> { 1 };

        for (int i = 1; i < s.Length; i++) {
            if (s[i] == s[i - 1]) {
                groups[groups.Count - 1]++;
            } else {
                groups.Add(1);
            }
        }

        int res = 0;
        for (int i = 1; i < groups.Count; i++) {
            res += Math.Min(groups[i - 1], groups[i]);
        }

        return res;
    }
}
```

```go
func countBinarySubstrings(s string) int {
    groups := []int{1}

    for i := 1; i < len(s); i++ {
        if s[i] == s[i-1] {
            groups[len(groups)-1]++
        } else {
            groups = append(groups, 1)
        }
    }

    res := 0
    for i := 1; i < len(groups); i++ {
        if groups[i-1] < groups[i] {
            res += groups[i-1]
        } else {
            res += groups[i]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countBinarySubstrings(s: String): Int {
        val groups = mutableListOf(1)

        for (i in 1 until s.length) {
            if (s[i] == s[i - 1]) {
                groups[groups.size - 1]++
            } else {
                groups.add(1)
            }
        }

        var res = 0
        for (i in 1 until groups.size) {
            res += minOf(groups[i - 1], groups[i])
        }

        return res
    }
}
```

```swift
class Solution {
    func countBinarySubstrings(_ s: String) -> Int {
        let chars = Array(s)
        var groups = [1]

        for i in 1..<chars.count {
            if chars[i] == chars[i - 1] {
                groups[groups.count - 1] += 1
            } else {
                groups.append(1)
            }
        }

        var res = 0
        for i in 1..<groups.count {
            res += min(groups[i - 1], groups[i])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_binary_substrings(s: String) -> i32 {
        let chars = s.as_bytes();
        let mut groups: Vec<i32> = vec![1];

        for i in 1..chars.len() {
            if chars[i] == chars[i - 1] {
                *groups.last_mut().unwrap() += 1;
            } else {
                groups.push(1);
            }
        }

        let mut res = 0;
        for i in 1..groups.len() {
            res += groups[i - 1].min(groups[i]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countBinarySubstrings(s: string): number {
        const groups: number[] = [1];

        for (let i = 1; i < s.length; i++) {
            if (s[i] === s[i - 1]) {
                groups[groups.length - 1]++;
            } else {
                groups.push(1);
            }
        }

        let res = 0;
        for (let i = 1; i < groups.length; i++) {
            res += Math.min(groups[i - 1], groups[i]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Two Running Counters

### Intuition

The array of block lengths is only ever read two entries at a time, so we do not need to store it. Keep `cur`, the length of the block we are currently inside, and `prev`, the length of the block just before it. When the character changes, the block that just ended is finished, so we add `min(prev, cur)` to the answer, then shift: the finished block becomes `prev` and a new block of length `1` begins.

After the loop the last block has not been paired with its predecessor yet, so we add one final `min(prev, cur)`.

### Algorithm

1. Initialize `res = 0`, `prev = 0` and `cur = 1`.
2. For each index `i` from `1` to `n - 1`:
    - If `s[i] == s[i - 1]`, increment `cur`.
    - Otherwise, add `min(prev, cur)` to `res`, set `prev = cur` and reset `cur = 1`.
3. Add `min(prev, cur)` to `res` for the last block and return it.

::tabs-start

```python
class Solution:
    def countBinarySubstrings(self, s: str) -> int:
        res = 0
        prev, cur = 0, 1

        for i in range(1, len(s)):
            if s[i] == s[i - 1]:
                cur += 1
            else:
                res += min(prev, cur)
                prev, cur = cur, 1

        return res + min(prev, cur)
```

```java
public class Solution {
    public int countBinarySubstrings(String s) {
        int res = 0, prev = 0, cur = 1;

        for (int i = 1; i < s.length(); i++) {
            if (s.charAt(i) == s.charAt(i - 1)) {
                cur++;
            } else {
                res += Math.min(prev, cur);
                prev = cur;
                cur = 1;
            }
        }

        return res + Math.min(prev, cur);
    }
}
```

```cpp
class Solution {
public:
    int countBinarySubstrings(string s) {
        int res = 0, prev = 0, cur = 1;

        for (int i = 1; i < (int)s.size(); i++) {
            if (s[i] == s[i - 1]) {
                cur++;
            } else {
                res += min(prev, cur);
                prev = cur;
                cur = 1;
            }
        }

        return res + min(prev, cur);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countBinarySubstrings(s) {
        let res = 0, prev = 0, cur = 1;

        for (let i = 1; i < s.length; i++) {
            if (s[i] === s[i - 1]) {
                cur++;
            } else {
                res += Math.min(prev, cur);
                prev = cur;
                cur = 1;
            }
        }

        return res + Math.min(prev, cur);
    }
}
```

```csharp
public class Solution {
    public int CountBinarySubstrings(string s) {
        int res = 0, prev = 0, cur = 1;

        for (int i = 1; i < s.Length; i++) {
            if (s[i] == s[i - 1]) {
                cur++;
            } else {
                res += Math.Min(prev, cur);
                prev = cur;
                cur = 1;
            }
        }

        return res + Math.Min(prev, cur);
    }
}
```

```go
func countBinarySubstrings(s string) int {
    res, prev, cur := 0, 0, 1

    for i := 1; i < len(s); i++ {
        if s[i] == s[i-1] {
            cur++
        } else {
            res += min(prev, cur)
            prev = cur
            cur = 1
        }
    }

    return res + min(prev, cur)
}
```

```kotlin
class Solution {
    fun countBinarySubstrings(s: String): Int {
        var res = 0
        var prev = 0
        var cur = 1

        for (i in 1 until s.length) {
            if (s[i] == s[i - 1]) {
                cur++
            } else {
                res += minOf(prev, cur)
                prev = cur
                cur = 1
            }
        }

        return res + minOf(prev, cur)
    }
}
```

```swift
class Solution {
    func countBinarySubstrings(_ s: String) -> Int {
        let chars = Array(s)
        var res = 0, prev = 0, cur = 1

        for i in 1..<chars.count {
            if chars[i] == chars[i - 1] {
                cur += 1
            } else {
                res += min(prev, cur)
                prev = cur
                cur = 1
            }
        }

        return res + min(prev, cur)
    }
}
```

```rust
impl Solution {
    pub fn count_binary_substrings(s: String) -> i32 {
        let chars = s.as_bytes();
        let (mut res, mut prev, mut cur) = (0, 0, 1);

        for i in 1..chars.len() {
            if chars[i] == chars[i - 1] {
                cur += 1;
            } else {
                res += prev.min(cur);
                prev = cur;
                cur = 1;
            }
        }

        res + prev.min(cur)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    countBinarySubstrings(s: string): number {
        let res = 0, prev = 0, cur = 1;

        for (let i = 1; i < s.length; i++) {
            if (s[i] === s[i - 1]) {
                cur++;
            } else {
                res += Math.min(prev, cur);
                prev = cur;
                cur = 1;
            }
        }

        return res + Math.min(prev, cur);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Counting Every Substring with Equal Counts

Equal numbers of `0`s and `1`s are not enough. In `"1010"` the whole string has two of each, but the characters alternate, so it is not valid. Each valid substring must lie across exactly one boundary between two blocks, which is why only adjacent block lengths matter.

### Forgetting the Last Block

The running-counter loop only adds to `res` when the character changes. The final block never triggers a change, so its pairing with the previous block must be added after the loop. Without it, `"01"` would return `0` instead of `1`.

### Using the Sum Instead of the Minimum

Two adjacent blocks of lengths `a` and `b` contribute `min(a, b)` substrings, not `a + b` or `a * b`. A longer block can only match as many characters as the shorter neighbor offers.

### Resetting the Block Length to Zero

When the character changes, the new block already contains the current character, so `cur` must restart at `1`, not `0`. Starting from `0` undercounts every block by one.
