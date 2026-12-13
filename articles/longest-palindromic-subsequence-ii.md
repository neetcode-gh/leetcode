## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Interval Dynamic Programming** - Solving subproblems defined over substring ranges `s[i..j]` by shrinking from both ends
- **Longest Palindromic Subsequence** - Understanding the standard two-pointer recurrence on `s[i]` and `s[j]`
- **Space Optimization in 2D DP** - Compressing a DP table when row `i` depends only on row `i + 1` and the current row

---

## 1. Dynamic Programming (Top-Down)

### Intuition

To build a valid even-length palindromic subsequence from the outside in, we choose matching pairs of characters `(s[i], s[j])` with `i < j` and recursively solve the inner range `s[i + 1..j - 1]`. The extra rule that no two adjacent characters may be equal (except the central pair) means the next inner pair we pick simply cannot match the character `prev` we just used for the enclosing pair. When `s[i] == s[j]` and `s[i]` differs from `prev`, greedily pairing `s[i]` with `s[j]` is always optimal: any valid palindrome inside `s[i..j]` either has a different outer character (so wrapping it with `s[i]` and `s[j]` increases its length by `2`) or has the same outer character `s[i]` (so replacing its outermost pair with `(i, j)` preserves its length).

### Algorithm

1. Define `dfs(i, j, prev)` as the maximum length of a valid palindromic subsequence in `s[i..j]` whose outermost character is not `prev` (use `26` initially to represent no previous character).
2. Base case: if `i >= j`, no even-length pair can be formed, so return `0`.
3. If `(i, j, prev)` is already memoized, return the cached value.
4. Let `c = s[i] - 'a'`. If `s[i] == s[j]` and `c != prev`, match both endpoints and compute `2 + dfs(i + 1, j - 1, c)`.
5. Otherwise, skip either endpoint and take `max(dfs(i + 1, j, prev), dfs(i, j - 1, prev))`.
6. Cache and return the result. Start from `dfs(0, n - 1, 26)`.

::tabs-start

```python
class Solution:
    def longestPalindromeSubseq(self, s: str) -> int:
        n = len(s)
        memo = [[[-1] * 27 for _ in range(n)] for _ in range(n)]

        def dfs(i: int, j: int, prev: int) -> int:
            if i >= j:
                return 0
            if memo[i][j][prev] != -1:
                return memo[i][j][prev]

            c = ord(s[i]) - ord("a")
            if s[i] == s[j] and c != prev:
                res = 2 + dfs(i + 1, j - 1, c)
            else:
                res = max(dfs(i + 1, j, prev), dfs(i, j - 1, prev))

            memo[i][j][prev] = res
            return res

        return dfs(0, n - 1, 26)
```

```java
class Solution {
    public int longestPalindromeSubseq(String s) {
        int n = s.length();
        int[][][] memo = new int[n][n][27];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                Arrays.fill(memo[i][j], -1);
            }
        }
        return dfs(s, 0, n - 1, 26, memo);
    }

    private int dfs(String s, int i, int j, int prev, int[][][] memo) {
        if (i >= j) {
            return 0;
        }
        if (memo[i][j][prev] != -1) {
            return memo[i][j][prev];
        }

        int c = s.charAt(i) - 'a';
        int res;
        if (s.charAt(i) == s.charAt(j) && c != prev) {
            res = 2 + dfs(s, i + 1, j - 1, c, memo);
        } else {
            res = Math.max(dfs(s, i + 1, j, prev, memo), dfs(s, i, j - 1, prev, memo));
        }

        memo[i][j][prev] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<vector<int>>> memo(n, vector<vector<int>>(n, vector<int>(27, -1)));
        return dfs(s, 0, n - 1, 26, memo);
    }

private:
    int dfs(const string& s, int i, int j, int prev, vector<vector<vector<int>>>& memo) {
        if (i >= j) {
            return 0;
        }
        if (memo[i][j][prev] != -1) {
            return memo[i][j][prev];
        }

        int c = s[i] - 'a';
        int res;
        if (s[i] == s[j] && c != prev) {
            res = 2 + dfs(s, i + 1, j - 1, c, memo);
        } else {
            res = max(dfs(s, i + 1, j, prev, memo), dfs(s, i, j - 1, prev, memo));
        }

        return memo[i][j][prev] = res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestPalindromeSubseq(s) {
        const n = s.length;
        const memo = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Int16Array(27).fill(-1)),
        );

        const dfs = (i, j, prev) => {
            if (i >= j) return 0;
            if (memo[i][j][prev] !== -1) return memo[i][j][prev];

            const c = s.charCodeAt(i) - 97;
            let res;
            if (s[i] === s[j] && c !== prev) {
                res = 2 + dfs(i + 1, j - 1, c);
            } else {
                res = Math.max(dfs(i + 1, j, prev), dfs(i, j - 1, prev));
            }

            memo[i][j][prev] = res;
            return res;
        };

        return dfs(0, n - 1, 26);
    }
}
```

