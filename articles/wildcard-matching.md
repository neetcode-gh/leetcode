## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - The matching state is a pair of positions, one in the string and one in the pattern
- **Two Pointers** - The optimal solution walks through `s` and `p` with two indices
- **Greedy Backtracking** - Remembering the last `'*'` so we can retry it with a longer match instead of exploring every branch

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

Let `dp[i][j]` be `true` if the suffix `s[i:]` can be matched completely by the suffix `p[j:]`. The answer is `dp[0][0]`.

To compute `dp[i][j]`, look at the pattern character `p[j]`:

- If it is a **letter or `'?'`**, it must consume exactly one character of `s`. So we need `i < m`, the characters must be compatible (`'?'` matches anything), and the rest must match: `dp[i + 1][j + 1]`.
- If it is **`'*'`**, it can match the empty sequence, which leaves `s[i:]` to be matched by `p[j + 1:]`, or it can swallow `s[i]` and stay in the pattern to possibly swallow more, which leaves `s[i + 1:]` to be matched by `p[j:]`. So `dp[i][j] = dp[i][j + 1] or dp[i + 1][j]`.

For the base cases, an empty pattern matches only an empty string, so `dp[m][n] = true` and `dp[i][n] = false` for `i < m`. An empty string is matched by a pattern only if all of its remaining characters are `'*'`.

### Algorithm

1. Let `m = len(s)` and `n = len(p)`. Create a `(m + 1) x (n + 1)` table `dp` of `false`, and set `dp[m][n] = true`.
2. For `i` from `m` down to `0` and `j` from `n - 1` down to `0`:
    - If `p[j]` is `'*'`:
        - Set `dp[i][j] = dp[i][j + 1]`.
        - If `i < m`, also allow `dp[i + 1][j]`.
    - Otherwise, if `i < m` and (`p[j] == '?'` or `p[j] == s[i]`):
        - Set `dp[i][j] = dp[i + 1][j + 1]`.
3. Return `dp[0][0]`.

::tabs-start

```python
class Solution:
    def isMatch(self, s: str, p: str) -> bool:
        m, n = len(s), len(p)
        dp = [[False] * (n + 1) for _ in range(m + 1)]
        dp[m][n] = True

        for i in range(m, -1, -1):
            for j in range(n - 1, -1, -1):
                if p[j] == '*':
                    dp[i][j] = dp[i][j + 1] or (i < m and dp[i + 1][j])
                elif i < m and (p[j] == '?' or p[j] == s[i]):
                    dp[i][j] = dp[i + 1][j + 1]

        return dp[0][0]
```

```java
public class Solution {
    public boolean isMatch(String s, String p) {
        int m = s.length(), n = p.length();
        boolean[][] dp = new boolean[m + 1][n + 1];
        dp[m][n] = true;

        for (int i = m; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (p.charAt(j) == '*') {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j]);
                } else if (i < m && (p.charAt(j) == '?' || p.charAt(j) == s.charAt(i))) {
                    dp[i][j] = dp[i + 1][j + 1];
                }
            }
        }

        return dp[0][0];
    }
}
```

```cpp
class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.size(), n = p.size();
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        dp[m][n] = true;

        for (int i = m; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (p[j] == '*') {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j]);
                } else if (i < m && (p[j] == '?' || p[j] == s[i])) {
                    dp[i][j] = dp[i + 1][j + 1];
                }
            }
        }

        return dp[0][0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {string} p
     * @return {boolean}
     */
    isMatch(s, p) {
        const m = s.length,
            n = p.length;
        const dp = Array.from({ length: m + 1 }, () => new Array(n + 1).fill(false));
        dp[m][n] = true;

        for (let i = m; i >= 0; i--) {
            for (let j = n - 1; j >= 0; j--) {
                if (p[j] === '*') {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j]);
                } else if (i < m && (p[j] === '?' || p[j] === s[i])) {
                    dp[i][j] = dp[i + 1][j + 1];
                }
            }
        }

        return dp[0][0];
    }
}
```

