## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - Computing common substring lengths between pairs of prefixes
- **Binary Search on Answer** - Exploiting monotonicity when a repeating substring of length `L` guarantees one of every smaller length
- **Rolling Hash (Rabin-Karp)** - Computing substring hashes in $O(1)$ per slide to detect duplicates efficiently

---

## 1. Dynamic Programming (Bottom-Up 2D)

### Intuition

A repeating substring occurs at two distinct ending positions `i - 1` and `j - 1` (with `i < j`). If we define `dp[i][j]` as the length of the longest common suffix of prefixes `s[0..i-1]` and `s[0..j-1]` where `i < j`, then whenever `s[i - 1] == s[j - 1]`, we extend the matching suffix ending at `(i - 1, j - 1)` by `1`: `dp[i][j] = dp[i - 1][j - 1] + 1`. Because `i < j` enforces distinct starting positions while allowing the two occurrences to overlap, the maximum value across the table is our answer.

### Algorithm

1. Let $n$ be the length of `s`. Initialize a 2D array `dp` of size `(n + 1) x (n + 1)` with `0` and `answer = 0`.
2. For `i` from `1` to `n`:
   - For `j` from `i + 1` to `n`:
     - If `s[i - 1] == s[j - 1]`, set `dp[i][j] = dp[i - 1][j - 1] + 1` and update `answer = max(answer, dp[i][j])`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def longestRepeatingSubstring(self, s: str) -> int:
        n = len(s)
        dp = [[0] * (n + 1) for _ in range(n + 1)]
        answer = 0

        for i in range(1, n + 1):
            for j in range(i + 1, n + 1):
                if s[i - 1] == s[j - 1]:
                    dp[i][j] = dp[i - 1][j - 1] + 1
                    answer = max(answer, dp[i][j])

        return answer
