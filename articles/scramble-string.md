## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - A scramble is defined by recursively splitting a string into two parts
- **Dynamic Programming (Memoization)** - The same pair of substrings is checked again and again through different splits
- **3D DP Tables** - The bottom-up solution indexes states by two start positions and a length

---

## 1. Dynamic Programming (Top-Down)

### Intuition

The scrambling steps give us a direct way to check the answer. Take a substring of `s1` and a substring of `s2` of the same length `k`. If `k` is `1`, they match only if the characters are equal. Otherwise, the scramble must have made some first cut, so we try every cut position `l` (the left part of `s1` has length `l`) and ask whether either of these holds:

- **No swap:** the first `l` characters of `s1` scramble into the first `l` characters of `s2`, and the remaining `k - l` characters of `s1` scramble into the remaining `k - l` of `s2`.
- **Swap:** the first `l` characters of `s1` scramble into the **last** `l` characters of `s2`, and the remaining `k - l` of `s1` scramble into the **first** `k - l` of `s2`.

A state is fully described by `(i, j, k)`: the substring of `s1` starting at `i`, the substring of `s2` starting at `j`, and their shared length `k`. There are only $O(n^3)$ such states, but plain recursion would revisit them over and over, so we cache each result.

### Algorithm

1. Let `n` be the length of the strings and create a cache for every `(i, j, k)`.
2. Define `dfs(i, j, k)`:
    - If `k == 1`, return whether `s1[i] == s2[j]`.
    - If `(i, j, k)` is cached, return the cached value.
    - For each cut `l` from `1` to `k - 1`:
        - If `dfs(i, j, l)` and `dfs(i + l, j + l, k - l)` are both true, the answer is `true`.
        - If `dfs(i, j + k - l, l)` and `dfs(i + l, j, k - l)` are both true, the answer is `true`.
    - Otherwise the answer is `false`. Cache it and return it.
3. Return `dfs(0, 0, n)`.

::tabs-start

```python
class Solution:
    def isScramble(self, s1: str, s2: str) -> bool:
        n = len(s1)
        memo = {}

        def dfs(i, j, k):
            if k == 1:
                return s1[i] == s2[j]
            if (i, j, k) in memo:
                return memo[(i, j, k)]

            res = False
            for l in range(1, k):
                if dfs(i, j, l) and dfs(i + l, j + l, k - l):
                    res = True
                    break
                if dfs(i, j + k - l, l) and dfs(i + l, j, k - l):
                    res = True
                    break

            memo[(i, j, k)] = res
            return res

        return dfs(0, 0, n)
```

```java
public class Solution {
    private int[][][] memo;

    public boolean isScramble(String s1, String s2) {
        int n = s1.length();
        memo = new int[n][n][n + 1];
        return dfs(0, 0, n, s1, s2);
    }

    private boolean dfs(int i, int j, int k, String s1, String s2) {
        if (k == 1) return s1.charAt(i) == s2.charAt(j);
        if (memo[i][j][k] != 0) return memo[i][j][k] == 1;

        boolean res = false;
        for (int l = 1; l < k && !res; l++) {
            if (dfs(i, j, l, s1, s2) && dfs(i + l, j + l, k - l, s1, s2)) {
                res = true;
            } else if (dfs(i, j + k - l, l, s1, s2) && dfs(i + l, j, k - l, s1, s2)) {
                res = true;
            }
        }

        memo[i][j][k] = res ? 1 : 2;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int memo[30][30][31];

    bool isScramble(string s1, string s2) {
        int n = s1.size();
        memset(memo, 0, sizeof(memo));
        return dfs(0, 0, n, s1, s2);
    }

    bool dfs(int i, int j, int k, string& s1, string& s2) {
        if (k == 1) return s1[i] == s2[j];
        if (memo[i][j][k] != 0) return memo[i][j][k] == 1;

        bool res = false;
        for (int l = 1; l < k && !res; l++) {
            if (dfs(i, j, l, s1, s2) && dfs(i + l, j + l, k - l, s1, s2)) {
                res = true;
            } else if (dfs(i, j + k - l, l, s1, s2) && dfs(i + l, j, k - l, s1, s2)) {
                res = true;
            }
        }

        memo[i][j][k] = res ? 1 : 2;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    isScramble(s1, s2) {
        const n = s1.length;
        const memo = new Map();

        const dfs = (i, j, k) => {
            if (k === 1) return s1[i] === s2[j];
            const key = (i * 31 + j) * 31 + k;
            if (memo.has(key)) return memo.get(key);

            let res = false;
            for (let l = 1; l < k && !res; l++) {
                if (dfs(i, j, l) && dfs(i + l, j + l, k - l)) {
                    res = true;
                } else if (dfs(i, j + k - l, l) && dfs(i + l, j, k - l)) {
                    res = true;
                }
            }

            memo.set(key, res);
            return res;
        };

        return dfs(0, 0, n);
    }
}
```

