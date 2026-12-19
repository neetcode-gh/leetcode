## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Palindromes** - Knowing what makes a string read the same in both directions and how to compare its two ends
- **Recursion with Memoization** - The top-down solution works on substrings `s[l..r]` and caches each one
- **2D Dynamic Programming** - The bottom-up solution fills a table indexed by the two ends of a substring

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Think about the two ends of a substring `s[l..r]`.

- If `s[l] == s[r]`, these two characters already pair up, so we only need to fix the inside, `s[l + 1..r - 1]`.
- If they differ, one of them has no partner. We can insert a copy of `s[r]` on the left, which pairs it up and leaves `s[l..r - 1]` to fix, or insert a copy of `s[l]` on the right, which leaves `s[l + 1..r]`. Either way it costs one insertion, and we take the cheaper of the two.

A substring with at most one character is already a palindrome, so it needs `0` insertions.

Let `dfs(l, r)` be the minimum number of insertions to make `s[l..r]` a palindrome. The substrings are determined by `(l, r)`, so there are only $O(n^2)$ different calls, and we cache each of them.

### Algorithm

1. Let `n` be the length of `s` and create a cache for each pair `(l, r)`.
2. Define `dfs(l, r)`:
    - If `l >= r`, return `0`.
    - If `(l, r)` is cached, return the cached value.
    - If `s[l] == s[r]`, the answer is `dfs(l + 1, r - 1)`.
    - Otherwise, the answer is `1 + min(dfs(l + 1, r), dfs(l, r - 1))`.
    - Cache and return the answer.
3. Return `dfs(0, n - 1)`.

::tabs-start

```python
class Solution:
    def minInsertions(self, s: str) -> int:
        n = len(s)
        memo = {}

        def dfs(l, r):
            if l >= r:
                return 0
            if (l, r) in memo:
                return memo[(l, r)]

            if s[l] == s[r]:
                memo[(l, r)] = dfs(l + 1, r - 1)
            else:
                memo[(l, r)] = 1 + min(dfs(l + 1, r), dfs(l, r - 1))
            return memo[(l, r)]

        return dfs(0, n - 1)
```

```java
public class Solution {
    private int[][] memo;

    public int minInsertions(String s) {
        int n = s.length();
        memo = new int[n][n];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }
        return dfs(0, n - 1, s);
    }

    private int dfs(int l, int r, String s) {
        if (l >= r) return 0;
        if (memo[l][r] != -1) return memo[l][r];

        if (s.charAt(l) == s.charAt(r)) {
            memo[l][r] = dfs(l + 1, r - 1, s);
        } else {
            memo[l][r] = 1 + Math.min(dfs(l + 1, r, s), dfs(l, r - 1, s));
        }
        return memo[l][r];
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> memo;

    int minInsertions(string s) {
        int n = s.size();
        memo.assign(n, vector<int>(n, -1));
        return dfs(0, n - 1, s);
    }

    int dfs(int l, int r, string& s) {
        if (l >= r) return 0;
        if (memo[l][r] != -1) return memo[l][r];

        if (s[l] == s[r]) {
            memo[l][r] = dfs(l + 1, r - 1, s);
        } else {
            memo[l][r] = 1 + min(dfs(l + 1, r, s), dfs(l, r - 1, s));
        }
        return memo[l][r];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minInsertions(s) {
        const n = s.length;
        const memo = Array.from({ length: n }, () => new Array(n).fill(-1));

        const dfs = (l, r) => {
            if (l >= r) return 0;
            if (memo[l][r] !== -1) return memo[l][r];

            if (s[l] === s[r]) {
                memo[l][r] = dfs(l + 1, r - 1);
            } else {
                memo[l][r] = 1 + Math.min(dfs(l + 1, r), dfs(l, r - 1));
            }
            return memo[l][r];
        };

        return dfs(0, n - 1);
    }
}
```

```csharp
public class Solution {
    private int[,] memo;

    public int MinInsertions(string s) {
        int n = s.Length;
        memo = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                memo[i, j] = -1;
            }
        }
        return Dfs(0, n - 1, s);
    }

    private int Dfs(int l, int r, string s) {
        if (l >= r) return 0;
        if (memo[l, r] != -1) return memo[l, r];

        if (s[l] == s[r]) {
            memo[l, r] = Dfs(l + 1, r - 1, s);
        } else {
            memo[l, r] = 1 + Math.Min(Dfs(l + 1, r, s), Dfs(l, r - 1, s));
        }
        return memo[l, r];
    }
}
```

```go
func minInsertions(s string) int {
    n := len(s)
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, n)
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }

    var dfs func(l, r int) int
    dfs = func(l, r int) int {
        if l >= r {
            return 0
        }
        if memo[l][r] != -1 {
            return memo[l][r]
        }

        if s[l] == s[r] {
            memo[l][r] = dfs(l+1, r-1)
        } else {
            a, b := dfs(l+1, r), dfs(l, r-1)
            if b < a {
                a = b
            }
            memo[l][r] = 1 + a
        }
        return memo[l][r]
    }

    return dfs(0, n-1)
}
```

