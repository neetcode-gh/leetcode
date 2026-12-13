## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Longest Palindromic Subsequence (LPS)** - Finding the longest palindromic subsequence of a string using interval dynamic programming
- **Dynamic Programming (2D)** - Building bottom-up DP tables over substring ranges `[i, j]`
- **Space Optimization in DP** - Compressing a 2D DP table into a 1D rolling array using a temporary variable for diagonal dependencies

---

## 1. Dynamic Programming (Longest Palindromic Subsequence)

### Intuition

A string `s` of length `n` can be transformed into a palindrome by deleting at most `k` characters if and only if `s` contains a palindromic subsequence of length at least `n - k`. Every character outside that subsequence is removed, so the minimum number of removals needed is `n - LPS(s)`.

Define `dp[i][j]` as the length of the longest palindromic subsequence within `s[i..j]`. Every single character is a palindrome of length `1` (`dp[i][i] = 1`). When `s[i] == s[j]`, both endpoints match and extend the inner palindrome by `2` (`dp[i + 1][j - 1] + 2`). Otherwise, we drop either endpoint and take the better result: `max(dp[i + 1][j], dp[i][j - 1])`.

### Algorithm

1. Initialize an `n x n` DP table `dp` filled with `0`, and set `dp[i][i] = 1` for all `0 <= i < n`.
2. Iterate `i` from `n - 2` down to `0` and `j` from `i + 1` to `n - 1`:
   - If `s[i] == s[j]`, set `dp[i][j] = dp[i + 1][j - 1] + 2`.
   - Otherwise, set `dp[i][j] = max(dp[i + 1][j], dp[i][j - 1])`.
3. Return `n - dp[0][n - 1] <= k`.

::tabs-start

```python
class Solution:
    def isValidPalindrome(self, s: str, k: int) -> bool:
        n = len(s)
        dp = [[0] * n for _ in range(n)]
        for i in range(n):
            dp[i][i] = 1

        for i in range(n - 2, -1, -1):
            for j in range(i + 1, n):
                if s[i] == s[j]:
                    dp[i][j] = dp[i + 1][j - 1] + 2
                else:
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1])

        return n - dp[0][n - 1] <= k
```

```java
class Solution {
    public boolean isValidPalindrome(String s, int k) {
        int n = s.length();
        int[][] dp = new int[n][n];
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s.charAt(i) == s.charAt(j)) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = Math.max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return n - dp[0][n - 1] <= k;
    }
}
```

```cpp
class Solution {
public:
    bool isValidPalindrome(string s, int k) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return n - dp[0][n - 1] <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s, k) {
        const n = s.length;
        const dp = Array.from({ length: n }, () => new Array(n).fill(0));
        for (let i = 0; i < n; i++) {
            dp[i][i] = 1;
        }

        for (let i = n - 2; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (s[i] === s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = Math.max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return n - dp[0][n - 1] <= k;
    }
}
```

```csharp
public class Solution {
    public bool IsValidPalindrome(string s, int k) {
        int n = s.Length;
        int[][] dp = new int[n][];
        for (int i = 0; i < n; i++) {
            dp[i] = new int[n];
            dp[i][i] = 1;
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = Math.Max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return n - dp[0][n - 1] <= k;
    }
}
```

```go
func isValidPalindrome(s string, k int) bool {
    n := len(s)
    dp := make([][]int, n)
    for i := 0; i < n; i++ {
        dp[i] = make([]int, n)
        dp[i][i] = 1
    }

    for i := n - 2; i >= 0; i-- {
        for j := i + 1; j < n; j++ {
            if s[i] == s[j] {
                dp[i][j] = dp[i+1][j-1] + 2
            } else if dp[i+1][j] >= dp[i][j-1] {
                dp[i][j] = dp[i+1][j]
            } else {
                dp[i][j] = dp[i][j-1]
            }
        }
    }

    return n-dp[0][n-1] <= k
}
```

```kotlin
class Solution {
    fun isValidPalindrome(s: String, k: Int): Boolean {
        val n = s.length
        val dp = Array(n) { IntArray(n) }
        for (i in 0 until n) {
            dp[i][i] = 1
        }

        for (i in n - 2 downTo 0) {
            for (j in i + 1 until n) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2
                } else {
                    dp[i][j] = maxOf(dp[i + 1][j], dp[i][j - 1])
                }
            }
        }

        return n - dp[0][n - 1] <= k
    }
}
```