```csharp
public class Solution {
    private int[,,] memo;

    public bool IsScramble(string s1, string s2) {
        int n = s1.Length;
        memo = new int[n, n, n + 1];
        return Dfs(0, 0, n, s1, s2);
    }

    private bool Dfs(int i, int j, int k, string s1, string s2) {
        if (k == 1) return s1[i] == s2[j];
        if (memo[i, j, k] != 0) return memo[i, j, k] == 1;

        bool res = false;
        for (int l = 1; l < k && !res; l++) {
            if (Dfs(i, j, l, s1, s2) && Dfs(i + l, j + l, k - l, s1, s2)) {
                res = true;
            } else if (Dfs(i, j + k - l, l, s1, s2) && Dfs(i + l, j, k - l, s1, s2)) {
                res = true;
            }
        }

        memo[i, j, k] = res ? 1 : 2;
        return res;
    }
}
```

```go
func isScramble(s1 string, s2 string) bool {
    n := len(s1)
    memo := make([][][]int, n)
    for i := range memo {
        memo[i] = make([][]int, n)
        for j := range memo[i] {
            memo[i][j] = make([]int, n+1)
        }
    }

    var dfs func(i, j, k int) bool
    dfs = func(i, j, k int) bool {
        if k == 1 {
            return s1[i] == s2[j]
        }
        if memo[i][j][k] != 0 {
            return memo[i][j][k] == 1
        }

        res := false
        for l := 1; l < k && !res; l++ {
            if dfs(i, j, l) && dfs(i+l, j+l, k-l) {
                res = true
            } else if dfs(i, j+k-l, l) && dfs(i+l, j, k-l) {
                res = true
            }
        }

        if res {
            memo[i][j][k] = 1
        } else {
            memo[i][j][k] = 2
        }
        return res
    }

    return dfs(0, 0, n)
}
```

```kotlin
class Solution {
    fun isScramble(s1: String, s2: String): Boolean {
        val n = s1.length
        val memo = Array(n) { Array(n) { IntArray(n + 1) } }

        fun dfs(i: Int, j: Int, k: Int): Boolean {
            if (k == 1) return s1[i] == s2[j]
            if (memo[i][j][k] != 0) return memo[i][j][k] == 1

            var res = false
            var l = 1
            while (l < k && !res) {
                if (dfs(i, j, l) && dfs(i + l, j + l, k - l)) {
                    res = true
                } else if (dfs(i, j + k - l, l) && dfs(i + l, j, k - l)) {
                    res = true
                }
                l++
            }

            memo[i][j][k] = if (res) 1 else 2
            return res
        }

        return dfs(0, 0, n)
    }
}
```

```swift
class Solution {
    func isScramble(_ s1: String, _ s2: String) -> Bool {
        let a = Array(s1), b = Array(s2)
        let n = a.count
        var memo = Array(
            repeating: Array(repeating: Array(repeating: 0, count: n + 1), count: n),
            count: n
        )

        func dfs(_ i: Int, _ j: Int, _ k: Int) -> Bool {
            if k == 1 { return a[i] == b[j] }
            if memo[i][j][k] != 0 { return memo[i][j][k] == 1 }

            var res = false
            var l = 1
            while l < k && !res {
                if dfs(i, j, l) && dfs(i + l, j + l, k - l) {
                    res = true
                } else if dfs(i, j + k - l, l) && dfs(i + l, j, k - l) {
                    res = true
                }
                l += 1
            }

            memo[i][j][k] = res ? 1 : 2
            return res
        }

        return dfs(0, 0, n)
    }
}
```

