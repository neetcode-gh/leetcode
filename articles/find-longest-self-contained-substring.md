## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Working with substrings and indices, and mapping letters to indices with `c - 'a'`
- **Hash Maps / Arrays** - Recording the first and last position of every letter
- **Intervals** - Reasoning about a range that must contain every occurrence of the letters inside it

---

## 1. Brute Force (Try Every Substring)

### Intuition

A substring `s[l..r]` is self-contained exactly when every letter inside it has all of its occurrences inside it. For a letter `c`, that means its first occurrence is at index `l` or later and its last occurrence is at index `r` or earlier. So if we know `first[c]` and `last[c]` for every letter, we can check a substring by looking at the smallest `first` and the largest `last` among the letters it contains.

We try every start `l`, extend `r` one character at a time, and keep the smallest `first` and the largest `last` seen. The substring is self-contained when the smallest `first` is at least `l`, the largest `last` equals `r`, and the substring is not the whole string. In `"abacd"`, the substring `"abac"` has smallest first `0` and largest last `3`, which is its own end, so its length `4` is a candidate.

### Algorithm

1. Compute `first[c]` and `last[c]` for every letter by scanning `s` once.
2. Set `best = -1`.
3. For each start index `l` from `0` to `n - 1`:
    - Set `minFirst = n` and `maxLast = -1`.
    - For each end index `r` from `l` to `n - 1`:
        - Let `c = s[r]`. Update `minFirst = min(minFirst, first[c])` and `maxLast = max(maxLast, last[c])`.
        - If `minFirst >= l`, `maxLast == r` and `r - l + 1 < n`, update `best = max(best, r - l + 1)`.
4. Return `best`.

::tabs-start

```python
class Solution:
    def maxSubstringLength(self, s: str) -> int:
        n = len(s)
        first = [-1] * 26
        last = [-1] * 26

        for i, ch in enumerate(s):
            c = ord(ch) - ord('a')
            if first[c] == -1:
                first[c] = i
            last[c] = i

        best = -1
        for l in range(n):
            min_first = n
            max_last = -1
            for r in range(l, n):
                c = ord(s[r]) - ord('a')
                min_first = min(min_first, first[c])
                max_last = max(max_last, last[c])
                if min_first >= l and max_last == r and r - l + 1 < n:
                    best = max(best, r - l + 1)

        return best
```

```java
public class Solution {
    public int maxSubstringLength(String s) {
        int n = s.length();
        int[] first = new int[26];
        int[] last = new int[26];
        Arrays.fill(first, -1);

        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int l = 0; l < n; l++) {
            int minFirst = n;
            int maxLast = -1;
            for (int r = l; r < n; r++) {
                int c = s.charAt(r) - 'a';
                minFirst = Math.min(minFirst, first[c]);
                maxLast = Math.max(maxLast, last[c]);
                if (minFirst >= l && maxLast == r && r - l + 1 < n) {
                    best = Math.max(best, r - l + 1);
                }
            }
        }

        return best;
    }
}
```

```cpp
class Solution {
public:
    int maxSubstringLength(string s) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int l = 0; l < n; l++) {
            int minFirst = n;
            int maxLast = -1;
            for (int r = l; r < n; r++) {
                int c = s[r] - 'a';
                minFirst = min(minFirst, first[c]);
                maxLast = max(maxLast, last[c]);
                if (minFirst >= l && maxLast == r && r - l + 1 < n) {
                    best = max(best, r - l + 1);
                }
            }
        }

        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxSubstringLength(s) {
        const n = s.length;
        const first = new Array(26).fill(-1);
        const last = new Array(26).fill(-1);

        for (let i = 0; i < n; i++) {
            const c = s.charCodeAt(i) - 97;
            if (first[c] === -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        let best = -1;
        for (let l = 0; l < n; l++) {
            let minFirst = n;
            let maxLast = -1;
            for (let r = l; r < n; r++) {
                const c = s.charCodeAt(r) - 97;
                minFirst = Math.min(minFirst, first[c]);
                maxLast = Math.max(maxLast, last[c]);
                if (minFirst >= l && maxLast === r && r - l + 1 < n) {
                    best = Math.max(best, r - l + 1);
                }
            }
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public int MaxSubstringLength(string s) {
        int n = s.Length;
        int[] first = new int[26];
        int[] last = new int[26];
        Array.Fill(first, -1);

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int l = 0; l < n; l++) {
            int minFirst = n;
            int maxLast = -1;
            for (int r = l; r < n; r++) {
                int c = s[r] - 'a';
                minFirst = Math.Min(minFirst, first[c]);
                maxLast = Math.Max(maxLast, last[c]);
                if (minFirst >= l && maxLast == r && r - l + 1 < n) {
                    best = Math.Max(best, r - l + 1);
                }
            }
        }

        return best;
    }
}
```