```swift
class Solution {
    func isValidPalindrome(_ s: String, _ k: Int) -> Bool {
        let chars = Array(s)
        let n = chars.count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: n)
        for i in 0..<n {
            dp[i][i] = 1
        }

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                for j in (i + 1)..<n {
                    if chars[i] == chars[j] {
                        dp[i][j] = dp[i + 1][j - 1] + 2
                    } else {
                        dp[i][j] = max(dp[i + 1][j], dp[i][j - 1])
                    }
                }
            }
        }

        return n - dp[0][n - 1] <= k
    }
}
```

```rust
impl Solution {
    pub fn is_valid_palindrome(s: String, k: i32) -> bool {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut dp = vec![vec![0; n]; n];
        for i in 0..n {
            dp[i][i] = 1;
        }

        for i in (0..n - 1).rev() {
            for j in (i + 1)..n {
                if bytes[i] == bytes[j] {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = dp[i + 1][j].max(dp[i][j - 1]);
                }
            }
        }

        (n as i32) - dp[0][n - 1] <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s: string, k: number): boolean {
        const n = s.length;
        const dp: number[][] = Array.from({ length: n }, () =>
            new Array(n).fill(0),
        );
        for (let i = 0; i < n; i++) {
            dp[i][i] = 1;
        }

        for (let i = n - 2; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (s[i] === s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = Math.max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return n - dp[0][n - 1] <= k;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `s`.

---

## 2. Dynamic Programming (Minimum Removals - 2D)

### Intuition

Instead of computing the longest palindromic subsequence first, we can directly define `dp[i][j]` as the minimum number of character removals needed to turn `s[i..j]` into a palindrome. Any substring of length `0` or `1` is already a palindrome, so `dp[i][j] = 0` whenever `i >= j`.

If `s[i] == s[j]`, neither endpoint needs to be removed, so `dp[i][j] = dp[i + 1][j - 1]`. Otherwise, we must remove either `s[i]` or `s[j]`, costing `1` removal plus the minimum of the two smaller subproblems: `1 + min(dp[i + 1][j], dp[i][j - 1])`.

### Algorithm

1. Initialize an `n x n` DP table `dp` filled with `0`.
2. Iterate `i` from `n - 2` down to `0` and `j` from `i + 1` to `n - 1`:
   - If `s[i] == s[j]`, set `dp[i][j] = dp[i + 1][j - 1]`.
   - Otherwise, set `dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1])`.
3. Return `dp[0][n - 1] <= k`.

::tabs-start

```python
class Solution:
    def isValidPalindrome(self, s: str, k: int) -> bool:
        n = len(s)
        dp = [[0] * n for _ in range(n)]

        for i in range(n - 2, -1, -1):
            for j in range(i + 1, n):
                if s[i] == s[j]:
                    dp[i][j] = dp[i + 1][j - 1]
                else:
                    dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1])

        return dp[0][n - 1] <= k