```rust
impl Solution {
    pub fn is_scramble(s1: String, s2: String) -> bool {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let n = a.len();
        let mut memo = vec![vec![vec![0u8; n + 1]; n]; n];

        fn dfs(i: usize, j: usize, k: usize, a: &[u8], b: &[u8], memo: &mut Vec<Vec<Vec<u8>>>) -> bool {
            if k == 1 {
                return a[i] == b[j];
            }
            if memo[i][j][k] != 0 {
                return memo[i][j][k] == 1;
            }

            let mut res = false;
            for l in 1..k {
                if dfs(i, j, l, a, b, memo) && dfs(i + l, j + l, k - l, a, b, memo) {
                    res = true;
                    break;
                }
                if dfs(i, j + k - l, l, a, b, memo) && dfs(i + l, j, k - l, a, b, memo) {
                    res = true;
                    break;
                }
            }

            memo[i][j][k] = if res { 1 } else { 2 };
            res
        }

        dfs(0, 0, n, a, b, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    isScramble(s1: string, s2: string): boolean {
        const n = s1.length;
        const memo = new Map<number, boolean>();

        const dfs = (i: number, j: number, k: number): boolean => {
            if (k === 1) return s1[i] === s2[j];
            const key = (i * 31 + j) * 31 + k;
            if (memo.has(key)) return memo.get(key)!;

            let res = false;
            for (let l = 1; l < k && !res; l++) {
                if (dfs(i, j, l) && dfs(i + l, j + l, k - l)) {
                    res = true;
                } else if (dfs(i, j + k - l, l) && dfs(i + l, j, k - l)) {
                    res = true;
                }
            }

            memo.set(key, res);
            return res;
        };

        return dfs(0, 0, n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^4)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of the strings `s1` and `s2`.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

The top-down recursion for length `k` only calls itself with strictly shorter lengths. So instead of recursing, we can fill the same table in order of increasing length.

Let `dp[k][i][j]` be `true` if the substring of `s1` of length `k` starting at `i` can be scrambled into the substring of `s2` of length `k` starting at `j`. Length `1` is the base case: `dp[1][i][j] = (s1[i] == s2[j])`. For larger lengths, every cut `l` is checked with exactly the same two conditions (no swap, swap), now reading already computed shorter lengths from the table.

The answer is `dp[n][0][0]`.

### Algorithm

1. Create `dp` of dimensions `(n + 1) x n x n`, filled with `false`.
2. For every `i` and `j`, set `dp[1][i][j] = (s1[i] == s2[j])`.
3. For each length `k` from `2` to `n`:
    - For each `i` from `0` to `n - k` and each `j` from `0` to `n - k`:
        - For each cut `l` from `1` to `k - 1`:
            - If `dp[l][i][j]` and `dp[k - l][i + l][j + l]` are true, set `dp[k][i][j] = true`.
            - If `dp[l][i][j + k - l]` and `dp[k - l][i + l][j]` are true, set `dp[k][i][j] = true`.
4. Return `dp[n][0][0]`.

::tabs-start

```python
class Solution:
    def isScramble(self, s1: str, s2: str) -> bool:
        n = len(s1)
        dp = [[[False] * n for _ in range(n)] for _ in range(n + 1)]

        for i in range(n):
            for j in range(n):
                dp[1][i][j] = s1[i] == s2[j]

        for k in range(2, n + 1):
            for i in range(n - k + 1):
                for j in range(n - k + 1):
                    for l in range(1, k):
                        if dp[l][i][j] and dp[k - l][i + l][j + l]:
                            dp[k][i][j] = True
                            break
                        if dp[l][i][j + k - l] and dp[k - l][i + l][j]:
                            dp[k][i][j] = True
                            break

        return dp[n][0][0]