```go
func maxSubstringLength(s string) int {
    n := len(s)
    first := make([]int, 26)
    last := make([]int, 26)
    for i := range first {
        first[i] = -1
        last[i] = -1
    }

    for i := 0; i < n; i++ {
        c := int(s[i] - 'a')
        if first[c] == -1 {
            first[c] = i
        }
        last[c] = i
    }

    best := -1
    for l := 0; l < n; l++ {
        minFirst := n
        maxLast := -1
        for r := l; r < n; r++ {
            c := int(s[r] - 'a')
            if first[c] < minFirst {
                minFirst = first[c]
            }
            if last[c] > maxLast {
                maxLast = last[c]
            }
            if minFirst >= l && maxLast == r && r-l+1 < n && r-l+1 > best {
                best = r - l + 1
            }
        }
    }

    return best
}
```

```kotlin
class Solution {
    fun maxSubstringLength(s: String): Int {
        val n = s.length
        val first = IntArray(26) { -1 }
        val last = IntArray(26) { -1 }

        for (i in 0 until n) {
            val c = s[i] - 'a'
            if (first[c] == -1) {
                first[c] = i
            }
            last[c] = i
        }

        var best = -1
        for (l in 0 until n) {
            var minFirst = n
            var maxLast = -1
            for (r in l until n) {
                val c = s[r] - 'a'
                minFirst = minOf(minFirst, first[c])
                maxLast = maxOf(maxLast, last[c])
                if (minFirst >= l && maxLast == r && r - l + 1 < n) {
                    best = maxOf(best, r - l + 1)
                }
            }
        }

        return best
    }
}
```

```swift
class Solution {
    func maxSubstringLength(_ s: String) -> Int {
        let chars = Array(s.utf8).map { Int($0) - 97 }
        let n = chars.count
        var first = Array(repeating: -1, count: 26)
        var last = Array(repeating: -1, count: 26)

        for i in 0..<n {
            let c = chars[i]
            if first[c] == -1 {
                first[c] = i
            }
            last[c] = i
        }

        var best = -1
        for l in 0..<n {
            var minFirst = n
            var maxLast = -1
            for r in l..<n {
                let c = chars[r]
                minFirst = min(minFirst, first[c])
                maxLast = max(maxLast, last[c])
                if minFirst >= l && maxLast == r && r - l + 1 < n {
                    best = max(best, r - l + 1)
                }
            }
        }

        return best
    }
}
```

```rust
impl Solution {
    pub fn max_substring_length(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut first = [-1i32; 26];
        let mut last = [-1i32; 26];

        for i in 0..n {
            let c = (b[i] - b'a') as usize;
            if first[c] == -1 {
                first[c] = i as i32;
            }
            last[c] = i as i32;
        }

        let mut best = -1;
        for l in 0..n as i32 {
            let mut min_first = n as i32;
            let mut max_last = -1;
            for r in l..n as i32 {
                let c = (b[r as usize] - b'a') as usize;
                min_first = min_first.min(first[c]);
                max_last = max_last.max(last[c]);
                if min_first >= l && max_last == r && r - l + 1 < n as i32 {
                    best = best.max(r - l + 1);
                }
            }
        }

        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxSubstringLength(s: string): number {
        const n = s.length;
        const first: number[] = new Array(26).fill(-1);
        const last: number[] = new Array(26).fill(-1);

        for (let i = 0; i < n; i++) {
            const c = s.charCodeAt(i) - 97;
            if (first[c] === -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        let best = -1;
        for (let l = 0; l < n; l++) {
            let minFirst = n;
            let maxLast = -1;
            for (let r = l; r < n; r++) {
                const c = s.charCodeAt(r) - 97;
                minFirst = Math.min(minFirst, first[c]);
                maxLast = Math.max(maxLast, last[c]);
                if (minFirst >= l && maxLast === r && r - l + 1 < n) {
                    best = Math.max(best, r - l + 1);
                }
            }
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`. The `first` and `last` arrays have 26 entries each.

---

## 2. Scan From Each Letter's First Occurrence

### Intuition