```csharp
public class Solution {
    public bool IsMatch(string s, string p) {
        int m = s.Length, n = p.Length;
        bool[,] dp = new bool[m + 1, n + 1];
        dp[m, n] = true;

        for (int i = m; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (p[j] == '*') {
                    dp[i, j] = dp[i, j + 1] || (i < m && dp[i + 1, j]);
                } else if (i < m && (p[j] == '?' || p[j] == s[i])) {
                    dp[i, j] = dp[i + 1, j + 1];
                }
            }
        }

        return dp[0, 0];
    }
}
```

```go
func isMatch(s string, p string) bool {
    m, n := len(s), len(p)
    dp := make([][]bool, m+1)
    for i := range dp {
        dp[i] = make([]bool, n+1)
    }
    dp[m][n] = true

    for i := m; i >= 0; i-- {
        for j := n - 1; j >= 0; j-- {
            if p[j] == '*' {
                dp[i][j] = dp[i][j+1] || (i < m && dp[i+1][j])
            } else if i < m && (p[j] == '?' || p[j] == s[i]) {
                dp[i][j] = dp[i+1][j+1]
            }
        }
    }

    return dp[0][0]
}
```

```kotlin
class Solution {
    fun isMatch(s: String, p: String): Boolean {
        val m = s.length
        val n = p.length
        val dp = Array(m + 1) { BooleanArray(n + 1) }
        dp[m][n] = true

        for (i in m downTo 0) {
            for (j in n - 1 downTo 0) {
                if (p[j] == '*') {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j])
                } else if (i < m && (p[j] == '?' || p[j] == s[i])) {
                    dp[i][j] = dp[i + 1][j + 1]
                }
            }
        }

        return dp[0][0]
    }
}
```

```swift
class Solution {
    func isMatch(_ s: String, _ p: String) -> Bool {
        let s = Array(s), p = Array(p)
        let m = s.count, n = p.count
        var dp = Array(repeating: Array(repeating: false, count: n + 1), count: m + 1)
        dp[m][n] = true

        for i in stride(from: m, through: 0, by: -1) {
            for j in stride(from: n - 1, through: 0, by: -1) {
                if p[j] == "*" {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j])
                } else if i < m && (p[j] == "?" || p[j] == s[i]) {
                    dp[i][j] = dp[i + 1][j + 1]
                }
            }
        }

        return dp[0][0]
    }
}
```

```rust
impl Solution {
    pub fn is_match(s: String, p: String) -> bool {
        let s = s.as_bytes();
        let p = p.as_bytes();
        let m = s.len();
        let n = p.len();
        let mut dp = vec![vec![false; n + 1]; m + 1];
        dp[m][n] = true;

        for i in (0..=m).rev() {
            for j in (0..n).rev() {
                if p[j] == b'*' {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j]);
                } else if i < m && (p[j] == b'?' || p[j] == s[i]) {
                    dp[i][j] = dp[i + 1][j + 1];
                }
            }
        }

        dp[0][0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string} p
     * @return {boolean}
     */
    isMatch(s: string, p: string): boolean {
        const m = s.length,
            n = p.length;
        const dp: boolean[][] = Array.from({ length: m + 1 }, () => new Array(n + 1).fill(false));
        dp[m][n] = true;

        for (let i = m; i >= 0; i--) {
            for (let j = n - 1; j >= 0; j--) {
                if (p[j] === '*') {
                    dp[i][j] = dp[i][j + 1] || (i < m && dp[i + 1][j]);
                } else if (i < m && (p[j] === '?' || p[j] === s[i])) {
                    dp[i][j] = dp[i + 1][j + 1];
                }
            }
        }

        return dp[0][0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$

> Where $m$ is the length of the string `s` and $n$ is the length of the pattern `p`.

---

## 2. Greedy (Two Pointers with Backtracking)

### Intuition

The table above explores every way a `'*'` can match. But we do not need all of them. A `'*'` can stretch to any length, so the only decision that ever matters is how far the **most recent** `'*'` stretches. Earlier stars can always keep their earliest, shortest choice: if a match exists, extending the last star instead is at least as good.

So we scan both strings with two pointers. When letters or `'?'` agree, we advance both. When we hit a `'*'`, we remember where it is in the pattern and where we are in `s`, and first try to match it with the empty sequence. If we later get stuck, we go back to that remembered star and let it swallow one more character of `s`, then continue matching from just after the star. If we get stuck with no star to go back to, the answer is `false`.

Once `s` is fully consumed, any pattern characters left must all be `'*'`, since they can match the empty sequence.

### Algorithm

1. Set `i = 0` (in `s`), `j = 0` (in `p`), `star = -1` (index of the last `'*'` in `p`) and `mark = 0` (the index in `s` where that star's match currently ends).
2. While `i < len(s)`:
    - If `j < len(p)` and (`p[j] == '?'` or `p[j] == s[i]`), advance both `i` and `j`.
    - Else if `j < len(p)` and `p[j] == '*'`, record `star = j` and `mark = i`, then advance `j` only, so the star first matches the empty sequence.
    - Else if a star was recorded, backtrack: set `j = star + 1`, increase `mark` by one so the star swallows one more character, and set `i = mark`.
    - Otherwise return `false`.
3. Skip any remaining `'*'` characters in `p`.
4. Return `true` if `j` reached the end of `p`, otherwise `false`.

::tabs-start

```python
class Solution:
    def isMatch(self, s: str, p: str) -> bool:
        m, n = len(s), len(p)
        i = j = 0
        star = -1
        mark = 0

        while i < m:
            if j < n and (p[j] == '?' or p[j] == s[i]):
                i += 1
                j += 1
            elif j < n and p[j] == '*':
                star = j
                mark = i
                j += 1
            elif star != -1:
                j = star + 1
                mark += 1
                i = mark
            else:
                return False

        while j < n and p[j] == '*':
            j += 1

        return j == n