```csharp
public class Solution {
    public int LongestPalindromeSubseq(string s) {
        int n = s.Length;
        int[,,] memo = new int[n, n, 27];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < 27; k++) {
                    memo[i, j, k] = -1;
                }
            }
        }
        return Dfs(s, 0, n - 1, 26, memo);
    }

    private int Dfs(string s, int i, int j, int prev, int[,,] memo) {
        if (i >= j) {
            return 0;
        }
        if (memo[i, j, prev] != -1) {
            return memo[i, j, prev];
        }

        int c = s[i] - 'a';
        int res;
        if (s[i] == s[j] && c != prev) {
            res = 2 + Dfs(s, i + 1, j - 1, c, memo);
        } else {
            res = Math.Max(Dfs(s, i + 1, j, prev, memo), Dfs(s, i, j - 1, prev, memo));
        }

        memo[i, j, prev] = res;
        return res;
    }
}
```

```go
func longestPalindromeSubseq(s string) int {
    n := len(s)
    memo := make([][][27]int, n)
    for i := 0; i < n; i++ {
        memo[i] = make([][27]int, n)
        for j := 0; j < n; j++ {
            for k := 0; k < 27; k++ {
                memo[i][j][k] = -1
            }
        }
    }

    var dfs func(i, j, prev int) int
    dfs = func(i, j, prev int) int {
        if i >= j {
            return 0
        }
        if memo[i][j][prev] != -1 {
            return memo[i][j][prev]
        }

        c := int(s[i] - 'a')
        var res int
        if s[i] == s[j] && c != prev {
            res = 2 + dfs(i+1, j-1, c)
        } else {
            left := dfs(i+1, j, prev)
            right := dfs(i, j-1, prev)
            if left > right {
                res = left
            } else {
                res = right
            }
        }

        memo[i][j][prev] = res
        return res
    }

    return dfs(0, n-1, 26)
}
```

```kotlin
class Solution {
    fun longestPalindromeSubseq(s: String): Int {
        val n = s.length
        val memo = Array(n) { Array(n) { IntArray(27) { -1 } } }

        fun dfs(i: Int, j: Int, prev: Int): Int {
            if (i >= j) return 0
            if (memo[i][j][prev] != -1) return memo[i][j][prev]

            val c = s[i] - 'a'
            val res = if (s[i] == s[j] && c != prev) {
                2 + dfs(i + 1, j - 1, c)
            } else {
                maxOf(dfs(i + 1, j, prev), dfs(i, j - 1, prev))
            }

            memo[i][j][prev] = res
            return res
        }

        return dfs(0, n - 1, 26)
    }
}
```

```swift
class Solution {
    func longestPalindromeSubseq(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var memo = Array(
            repeating: Array(repeating: Array(repeating: -1, count: 27), count: n),
            count: n
        )

        func dfs(_ i: Int, _ j: Int, _ prev: Int) -> Int {
            if i >= j { return 0 }
            if memo[i][j][prev] != -1 { return memo[i][j][prev] }

            let c = Int(chars[i] - 97)
            let res: Int
            if chars[i] == chars[j] && c != prev {
                res = 2 + dfs(i + 1, j - 1, c)
            } else {
                res = max(dfs(i + 1, j, prev), dfs(i, j - 1, prev))
            }

            memo[i][j][prev] = res
            return res
        }

        return dfs(0, n - 1, 26)
    }
}
```