```

```java
class Solution {
    public int longestRepeatingSubstring(String s) {
        int n = s.length();
        int[][] dp = new int[n + 1][n + 1];
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (s.charAt(i - 1) == s.charAt(j - 1)) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = Math.max(answer, dp[i][j]);
                }
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int longestRepeatingSubstring(string s) {
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (s[i - 1] == s[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = max(answer, dp[i][j]);
                }
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s) {
        const n = s.length;
        const dp = Array.from({ length: n + 1 }, () => Array(n + 1).fill(0));
        let answer = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (s[i - 1] === s[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = Math.max(answer, dp[i][j]);
                }
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int LongestRepeatingSubstring(string s) {
        int n = s.Length;
        int[][] dp = new int[n + 1][];
        for (int i = 0; i <= n; i++) {
            dp[i] = new int[n + 1];
        }
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (s[i - 1] == s[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = Math.Max(answer, dp[i][j]);
                }
            }
        }

        return answer;
    }
}
```

```go
func longestRepeatingSubstring(s string) int {
    n := len(s)
    dp := make([][]int, n+1)
    for i := range dp {
        dp[i] = make([]int, n+1)
    }
    answer := 0

    for i := 1; i <= n; i++ {
        for j := i + 1; j <= n; j++ {
            if s[i-1] == s[j-1] {
                dp[i][j] = dp[i-1][j-1] + 1
                if dp[i][j] > answer {
                    answer = dp[i][j]
                }
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestRepeatingSubstring(s: String): Int {
        val n = s.length
        val dp = Array(n + 1) { IntArray(n + 1) }
        var answer = 0

        for (i in 1..n) {
            for (j in i + 1..n) {
                if (s[i - 1] == s[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1
                    answer = maxOf(answer, dp[i][j])
                }
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestRepeatingSubstring(_ s: String) -> Int {
        let a = Array(s.utf8)
        let n = a.count
        var dp = Array(repeating: Array(repeating: 0, count: n + 1), count: n + 1)
        var answer = 0

        for i in 1...n {
            if i == n { break }
            for j in (i + 1)...n {
                if a[i - 1] == a[j - 1] {
                    dp[i][j] = dp[i - 1][j - 1] + 1
                    answer = max(answer, dp[i][j])
                }
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_repeating_substring(s: String) -> i32 {
        let a = s.as_bytes();
        let n = a.len();
        let mut dp = vec![vec![0; n + 1]; n + 1];
        let mut answer = 0;

        for i in 1..=n {
            for j in i + 1..=n {
                if a[i - 1] == a[j - 1] {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = answer.max(dp[i][j]);
                }
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s: string): number {
        const n = s.length;
        const dp: number[][] = Array.from({ length: n + 1 }, () =>
            Array(n + 1).fill(0),
        );
        let answer = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = i + 1; j <= n; j++) {
                if (s[i - 1] === s[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    answer = Math.max(answer, dp[i][j]);
                }
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of the string `s`.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Notice that `dp[i][j]` only depends on the diagonal predecessor `dp[i - 1][j - 1]` from the immediately preceding row. We can maintain just a single 1D array `dp` of length `n + 1` and iterate `j` backward from `n` down to `i + 1`. Because `dp[j - 1]` has not yet been updated for row `i`, it still stores `dp[i - 1][j - 1]`, and when characters do not match we explicitly reset `dp[j]` to `0` so stale values from earlier rows are cleared.

### Algorithm

1. Initialize a 1D array `dp` of length `n + 1` with `0` and `answer = 0`.
2. For `i` from `1` to `n`:
   - For `j` from `n` down to `i + 1`:
     - If `s[i - 1] == s[j - 1]`, set `dp[j] = dp[j - 1] + 1`; otherwise set `dp[j] = 0`.
     - Update `answer = max(answer, dp[j])`.
3. Return `answer`.

::tabs-start

```python
class Solution:
    def longestRepeatingSubstring(self, s: str) -> int:
        n = len(s)
        dp = [0] * (n + 1)
        answer = 0

        for i in range(1, n + 1):
            for j in range(n, i, -1):
                dp[j] = dp[j - 1] + 1 if s[i - 1] == s[j - 1] else 0
                answer = max(answer, dp[j])

        return answer
```

```java
class Solution {
    public int longestRepeatingSubstring(String s) {
        int n = s.length();
        int[] dp = new int[n + 1];
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = n; j > i; j--) {
                dp[j] = s.charAt(i - 1) == s.charAt(j - 1) ? dp[j - 1] + 1 : 0;
                answer = Math.max(answer, dp[j]);
            }
        }

        return answer;
    }
}
```

```cpp
class Solution {
public:
    int longestRepeatingSubstring(string s) {
        int n = s.size();
        vector<int> dp(n + 1, 0);
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = n; j > i; j--) {
                dp[j] = s[i - 1] == s[j - 1] ? dp[j - 1] + 1 : 0;
                answer = max(answer, dp[j]);
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s) {
        const n = s.length;
        const dp = Array(n + 1).fill(0);
        let answer = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = n; j > i; j--) {
                dp[j] = s[i - 1] === s[j - 1] ? dp[j - 1] + 1 : 0;
                answer = Math.max(answer, dp[j]);
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    public int LongestRepeatingSubstring(string s) {
        int n = s.Length;
        int[] dp = new int[n + 1];
        int answer = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = n; j > i; j--) {
                dp[j] = s[i - 1] == s[j - 1] ? dp[j - 1] + 1 : 0;
                answer = Math.Max(answer, dp[j]);
            }
        }

        return answer;
    }
}
```

```go
func longestRepeatingSubstring(s string) int {
    n := len(s)
    dp := make([]int, n+1)
    answer := 0

    for i := 1; i <= n; i++ {
        for j := n; j > i; j-- {
            if s[i-1] == s[j-1] {
                dp[j] = dp[j-1] + 1
            } else {
                dp[j] = 0
            }
            if dp[j] > answer {
                answer = dp[j]
            }
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestRepeatingSubstring(s: String): Int {
        val n = s.length
        val dp = IntArray(n + 1)
        var answer = 0

        for (i in 1..n) {
            for (j in n downTo i + 1) {
                dp[j] = if (s[i - 1] == s[j - 1]) dp[j - 1] + 1 else 0
                answer = maxOf(answer, dp[j])
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestRepeatingSubstring(_ s: String) -> Int {
        let a = Array(s.utf8)
        let n = a.count
        var dp = Array(repeating: 0, count: n + 1)
        var answer = 0

        for i in 1...n {
            for j in stride(from: n, to: i, by: -1) {
                dp[j] = a[i - 1] == a[j - 1] ? dp[j - 1] + 1 : 0
                answer = max(answer, dp[j])
            }
        }

        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_repeating_substring(s: String) -> i32 {
        let a = s.as_bytes();
        let n = a.len();
        let mut dp = vec![0; n + 1];
        let mut answer = 0;

        for i in 1..=n {
            for j in (i + 1..=n).rev() {
                dp[j] = if a[i - 1] == a[j - 1] {
                    dp[j - 1] + 1
                } else {
                    0
                };
                answer = answer.max(dp[j]);
            }
        }

        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s: string): number {
        const n = s.length;
        const dp: number[] = Array(n + 1).fill(0);
        let answer = 0;

        for (let i = 1; i <= n; i++) {
            for (let j = n; j > i; j--) {
                dp[j] = s[i - 1] === s[j - 1] ? dp[j - 1] + 1 : 0;
                answer = Math.max(answer, dp[j]);
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 3. Binary Search + Rolling Hash (Rabin-Karp)

### Intuition

The existence of a repeating substring is monotonic with respect to its length: if a repeating substring of length `L` exists, then every length smaller than `L` also has a repeating substring; if none of length `L` exists, then no larger length can exist either. This lets us binary search on the length `L` in `[1, n - 1]`. To test a candidate length `L` in $O(n)$ time, we slide a window of size `L` across `s` using a **double polynomial rolling hash** (two independent base/modulus pairs to virtually eliminate hash collisions) and check if any hash pair repeats in a hash set.

### Algorithm

1. Binary search over candidate length `L` with `left = 1`, `right = n - 1`, and `answer = 0`.
2. For each `mid = left + (right - left) // 2`, test `hasDuplicate(mid)`:
   - Compute two rolling hashes `(h1, h2)` for the initial window `s[0..mid-1]` along with `pow1 = BASE1^mid % MOD1` and `pow2 = BASE2^mid % MOD2`.
   - Store the combined hash key in a hash set `seen`.
   - Slide the window from index `i = mid` to `n - 1`, updating `h1` and `h2` in $O(1)$ by adding `s[i]` and removing `s[i - mid]`.
   - If the updated hash key is already in `seen`, return `true`; otherwise insert it.
   - Return `false` if the loop finishes without a match.
3. If `hasDuplicate(mid)` is `true`, record `answer = mid` and search right (`left = mid + 1`); otherwise search left (`right = mid - 1`).
4. Return `answer`.

::tabs-start

```python
class Solution:
    def longestRepeatingSubstring(self, s: str) -> int:
        n = len(s)
        nums = [ord(ch) - ord('a') + 1 for ch in s]
        BASE1, MOD1 = 31, 1_000_000_007
        BASE2, MOD2 = 37, 1_000_000_009

        def has_duplicate(length: int) -> bool:
            h1 = h2 = 0
            pow1 = pow2 = 1
            for i in range(length):
                h1 = (h1 * BASE1 + nums[i]) % MOD1
                h2 = (h2 * BASE2 + nums[i]) % MOD2
                pow1 = (pow1 * BASE1) % MOD1
                pow2 = (pow2 * BASE2) % MOD2

            seen = {h1 * MOD2 + h2}
            for i in range(length, n):
                out_val = nums[i - length]
                in_val = nums[i]
                h1 = (h1 * BASE1 + in_val - out_val * pow1) % MOD1
                h2 = (h2 * BASE2 + in_val - out_val * pow2) % MOD2
                key = h1 * MOD2 + h2
                if key in seen:
                    return True
                seen.add(key)
            return False

        left, right, answer = 1, n - 1, 0
        while left <= right:
            mid = (left + right) // 2
            if has_duplicate(mid):
                answer = mid
                left = mid + 1
            else:
                right = mid - 1
        return answer
```

```java
class Solution {
    private static final long BASE1 = 31L, MOD1 = 1_000_000_007L;
    private static final long BASE2 = 37L, MOD2 = 1_000_000_009L;

    public int longestRepeatingSubstring(String s) {
        int n = s.length();
        int left = 1, right = n - 1, answer = 0;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (hasDuplicate(s, mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }

    private boolean hasDuplicate(String s, int length) {
        int n = s.length();
        long h1 = 0, h2 = 0, pow1 = 1, pow2 = 1;

        for (int i = 0; i < length; i++) {
            int val = s.charAt(i) - 'a' + 1;
            h1 = (h1 * BASE1 + val) % MOD1;
            h2 = (h2 * BASE2 + val) % MOD2;
            pow1 = (pow1 * BASE1) % MOD1;
            pow2 = (pow2 * BASE2) % MOD2;
        }

        HashSet<Long> seen = new HashSet<>();
        seen.add(h1 * MOD2 + h2);

        for (int i = length; i < n; i++) {
            int outVal = s.charAt(i - length) - 'a' + 1;
            int inVal = s.charAt(i) - 'a' + 1;
            h1 = (h1 * BASE1 + inVal - (outVal * pow1) % MOD1 + MOD1) % MOD1;
            h2 = (h2 * BASE2 + inVal - (outVal * pow2) % MOD2 + MOD2) % MOD2;
            long key = h1 * MOD2 + h2;
            if (!seen.add(key)) {
                return true;
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
    static constexpr long long BASE1 = 31, MOD1 = 1000000007;
    static constexpr long long BASE2 = 37, MOD2 = 1000000009;

    bool hasDuplicate(const string& s, int length) {
        int n = s.size();
        long long h1 = 0, h2 = 0, pow1 = 1, pow2 = 1;

        for (int i = 0; i < length; i++) {
            int val = s[i] - 'a' + 1;
            h1 = (h1 * BASE1 + val) % MOD1;
            h2 = (h2 * BASE2 + val) % MOD2;
            pow1 = (pow1 * BASE1) % MOD1;
            pow2 = (pow2 * BASE2) % MOD2;
        }

        unordered_set<long long> seen;
        seen.insert(h1 * MOD2 + h2);

        for (int i = length; i < n; i++) {
            int outVal = s[i - length] - 'a' + 1;
            int inVal = s[i] - 'a' + 1;
            h1 = (h1 * BASE1 + inVal - (outVal * pow1) % MOD1 + MOD1) % MOD1;
            h2 = (h2 * BASE2 + inVal - (outVal * pow2) % MOD2 + MOD2) % MOD2;
            long long key = h1 * MOD2 + h2;
            if (!seen.insert(key).second) {
                return true;
            }
        }

        return false;
    }

public:
    int longestRepeatingSubstring(string s) {
        int n = s.size();
        int left = 1, right = n - 1, answer = 0;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (hasDuplicate(s, mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s) {
        const n = s.length;
        const BASE1 = 31,
            MOD1 = 1000000007;
        const BASE2 = 37,
            MOD2 = 1000000009;

        const hasDuplicate = (length) => {
            let h1 = 0,
                h2 = 0,
                pow1 = 1,
                pow2 = 1;

            for (let i = 0; i < length; i++) {
                const val = s.charCodeAt(i) - 96;
                h1 = (h1 * BASE1 + val) % MOD1;
                h2 = (h2 * BASE2 + val) % MOD2;
                pow1 = (pow1 * BASE1) % MOD1;
                pow2 = (pow2 * BASE2) % MOD2;
            }

            const seen = new Set([`${h1},${h2}`]);
            for (let i = length; i < n; i++) {
                const outVal = s.charCodeAt(i - length) - 96;
                const inVal = s.charCodeAt(i) - 96;
                h1 = (h1 * BASE1 + inVal - ((outVal * pow1) % MOD1) + MOD1) % MOD1;
                h2 = (h2 * BASE2 + inVal - ((outVal * pow2) % MOD2) + MOD2) % MOD2;
                const key = `${h1},${h2}`;
                if (seen.has(key)) {
                    return true;
                }
                seen.add(key);
            }
            return false;
        };

        let left = 1,
            right = n - 1,
            answer = 0;
        while (left <= right) {
            const mid = left + ((right - left) >> 1);
            if (hasDuplicate(mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }
}
```

```csharp
public class Solution {
    private const long BASE1 = 31L, MOD1 = 1_000_000_007L;
    private const long BASE2 = 37L, MOD2 = 1_000_000_009L;

    public int LongestRepeatingSubstring(string s) {
        int n = s.Length;
        int left = 1, right = n - 1, answer = 0;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (HasDuplicate(s, mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }

    private bool HasDuplicate(string s, int length) {
        int n = s.Length;
        long h1 = 0, h2 = 0, pow1 = 1, pow2 = 1;

        for (int i = 0; i < length; i++) {
            int val = s[i] - 'a' + 1;
            h1 = (h1 * BASE1 + val) % MOD1;
            h2 = (h2 * BASE2 + val) % MOD2;
            pow1 = (pow1 * BASE1) % MOD1;
            pow2 = (pow2 * BASE2) % MOD2;
        }

        HashSet<long> seen = new HashSet<long>();
        seen.Add(h1 * MOD2 + h2);

        for (int i = length; i < n; i++) {
            int outVal = s[i - length] - 'a' + 1;
            int inVal = s[i] - 'a' + 1;
            h1 = (h1 * BASE1 + inVal - (outVal * pow1) % MOD1 + MOD1) % MOD1;
            h2 = (h2 * BASE2 + inVal - (outVal * pow2) % MOD2 + MOD2) % MOD2;
            if (!seen.Add(h1 * MOD2 + h2)) {
                return true;
            }
        }

        return false;
    }
}
```

```go
func longestRepeatingSubstring(s string) int {
    const (
        base1 int64 = 31
        mod1  int64 = 1000000007
        base2 int64 = 37
        mod2  int64 = 1000000009
    )

    n := len(s)
    hasDuplicate := func(length int) bool {
        var h1, h2 int64
        var pow1, pow2 int64 = 1, 1

        for i := 0; i < length; i++ {
            val := int64(s[i]-'a') + 1
            h1 = (h1*base1 + val) % mod1
            h2 = (h2*base2 + val) % mod2
            pow1 = (pow1 * base1) % mod1
            pow2 = (pow2 * base2) % mod2
        }

        seen := make(map[int64]struct{}, n-length+1)
        seen[h1*mod2+h2] = struct{}{}

        for i := length; i < n; i++ {
            outVal := int64(s[i-length]-'a') + 1
            inVal := int64(s[i]-'a') + 1
            h1 = (h1*base1 + inVal - (outVal*pow1)%mod1 + mod1) % mod1
            h2 = (h2*base2 + inVal - (outVal*pow2)%mod2 + mod2) % mod2
            key := h1*mod2 + h2
            if _, exists := seen[key]; exists {
                return true
            }
            seen[key] = struct{}{}
        }
        return false
    }

    left, right, answer := 1, n-1, 0
    for left <= right {
        mid := left + (right-left)/2
        if hasDuplicate(mid) {
            answer = mid
            left = mid + 1
        } else {
            right = mid - 1
        }
    }

    return answer
}
```

```kotlin
class Solution {
    fun longestRepeatingSubstring(s: String): Int {
        val base1 = 31L
        val mod1 = 1_000_000_007L
        val base2 = 37L
        val mod2 = 1_000_000_009L
        val n = s.length

        fun hasDuplicate(length: Int): Boolean {
            var h1 = 0L
            var h2 = 0L
            var pow1 = 1L
            var pow2 = 1L

            for (i in 0 until length) {
                val v = (s[i] - 'a' + 1).toLong()
                h1 = (h1 * base1 + v) % mod1
                h2 = (h2 * base2 + v) % mod2
                pow1 = (pow1 * base1) % mod1
                pow2 = (pow2 * base2) % mod2
            }

            val seen = HashSet<Long>()
            seen.add(h1 * mod2 + h2)

            for (i in length until n) {
                val outVal = (s[i - length] - 'a' + 1).toLong()
                val inVal = (s[i] - 'a' + 1).toLong()
                h1 = (h1 * base1 + inVal - (outVal * pow1) % mod1 + mod1) % mod1
                h2 = (h2 * base2 + inVal - (outVal * pow2) % mod2 + mod2) % mod2
                if (!seen.add(h1 * mod2 + h2)) {
                    return true
                }
            }
            return false
        }

        var left = 1
        var right = n - 1
        var answer = 0
        while (left <= right) {
            val mid = left + (right - left) / 2
            if (hasDuplicate(mid)) {
                answer = mid
                left = mid + 1
            } else {
                right = mid - 1
            }
        }

        return answer
    }
}
```

```swift
class Solution {
    func longestRepeatingSubstring(_ s: String) -> Int {
        let a = Array(s.utf8)
        let n = a.count
        let base1: Int64 = 31
        let mod1: Int64 = 1_000_000_007
        let base2: Int64 = 37
        let mod2: Int64 = 1_000_000_009

        func hasDuplicate(_ length: Int) -> Bool {
            var h1: Int64 = 0
            var h2: Int64 = 0
            var pow1: Int64 = 1
            var pow2: Int64 = 1

            for i in 0..<length {
                let val = Int64(a[i]) - 96
                h1 = (h1 * base1 + val) % mod1
                h2 = (h2 * base2 + val) % mod2
                pow1 = (pow1 * base1) % mod1
                pow2 = (pow2 * base2) % mod2
            }

            var seen = Set<Int64>()
            seen.insert(h1 * mod2 + h2)

            for i in length..<n {
                let outVal = Int64(a[i - length]) - 96
                let inVal = Int64(a[i]) - 96
                h1 = (h1 * base1 + inVal - (outVal * pow1) % mod1 + mod1) % mod1
                h2 = (h2 * base2 + inVal - (outVal * pow2) % mod2 + mod2) % mod2
                let key = h1 * mod2 + h2
                if !seen.insert(key).inserted {
                    return true
                }
            }
            return false
        }

        var left = 1
        var right = n - 1
        var answer = 0
        while left <= right {
            let mid = left + (right - left) / 2
            if hasDuplicate(mid) {
                answer = mid
                left = mid + 1
            } else {
                right = mid - 1
            }
        }

        return answer
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn longest_repeating_substring(s: String) -> i32 {
        let a = s.as_bytes();
        let n = a.len();
        const BASE1: i64 = 31;
        const MOD1: i64 = 1_000_000_007;
        const BASE2: i64 = 37;
        const MOD2: i64 = 1_000_000_009;

        let has_duplicate = |length: usize| -> bool {
            let (mut h1, mut h2) = (0_i64, 0_i64);
            let (mut pow1, mut pow2) = (1_i64, 1_i64);

            for i in 0..length {
                let val = (a[i] - b'a' + 1) as i64;
                h1 = (h1 * BASE1 + val) % MOD1;
                h2 = (h2 * BASE2 + val) % MOD2;
                pow1 = (pow1 * BASE1) % MOD1;
                pow2 = (pow2 * BASE2) % MOD2;
            }

            let mut seen = HashSet::with_capacity(n - length + 1);
            seen.insert(h1 * MOD2 + h2);

            for i in length..n {
                let out_val = (a[i - length] - b'a' + 1) as i64;
                let in_val = (a[i] - b'a' + 1) as i64;
                h1 = (h1 * BASE1 + in_val - (out_val * pow1) % MOD1 + MOD1) % MOD1;
                h2 = (h2 * BASE2 + in_val - (out_val * pow2) % MOD2 + MOD2) % MOD2;
                if !seen.insert(h1 * MOD2 + h2) {
                    return true;
                }
            }
            false
        };

        let mut left = 1usize;
        let mut right = n.saturating_sub(1);
        let mut answer = 0usize;

        while left <= right {
            let mid = left + (right - left) / 2;
            if has_duplicate(mid) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        answer as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    longestRepeatingSubstring(s: string): number {
        const n = s.length;
        const BASE1 = 31,
            MOD1 = 1000000007;
        const BASE2 = 37,
            MOD2 = 1000000009;

        const hasDuplicate = (length: number): boolean => {
            let h1 = 0,
                h2 = 0,
                pow1 = 1,
                pow2 = 1;

            for (let i = 0; i < length; i++) {
                const val = s.charCodeAt(i) - 96;
                h1 = (h1 * BASE1 + val) % MOD1;
                h2 = (h2 * BASE2 + val) % MOD2;
                pow1 = (pow1 * BASE1) % MOD1;
                pow2 = (pow2 * BASE2) % MOD2;
            }

            const seen = new Set<string>([`${h1},${h2}`]);
            for (let i = length; i < n; i++) {
                const outVal = s.charCodeAt(i - length) - 96;
                const inVal = s.charCodeAt(i) - 96;
                h1 = (h1 * BASE1 + inVal - ((outVal * pow1) % MOD1) + MOD1) % MOD1;
                h2 = (h2 * BASE2 + inVal - ((outVal * pow2) % MOD2) + MOD2) % MOD2;
                const key = `${h1},${h2}`;
                if (seen.has(key)) {
                    return true;
                }
                seen.add(key);
            }
            return false;
        };

        let left = 1,
            right = n - 1,
            answer = 0;
        while (left <= right) {
            const mid = left + ((right - left) >> 1);
            if (hasDuplicate(mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Allowing `i == j` in the DP Table

If the DP loop permits `i == j`, every prefix matches itself and the algorithm returns `n` (the entire string) instead of a repeating substring at two distinct starting positions. Restrict the inner loop to `j > i` so the two occurrences always start at different indices.

### Forgetting to Reset `dp[j]` on Mismatch in 1D DP

In the space-optimized 1D DP, `dp[j]` holds a value from the previous row `i - 1`. If you only update `dp[j]` when `s[i - 1] == s[j - 1]` and forget to set `dp[j] = 0` on a mismatch, stale lengths carry forward and corrupt later transitions.

### Disallowing Overlapping Occurrences

A substring like `"aaa"` in `"aaaa"` (indices `0..2` and `1..3`) is valid because the problem explicitly allows overlapping occurrences. Adding a condition like `j - i >= dp[i][j]` artificially restricts occurrences to be non-overlapping and produces wrong answers on inputs such as `"aaaa"` or `"banana"`.
