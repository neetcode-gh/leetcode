## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Combinatorics & Recurrence Relations** - Deriving a counting recurrence by partitioning valid arrangements into disjoint cases
- **Dynamic Programming (1D)** - Computing recurrence values bottom-up and optimizing space with rolling variables
- **Modular Arithmetic** - Preventing integer overflow when taking results modulo $10^9 + 7$

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

Let `dp[i]` be the number of derangements of `i` distinct elements. To derive a recurrence for `dp[i]`, focus on where element `1` is placed: it cannot stay at position `1`, so it has `i - 1` valid destinations. Suppose we place element `1` at position `k` (`2 <= k <= i`). There are two mutually exclusive cases for element `k`:

1. **Element `k` is placed at position `1`** (they swap positions). The remaining `i - 2` elements must all avoid their own positions, giving `dp[i - 2]` ways.
2. **Element `k` is NOT placed at position `1`**. Now element `k` is forbidden from position `1`, while each of the other `i - 2` elements is forbidden from its own original position. Relabeling position `1` as element `k`'s forbidden slot reduces this directly to a derangement of `i - 1` elements, giving `dp[i - 1]` ways.

Multiplying by the `i - 1` choices for `k` yields the classic derangement recurrence: `dp[i] = (i - 1) * (dp[i - 1] + dp[i - 2])`, with base cases `dp[0] = 1` and `dp[1] = 0`.

### Algorithm

1. Set `MOD = 1_000_000_007`.
2. Allocate an array `dp` of size `n + 1` with 64-bit integers (or perform intermediate multiplications in 64-bit) and set `dp[0] = 1`, `dp[1] = 0`.
3. For `i` from `2` to `n`:
   - Compute `dp[i] = (i - 1) * (dp[i - 1] + dp[i - 2]) % MOD`.
4. Return `dp[n]`.

::tabs-start

```python
class Solution:
    def findDerangement(self, n: int) -> int:
        MOD = 10**9 + 7
        dp = [0] * (n + 1)
        dp[0] = 1

        for i in range(2, n + 1):
            dp[i] = (i - 1) * (dp[i - 1] + dp[i - 2]) % MOD

        return dp[n]
```

```java
class Solution {
    public int findDerangement(int n) {
        final long MOD = 1_000_000_007L;
        long[] dp = new long[n + 1];
        dp[0] = 1;

        for (int i = 2; i <= n; i++) {
            dp[i] = (i - 1L) * (dp[i - 1] + dp[i - 2]) % MOD;
        }

        return (int) dp[n];
    }
}
```

```cpp
class Solution {
public:
    int findDerangement(int n) {
        const long long MOD = 1000000007LL;
        vector<long long> dp(n + 1, 0);
        dp[0] = 1;

        for (int i = 2; i <= n; i++) {
            dp[i] = (i - 1LL) * (dp[i - 1] + dp[i - 2]) % MOD;
        }

        return (int)dp[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n) {
        const MOD = 1000000007;
        const dp = new Array(n + 1).fill(0);
        dp[0] = 1;

        for (let i = 2; i <= n; i++) {
            dp[i] = ((i - 1) * (dp[i - 1] + dp[i - 2])) % MOD;
        }

        return dp[n];
    }
}
```

```csharp
public class Solution {
    public int FindDerangement(int n) {
        const long MOD = 1_000_000_007L;
        long[] dp = new long[n + 1];
        dp[0] = 1;

        for (int i = 2; i <= n; i++) {
            dp[i] = (i - 1L) * (dp[i - 1] + dp[i - 2]) % MOD;
        }

        return (int)dp[n];
    }
}
```

```go
func findDerangement(n int) int {
    const mod int64 = 1000000007
    dp := make([]int64, n+1)
    dp[0] = 1

    for i := 2; i <= n; i++ {
        dp[i] = int64(i-1) * (dp[i-1] + dp[i-2]) % mod
    }

    return int(dp[n])
}
```

```kotlin
class Solution {
    fun findDerangement(n: Int): Int {
        val mod = 1_000_000_007L
        val dp = LongArray(n + 1)
        dp[0] = 1L

        for (i in 2..n) {
            dp[i] = (i - 1L) * (dp[i - 1] + dp[i - 2]) % mod
        }

        return dp[n].toInt()
    }
}
```

```swift
class Solution {
    func findDerangement(_ n: Int) -> Int {
        let mod = 1_000_000_007
        var dp = Array(repeating: 0, count: n + 1)
        dp[0] = 1

        if n >= 2 {
            for i in 2...n {
                dp[i] = (i - 1) * (dp[i - 1] + dp[i - 2]) % mod
            }
        }

        return dp[n]
    }
}
```