```rust
impl Solution {
    pub fn longest_palindrome_subseq(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut memo = vec![vec![[-1i32; 27]; n]; n];
        Self::dfs(bytes, 0, n - 1, 26, &mut memo)
    }

    fn dfs(s: &[u8], i: usize, j: usize, prev: usize, memo: &mut Vec<Vec<[i32; 27]>>) -> i32 {
        if i >= j {
            return 0;
        }
        if memo[i][j][prev] != -1 {
            return memo[i][j][prev];
        }

        let c = (s[i] - b'a') as usize;
        let res = if s[i] == s[j] && c != prev {
            2 + Self::dfs(s, i + 1, j - 1, c, memo)
        } else {
            Self::dfs(s, i + 1, j, prev, memo).max(Self::dfs(s, i, j - 1, prev, memo))
        };

        memo[i][j][prev] = res;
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
    longestPalindromeSubseq(s: string): number {
        const n = s.length;
        const memo: Int16Array[][] = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Int16Array(27).fill(-1)),
        );

        const dfs = (i: number, j: number, prev: number): number => {
            if (i >= j) return 0;
            if (memo[i][j][prev] !== -1) return memo[i][j][prev];

            const c = s.charCodeAt(i) - 97;
            let res: number;
            if (s[i] === s[j] && c !== prev) {
                res = 2 + dfs(i + 1, j - 1, c);
            } else {
                res = Math.max(dfs(i + 1, j, prev), dfs(i, j - 1, prev));
            }

            memo[i][j][prev] = res;
            return res;
        };

        return dfs(0, n - 1, 26);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n^2)$
- Space complexity: $O(26 \cdot n^2)$

> Where $n$ is the length of the string `s` and $26$ is the size of the lowercase English alphabet.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Instead of tracking the forbidden outer character from above, we can build subproblems bottom-up by tracking the outermost character of each valid palindrome. Let `dp[i][j][c]` be the length of the longest valid even palindromic subsequence within `s[i..j]` whose outermost characters are `c`. For any range `s[i..j]`, we can always inherit results from `s[i + 1..j]` or `s[i..j - 1]`. When `s[i] == s[j]`, we can also form a new palindrome with outer character `c = s[i] - 'a'` by wrapping any valid palindrome in `s[i + 1..j - 1]` whose outer character `k` differs from `c`.

### Algorithm

1. Allocate a 3D table `dp[n][n][26]` initialized to `0`.
2. Iterate `i` from `n - 1` down to `0`, and `j` from `i + 1` to `n - 1`:
   - For each character `c` from `0` to `25`, set `dp[i][j][c] = max(dp[i + 1][j][c], dp[i][j - 1][c])`.
   - If `s[i] == s[j]`, let `c = s[i] - 'a'`. Find `best = max(dp[i + 1][j - 1][k])` over all `k != c`, and update `dp[i][j][c] = max(dp[i][j][c], best + 2)`.
3. Return the maximum value in `dp[0][n - 1]`.

::tabs-start

```python
class Solution:
    def longestPalindromeSubseq(self, s: str) -> int:
        n = len(s)
        dp = [[[0] * 26 for _ in range(n)] for _ in range(n)]

        for i in range(n - 1, -1, -1):
            for j in range(i + 1, n):
                for c in range(26):
                    dp[i][j][c] = max(dp[i + 1][j][c], dp[i][j - 1][c])
                if s[i] == s[j]:
                    c = ord(s[i]) - ord("a")
                    best = max(dp[i + 1][j - 1][k] for k in range(26) if k != c)
                    dp[i][j][c] = max(dp[i][j][c], best + 2)

        return max(dp[0][n - 1])
```

```java
class Solution {
    public int longestPalindromeSubseq(String s) {
        int n = s.length();
        int[][][] dp = new int[n][n][26];

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                for (int c = 0; c < 26; c++) {
                    dp[i][j][c] = Math.max(dp[i + 1][j][c], dp[i][j - 1][c]);
                }
                if (s.charAt(i) == s.charAt(j)) {
                    int c = s.charAt(i) - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = Math.max(best, dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = Math.max(dp[i][j][c], best + 2);
                }
            }
        }