```

```java
public class Solution {
    public boolean isMatch(String s, String p) {
        int m = s.length(), n = p.length();
        int i = 0, j = 0, star = -1, mark = 0;

        while (i < m) {
            if (j < n && (p.charAt(j) == '?' || p.charAt(j) == s.charAt(i))) {
                i++;
                j++;
            } else if (j < n && p.charAt(j) == '*') {
                star = j;
                mark = i;
                j++;
            } else if (star != -1) {
                j = star + 1;
                mark++;
                i = mark;
            } else {
                return false;
            }
        }

        while (j < n && p.charAt(j) == '*') {
            j++;
        }

        return j == n;
    }
}
```

```cpp
class Solution {
public:
    bool isMatch(string s, string p) {
        int m = s.size(), n = p.size();
        int i = 0, j = 0, star = -1, mark = 0;

        while (i < m) {
            if (j < n && (p[j] == '?' || p[j] == s[i])) {
                i++;
                j++;
            } else if (j < n && p[j] == '*') {
                star = j;
                mark = i;
                j++;
            } else if (star != -1) {
                j = star + 1;
                mark++;
                i = mark;
            } else {
                return false;
            }
        }

        while (j < n && p[j] == '*') {
            j++;
        }

        return j == n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {string} p
     * @return {boolean}
     */
    isMatch(s, p) {
        const m = s.length,
            n = p.length;
        let i = 0,
            j = 0,
            star = -1,
            mark = 0;

        while (i < m) {
            if (j < n && (p[j] === '?' || p[j] === s[i])) {
                i++;
                j++;
            } else if (j < n && p[j] === '*') {
                star = j;
                mark = i;
                j++;
            } else if (star !== -1) {
                j = star + 1;
                mark++;
                i = mark;
            } else {
                return false;
            }
        }

        while (j < n && p[j] === '*') {
            j++;
        }

        return j === n;
    }
}
```

```csharp
public class Solution {
    public bool IsMatch(string s, string p) {
        int m = s.Length, n = p.Length;
        int i = 0, j = 0, star = -1, mark = 0;

        while (i < m) {
            if (j < n && (p[j] == '?' || p[j] == s[i])) {
                i++;
                j++;
            } else if (j < n && p[j] == '*') {
                star = j;
                mark = i;
                j++;
            } else if (star != -1) {
                j = star + 1;
                mark++;
                i = mark;
            } else {
                return false;
            }
        }

        while (j < n && p[j] == '*') {
            j++;
        }

        return j == n;
    }
}
```

```go
func isMatch(s string, p string) bool {
    m, n := len(s), len(p)
    i, j, star, mark := 0, 0, -1, 0

    for i < m {
        if j < n && (p[j] == '?' || p[j] == s[i]) {
            i++
            j++
        } else if j < n && p[j] == '*' {
            star = j
            mark = i
            j++
        } else if star != -1 {
            j = star + 1
            mark++
            i = mark
        } else {
            return false
        }
    }

    for j < n && p[j] == '*' {
        j++
    }

    return j == n
}
```

```kotlin
class Solution {
    fun isMatch(s: String, p: String): Boolean {
        val m = s.length
        val n = p.length
        var i = 0
        var j = 0
        var star = -1
        var mark = 0

        while (i < m) {
            if (j < n && (p[j] == '?' || p[j] == s[i])) {
                i++
                j++
            } else if (j < n && p[j] == '*') {
                star = j
                mark = i
                j++
            } else if (star != -1) {
                j = star + 1
                mark++
                i = mark
            } else {
                return false
            }
        }

        while (j < n && p[j] == '*') {
            j++
        }

        return j == n
    }
}
```

```swift
class Solution {
    func isMatch(_ s: String, _ p: String) -> Bool {
        let s = Array(s), p = Array(p)
        let m = s.count, n = p.count
        var i = 0, j = 0, star = -1, mark = 0

        while i < m {
            if j < n && (p[j] == "?" || p[j] == s[i]) {
                i += 1
                j += 1
            } else if j < n && p[j] == "*" {
                star = j
                mark = i
                j += 1
            } else if star != -1 {
                j = star + 1
                mark += 1
                i = mark
            } else {
                return false
            }
        }

        while j < n && p[j] == "*" {
            j += 1
        }

        return j == n
    }
}
```

```rust
impl Solution {
    pub fn is_match(s: String, p: String) -> bool {
        let s = s.as_bytes();
        let p = p.as_bytes();
        let m = s.len();
        let n = p.len();
        let (mut i, mut j, mut mark) = (0, 0, 0);
        let mut star: i32 = -1;

        while i < m {
            if j < n && (p[j] == b'?' || p[j] == s[i]) {
                i += 1;
                j += 1;
            } else if j < n && p[j] == b'*' {
                star = j as i32;
                mark = i;
                j += 1;
            } else if star != -1 {
                j = star as usize + 1;
                mark += 1;
                i = mark;
            } else {
                return false;
            }
        }

        while j < n && p[j] == b'*' {
            j += 1;
        }

        j == n
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string} p
     * @return {boolean}
     */
    isMatch(s: string, p: string): boolean {
        const m = s.length,
            n = p.length;
        let i = 0,
            j = 0,
            star = -1,
            mark = 0;

        while (i < m) {
            if (j < n && (p[j] === '?' || p[j] === s[i])) {
                i++;
                j++;
            } else if (j < n && p[j] === '*') {
                star = j;
                mark = i;
                j++;
            } else if (star !== -1) {
                j = star + 1;
                mark++;
                i = mark;
            } else {
                return false;
            }
        }

        while (j < n && p[j] === '*') {
            j++;
        }

        return j === n;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(1)$

> Where $m$ is the length of the string `s` and $n$ is the length of the pattern `p`.

---

## Common Pitfalls

### Treating `'*'` Like the Regular-Expression Star

In this problem `'*'` is a standalone wildcard that matches any sequence on its own, not "zero or more of the previous character". Reusing the logic for `x*` patterns gives wrong answers.

### Forgetting Trailing Stars When `s` Is Exhausted

An empty string (or a fully consumed one) still matches a pattern that ends in `'*'` characters, since each can match the empty sequence. Both the DP base row and the final loop in the greedy solution must handle this, for example for `s = ""` and `p = "**"`.

### Backtracking to the Wrong Star

The greedy solution only ever returns to the **last** `'*'` seen. Restoring `j` to an earlier star, or forgetting to advance `mark` before retrying, either loops forever or misses valid matches.