```kotlin
class Solution {
    fun minInsertions(s: String): Int {
        val n = s.length
        val memo = Array(n) { IntArray(n) { -1 } }

        fun dfs(l: Int, r: Int): Int {
            if (l >= r) return 0
            if (memo[l][r] != -1) return memo[l][r]

            if (s[l] == s[r]) {
                memo[l][r] = dfs(l + 1, r - 1)
            } else {
                memo[l][r] = 1 + minOf(dfs(l + 1, r), dfs(l, r - 1))
            }
            return memo[l][r]
        }

        return dfs(0, n - 1)
    }
}
```

```swift
class Solution {
    func minInsertions(_ s: String) -> Int {
        let chars = Array(s)
        let n = chars.count
        var memo = Array(repeating: Array(repeating: -1, count: n), count: n)

        func dfs(_ l: Int, _ r: Int) -> Int {
            if l >= r { return 0 }
            if memo[l][r] != -1 { return memo[l][r] }

            if chars[l] == chars[r] {
                memo[l][r] = dfs(l + 1, r - 1)
            } else {
                memo[l][r] = 1 + min(dfs(l + 1, r), dfs(l, r - 1))
            }
            return memo[l][r]
        }

        return dfs(0, n - 1)
    }
}
```

```rust
impl Solution {
    pub fn min_insertions(s: String) -> i32 {
        let chars = s.as_bytes();
        let n = chars.len();
        let mut memo = vec![vec![-1; n]; n];

        fn dfs(l: i32, r: i32, chars: &[u8], memo: &mut Vec<Vec<i32>>) -> i32 {
            if l >= r {
                return 0;
            }
            let (lu, ru) = (l as usize, r as usize);
            if memo[lu][ru] != -1 {
                return memo[lu][ru];
            }

            let res = if chars[lu] == chars[ru] {
                dfs(l + 1, r - 1, chars, memo)
            } else {
                1 + dfs(l + 1, r, chars, memo).min(dfs(l, r - 1, chars, memo))
            };
            memo[lu][ru] = res;
            res
        }

        dfs(0, n as i32 - 1, chars, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minInsertions(s: string): number {
        const n = s.length;
        const memo: number[][] = Array.from({ length: n }, () => new Array(n).fill(-1));

        const dfs = (l: number, r: number): number => {
            if (l >= r) return 0;
            if (memo[l][r] !== -1) return memo[l][r];

            if (s[l] === s[r]) {
                memo[l][r] = dfs(l + 1, r - 1);
            } else {
                memo[l][r] = 1 + Math.min(dfs(l + 1, r), dfs(l, r - 1));
            }
            return memo[l][r];
        };

        return dfs(0, n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of the string `s`.

---

## 2. Dynamic Programming (Bottom-Up, Space Optimized)

### Intuition

The recursion for `(l, r)` only needs substrings that are shorter: `(l + 1, r - 1)`, `(l + 1, r)` and `(l, r - 1)`. So we can fill the table by moving `l` from the end of the string toward the start, and for each `l` moving `r` to the right.

Let `dp[l][r]` be the answer for `s[l..r]`, with `dp[l][r] = 0` whenever `l >= r`. Row `l` depends only on row `l + 1` (the previous row we computed) and on earlier entries of its own row, so we keep just two arrays: `prev` for row `l + 1` and `cur` for row `l`.

- If `s[l] == s[r]`: `cur[r] = prev[r - 1]`
- Otherwise: `cur[r] = 1 + min(prev[r], cur[r - 1])`

When all rows are done, `prev[n - 1]` holds `dp[0][n - 1]`.

### Algorithm

1. Create `prev` of size `n` filled with `0`.
2. For `l` from `n - 1` down to `0`:
    - Create `cur` of size `n` filled with `0`.
    - For `r` from `l + 1` to `n - 1`:
        - If `s[l] == s[r]`, set `cur[r] = prev[r - 1]`.
        - Otherwise, set `cur[r] = 1 + min(prev[r], cur[r - 1])`.
    - Set `prev = cur`.
3. Return `prev[n - 1]`.

::tabs-start

```python
class Solution:
    def minInsertions(self, s: str) -> int:
        n = len(s)
        prev = [0] * n

        for l in range(n - 1, -1, -1):
            cur = [0] * n
            for r in range(l + 1, n):
                if s[l] == s[r]:
                    cur[r] = prev[r - 1]
                else:
                    cur[r] = 1 + min(prev[r], cur[r - 1])
            prev = cur

        return prev[n - 1]