A self-contained substring must hold every occurrence of each letter it contains, so its first character is the first occurrence of some letter. That leaves at most 26 possible starts instead of `n`.

From a start `l`, we walk right and keep `end`, the furthest last occurrence among the letters seen so far. Every one of those occurrences must lie inside the substring, so the substring cannot end before `end`. If we reach a letter whose first occurrence is before `l`, then part of that letter lies outside to the left, and no longer substring from `l` can work, so we stop. Whenever the current index `j` equals `end`, the substring `s[l..j]` is closed under its letters, and it counts if it is shorter than the whole string.

For `"abba"` the start `1` (letter `b`) gives `end = 2` at `j = 2`, which is a valid substring of length `2`. The start `0` (letter `a`) only closes at `j = 3`, which is the whole string, so it is rejected.

### Algorithm

1. Compute `first[c]` and `last[c]` for every letter by scanning `s` once.
2. Set `best = -1`.
3. For each letter `c` that appears in `s`, let `start = first[c]` and `end = start`:
    - For `j` from `start` to `n - 1`, with `d = s[j]`:
        - If `first[d] < start`, stop scanning this start.
        - Update `end = max(end, last[d])`.
        - If `j == end` and `end - start + 1 < n`, update `best = max(best, end - start + 1)`.
4. Return `best`.

::tabs-start

```python
class Solution:
    def maxSubstringLength(self, s: str) -> int:
        n = len(s)
        first, last = {}, {}
        for i, c in enumerate(s):
            first.setdefault(c, i)
            last[c] = i

        best = -1
        for start in first.values():
            end = start
            for j in range(start, n):
                if first[s[j]] < start:
                    break
                end = max(end, last[s[j]])
                if j == end and end - start + 1 < n:
                    best = max(best, end - start + 1)

        return best
```

```java
public class Solution {
    public int maxSubstringLength(String s) {
        int n = s.length();
        int[] first = new int[26];
        int[] last = new int[26];
        Arrays.fill(first, -1);

        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1) {
                continue;
            }
            int start = first[c];
            int end = start;
            for (int j = start; j < n; j++) {
                int d = s.charAt(j) - 'a';
                if (first[d] < start) {
                    break;
                }
                end = Math.max(end, last[d]);
                if (j == end && end - start + 1 < n) {
                    best = Math.max(best, end - start + 1);
                }
            }
        }

        return best;
    }
}
```

```cpp
class Solution {
public:
    int maxSubstringLength(string s) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1) {
                continue;
            }
            int start = first[c];
            int end = start;
            for (int j = start; j < n; j++) {
                int d = s[j] - 'a';
                if (first[d] < start) {
                    break;
                }
                end = max(end, last[d]);
                if (j == end && end - start + 1 < n) {
                    best = max(best, end - start + 1);
                }
            }
        }

        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxSubstringLength(s) {
        const n = s.length;
        const first = new Array(26).fill(-1);
        const last = new Array(26).fill(-1);

        for (let i = 0; i < n; i++) {
            const c = s.charCodeAt(i) - 97;
            if (first[c] === -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        let best = -1;
        for (let c = 0; c < 26; c++) {
            if (first[c] === -1) {
                continue;
            }
            const start = first[c];
            let end = start;
            for (let j = start; j < n; j++) {
                const d = s.charCodeAt(j) - 97;
                if (first[d] < start) {
                    break;
                }
                end = Math.max(end, last[d]);
                if (j === end && end - start + 1 < n) {
                    best = Math.max(best, end - start + 1);
                }
            }
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public int MaxSubstringLength(string s) {
        int n = s.Length;
        int[] first = new int[26];
        int[] last = new int[26];
        Array.Fill(first, -1);

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        int best = -1;
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1) {
                continue;
            }
            int start = first[c];
            int end = start;
            for (int j = start; j < n; j++) {
                int d = s[j] - 'a';
                if (first[d] < start) {
                    break;
                }
                end = Math.Max(end, last[d]);
                if (j == end && end - start + 1 < n) {
                    best = Math.Max(best, end - start + 1);
                }
            }
        }

        return best;
    }
}
```

```go
func maxSubstringLength(s string) int {
    n := len(s)
    first := make([]int, 26)
    last := make([]int, 26)
    for i := range first {
        first[i] = -1
        last[i] = -1
    }

    for i := 0; i < n; i++ {
        c := int(s[i] - 'a')
        if first[c] == -1 {
            first[c] = i
        }
        last[c] = i
    }

    best := -1
    for c := 0; c < 26; c++ {
        if first[c] == -1 {
            continue
        }
        start := first[c]
        end := start
        for j := start; j < n; j++ {
            d := int(s[j] - 'a')
            if first[d] < start {
                break
            }
            if last[d] > end {
                end = last[d]
            }
            if j == end && end-start+1 < n && end-start+1 > best {
                best = end - start + 1
            }
        }
    }

    return best
}
```