```rust
impl Solution {
    pub fn find_derangement(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = n as usize;
        let mut dp = vec![0i64; n + 1];
        dp[0] = 1;

        for i in 2..=n {
            dp[i] = (i as i64 - 1) * (dp[i - 1] + dp[i - 2]) % MOD;
        }

        dp[n] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n: number): number {
        const MOD = 1000000007;
        const dp: number[] = new Array(n + 1).fill(0);
        dp[0] = 1;

        for (let i = 2; i <= n; i++) {
            dp[i] = ((i - 1) * (dp[i - 1] + dp[i - 2])) % MOD;
        }

        return dp[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 2. Dynamic Programming (Space-Optimized)

### Intuition

Each state `dp[i]` depends only on the two preceding states `dp[i - 1]` and `dp[i - 2]`. Instead of storing the entire table of size `n + 1`, we can keep just two rolling variables `prev2` and `prev1`, reducing auxiliary space to $O(1)$.

### Algorithm

1. Set `MOD = 1_000_000_007`, `prev2 = 1` (representing `dp[0]`), and `prev1 = 0` (representing `dp[1]`).
2. For `i` from `2` to `n`:
   - Compute `curr = (i - 1) * (prev1 + prev2) % MOD`.
   - Shift `prev2 = prev1` and `prev1 = curr`.
3. Return `prev1`.

::tabs-start

```python
class Solution:
    def findDerangement(self, n: int) -> int:
        MOD = 10**9 + 7
        prev2, prev1 = 1, 0

        for i in range(2, n + 1):
            prev2, prev1 = prev1, (i - 1) * (prev1 + prev2) % MOD

        return prev1
