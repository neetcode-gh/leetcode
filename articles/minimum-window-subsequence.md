## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Subsequences vs. Substrings** - Understanding that subsequences preserve relative order without requiring adjacency, while substrings must be contiguous
- **2-D Dynamic Programming** - Formulating string matching DP tables and optimizing space from 2-D to 1-D
- **Two Pointers** - Scanning forward and backward over a string to shrink candidate windows

---

## 1. Dynamic Programming (Bottom-Up 2D)

### Intuition

To minimize the length of a substring ending at index `i - 1` in `s1` that contains `s2` as a subsequence, we want its **starting index** in `s1` to be as large (far right) as possible.

Define `dp[i][j]` as the largest starting index in `s1` such that the substring `s1[dp[i][j] .. i - 1]` contains the prefix `s2[0 .. j - 1]` as a subsequence, or `-1` if no such substring exists.

- For `j == 0`, an empty prefix of `s2` is matched by the empty substring starting at `i`, so `dp[i][0] = i`.
- If `s1[i - 1] == s2[j - 1]`, we can extend the best starting index for `s2[0 .. j - 2]` using `s1[0 .. i - 2]`, so `dp[i][j] = dp[i - 1][j - 1]`.
- Otherwise, `s1[i - 1]` cannot match `s2[j - 1]`, so we carry over the best starting index found before `i - 1`: `dp[i][j] = dp[i - 1][j]`.

Whenever `dp[i][m] != -1`, we have a valid window of length `i - dp[i][m]` starting at `dp[i][m]`. Because we scan `i` from left to right and update only on a strict length improvement (`<`), ties automatically keep the leftmost starting index. If we ever find a window of length `m`, we can stop immediately because no shorter valid window can exist.

### Algorithm

1. Let `n = len(s1)` and `m = len(s2)`. Create an `(n + 1) x (m + 1)` table `dp` initialized to `-1`.
2. For every `i` from `0` to `n`, set `dp[i][0] = i`.
3. Initialize `bestLen = n + 1` and `bestStart = 0`.
4. For `i` from `1` to `n`:
   - For `j` from `1` to `m`:
     - If `s1[i - 1] == s2[j - 1]`, set `dp[i][j] = dp[i - 1][j - 1]`.
     - Else set `dp[i][j] = dp[i - 1][j]`.
   - If `dp[i][m] != -1` and `i - dp[i][m] < bestLen`:
     - Set `bestLen = i - dp[i][m]` and `bestStart = dp[i][m]`.
     - If `bestLen == m`, break early.
5. Return `""` if `bestLen > n`, otherwise return `s1[bestStart .. bestStart + bestLen]`.

::tabs-start

```python
class Solution:
    def minWindow(self, s1: str, s2: str) -> str:
        n, m = len(s1), len(s2)
        dp = [[-1] * (m + 1) for _ in range(n + 1)]
        for i in range(n + 1):
            dp[i][0] = i

        best_len = n + 1
        best_start = 0

        for i in range(1, n + 1):
            c = s1[i - 1]
            prev = dp[i - 1]
            curr = dp[i]
            for j in range(1, m + 1):
                curr[j] = prev[j - 1] if c == s2[j - 1] else prev[j]
            if curr[m] != -1 and i - curr[m] < best_len:
                best_len = i - curr[m]
                best_start = curr[m]
                if best_len == m:
                    break

        return "" if best_len > n else s1[best_start : best_start + best_len]
```

```java
class Solution {
    public String minWindow(String s1, String s2) {
        int n = s1.length();
        int m = s2.length();
        int[][] dp = new int[n + 1][m + 1];
        for (int i = 0; i <= n; i++) {
            Arrays.fill(dp[i], -1);
            dp[i][0] = i;
        }

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1.charAt(i - 1) == s2.charAt(j - 1)) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
            if (dp[i][m] != -1 && i - dp[i][m] < bestLen) {
                bestLen = i - dp[i][m];
                bestStart = dp[i][m];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.substring(bestStart, bestStart + bestLen);
    }
}
```