```kotlin
class Solution {
    fun maxSubstringLength(s: String): Int {
        val n = s.length
        val first = IntArray(26) { -1 }
        val last = IntArray(26) { -1 }

        for (i in 0 until n) {
            val c = s[i] - 'a'
            if (first[c] == -1) {
                first[c] = i
            }
            last[c] = i
        }

        var best = -1
        for (c in 0 until 26) {
            if (first[c] == -1) {
                continue
            }
            val start = first[c]
            var end = start
            for (j in start until n) {
                val d = s[j] - 'a'
                if (first[d] < start) {
                    break
                }
                end = maxOf(end, last[d])
                if (j == end && end - start + 1 < n) {
                    best = maxOf(best, end - start + 1)
                }
            }
        }

        return best
    }
}
```

```swift
class Solution {
    func maxSubstringLength(_ s: String) -> Int {
        let chars = Array(s.utf8).map { Int($0) - 97 }
        let n = chars.count
        var first = Array(repeating: -1, count: 26)
        var last = Array(repeating: -1, count: 26)

        for i in 0..<n {
            let c = chars[i]
            if first[c] == -1 {
                first[c] = i
            }
            last[c] = i
        }

        var best = -1
        for c in 0..<26 {
            if first[c] == -1 {
                continue
            }
            let start = first[c]
            var end = start
            for j in start..<n {
                let d = chars[j]
                if first[d] < start {
                    break
                }
                end = max(end, last[d])
                if j == end && end - start + 1 < n {
                    best = max(best, end - start + 1)
                }
            }
        }

        return best
    }
}
```

```rust
impl Solution {
    pub fn max_substring_length(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len();
        let mut first = [-1i32; 26];
        let mut last = [-1i32; 26];

        for i in 0..n {
            let c = (b[i] - b'a') as usize;
            if first[c] == -1 {
                first[c] = i as i32;
            }
            last[c] = i as i32;
        }

        let mut best = -1;
        for c in 0..26 {
            if first[c] == -1 {
                continue;
            }
            let start = first[c];
            let mut end = start;
            for j in start..n as i32 {
                let d = (b[j as usize] - b'a') as usize;
                if first[d] < start {
                    break;
                }
                end = end.max(last[d]);
                if j == end && end - start + 1 < n as i32 {
                    best = best.max(end - start + 1);
                }
            }
        }

        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    maxSubstringLength(s: string): number {
        const n = s.length;
        const first: number[] = new Array(26).fill(-1);
        const last: number[] = new Array(26).fill(-1);

        for (let i = 0; i < n; i++) {
            const c = s.charCodeAt(i) - 97;
            if (first[c] === -1) {
                first[c] = i;
            }
            last[c] = i;
        }

        let best = -1;
        for (let c = 0; c < 26; c++) {
            if (first[c] === -1) {
                continue;
            }
            const start = first[c];
            let end = start;
            for (let j = start; j < n; j++) {
                const d = s.charCodeAt(j) - 97;
                if (first[d] < start) {
                    break;
                }
                end = Math.max(end, last[d]);
                if (j === end && end - start + 1 < n) {
                    best = Math.max(best, end - start + 1);
                }
            }
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`. There are at most 26 starts, and each scan walks at most `n` characters.

---

## Common Pitfalls

### Counting the Whole String

The whole string is always closed under its own letters, but the problem excludes it. Skipping the check `length < n` returns `n` for inputs like `"aa"` or `"abab"`, where the correct answer is `-1`.

### Ending at the First Valid Position

A substring is only valid when it contains every occurrence of each of its letters, and including a new letter can push the required end further right. In `"abacd"`, the scan from `a` is not closed at index `1` because `a` reappears at index `2`. Always extend `end` to the largest `last` seen so far and accept only when the index equals it.

### Allowing a Letter That Starts Before the Substring

If a letter inside the substring also appears to the left of the start, it is not self-contained. In `"zabcz"`, starting at `a` is fine, but the scan that reaches the second `z` must stop for any start after the first `z`. Compare each letter's `first` position against the start, not only its `last` position against the end.