```

```java
class Solution {
    public int findDerangement(int n) {
        final long MOD = 1_000_000_007L;
        long prev2 = 1;
        long prev1 = 0;

        for (int i = 2; i <= n; i++) {
            long curr = (i - 1L) * (prev1 + prev2) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        return (int) prev1;
    }
}
```

```cpp
class Solution {
public:
    int findDerangement(int n) {
        const long long MOD = 1000000007LL;
        long long prev2 = 1;
        long long prev1 = 0;

        for (int i = 2; i <= n; i++) {
            long long curr = (i - 1LL) * (prev1 + prev2) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        return (int)prev1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n) {
        const MOD = 1000000007;
        let prev2 = 1;
        let prev1 = 0;

        for (let i = 2; i <= n; i++) {
            const curr = ((i - 1) * (prev1 + prev2)) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
}
```

```csharp
public class Solution {
    public int FindDerangement(int n) {
        const long MOD = 1_000_000_007L;
        long prev2 = 1;
        long prev1 = 0;

        for (int i = 2; i <= n; i++) {
            long curr = (i - 1L) * (prev1 + prev2) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        return (int)prev1;
    }
}
```

```go
func findDerangement(n int) int {
    const mod int64 = 1000000007
    var prev2 int64 = 1
    var prev1 int64 = 0

    for i := 2; i <= n; i++ {
        curr := int64(i-1) * (prev1 + prev2) % mod
        prev2 = prev1
        prev1 = curr
    }

    return int(prev1)
}
```

```kotlin
class Solution {
    fun findDerangement(n: Int): Int {
        val mod = 1_000_000_007L
        var prev2 = 1L
        var prev1 = 0L

        for (i in 2..n) {
            val curr = (i - 1L) * (prev1 + prev2) % mod
            prev2 = prev1
            prev1 = curr
        }

        return prev1.toInt()
    }
}
```

```swift
class Solution {
    func findDerangement(_ n: Int) -> Int {
        let mod = 1_000_000_007
        var prev2 = 1
        var prev1 = 0

        if n >= 2 {
            for i in 2...n {
                let curr = (i - 1) * (prev1 + prev2) % mod
                prev2 = prev1
                prev1 = curr
            }
        }

        return prev1
    }
}
```

```rust
impl Solution {
    pub fn find_derangement(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let (mut prev2, mut prev1) = (1i64, 0i64);

        for i in 2..=n {
            let curr = (i as i64 - 1) * (prev1 + prev2) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        prev1 as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n: number): number {
        const MOD = 1000000007;
        let prev2 = 1;
        let prev1 = 0;

        for (let i = 2; i <= n; i++) {
            const curr = ((i - 1) * (prev1 + prev2)) % MOD;
            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## 3. Math (Inclusion-Exclusion Recurrence)

### Intuition

By the Principle of Inclusion-Exclusion, the number of derangements of `n` elements has the closed-form sum $D(n) = n! \sum_{k=0}^{n} \frac{(-1)^k}{k!}$. Comparing $D(n)$ with $n \cdot D(n - 1)$ immediately cancels every term except $k = n$, yielding the single-variable recurrence $D(n) = n \cdot D(n - 1) + (-1)^n$ with $D(0) = 1$.

This lets us compute $D(n)$ iteratively using only a single accumulator `ans`. When subtracting `1` for odd `i`, we add `MOD` before taking the remainder so the result stays non-negative across all languages.

### Algorithm

1. Set `MOD = 1_000_000_007` and `ans = 1` (representing $D(0) = 1$).
2. For `i` from `1` to `n`:
   - Set `sign = 1` if `i` is even, or `-1` if `i` is odd.
   - Update `ans = (ans * i + sign + MOD) % MOD`.
3. Return `ans`.

::tabs-start

```python
class Solution:
    def findDerangement(self, n: int) -> int:
        MOD = 10**9 + 7
        ans = 1

        for i in range(1, n + 1):
            sign = 1 if i % 2 == 0 else -1
            ans = (ans * i + sign) % MOD

        return ans
```

```java
class Solution {
    public int findDerangement(int n) {
        final long MOD = 1_000_000_007L;
        long ans = 1;

        for (int i = 1; i <= n; i++) {
            long sign = (i % 2 == 0) ? 1 : -1;
            ans = (ans * i + sign + MOD) % MOD;
        }

        return (int) ans;
    }
}
```

```cpp
class Solution {
public:
    int findDerangement(int n) {
        const long long MOD = 1000000007LL;
        long long ans = 1;

        for (int i = 1; i <= n; i++) {
            long long sign = (i % 2 == 0) ? 1 : -1;
            ans = (ans * i + sign + MOD) % MOD;
        }

        return (int)ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n) {
        const MOD = 1000000007;
        let ans = 1;

        for (let i = 1; i <= n; i++) {
            const sign = i % 2 === 0 ? 1 : -1;
            ans = (ans * i + sign + MOD) % MOD;
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int FindDerangement(int n) {
        const long MOD = 1_000_000_007L;
        long ans = 1;

        for (int i = 1; i <= n; i++) {
            long sign = (i % 2 == 0) ? 1 : -1;
            ans = (ans * i + sign + MOD) % MOD;
        }

        return (int)ans;
    }
}
```

```go
func findDerangement(n int) int {
    const mod int64 = 1000000007
    var ans int64 = 1

    for i := 1; i <= n; i++ {
        var sign int64 = -1
        if i%2 == 0 {
            sign = 1
        }
        ans = (ans*int64(i) + sign + mod) % mod
    }

    return int(ans)
}
```

```kotlin
class Solution {
    fun findDerangement(n: Int): Int {
        val mod = 1_000_000_007L
        var ans = 1L

        for (i in 1..n) {
            val sign = if (i % 2 == 0) 1L else -1L
            ans = (ans * i + sign + mod) % mod
        }

        return ans.toInt()
    }
}
```

```swift
class Solution {
    func findDerangement(_ n: Int) -> Int {
        let mod = 1_000_000_007
        var ans = 1

        for i in 1...n {
            let sign = (i % 2 == 0) ? 1 : -1
            ans = (ans * i + sign + mod) % mod
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn find_derangement(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut ans = 1i64;

        for i in 1..=n {
            let sign = if i % 2 == 0 { 1 } else { -1 };
            ans = (ans * i as i64 + sign + MOD) % MOD;
        }

        ans as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    findDerangement(n: number): number {
        const MOD = 1000000007;
        let ans = 1;

        for (let i = 1; i <= n; i++) {
            const sign = i % 2 === 0 ? 1 : -1;
            ans = (ans * i + sign + MOD) % MOD;
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### 32-Bit Integer Overflow During Multiplication

Even though `prev1` and `prev2` are each below $10^9 + 7$, multiplying `(i - 1) * (prev1 + prev2)` can reach roughly $2 \times 10^{15}$ when `n = 10^6`. Always promote the intermediate multiplication to a 64-bit integer before taking `% MOD`.

### Negative Modulo Remainder on Subtraction

In the inclusion-exclusion recurrence `D(i) = i * D(i - 1) - 1` for odd `i`, when `ans * i` happens to be `0` (for example at `i = 1` if starting from `0`, or whenever `ans == 0`), computing `(-1) % MOD` yields `-1` in C++, Java, C#, Go, Kotlin, Swift, and Rust. Always add `MOD` before taking the modulo.

### Stack Overflow with Top-Down Recursion

With `n` up to $10^6$, a naive recursive memoization implementation exceeds the call stack limit in most languages. Prefer bottom-up iteration or the $O(1)$ space recurrence instead.