```

```java
class Solution {
    public boolean isValidPalindrome(String s, int k) {
        int n = s.length();
        int[][] dp = new int[n][n];

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s.charAt(i) == s.charAt(j)) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + Math.min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1] <= k;
    }
}
```

```cpp
class Solution {
public:
    bool isValidPalindrome(string s, int k) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1] <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s, k) {
        const n = s.length;
        const dp = Array.from({ length: n }, () => new Array(n).fill(0));

        for (let i = n - 2; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (s[i] === s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + Math.min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1] <= k;
    }
}
```

```csharp
public class Solution {
    public bool IsValidPalindrome(string s, int k) {
        int n = s.Length;
        int[][] dp = new int[n][];
        for (int i = 0; i < n; i++) {
            dp[i] = new int[n];
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + Math.Min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1] <= k;
    }
}
```

```go
func isValidPalindrome(s string, k int) bool {
    n := len(s)
    dp := make([][]int, n)
    for i := 0; i < n; i++ {
        dp[i] = make([]int, n)
    }

    for i := n - 2; i >= 0; i-- {
        for j := i + 1; j < n; j++ {
            if s[i] == s[j] {
                dp[i][j] = dp[i+1][j-1]
            } else if dp[i+1][j] <= dp[i][j-1] {
                dp[i][j] = 1 + dp[i+1][j]
            } else {
                dp[i][j] = 1 + dp[i][j-1]
            }
        }
    }

    return dp[0][n-1] <= k
}
```

```kotlin
class Solution {
    fun isValidPalindrome(s: String, k: Int): Boolean {
        val n = s.length
        val dp = Array(n) { IntArray(n) }

        for (i in n - 2 downTo 0) {
            for (j in i + 1 until n) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1]
                } else {
                    dp[i][j] = 1 + minOf(dp[i + 1][j], dp[i][j - 1])
                }
            }
        }

        return dp[0][n - 1] <= k
    }
}
```

```swift
class Solution {
    func isValidPalindrome(_ s: String, _ k: Int) -> Bool {
        let chars = Array(s)
        let n = chars.count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: n)

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                for j in (i + 1)..<n {
                    if chars[i] == chars[j] {
                        dp[i][j] = dp[i + 1][j - 1]
                    } else {
                        dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1])
                    }
                }
            }
        }

        return dp[0][n - 1] <= k
    }
}
```

```rust
impl Solution {
    pub fn is_valid_palindrome(s: String, k: i32) -> bool {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut dp = vec![vec![0; n]; n];

        for i in (0..n - 1).rev() {
            for j in (i + 1)..n {
                if bytes[i] == bytes[j] {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + dp[i + 1][j].min(dp[i][j - 1]);
                }
            }
        }

        dp[0][n - 1] <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s: string, k: number): boolean {
        const n = s.length;
        const dp: number[][] = Array.from({ length: n }, () =>
            new Array(n).fill(0),
        );

        for (let i = n - 2; i >= 0; i--) {
            for (let j = i + 1; j < n; j++) {
                if (s[i] === s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + Math.min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[0][n - 1] <= k;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `s`.

---

## 3. Dynamic Programming (Space-Optimized)

### Intuition

Notice that when computing row `i` in the 2D table, every cell `dp[i][j]` only references `dp[i + 1][j - 1]` (the previous row's previous column), `dp[i + 1][j]` (the previous row's current column), and `dp[i][j - 1]` (the current row's previous column).

We can collapse the table into a single 1D array `dp` of length `n`. As `j` moves from `i + 1` to `n - 1`, `dp[j]` still holds `dp[i + 1][j]` before we overwrite it, `dp[j - 1]` already holds `dp[i][j - 1]`, and a scalar variable `prev` carries `dp[i + 1][j - 1]` from the previous iteration of `j`. This cuts space usage from $O(n^2)$ to $O(n)$.

### Algorithm

1. Initialize a 1D array `dp` of length `n` filled with `0`.
2. For `i` from `n - 2` down to `0`:
   - Set `prev = 0` (representing `dp[i + 1][i] = 0`).
   - For `j` from `i + 1` to `n - 1`:
     - Save `temp = dp[j]` (the value of `dp[i + 1][j]` before updating).
     - If `s[i] == s[j]`, set `dp[j] = prev`.
     - Otherwise, set `dp[j] = 1 + min(dp[j], dp[j - 1])`.
     - Update `prev = temp`.
3. Return `dp[n - 1] <= k`.

::tabs-start

```python
class Solution:
    def isValidPalindrome(self, s: str, k: int) -> bool:
        n = len(s)
        dp = [0] * n

        for i in range(n - 2, -1, -1):
            prev = 0
            for j in range(i + 1, n):
                temp = dp[j]
                if s[i] == s[j]:
                    dp[j] = prev
                else:
                    dp[j] = 1 + min(dp[j], dp[j - 1])
                prev = temp

        return dp[n - 1] <= k
```

```java
class Solution {
    public boolean isValidPalindrome(String s, int k) {
        int n = s.length();
        int[] dp = new int[n];

        for (int i = n - 2; i >= 0; i--) {
            int prev = 0;
            for (int j = i + 1; j < n; j++) {
                int temp = dp[j];
                if (s.charAt(i) == s.charAt(j)) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + Math.min(dp[j], dp[j - 1]);
                }
                prev = temp;
            }
        }

        return dp[n - 1] <= k;
    }
}
```

```cpp
class Solution {
public:
    bool isValidPalindrome(string s, int k) {
        int n = s.length();
        vector<int> dp(n, 0);

        for (int i = n - 2; i >= 0; i--) {
            int prev = 0;
            for (int j = i + 1; j < n; j++) {
                int temp = dp[j];
                if (s[i] == s[j]) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + min(dp[j], dp[j - 1]);
                }
                prev = temp;
            }
        }

        return dp[n - 1] <= k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s, k) {
        const n = s.length;
        const dp = new Array(n).fill(0);

        for (let i = n - 2; i >= 0; i--) {
            let prev = 0;
            for (let j = i + 1; j < n; j++) {
                const temp = dp[j];
                if (s[i] === s[j]) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + Math.min(dp[j], dp[j - 1]);
                }
                prev = temp;
            }
        }

        return dp[n - 1] <= k;
    }
}
```

```csharp
public class Solution {
    public bool IsValidPalindrome(string s, int k) {
        int n = s.Length;
        int[] dp = new int[n];

        for (int i = n - 2; i >= 0; i--) {
            int prev = 0;
            for (int j = i + 1; j < n; j++) {
                int temp = dp[j];
                if (s[i] == s[j]) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + Math.Min(dp[j], dp[j - 1]);
                }
                prev = temp;
            }
        }

        return dp[n - 1] <= k;
    }
}
```

```go
func isValidPalindrome(s string, k int) bool {
    n := len(s)
    dp := make([]int, n)

    for i := n - 2; i >= 0; i-- {
        prev := 0
        for j := i + 1; j < n; j++ {
            temp := dp[j]
            if s[i] == s[j] {
                dp[j] = prev
            } else if dp[j] <= dp[j-1] {
                dp[j] = 1 + dp[j]
            } else {
                dp[j] = 1 + dp[j-1]
            }
            prev = temp
        }
    }

    return dp[n-1] <= k
}
```

```kotlin
class Solution {
    fun isValidPalindrome(s: String, k: Int): Boolean {
        val n = s.length
        val dp = IntArray(n)

        for (i in n - 2 downTo 0) {
            var prev = 0
            for (j in i + 1 until n) {
                val temp = dp[j]
                if (s[i] == s[j]) {
                    dp[j] = prev
                } else {
                    dp[j] = 1 + minOf(dp[j], dp[j - 1])
                }
                prev = temp
            }
        }

        return dp[n - 1] <= k
    }
}
```

```swift
class Solution {
    func isValidPalindrome(_ s: String, _ k: Int) -> Bool {
        let chars = Array(s)
        let n = chars.count
        var dp = Array(repeating: 0, count: n)

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                var prev = 0
                for j in (i + 1)..<n {
                    let temp = dp[j]
                    if chars[i] == chars[j] {
                        dp[j] = prev
                    } else {
                        dp[j] = 1 + min(dp[j], dp[j - 1])
                    }
                    prev = temp
                }
            }
        }

        return dp[n - 1] <= k
    }
}
```

```rust
impl Solution {
    pub fn is_valid_palindrome(s: String, k: i32) -> bool {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut dp = vec![0; n];

        for i in (0..n - 1).rev() {
            let mut prev = 0;
            for j in (i + 1)..n {
                let temp = dp[j];
                if bytes[i] == bytes[j] {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + dp[j].min(dp[j - 1]);
                }
                prev = temp;
            }
        }

        dp[n - 1] <= k
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} k
     * @return {boolean}
     */
    isValidPalindrome(s: string, k: number): boolean {
        const n = s.length;
        const dp: number[] = new Array(n).fill(0);

        for (let i = n - 2; i >= 0; i--) {
            let prev = 0;
            for (let j = i + 1; j < n; j++) {
                const temp = dp[j];
                if (s[i] === s[j]) {
                    dp[j] = prev;
                } else {
                    dp[j] = 1 + Math.min(dp[j], dp[j - 1]);
                }
                prev = temp;
            }
        }

        return dp[n - 1] <= k;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `s`.

---

## Common Pitfalls

### Overwriting the Diagonal Value in 1D Space Optimization

In the space-optimized approach, updating `dp[j]` immediately destroys `dp[i + 1][j]`, which is needed as the diagonal `dp[i + 1][(j + 1) - 1]` on the very next iteration of `j`. Always save `temp = dp[j]` before modifying `dp[j]` and assign `prev = temp` at the end of each inner iteration.

### Iterating Outer Index `i` in the Wrong Direction

Because `dp[i][j]` depends on `dp[i + 1][j]` and `dp[i + 1][j - 1]`, row `i + 1` must be computed before row `i`. Looping `i` forward from `0` to `n - 1` reads uncomputed future rows and produces wrong answers.