```

```java
public class Solution {
    public int minInsertions(String s) {
        int n = s.length();
        int[] prev = new int[n];

        for (int l = n - 1; l >= 0; l--) {
            int[] cur = new int[n];
            for (int r = l + 1; r < n; r++) {
                if (s.charAt(l) == s.charAt(r)) {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + Math.min(prev[r], cur[r - 1]);
                }
            }
            prev = cur;
        }

        return prev[n - 1];
    }
}
```

```cpp
class Solution {
public:
    int minInsertions(string s) {
        int n = s.size();
        vector<int> prev(n, 0);

        for (int l = n - 1; l >= 0; l--) {
            vector<int> cur(n, 0);
            for (int r = l + 1; r < n; r++) {
                if (s[l] == s[r]) {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + min(prev[r], cur[r - 1]);
                }
            }
            prev = cur;
        }

        return prev[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minInsertions(s) {
        const n = s.length;
        let prev = new Array(n).fill(0);

        for (let l = n - 1; l >= 0; l--) {
            const cur = new Array(n).fill(0);
            for (let r = l + 1; r < n; r++) {
                if (s[l] === s[r]) {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + Math.min(prev[r], cur[r - 1]);
                }
            }
            prev = cur;
        }

        return prev[n - 1];
    }
}
```

```csharp
public class Solution {
    public int MinInsertions(string s) {
        int n = s.Length;
        int[] prev = new int[n];

        for (int l = n - 1; l >= 0; l--) {
            int[] cur = new int[n];
            for (int r = l + 1; r < n; r++) {
                if (s[l] == s[r]) {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + Math.Min(prev[r], cur[r - 1]);
                }
            }
            prev = cur;
        }

        return prev[n - 1];
    }
}
```

```go
func minInsertions(s string) int {
    n := len(s)
    prev := make([]int, n)

    for l := n - 1; l >= 0; l-- {
        cur := make([]int, n)
        for r := l + 1; r < n; r++ {
            if s[l] == s[r] {
                cur[r] = prev[r-1]
            } else {
                best := prev[r]
                if cur[r-1] < best {
                    best = cur[r-1]
                }
                cur[r] = 1 + best
            }
        }
        prev = cur
    }

    return prev[n-1]
}
```

```kotlin
class Solution {
    fun minInsertions(s: String): Int {
        val n = s.length
        var prev = IntArray(n)

        for (l in n - 1 downTo 0) {
            val cur = IntArray(n)
            for (r in l + 1 until n) {
                if (s[l] == s[r]) {
                    cur[r] = prev[r - 1]
                } else {
                    cur[r] = 1 + minOf(prev[r], cur[r - 1])
                }
            }
            prev = cur
        }

        return prev[n - 1]
    }
}
```

```swift
class Solution {
    func minInsertions(_ s: String) -> Int {
        let chars = Array(s)
        let n = chars.count
        var prev = Array(repeating: 0, count: n)

        for l in stride(from: n - 1, through: 0, by: -1) {
            var cur = Array(repeating: 0, count: n)
            if l + 1 < n {
                for r in (l + 1)..<n {
                    if chars[l] == chars[r] {
                        cur[r] = prev[r - 1]
                    } else {
                        cur[r] = 1 + min(prev[r], cur[r - 1])
                    }
                }
            }
            prev = cur
        }

        return prev[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn min_insertions(s: String) -> i32 {
        let chars = s.as_bytes();
        let n = chars.len();
        let mut prev = vec![0; n];

        for l in (0..n).rev() {
            let mut cur = vec![0; n];
            for r in (l + 1)..n {
                if chars[l] == chars[r] {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + prev[r].min(cur[r - 1]);
                }
            }
            prev = cur;
        }

        prev[n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minInsertions(s: string): number {
        const n = s.length;
        let prev: number[] = new Array(n).fill(0);

        for (let l = n - 1; l >= 0; l--) {
            const cur: number[] = new Array(n).fill(0);
            for (let r = l + 1; r < n; r++) {
                if (s[l] === s[r]) {
                    cur[r] = prev[r - 1];
                } else {
                    cur[r] = 1 + Math.min(prev[r], cur[r - 1]);
                }
            }
            prev = cur;
        }

        return prev[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Inserting into the Wrong Place

When the ends differ, the inserted character must mirror one end on the opposite side: add a copy of `s[r]` before `s[l]`, or a copy of `s[l]` after `s[r]`. Adding characters anywhere else cannot pair the mismatched end, so only the two recursive options `(l + 1, r)` and `(l, r - 1)` need to be considered.

### Wrong Base Case

A substring of length `0` or `1` is already a palindrome and costs `0`. Using `l == r` as the only base case misses the empty range reached when `s[l] == s[r]` for adjacent characters, giving `l > r`. Use `l >= r`.

### Taking the Minimum Even when the Ends Match

If `s[l] == s[r]`, pairing them is always at least as good as inserting a character. Also trying the two insertion options there is unnecessary, and forgetting the matching case entirely would overcount insertions.