```cpp
class Solution {
public:
    string minWindow(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
        for (int i = 0; i <= n; i++) {
            dp[i][0] = i;
        }

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
            if (dp[i][m] != -1 && i - dp[i][m] < bestLen) {
                bestLen = i - dp[i][m];
                bestStart = dp[i][m];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.substr(bestStart, bestLen);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1, s2) {
        const n = s1.length;
        const m = s2.length;
        const dp = Array.from({ length: n + 1 }, () => Array(m + 1).fill(-1));
        for (let i = 0; i <= n; i++) {
            dp[i][0] = i;
        }

        let bestLen = n + 1;
        let bestStart = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = 1; j <= m; j++) {
                if (s1[i - 1] === s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
            if (dp[i][m] !== -1 && i - dp[i][m] < bestLen) {
                bestLen = i - dp[i][m];
                bestStart = dp[i][m];
                if (bestLen === m) {
                    break;
                }
            }
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

```csharp
public class Solution {
    public string MinWindow(string s1, string s2) {
        int n = s1.Length;
        int m = s2.Length;
        int[,] dp = new int[n + 1, m + 1];
        for (int i = 0; i <= n; i++) {
            dp[i, 0] = i;
            for (int j = 1; j <= m; j++) {
                dp[i, j] = -1;
            }
        }

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i, j] = dp[i - 1, j - 1];
                } else {
                    dp[i, j] = dp[i - 1, j];
                }
            }
            if (dp[i, m] != -1 && i - dp[i, m] < bestLen) {
                bestLen = i - dp[i, m];
                bestStart = dp[i, m];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.Substring(bestStart, bestLen);
    }
}
```

```go
func minWindow(s1, s2 string) string {
    n, m := len(s1), len(s2)
    dp := make([][]int, n+1)
    for i := 0; i <= n; i++ {
        dp[i] = make([]int, m+1)
        dp[i][0] = i
        for j := 1; j <= m; j++ {
            dp[i][j] = -1
        }
    }

    bestLen, bestStart := n+1, 0
    for i := 1; i <= n; i++ {
        for j := 1; j <= m; j++ {
            if s1[i-1] == s2[j-1] {
                dp[i][j] = dp[i-1][j-1]
            } else {
                dp[i][j] = dp[i-1][j]
            }
        }
        if dp[i][m] != -1 && i-dp[i][m] < bestLen {
            bestLen = i - dp[i][m]
            bestStart = dp[i][m]
            if bestLen == m {
                break
            }
        }
    }

    if bestLen > n {
        return ""
    }
    return s1[bestStart : bestStart+bestLen]
}
```

```kotlin
class Solution {
    fun minWindow(s1: String, s2: String): String {
        val n = s1.length
        val m = s2.length
        val dp = Array(n + 1) { IntArray(m + 1) { -1 } }
        for (i in 0..n) {
            dp[i][0] = i
        }

        var bestLen = n + 1
        var bestStart = 0

        for (i in 1..n) {
            for (j in 1..m) {
                dp[i][j] = if (s1[i - 1] == s2[j - 1]) {
                    dp[i - 1][j - 1]
                } else {
                    dp[i - 1][j]
                }
            }
            if (dp[i][m] != -1 && i - dp[i][m] < bestLen) {
                bestLen = i - dp[i][m]
                bestStart = dp[i][m]
                if (bestLen == m) {
                    break
                }
            }
        }

        return if (bestLen > n) "" else s1.substring(bestStart, bestStart + bestLen)
    }
}
```

```swift
class Solution {
    func minWindow(_ s1: String, _ s2: String) -> String {
        let a = Array(s1.utf8)
        let b = Array(s2.utf8)
        let n = a.count
        let m = b.count
        var dp = Array(repeating: Array(repeating: -1, count: m + 1), count: n + 1)
        for i in 0...n {
            dp[i][0] = i
        }

        var bestLen = n + 1
        var bestStart = 0

        for i in 1...n {
            for j in 1...m {
                if a[i - 1] == b[j - 1] {
                    dp[i][j] = dp[i - 1][j - 1]
                } else {
                    dp[i][j] = dp[i - 1][j]
                }
            }
            if dp[i][m] != -1 && i - dp[i][m] < bestLen {
                bestLen = i - dp[i][m]
                bestStart = dp[i][m]
                if bestLen == m {
                    break
                }
            }
        }

        return bestLen > n ? "" : String(decoding: a[bestStart..<(bestStart + bestLen)], as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn min_window(s1: String, s2: String) -> String {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let n = a.len();
        let m = b.len();
        let mut dp = vec![vec![-1i32; m + 1]; n + 1];
        for i in 0..=n {
            dp[i][0] = i as i32;
        }

        let mut best_len = n + 1;
        let mut best_start = 0;

        for i in 1..=n {
            for j in 1..=m {
                dp[i][j] = if a[i - 1] == b[j - 1] {
                    dp[i - 1][j - 1]
                } else {
                    dp[i - 1][j]
                };
            }
            if dp[i][m] != -1 {
                let start = dp[i][m] as usize;
                if i - start < best_len {
                    best_len = i - start;
                    best_start = start;
                    if best_len == m {
                        break;
                    }
                }
            }
        }

        if best_len > n {
            String::new()
        } else {
            s1[best_start..best_start + best_len].to_string()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1: string, s2: string): string {
        const n = s1.length;
        const m = s2.length;
        const dp: number[][] = Array.from({ length: n + 1 }, () =>
            Array(m + 1).fill(-1),
        );
        for (let i = 0; i <= n; i++) {
            dp[i][0] = i;
        }

        let bestLen = n + 1;
        let bestStart = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = 1; j <= m; j++) {
                if (s1[i - 1] === s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
            if (dp[i][m] !== -1 && i - dp[i][m] < bestLen) {
                bestLen = i - dp[i][m];
                bestStart = dp[i][m];
                if (bestLen === m) {
                    break;
                }
            }
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n \cdot m)$

> Where $n$ is the length of `s1` and $m$ is the length of `s2`.

---

## 2. Dynamic Programming (Space-Optimized)

### Intuition

Notice that row `i` of the 2D table only reads `dp[i - 1][j - 1]` and `dp[i - 1][j]`. By collapsing `dp` into a single 1D array of length `m` (where `dp[j]` stores the largest starting index for matching `s2[0 .. j]`) and updating `j` **backwards** from `m - 1` down to `0`, `dp[j - 1]` still holds its value from the previous character of `s1`.

When `s1[i] != s2[j]`, `dp[j]` simply stays unchanged. When `s1[i] == s2[j]`, `dp[j]` becomes `i` if `j == 0`, else `dp[j - 1]`. Whenever `s1[i] == s2[m - 1]` and `dp[m - 1] != -1`, we check whether `s1[dp[m - 1] .. i]` improves our shortest window.

### Algorithm

1. Initialize a 1D array `dp` of length `m` filled with `-1`, along with `bestLen = n + 1` and `bestStart = 0`.
2. For each index `i` from `0` to `n - 1`:
   - Loop `j` from `m - 1` down to `0`:
     - If `s1[i] == s2[j]`, set `dp[j] = i` if `j == 0`, else `dp[j - 1]`.
   - If `s1[i] == s2[m - 1]` and `dp[m - 1] != -1`:
     - If `i - dp[m - 1] + 1 < bestLen`, update `bestLen = i - dp[m - 1] + 1` and `bestStart = dp[m - 1]`.
     - If `bestLen == m`, break early.
3. Return `""` if `bestLen > n`, otherwise return `s1[bestStart .. bestStart + bestLen]`.

::tabs-start

```python
class Solution:
    def minWindow(self, s1: str, s2: str) -> str:
        n, m = len(s1), len(s2)
        dp = [-1] * m
        best_len = n + 1
        best_start = 0

        for i, c in enumerate(s1):
            for j in range(m - 1, -1, -1):
                if c == s2[j]:
                    dp[j] = i if j == 0 else dp[j - 1]
            if c == s2[-1] and dp[-1] != -1 and i - dp[-1] + 1 < best_len:
                best_len = i - dp[-1] + 1
                best_start = dp[-1]
                if best_len == m:
                    break

        return "" if best_len > n else s1[best_start : best_start + best_len]
```

```java
class Solution {
    public String minWindow(String s1, String s2) {
        int n = s1.length();
        int m = s2.length();
        int[] dp = new int[m];
        Arrays.fill(dp, -1);

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 0; i < n; i++) {
            char c = s1.charAt(i);
            for (int j = m - 1; j >= 0; j--) {
                if (c == s2.charAt(j)) {
                    dp[j] = (j == 0) ? i : dp[j - 1];
                }
            }
            if (c == s2.charAt(m - 1) && dp[m - 1] != -1 && i - dp[m - 1] + 1 < bestLen) {
                bestLen = i - dp[m - 1] + 1;
                bestStart = dp[m - 1];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.substring(bestStart, bestStart + bestLen);
    }
}
```

```cpp
class Solution {
public:
    string minWindow(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        vector<int> dp(m, -1);

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 0; i < n; i++) {
            for (int j = m - 1; j >= 0; j--) {
                if (s1[i] == s2[j]) {
                    dp[j] = (j == 0) ? i : dp[j - 1];
                }
            }
            if (s1[i] == s2[m - 1] && dp[m - 1] != -1 && i - dp[m - 1] + 1 < bestLen) {
                bestLen = i - dp[m - 1] + 1;
                bestStart = dp[m - 1];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.substr(bestStart, bestLen);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1, s2) {
        const n = s1.length;
        const m = s2.length;
        const dp = Array(m).fill(-1);

        let bestLen = n + 1;
        let bestStart = 0;

        for (let i = 0; i < n; i++) {
            for (let j = m - 1; j >= 0; j--) {
                if (s1[i] === s2[j]) {
                    dp[j] = j === 0 ? i : dp[j - 1];
                }
            }
            if (
                s1[i] === s2[m - 1] &&
                dp[m - 1] !== -1 &&
                i - dp[m - 1] + 1 < bestLen
            ) {
                bestLen = i - dp[m - 1] + 1;
                bestStart = dp[m - 1];
                if (bestLen === m) {
                    break;
                }
            }
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

```csharp
public class Solution {
    public string MinWindow(string s1, string s2) {
        int n = s1.Length;
        int m = s2.Length;
        int[] dp = new int[m];
        for (int j = 0; j < m; j++) {
            dp[j] = -1;
        }

        int bestLen = n + 1;
        int bestStart = 0;

        for (int i = 0; i < n; i++) {
            for (int j = m - 1; j >= 0; j--) {
                if (s1[i] == s2[j]) {
                    dp[j] = (j == 0) ? i : dp[j - 1];
                }
            }
            if (s1[i] == s2[m - 1] && dp[m - 1] != -1 && i - dp[m - 1] + 1 < bestLen) {
                bestLen = i - dp[m - 1] + 1;
                bestStart = dp[m - 1];
                if (bestLen == m) {
                    break;
                }
            }
        }

        return bestLen > n ? "" : s1.Substring(bestStart, bestLen);
    }
}
```

```go
func minWindow(s1, s2 string) string {
    n, m := len(s1), len(s2)
    dp := make([]int, m)
    for j := range dp {
        dp[j] = -1
    }

    bestLen, bestStart := n+1, 0
    for i := 0; i < n; i++ {
        for j := m - 1; j >= 0; j-- {
            if s1[i] == s2[j] {
                if j == 0 {
                    dp[j] = i
                } else {
                    dp[j] = dp[j-1]
                }
            }
        }
        if s1[i] == s2[m-1] && dp[m-1] != -1 && i-dp[m-1]+1 < bestLen {
            bestLen = i - dp[m-1] + 1
            bestStart = dp[m-1]
            if bestLen == m {
                break
            }
        }
    }

    if bestLen > n {
        return ""
    }
    return s1[bestStart : bestStart+bestLen]
}
```

```kotlin
class Solution {
    fun minWindow(s1: String, s2: String): String {
        val n = s1.length
        val m = s2.length
        val dp = IntArray(m) { -1 }

        var bestLen = n + 1
        var bestStart = 0

        for (i in 0 until n) {
            for (j in m - 1 downTo 0) {
                if (s1[i] == s2[j]) {
                    dp[j] = if (j == 0) i else dp[j - 1]
                }
            }
            if (s1[i] == s2[m - 1] && dp[m - 1] != -1 && i - dp[m - 1] + 1 < bestLen) {
                bestLen = i - dp[m - 1] + 1
                bestStart = dp[m - 1]
                if (bestLen == m) {
                    break
                }
            }
        }

        return if (bestLen > n) "" else s1.substring(bestStart, bestStart + bestLen)
    }
}
```

```swift
class Solution {
    func minWindow(_ s1: String, _ s2: String) -> String {
        let a = Array(s1.utf8)
        let b = Array(s2.utf8)
        let n = a.count
        let m = b.count
        var dp = Array(repeating: -1, count: m)

        var bestLen = n + 1
        var bestStart = 0

        for i in 0..<n {
            for j in stride(from: m - 1, through: 0, by: -1) {
                if a[i] == b[j] {
                    dp[j] = (j == 0) ? i : dp[j - 1]
                }
            }
            if a[i] == b[m - 1] && dp[m - 1] != -1 && i - dp[m - 1] + 1 < bestLen {
                bestLen = i - dp[m - 1] + 1
                bestStart = dp[m - 1]
                if bestLen == m {
                    break
                }
            }
        }

        return bestLen > n ? "" : String(decoding: a[bestStart..<(bestStart + bestLen)], as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn min_window(s1: String, s2: String) -> String {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let n = a.len();
        let m = b.len();
        let mut dp = vec![-1i32; m];

        let mut best_len = n + 1;
        let mut best_start = 0;

        for i in 0..n {
            for j in (0..m).rev() {
                if a[i] == b[j] {
                    dp[j] = if j == 0 { i as i32 } else { dp[j - 1] };
                }
            }
            if a[i] == b[m - 1] && dp[m - 1] != -1 {
                let start = dp[m - 1] as usize;
                if i - start + 1 < best_len {
                    best_len = i - start + 1;
                    best_start = start;
                    if best_len == m {
                        break;
                    }
                }
            }
        }

        if best_len > n {
            String::new()
        } else {
            s1[best_start..best_start + best_len].to_string()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1: string, s2: string): string {
        const n = s1.length;
        const m = s2.length;
        const dp: number[] = Array(m).fill(-1);

        let bestLen = n + 1;
        let bestStart = 0;

        for (let i = 0; i < n; i++) {
            for (let j = m - 1; j >= 0; j--) {
                if (s1[i] === s2[j]) {
                    dp[j] = j === 0 ? i : dp[j - 1];
                }
            }
            if (
                s1[i] === s2[m - 1] &&
                dp[m - 1] !== -1 &&
                i - dp[m - 1] + 1 < bestLen
            ) {
                bestLen = i - dp[m - 1] + 1;
                bestStart = dp[m - 1];
                if (bestLen === m) {
                    break;
                }
            }
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `s1` and $m$ is the length of `s2`.

---

## 3. Two Pointers (Forward & Backward Scan)

### Intuition

We can eliminate all auxiliary DP memory by alternating between two greedy scans:

1. **Forward scan**: Starting from the current index `i`, advance through `s1` until we have matched all characters of `s2` in order, landing at the earliest possible end index `end`. If we reach the end of `s1` before matching `s2`, no more valid windows exist.
2. **Backward scan**: Starting from `end`, walk backwards through `s1` matching `s2` in reverse (`s2[m - 1]` down to `s2[0]`). This finds the **rightmost** starting index `start` for a valid subsequence ending at `end`, producing the shortest window ending at `end`.

After recording `[start, end]`, we stop early if its length equals `m`, or resume the next forward scan at `start + 1` so we never miss an overlapping shorter window that begins inside `(start, end]`.

### Algorithm

1. Initialize `i = 0`, `bestLen = n + 1`, and `bestStart = 0`.
2. While `i < n`:
   - Set `j = 0`. Advance `i` through `s1`; whenever `s1[i] == s2[j]`, increment `j` and break immediately if `j == m`.
   - If `j < m`, break out of the outer loop since no further subsequence exists.
   - Record `end = i`.
   - Scan backward from `k = end + 1` with `j = m`: while `j > 0`, decrement `k`, and if `s1[k] == s2[j - 1]`, decrement `j`.
   - Now `start = k` is the tightest start for `end`. If `end - start + 1 < bestLen`, update `bestLen = end - start + 1` and `bestStart = start`, and break early if `bestLen == m`.
   - Set `i = start + 1` to search for the next candidate window.
3. Return `""` if `bestLen > n`, otherwise return `s1[bestStart .. bestStart + bestLen]`.

::tabs-start

```python
class Solution:
    def minWindow(self, s1: str, s2: str) -> str:
        n, m = len(s1), len(s2)
        best_len = n + 1
        best_start = 0
        i = 0

        while i < n:
            j = 0
            while i < n:
                if s1[i] == s2[j]:
                    j += 1
                    if j == m:
                        break
                i += 1

            if j < m:
                break

            end = i
            k = end + 1
            while j > 0:
                k -= 1
                if s1[k] == s2[j - 1]:
                    j -= 1

            start = k
            if end - start + 1 < best_len:
                best_len = end - start + 1
                best_start = start
                if best_len == m:
                    break

            i = start + 1

        return "" if best_len > n else s1[best_start : best_start + best_len]
```

```java
class Solution {
    public String minWindow(String s1, String s2) {
        int n = s1.length();
        int m = s2.length();
        int bestLen = n + 1;
        int bestStart = 0;
        int i = 0;

        while (i < n) {
            int j = 0;
            while (i < n) {
                if (s1.charAt(i) == s2.charAt(j)) {
                    j++;
                    if (j == m) {
                        break;
                    }
                }
                i++;
            }

            if (j < m) {
                break;
            }

            int end = i;
            int k = end + 1;
            while (j > 0) {
                k--;
                if (s1.charAt(k) == s2.charAt(j - 1)) {
                    j--;
                }
            }

            int start = k;
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1;
                bestStart = start;
                if (bestLen == m) {
                    break;
                }
            }

            i = start + 1;
        }

        return bestLen > n ? "" : s1.substring(bestStart, bestStart + bestLen);
    }
}
```

```cpp
class Solution {
public:
    string minWindow(string s1, string s2) {
        int n = s1.size();
        int m = s2.size();
        int bestLen = n + 1;
        int bestStart = 0;
        int i = 0;

        while (i < n) {
            int j = 0;
            while (i < n) {
                if (s1[i] == s2[j]) {
                    j++;
                    if (j == m) {
                        break;
                    }
                }
                i++;
            }

            if (j < m) {
                break;
            }

            int end = i;
            int k = end + 1;
            while (j > 0) {
                k--;
                if (s1[k] == s2[j - 1]) {
                    j--;
                }
            }

            int start = k;
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1;
                bestStart = start;
                if (bestLen == m) {
                    break;
                }
            }

            i = start + 1;
        }

        return bestLen > n ? "" : s1.substr(bestStart, bestLen);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1, s2) {
        const n = s1.length;
        const m = s2.length;
        let bestLen = n + 1;
        let bestStart = 0;
        let i = 0;

        while (i < n) {
            let j = 0;
            while (i < n) {
                if (s1[i] === s2[j]) {
                    j++;
                    if (j === m) {
                        break;
                    }
                }
                i++;
            }

            if (j < m) {
                break;
            }

            const end = i;
            let k = end + 1;
            while (j > 0) {
                k--;
                if (s1[k] === s2[j - 1]) {
                    j--;
                }
            }

            const start = k;
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1;
                bestStart = start;
                if (bestLen === m) {
                    break;
                }
            }

            i = start + 1;
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

```csharp
public class Solution {
    public string MinWindow(string s1, string s2) {
        int n = s1.Length;
        int m = s2.Length;
        int bestLen = n + 1;
        int bestStart = 0;
        int i = 0;

        while (i < n) {
            int j = 0;
            while (i < n) {
                if (s1[i] == s2[j]) {
                    j++;
                    if (j == m) {
                        break;
                    }
                }
                i++;
            }

            if (j < m) {
                break;
            }

            int end = i;
            int k = end + 1;
            while (j > 0) {
                k--;
                if (s1[k] == s2[j - 1]) {
                    j--;
                }
            }

            int start = k;
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1;
                bestStart = start;
                if (bestLen == m) {
                    break;
                }
            }

            i = start + 1;
        }

        return bestLen > n ? "" : s1.Substring(bestStart, bestLen);
    }
}
```

```go
func minWindow(s1, s2 string) string {
    n, m := len(s1), len(s2)
    bestLen, bestStart := n+1, 0
    i := 0

    for i < n {
        j := 0
        for i < n {
            if s1[i] == s2[j] {
                j++
                if j == m {
                    break
                }
            }
            i++
        }

        if j < m {
            break
        }

        end := i
        k := end + 1
        for j > 0 {
            k--
            if s1[k] == s2[j-1] {
                j--
            }
        }

        start := k
        if end-start+1 < bestLen {
            bestLen = end - start + 1
            bestStart = start
            if bestLen == m {
                break
            }
        }

        i = start + 1
    }

    if bestLen > n {
        return ""
    }
    return s1[bestStart : bestStart+bestLen]
}
```

```kotlin
class Solution {
    fun minWindow(s1: String, s2: String): String {
        val n = s1.length
        val m = s2.length
        var bestLen = n + 1
        var bestStart = 0
        var i = 0

        while (i < n) {
            var j = 0
            while (i < n) {
                if (s1[i] == s2[j]) {
                    j++
                    if (j == m) {
                        break
                    }
                }
                i++
            }

            if (j < m) {
                break
            }

            val end = i
            var k = end + 1
            while (j > 0) {
                k--
                if (s1[k] == s2[j - 1]) {
                    j--
                }
            }

            val start = k
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1
                bestStart = start
                if (bestLen == m) {
                    break
                }
            }

            i = start + 1
        }

        return if (bestLen > n) "" else s1.substring(bestStart, bestStart + bestLen)
    }
}
```

```swift
class Solution {
    func minWindow(_ s1: String, _ s2: String) -> String {
        let a = Array(s1.utf8)
        let b = Array(s2.utf8)
        let n = a.count
        let m = b.count
        var bestLen = n + 1
        var bestStart = 0
        var i = 0

        while i < n {
            var j = 0
            while i < n {
                if a[i] == b[j] {
                    j += 1
                    if j == m {
                        break
                    }
                }
                i += 1
            }

            if j < m {
                break
            }

            let end = i
            var k = end + 1
            while j > 0 {
                k -= 1
                if a[k] == b[j - 1] {
                    j -= 1
                }
            }

            let start = k
            if end - start + 1 < bestLen {
                bestLen = end - start + 1
                bestStart = start
                if bestLen == m {
                    break
                }
            }

            i = start + 1
        }

        return bestLen > n ? "" : String(decoding: a[bestStart..<(bestStart + bestLen)], as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn min_window(s1: String, s2: String) -> String {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let n = a.len();
        let m = b.len();
        let mut best_len = n + 1;
        let mut best_start = 0;
        let mut i = 0;

        while i < n {
            let mut j = 0;
            while i < n {
                if a[i] == b[j] {
                    j += 1;
                    if j == m {
                        break;
                    }
                }
                i += 1;
            }

            if j < m {
                break;
            }

            let end = i;
            let mut k = end + 1;
            while j > 0 {
                k -= 1;
                if a[k] == b[j - 1] {
                    j -= 1;
                }
            }

            let start = k;
            if end - start + 1 < best_len {
                best_len = end - start + 1;
                best_start = start;
                if best_len == m {
                    break;
                }
            }

            i = start + 1;
        }

        if best_len > n {
            String::new()
        } else {
            s1[best_start..best_start + best_len].to_string()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {string}
     */
    minWindow(s1: string, s2: string): string {
        const n = s1.length;
        const m = s2.length;
        let bestLen = n + 1;
        let bestStart = 0;
        let i = 0;

        while (i < n) {
            let j = 0;
            while (i < n) {
                if (s1[i] === s2[j]) {
                    j++;
                    if (j === m) {
                        break;
                    }
                }
                i++;
            }

            if (j < m) {
                break;
            }

            const end = i;
            let k = end + 1;
            while (j > 0) {
                k--;
                if (s1[k] === s2[j - 1]) {
                    j--;
                }
            }

            const start = k;
            if (end - start + 1 < bestLen) {
                bestLen = end - start + 1;
                bestStart = start;
                if (bestLen === m) {
                    break;
                }
            }

            i = start + 1;
        }

        return bestLen > n ? '' : s1.slice(bestStart, bestStart + bestLen);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s1` and $m$ is the length of `s2`. In Java, Python, JavaScript, TypeScript, C#, Kotlin, and Go, indexing the input strings uses $O(1)$ extra space (ignoring the output substring); in Swift, converting to UTF-8 byte arrays takes $O(n + m)$ space for $O(1)$ random access.

---

## Common Pitfalls

### Updating the 1-D DP Array Forward Instead of Backward

In the space-optimized DP approach, iterating `j` from `0` to `m - 1` overwrites `dp[j - 1]` before `dp[j]` reads it, allowing a single character `s1[i]` to match multiple consecutive identical characters in `s2` (for example, matching `s2 = "aa"` using a single `'a'`). Always iterate `j` backward from `m - 1` down to `0`.

### Resuming After `end + 1` Instead of `start + 1` in Two Pointers

After finding a valid window `[start, end]`, jumping `i` to `end + 1` can skip a shorter window that begins inside `(start, end]` and overlaps with the current match. Always restart the next forward scan at `start + 1`.

### Breaking Ties with `<=` Instead of `<`

When two substrings achieve the same minimum length, the problem requires the one with the smallest starting index. Updating the best window with `<=` replaces an earlier optimal substring with a later one of equal length; always use strict `<`.