        int ans = 0;
        for (int x : dp[0][n - 1]) {
            ans = Math.max(ans, x);
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(26, 0)));

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                for (int c = 0; c < 26; c++) {
                    dp[i][j][c] = max(dp[i + 1][j][c], dp[i][j - 1][c]);
                }
                if (s[i] == s[j]) {
                    int c = s[i] - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = max(best, dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = max(dp[i][j][c], best + 2);
                }
            }
        }

        return *max_element(dp[0][n - 1].begin(), dp[0][n - 1].end());
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestPalindromeSubseq(s) {
        const n = s.length;
        const dp = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Int16Array(26)),
        );

        for (let i = n - 1; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                for (let c = 0; c < 26; c++) {
                    dp[i][j][c] = Math.max(dp[i + 1][j][c], dp[i][j - 1][c]);
                }
                if (s[i] === s[j]) {
                    const c = s.charCodeAt(i) - 97;
                    let best = 0;
                    for (let k = 0; k < 26; k++) {
                        if (k !== c) {
                            best = Math.max(best, dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = Math.max(dp[i][j][c], best + 2);
                }
            }
        }

        let ans = 0;
        for (let c = 0; c < 26; c++) {
            ans = Math.max(ans, dp[0][n - 1][c]);
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    public int LongestPalindromeSubseq(string s) {
        int n = s.Length;
        int[][][] dp = new int[n][][];
        for (int i = 0; i < n; i++) {
            dp[i] = new int[n][];
            for (int j = 0; j < n; j++) {
                dp[i][j] = new int[26];
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                for (int c = 0; c < 26; c++) {
                    dp[i][j][c] = Math.Max(dp[i + 1][j][c], dp[i][j - 1][c]);
                }
                if (s[i] == s[j]) {
                    int c = s[i] - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = Math.Max(best, dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = Math.Max(dp[i][j][c], best + 2);
                }
            }
        }

        int ans = 0;
        foreach (int x in dp[0][n - 1]) {
            ans = Math.Max(ans, x);
        }
        return ans;
    }
}
```

```go
func longestPalindromeSubseq(s string) int {
    n := len(s)
    dp := make([][][26]int, n)
    for i := 0; i < n; i++ {
        dp[i] = make([][26]int, n)
    }

    for i := n - 1; i >= 0; i-- {
        for j := i + 1; j < n; j++ {
            for c := 0; c < 26; c++ {
                if dp[i+1][j][c] > dp[i][j-1][c] {
                    dp[i][j][c] = dp[i+1][j][c]
                } else {
                    dp[i][j][c] = dp[i][j-1][c]
                }
            }
            if s[i] == s[j] {
                c := int(s[i] - 'a')
                best := 0
                for k := 0; k < 26; k++ {
                    if k != c && dp[i+1][j-1][k] > best {
                        best = dp[i+1][j-1][k]
                    }
                }
                if best+2 > dp[i][j][c] {
                    dp[i][j][c] = best + 2
                }
            }
        }
    }

    ans := 0
    for _, x := range dp[0][n-1] {
        if x > ans {
            ans = x
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun longestPalindromeSubseq(s: String): Int {
        val n = s.length
        val dp = Array(n) { Array(n) { IntArray(26) } }

        for (i in n - 1 downTo 0) {
            for (j in i + 1 until n) {
                for (c in 0 until 26) {
                    dp[i][j][c] = maxOf(dp[i + 1][j][c], dp[i][j - 1][c])
                }
                if (s[i] == s[j]) {
                    val c = s[i] - 'a'
                    var best = 0
                    for (k in 0 until 26) {
                        if (k != c) {
                            best = maxOf(best, dp[i + 1][j - 1][k])
                        }
                    }
                    dp[i][j][c] = maxOf(dp[i][j][c], best + 2)
                }
            }
        }

        return dp[0][n - 1].maxOrNull() ?: 0
    }
}
```

```swift
class Solution {
    func longestPalindromeSubseq(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var dp = Array(
            repeating: Array(repeating: Array(repeating: 0, count: 26), count: n),
            count: n
        )

        for i in stride(from: n - 1, through: 0, by: -1) {
            if i + 1 < n {
                for j in (i + 1)..<n {
                    for c in 0..<26 {
                        dp[i][j][c] = max(dp[i + 1][j][c], dp[i][j - 1][c])
                    }
                    if chars[i] == chars[j] {
                        let c = Int(chars[i] - 97)
                        var best = 0
                        for k in 0..<26 where k != c {
                            best = max(best, dp[i + 1][j - 1][k])
                        }
                        dp[i][j][c] = max(dp[i][j][c], best + 2)
                    }
                }
            }
        }

        return dp[0][n - 1].max() ?? 0
    }
}
```

```rust
impl Solution {
    pub fn longest_palindrome_subseq(s: String) -> i32 {
        let s = s.as_bytes();
        let n = s.len();
        let mut dp = vec![vec![[0i32; 26]; n]; n];

        for i in (0..n).rev() {
            for j in i + 1..n {
                for c in 0..26 {
                    dp[i][j][c] = dp[i + 1][j][c].max(dp[i][j - 1][c]);
                }
                if s[i] == s[j] {
                    let c = (s[i] - b'a') as usize;
                    let mut best = 0;
                    for k in 0..26 {
                        if k != c {
                            best = best.max(dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = dp[i][j][c].max(best + 2);
                }
            }
        }

        *dp[0][n - 1].iter().max().unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestPalindromeSubseq(s: string): number {
        const n = s.length;
        const dp: Int16Array[][] = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Int16Array(26)),
        );

        for (let i = n - 1; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                for (let c = 0; c < 26; c++) {
                    dp[i][j][c] = Math.max(dp[i + 1][j][c], dp[i][j - 1][c]);
                }
                if (s[i] === s[j]) {
                    const c = s.charCodeAt(i) - 97;
                    let best = 0;
                    for (let k = 0; k < 26; k++) {
                        if (k !== c) {
                            best = Math.max(best, dp[i + 1][j - 1][k]);
                        }
                    }
                    dp[i][j][c] = Math.max(dp[i][j][c], best + 2);
                }
            }
        }

        let ans = 0;
        for (let c = 0; c < 26; c++) {
            ans = Math.max(ans, dp[0][n - 1][c]);
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n^2)$
- Space complexity: $O(26 \cdot n^2)$

> Where $n$ is the length of the string `s` and $26$ is the size of the lowercase English alphabet.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

In the bottom-up table, computing row `i` only reads from row `i + 1` (`dp[i + 1][j]` and `dp[i + 1][j - 1]`) and the already updated entry to the left in row `i` (`dp[i][j - 1]`). We can collapse the first dimension into a single 2D array `dp[n][26]` updated in place as `i` moves from `n - 1` down to `0`. While sweeping `j` left to right, we save the previous value of `dp[j]` (from row `i + 1`) before overwriting it so it serves as the diagonal `dp[i + 1][j - 1]` for the next column `j + 1`.

### Algorithm

1. Allocate a 2D array `dp[n][26]` initialized to `0`.
2. Iterate `i` from `n - 1` down to `0`:
   - Initialize `diagonal` as an array of `26` zeros (representing `dp[i + 1][i]`, which is an empty range).
   - For `j` from `i + 1` to `n - 1`:
     - Save a copy `below = dp[j]` before modifying `dp[j]`.
     - For each `c` from `0` to `25`, set `dp[j][c] = max(dp[j][c], dp[j - 1][c])`.
     - If `s[i] == s[j]`, let `c = s[i] - 'a'`, find `best = max(diagonal[k])` for `k != c`, and set `dp[j][c] = max(dp[j][c], best + 2)`.
     - Set `diagonal = below`.
3. Return the maximum value in `dp[n - 1]`.

::tabs-start

```python
class Solution:
    def longestPalindromeSubseq(self, s: str) -> int:
        n = len(s)
        dp = [[0] * 26 for _ in range(n)]

        for i in range(n - 1, -1, -1):
            diagonal = [0] * 26
            for j in range(i + 1, n):
                below = dp[j][:]
                for c in range(26):
                    dp[j][c] = max(dp[j][c], dp[j - 1][c])
                if s[i] == s[j]:
                    c = ord(s[i]) - ord("a")
                    best = max(diagonal[k] for k in range(26) if k != c)
                    dp[j][c] = max(dp[j][c], best + 2)
                diagonal = below

        return max(dp[n - 1])
```

```java
class Solution {
    public int longestPalindromeSubseq(String s) {
        int n = s.length();
        int[][] dp = new int[n][26];

        for (int i = n - 1; i >= 0; i--) {
            int[] diagonal = new int[26];
            for (int j = i + 1; j < n; j++) {
                int[] below = dp[j].clone();
                for (int c = 0; c < 26; c++) {
                    dp[j][c] = Math.max(dp[j][c], dp[j - 1][c]);
                }
                if (s.charAt(i) == s.charAt(j)) {
                    int c = s.charAt(i) - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = Math.max(best, diagonal[k]);
                        }
                    }
                    dp[j][c] = Math.max(dp[j][c], best + 2);
                }
                diagonal = below;
            }
        }

        int ans = 0;
        for (int x : dp[n - 1]) {
            ans = Math.max(ans, x);
        }
        return ans;
    }
}
```

```cpp
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(26, 0));

        for (int i = n - 1; i >= 0; i--) {
            vector<int> diagonal(26, 0);
            for (int j = i + 1; j < n; j++) {
                vector<int> below = dp[j];
                for (int c = 0; c < 26; c++) {
                    dp[j][c] = max(dp[j][c], dp[j - 1][c]);
                }
                if (s[i] == s[j]) {
                    int c = s[i] - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = max(best, diagonal[k]);
                        }
                    }
                    dp[j][c] = max(dp[j][c], best + 2);
                }
                diagonal = move(below);
            }
        }

        return *max_element(dp[n - 1].begin(), dp[n - 1].end());
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestPalindromeSubseq(s) {
        const n = s.length;
        const dp = Array.from({ length: n }, () => Array(26).fill(0));

        for (let i = n - 1; i >= 0; i--) {
            let diagonal = Array(26).fill(0);
            for (let j = i + 1; j < n; j++) {
                const below = dp[j].slice();
                for (let c = 0; c < 26; c++) {
                    dp[j][c] = Math.max(dp[j][c], dp[j - 1][c]);
                }
                if (s[i] === s[j]) {
                    const c = s.charCodeAt(i) - 97;
                    let best = 0;
                    for (let k = 0; k < 26; k++) {
                        if (k !== c) {
                            best = Math.max(best, diagonal[k]);
                        }
                    }
                    dp[j][c] = Math.max(dp[j][c], best + 2);
                }
                diagonal = below;
            }
        }

        return Math.max(...dp[n - 1]);
    }
}
```

```csharp
public class Solution {
    public int LongestPalindromeSubseq(string s) {
        int n = s.Length;
        int[][] dp = new int[n][];
        for (int i = 0; i < n; i++) {
            dp[i] = new int[26];
        }

        for (int i = n - 1; i >= 0; i--) {
            int[] diagonal = new int[26];
            for (int j = i + 1; j < n; j++) {
                int[] below = (int[])dp[j].Clone();
                for (int c = 0; c < 26; c++) {
                    dp[j][c] = Math.Max(dp[j][c], dp[j - 1][c]);
                }
                if (s[i] == s[j]) {
                    int c = s[i] - 'a';
                    int best = 0;
                    for (int k = 0; k < 26; k++) {
                        if (k != c) {
                            best = Math.Max(best, diagonal[k]);
                        }
                    }
                    dp[j][c] = Math.Max(dp[j][c], best + 2);
                }
                diagonal = below;
            }
        }

        int ans = 0;
        foreach (int x in dp[n - 1]) {
            ans = Math.Max(ans, x);
        }
        return ans;
    }
}
```

```go
func longestPalindromeSubseq(s string) int {
    n := len(s)
    dp := make([][26]int, n)

    for i := n - 1; i >= 0; i-- {
        var diagonal [26]int
        for j := i + 1; j < n; j++ {
            below := dp[j]
            for c := 0; c < 26; c++ {
                if dp[j-1][c] > dp[j][c] {
                    dp[j][c] = dp[j-1][c]
                }
            }
            if s[i] == s[j] {
                c := int(s[i] - 'a')
                best := 0
                for k := 0; k < 26; k++ {
                    if k != c && diagonal[k] > best {
                        best = diagonal[k]
                    }
                }
                if best+2 > dp[j][c] {
                    dp[j][c] = best + 2
                }
            }
            diagonal = below
        }
    }

    ans := 0
    for _, x := range dp[n-1] {
        if x > ans {
            ans = x
        }
    }
    return ans
}
```

```kotlin
class Solution {
    fun longestPalindromeSubseq(s: String): Int {
        val n = s.length
        val dp = Array(n) { IntArray(26) }

        for (i in n - 1 downTo 0) {
            var diagonal = IntArray(26)
            for (j in i + 1 until n) {
                val below = dp[j].clone()
                for (c in 0 until 26) {
                    dp[j][c] = maxOf(dp[j][c], dp[j - 1][c])
                }
                if (s[i] == s[j]) {
                    val c = s[i] - 'a'
                    var best = 0
                    for (k in 0 until 26) {
                        if (k != c) {
                            best = maxOf(best, diagonal[k])
                        }
                    }
                    dp[j][c] = maxOf(dp[j][c], best + 2)
                }
                diagonal = below
            }
        }

        return dp[n - 1].maxOrNull() ?: 0
    }
}
```

```swift
class Solution {
    func longestPalindromeSubseq(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var dp = Array(repeating: Array(repeating: 0, count: 26), count: n)

        for i in stride(from: n - 1, through: 0, by: -1) {
            var diagonal = Array(repeating: 0, count: 26)
            if i + 1 < n {
                for j in (i + 1)..<n {
                    let below = dp[j]
                    for c in 0..<26 {
                        dp[j][c] = max(dp[j][c], dp[j - 1][c])
                    }
                    if chars[i] == chars[j] {
                        let c = Int(chars[i] - 97)
                        var best = 0
                        for k in 0..<26 where k != c {
                            best = max(best, diagonal[k])
                        }
                        dp[j][c] = max(dp[j][c], best + 2)
                    }
                    diagonal = below
                }
            }
        }

        return dp[n - 1].max() ?? 0
    }
}
```

```rust
impl Solution {
    pub fn longest_palindrome_subseq(s: String) -> i32 {
        let s = s.as_bytes();
        let n = s.len();
        let mut dp = vec![[0i32; 26]; n];

        for i in (0..n).rev() {
            let mut diagonal = [0i32; 26];
            for j in i + 1..n {
                let below = dp[j];
                for c in 0..26 {
                    dp[j][c] = dp[j][c].max(dp[j - 1][c]);
                }
                if s[i] == s[j] {
                    let c = (s[i] - b'a') as usize;
                    let mut best = 0;
                    for k in 0..26 {
                        if k != c {
                            best = best.max(diagonal[k]);
                        }
                    }
                    dp[j][c] = dp[j][c].max(best + 2);
                }
                diagonal = below;
            }
        }

        *dp[n - 1].iter().max().unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestPalindromeSubseq(s: string): number {
        const n = s.length;
        const dp: number[][] = Array.from({ length: n }, () =>
            Array(26).fill(0),
        );

        for (let i = n - 1; i >= 0; i--) {
            let diagonal: number[] = Array(26).fill(0);
            for (let j = i + 1; j < n; j++) {
                const below = dp[j].slice();
                for (let c = 0; c < 26; c++) {
                    dp[j][c] = Math.max(dp[j][c], dp[j - 1][c]);
                }
                if (s[i] === s[j]) {
                    const c = s.charCodeAt(i) - 97;
                    let best = 0;
                    for (let k = 0; k < 26; k++) {
                        if (k !== c) {
                            best = Math.max(best, diagonal[k]);
                        }
                    }
                    dp[j][c] = Math.max(dp[j][c], best + 2);
                }
                diagonal = below;
            }
        }

        return Math.max(...dp[n - 1]);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n^2)$
- Space complexity: $O(26 \cdot n)$

> Where $n$ is the length of the string `s` and $26$ is the size of the lowercase English alphabet.

---

## Common Pitfalls

### Allowing Odd-Length Palindromes

Unlike the standard Longest Palindromic Subsequence problem, single characters cannot form a valid base case of length `1`. Returning `1` when `i == j` produces odd-length palindromes, so the base case must return `0` whenever `i >= j`.

### Forgetting the No-Equal-Adjacent Constraint

Standard interval DP uses only `(i, j)` as the state, which allows subsequences like `"aaaa"` where adjacent characters outside the center are equal. You must include the outer character (or forbidden previous character) in the DP state so matching `s[i] == s[j]` only wraps an inner palindrome with a strictly different outer character.

### Overwriting the Diagonal Before Reading It

In the space-optimized bottom-up solution, `dp[j]` holds row `i + 1` before it is updated for row `i`. Failing to snapshot `below = dp[j]` before mutating `dp[j]` corrupts `diagonal` for the next column `j + 1`, causing inner ranges `s[i + 1..j - 1]` to read stale or already-overwritten values.