```

```java
public class Solution {
    public boolean isScramble(String s1, String s2) {
        int n = s1.length();
        boolean[][][] dp = new boolean[n + 1][n][n];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dp[1][i][j] = s1.charAt(i) == s2.charAt(j);
            }
        }

        for (int k = 2; k <= n; k++) {
            for (int i = 0; i + k <= n; i++) {
                for (int j = 0; j + k <= n; j++) {
                    for (int l = 1; l < k && !dp[k][i][j]; l++) {
                        if (dp[l][i][j] && dp[k - l][i + l][j + l]) {
                            dp[k][i][j] = true;
                        } else if (dp[l][i][j + k - l] && dp[k - l][i + l][j]) {
                            dp[k][i][j] = true;
                        }
                    }
                }
            }
        }

        return dp[n][0][0];
    }
}
```

```cpp
class Solution {
public:
    bool isScramble(string s1, string s2) {
        int n = s1.size();
        vector<vector<vector<bool>>> dp(
            n + 1, vector<vector<bool>>(n, vector<bool>(n, false)));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dp[1][i][j] = s1[i] == s2[j];
            }
        }

        for (int k = 2; k <= n; k++) {
            for (int i = 0; i + k <= n; i++) {
                for (int j = 0; j + k <= n; j++) {
                    for (int l = 1; l < k && !dp[k][i][j]; l++) {
                        if (dp[l][i][j] && dp[k - l][i + l][j + l]) {
                            dp[k][i][j] = true;
                        } else if (dp[l][i][j + k - l] && dp[k - l][i + l][j]) {
                            dp[k][i][j] = true;
                        }
                    }
                }
            }
        }

        return dp[n][0][0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    isScramble(s1, s2) {
        const n = s1.length;
        const dp = Array.from({ length: n + 1 }, () =>
            Array.from({ length: n }, () => new Array(n).fill(false)),
        );

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) {
                dp[1][i][j] = s1[i] === s2[j];
            }
        }

        for (let k = 2; k <= n; k++) {
            for (let i = 0; i + k <= n; i++) {
                for (let j = 0; j + k <= n; j++) {
                    for (let l = 1; l < k && !dp[k][i][j]; l++) {
                        if (dp[l][i][j] && dp[k - l][i + l][j + l]) {
                            dp[k][i][j] = true;
                        } else if (dp[l][i][j + k - l] && dp[k - l][i + l][j]) {
                            dp[k][i][j] = true;
                        }
                    }
                }
            }
        }

        return dp[n][0][0];
    }
}
```

```csharp
public class Solution {
    public bool IsScramble(string s1, string s2) {
        int n = s1.Length;
        bool[,,] dp = new bool[n + 1, n, n];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dp[1, i, j] = s1[i] == s2[j];
            }
        }

        for (int k = 2; k <= n; k++) {
            for (int i = 0; i + k <= n; i++) {
                for (int j = 0; j + k <= n; j++) {
                    for (int l = 1; l < k && !dp[k, i, j]; l++) {
                        if (dp[l, i, j] && dp[k - l, i + l, j + l]) {
                            dp[k, i, j] = true;
                        } else if (dp[l, i, j + k - l] && dp[k - l, i + l, j]) {
                            dp[k, i, j] = true;
                        }
                    }
                }
            }
        }

        return dp[n, 0, 0];
    }
}
```

```go
func isScramble(s1 string, s2 string) bool {
    n := len(s1)
    dp := make([][][]bool, n+1)
    for k := range dp {
        dp[k] = make([][]bool, n)
        for i := range dp[k] {
            dp[k][i] = make([]bool, n)
        }
    }

    for i := 0; i < n; i++ {
        for j := 0; j < n; j++ {
            dp[1][i][j] = s1[i] == s2[j]
        }
    }

    for k := 2; k <= n; k++ {
        for i := 0; i+k <= n; i++ {
            for j := 0; j+k <= n; j++ {
                for l := 1; l < k && !dp[k][i][j]; l++ {
                    if dp[l][i][j] && dp[k-l][i+l][j+l] {
                        dp[k][i][j] = true
                    } else if dp[l][i][j+k-l] && dp[k-l][i+l][j] {
                        dp[k][i][j] = true
                    }
                }
            }
        }
    }

    return dp[n][0][0]
}
```

```kotlin
class Solution {
    fun isScramble(s1: String, s2: String): Boolean {
        val n = s1.length
        val dp = Array(n + 1) { Array(n) { BooleanArray(n) } }

        for (i in 0 until n) {
            for (j in 0 until n) {
                dp[1][i][j] = s1[i] == s2[j]
            }
        }

        for (k in 2..n) {
            for (i in 0..n - k) {
                for (j in 0..n - k) {
                    var l = 1
                    while (l < k && !dp[k][i][j]) {
                        if (dp[l][i][j] && dp[k - l][i + l][j + l]) {
                            dp[k][i][j] = true
                        } else if (dp[l][i][j + k - l] && dp[k - l][i + l][j]) {
                            dp[k][i][j] = true
                        }
                        l++
                    }
                }
            }
        }

        return dp[n][0][0]
    }
}
```

```swift
class Solution {
    func isScramble(_ s1: String, _ s2: String) -> Bool {
        let a = Array(s1), b = Array(s2)
        let n = a.count
        var dp = Array(
            repeating: Array(repeating: Array(repeating: false, count: n), count: n),
            count: n + 1
        )

        for i in 0..<n {
            for j in 0..<n {
                dp[1][i][j] = a[i] == b[j]
            }
        }

        if n >= 2 {
            for k in 2...n {
                for i in 0...(n - k) {
                    for j in 0...(n - k) {
                        var l = 1
                        while l < k && !dp[k][i][j] {
                            if dp[l][i][j] && dp[k - l][i + l][j + l] {
                                dp[k][i][j] = true
                            } else if dp[l][i][j + k - l] && dp[k - l][i + l][j] {
                                dp[k][i][j] = true
                            }
                            l += 1
                        }
                    }
                }
            }
        }

        return dp[n][0][0]
    }
}
```

```rust
impl Solution {
    pub fn is_scramble(s1: String, s2: String) -> bool {
        let a = s1.as_bytes();
        let b = s2.as_bytes();
        let n = a.len();
        let mut dp = vec![vec![vec![false; n]; n]; n + 1];

        for i in 0..n {
            for j in 0..n {
                dp[1][i][j] = a[i] == b[j];
            }
        }

        for k in 2..=n {
            for i in 0..=(n - k) {
                for j in 0..=(n - k) {
                    for l in 1..k {
                        if dp[l][i][j] && dp[k - l][i + l][j + l] {
                            dp[k][i][j] = true;
                            break;
                        }
                        if dp[l][i][j + k - l] && dp[k - l][i + l][j] {
                            dp[k][i][j] = true;
                            break;
                        }
                    }
                }
            }
        }

        dp[n][0][0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s1
     * @param {string} s2
     * @return {boolean}
     */
    isScramble(s1: string, s2: string): boolean {
        const n = s1.length;
        const dp: boolean[][][] = Array.from({ length: n + 1 }, () =>
            Array.from({ length: n }, () => new Array(n).fill(false)),
        );

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) {
                dp[1][i][j] = s1[i] === s2[j];
            }
        }

        for (let k = 2; k <= n; k++) {
            for (let i = 0; i + k <= n; i++) {
                for (let j = 0; j + k <= n; j++) {
                    for (let l = 1; l < k && !dp[k][i][j]; l++) {
                        if (dp[l][i][j] && dp[k - l][i + l][j + l]) {
                            dp[k][i][j] = true;
                        } else if (dp[l][i][j + k - l] && dp[k - l][i + l][j]) {
                            dp[k][i][j] = true;
                        }
                    }
                }
            }
        }

        return dp[n][0][0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^4)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of the strings `s1` and `s2`.

---

## Common Pitfalls

### Forgetting the Swapped Case

After cutting, the left part of `s1` can end up at the **end** of `s2`. In that case it is compared against `s2[j + k - l ...]`, and the right part of `s1` against the beginning of `s2`. Checking only the in-order pairing misses scrambles such as `"abc"` to `"bca"`.

### Getting the Swapped Offsets Wrong

In the swapped case, the left part has length `l` and starts in `s2` at `j + k - l`, while the right part has length `k - l` and starts at `j`. Mixing up `l` and `k - l` produces mismatched substring lengths.

### Skipping Memoization

Without caching, the same `(i, j, k)` triple is solved many times through different cut sequences, and the running time grows exponentially with the length. Even though `n` is at most `30`, the plain recursion is far too slow.
