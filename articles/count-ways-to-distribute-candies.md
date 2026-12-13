## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Dynamic Programming** - Formulating recurrences over two state variables (items and groups)
- **Combinatorics (Stirling Numbers of the Second Kind)** - Counting partitions of $n$ labeled elements into $k$ unlabeled nonempty subsets
- **Modular Arithmetic & Modular Inverse** - Using binary exponentiation and Fermat's Little Theorem modulo $10^9 + 7$

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

We want to count the number of ways to partition `n` distinct candies into `k` unlabeled, nonempty bags — known in combinatorics as the Stirling number of the second kind, $S(n, k)$.

Let `dp[i][j]` be the number of ways to distribute the first `i` candies into `j` unlabeled nonempty bags. Consider where candy `i` can go:
- **Start a new bag:** Candy `i` goes into its own bag, and the previous `i - 1` candies fill the remaining `j - 1` bags in `dp[i - 1][j - 1]` ways.
- **Join an existing bag:** The previous `i - 1` candies already fill `j` nonempty bags in `dp[i - 1][j]` ways. Even though the bags are unlabeled, every bag is nonempty and holds distinct candies, so the `j` bags are distinguishable by their contents. Candy `i` has `j` distinct choices, contributing `j * dp[i - 1][j]` ways.

This gives the recurrence:
`dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD`.

### Algorithm

1. Create a 2D table `dp` of size `(n + 1) x (k + 1)` initialized to `0`, and set `dp[0][0] = 1`.
2. For each candy count `i` from `1` to `n`:
    - For each bag count `j` from `1` to `min(i, k)`:
        - Compute `dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD` using 64-bit arithmetic to avoid overflow.
3. Return `dp[n][k]`.

::tabs-start

```python
class Solution:
    def waysToDistribute(self, n: int, k: int) -> int:
        MOD = 10**9 + 7
        dp = [[0] * (k + 1) for _ in range(n + 1)]
        dp[0][0] = 1

        for i in range(1, n + 1):
            for j in range(1, min(i, k) + 1):
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD

        return dp[n][k]
```

```java
class Solution {
    public int waysToDistribute(int n, int k) {
        final long MOD = 1_000_000_007L;
        long[][] dp = new long[n + 1][k + 1];
        dp[0][0] = 1;

        for (int i = 1; i <= n; i++) {
            int limit = Math.min(i, k);
            for (int j = 1; j <= limit; j++) {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD;
            }
        }

        return (int) dp[n][k];
    }
}
```

```cpp
class Solution {
public:
    int waysToDistribute(int n, int k) {
        const long long MOD = 1000000007LL;
        vector<vector<long long>> dp(n + 1, vector<long long>(k + 1, 0));
        dp[0][0] = 1;

        for (int i = 1; i <= n; i++) {
            int limit = min(i, k);
            for (int j = 1; j <= limit; j++) {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD;
            }
        }

        return (int)dp[n][k];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n, k) {
        const MOD = 1000000007;
        const dp = Array.from({ length: n + 1 }, () => new Array(k + 1).fill(0));
        dp[0][0] = 1;

        for (let i = 1; i <= n; i++) {
            const limit = Math.min(i, k);
            for (let j = 1; j <= limit; j++) {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD;
            }
        }

        return dp[n][k];
    }
}
```

```csharp
public class Solution {
    public int WaysToDistribute(int n, int k) {
        const long MOD = 1000000007L;
        long[,] dp = new long[n + 1, k + 1];
        dp[0, 0] = 1;

        for (int i = 1; i <= n; i++) {
            int limit = Math.Min(i, k);
            for (int j = 1; j <= limit; j++) {
                dp[i, j] = (dp[i - 1, j - 1] + j * dp[i - 1, j]) % MOD;
            }
        }

        return (int)dp[n, k];
    }
}
```

```go
func waysToDistribute(n int, k int) int {
    const mod int64 = 1000000007
    dp := make([][]int64, n+1)
    for i := range dp {
        dp[i] = make([]int64, k+1)
    }
    dp[0][0] = 1

    for i := 1; i <= n; i++ {
        limit := i
        if k < limit {
            limit = k
        }
        for j := 1; j <= limit; j++ {
            dp[i][j] = (dp[i-1][j-1] + int64(j)*dp[i-1][j]) % mod
        }
    }

    return int(dp[n][k])
}
```

```kotlin
class Solution {
    fun waysToDistribute(n: Int, k: Int): Int {
        val mod = 1_000_000_007L
        val dp = Array(n + 1) { LongArray(k + 1) }
        dp[0][0] = 1L

        for (i in 1..n) {
            val limit = minOf(i, k)
            for (j in 1..limit) {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % mod
            }
        }

        return dp[n][k].toInt()
    }
}
```

```swift
class Solution {
    func waysToDistribute(_ n: Int, _ k: Int) -> Int {
        let mod = 1_000_000_007
        var dp = Array(repeating: Array(repeating: 0, count: k + 1), count: n + 1)
        dp[0][0] = 1

        for i in 1...n {
            let limit = min(i, k)
            for j in 1...limit {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % mod
            }
        }

        return dp[n][k]
    }
}
```

```rust
impl Solution {
    pub fn ways_to_distribute(n: i32, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let (n, k) = (n as usize, k as usize);
        let mut dp = vec![vec![0i64; k + 1]; n + 1];
        dp[0][0] = 1;

        for i in 1..=n {
            let limit = i.min(k);
            for j in 1..=limit {
                dp[i][j] = (dp[i - 1][j - 1] + j as i64 * dp[i - 1][j]) % MOD;
            }
        }

        dp[n][k] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n: number, k: number): number {
        const MOD = 1000000007;
        const dp: number[][] = Array.from({ length: n + 1 }, () =>
            new Array(k + 1).fill(0),
        );
        dp[0][0] = 1;

        for (let i = 1; i <= n; i++) {
            const limit = Math.min(i, k);
            for (let j = 1; j <= limit; j++) {
                dp[i][j] = (dp[i - 1][j - 1] + j * dp[i - 1][j]) % MOD;
            }
        }

        return dp[n][k];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(n \cdot k)$

> Where $n$ is the number of candies and $k$ is the number of bags.

---

## 2. Dynamic Programming (Space-Optimized)

### Intuition

Notice that row `i` in the 2D DP table only reads from row `i - 1`, specifically `dp[i - 1][j - 1]` and `dp[i - 1][j]`. We can therefore keep a single 1D array `dp` of size `k + 1`.

To prevent overwriting `dp[j - 1]` before it is read by `dp[j]`, we update `j` in reverse order from `min(i, k)` down to `1`. After updating row `i`, we reset `dp[0] = 0` because `i >= 1` candies cannot be placed into `0` bags.

### Algorithm

1. Initialize a 1D array `dp` of size `k + 1` with `dp[0] = 1` and all other entries `0`.
2. For each `i` from `1` to `n`:
    - For `j` from `min(i, k)` down to `1`:
        - Update `dp[j] = (dp[j - 1] + j * dp[j]) % MOD`.
    - Set `dp[0] = 0`.
3. Return `dp[k]`.

::tabs-start

```python
class Solution:
    def waysToDistribute(self, n: int, k: int) -> int:
        MOD = 10**9 + 7
        dp = [0] * (k + 1)
        dp[0] = 1

        for i in range(1, n + 1):
            for j in range(min(i, k), 0, -1):
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD
            dp[0] = 0

        return dp[k]
```

```java
class Solution {
    public int waysToDistribute(int n, int k) {
        final long MOD = 1_000_000_007L;
        long[] dp = new long[k + 1];
        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = Math.min(i, k); j >= 1; j--) {
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        return (int) dp[k];
    }
}
```

```cpp
class Solution {
public:
    int waysToDistribute(int n, int k) {
        const long long MOD = 1000000007LL;
        vector<long long> dp(k + 1, 0);
        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = min(i, k); j >= 1; j--) {
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        return (int)dp[k];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n, k) {
        const MOD = 1000000007;
        const dp = new Array(k + 1).fill(0);
        dp[0] = 1;

        for (let i = 1; i <= n; i++) {
            for (let j = Math.min(i, k); j >= 1; j--) {
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        return dp[k];
    }
}
```

```csharp
public class Solution {
    public int WaysToDistribute(int n, int k) {
        const long MOD = 1000000007L;
        long[] dp = new long[k + 1];
        dp[0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = Math.Min(i, k); j >= 1; j--) {
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        return (int)dp[k];
    }
}
```

```go
func waysToDistribute(n int, k int) int {
    const mod int64 = 1000000007
    dp := make([]int64, k+1)
    dp[0] = 1

    for i := 1; i <= n; i++ {
        limit := i
        if k < limit {
            limit = k
        }
        for j := limit; j >= 1; j-- {
            dp[j] = (dp[j-1] + int64(j)*dp[j]) % mod
        }
        dp[0] = 0
    }

    return int(dp[k])
}
```

```kotlin
class Solution {
    fun waysToDistribute(n: Int, k: Int): Int {
        val mod = 1_000_000_007L
        val dp = LongArray(k + 1)
        dp[0] = 1L

        for (i in 1..n) {
            for (j in minOf(i, k) downTo 1) {
                dp[j] = (dp[j - 1] + j * dp[j]) % mod
            }
            dp[0] = 0L
        }

        return dp[k].toInt()
    }
}
```

```swift
class Solution {
    func waysToDistribute(_ n: Int, _ k: Int) -> Int {
        let mod = 1_000_000_007
        var dp = Array(repeating: 0, count: k + 1)
        dp[0] = 1

        for i in 1...n {
            for j in stride(from: min(i, k), through: 1, by: -1) {
                dp[j] = (dp[j - 1] + j * dp[j]) % mod
            }
            dp[0] = 0
        }

        return dp[k]
    }
}
```

```rust
impl Solution {
    pub fn ways_to_distribute(n: i32, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let (n, k) = (n as usize, k as usize);
        let mut dp = vec![0i64; k + 1];
        dp[0] = 1;

        for i in 1..=n {
            for j in (1..=i.min(k)).rev() {
                dp[j] = (dp[j - 1] + j as i64 * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        dp[k] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n: number, k: number): number {
        const MOD = 1000000007;
        const dp: number[] = new Array(k + 1).fill(0);
        dp[0] = 1;

        for (let i = 1; i <= n; i++) {
            for (let j = Math.min(i, k); j >= 1; j--) {
                dp[j] = (dp[j - 1] + j * dp[j]) % MOD;
            }
            dp[0] = 0;
        }

        return dp[k];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(k)$

> Where $n$ is the number of candies and $k$ is the number of bags.

---

## 3. Inclusion-Exclusion (Combinatorics)

### Intuition

Suppose for a moment that the `k` bags were **labeled**. Assigning each of the `n` candies to one of `k` labeled bags gives $k^n$ total assignments, including ones that leave some bags empty. By the Principle of Inclusion-Exclusion, the number of surjective assignments (where every labeled bag is nonempty) is $\sum_{j=0}^{k} (-1)^{k - j} \binom{k}{j} j^n$.

Because the bags are actually unlabeled and every bag is nonempty (hence distinct), each valid grouping corresponds to exactly $k!$ labeled surjections. Dividing by $k!$ cancels the numerator of $\binom{k}{j} = \frac{k!}{j!(k - j)!}$ and gives the closed-form formula:
$S(n, k) = \sum_{j=1}^{k} (-1)^{k - j} \cdot \frac{1}{j!(k - j)!} \cdot j^n \pmod{10^9 + 7}$.

Since $10^9 + 7$ is prime, we can compute $(k!)^{-1}$ once with Fermat's Little Theorem, fill all inverse factorials `invFact[0..k]` in $O(k)$ time, and evaluate each term $j^n$ in $O(\log n)$ time via binary exponentiation.

### Algorithm

1. Compute $k! \bmod M$ where $M = 10^9 + 7$.
2. Compute `invFact[k] = modPow(k!, M - 2, M)` using binary exponentiation.
3. Fill `invFact[j - 1] = invFact[j] * j % M` for `j` from `k` down to `1`.
4. Initialize `res = 0`. For each `j` from `1` to `k`:
    - Compute `term = invFact[j] * invFact[k - j] % M * modPow(j, n, M) % M`.
    - If `(k - j)` is odd, subtract `term` from `res` modulo `M`; otherwise add `term` to `res` modulo `M`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def waysToDistribute(self, n: int, k: int) -> int:
        MOD = 10**9 + 7
        fact_k = 1
        for i in range(2, k + 1):
            fact_k = fact_k * i % MOD

        inv_fact = [1] * (k + 1)
        inv_fact[k] = pow(fact_k, MOD - 2, MOD)
        for j in range(k, 0, -1):
            inv_fact[j - 1] = inv_fact[j] * j % MOD

        res = 0
        for j in range(1, k + 1):
            term = inv_fact[j] * inv_fact[k - j] % MOD * pow(j, n, MOD) % MOD
            if (k - j) & 1:
                res = (res - term) % MOD
            else:
                res = (res + term) % MOD

        return res
```

```java
class Solution {
    private static final long MOD = 1_000_000_007L;

    public int waysToDistribute(int n, int k) {
        long factK = 1;
        for (int i = 2; i <= k; i++) {
            factK = factK * i % MOD;
        }

        long[] invFact = new long[k + 1];
        invFact[k] = modPow(factK, MOD - 2);
        for (int j = k; j >= 1; j--) {
            invFact[j - 1] = invFact[j] * j % MOD;
        }

        long res = 0;
        for (int j = 1; j <= k; j++) {
            long term = invFact[j] * invFact[k - j] % MOD * modPow(j, n) % MOD;
            if (((k - j) & 1) == 1) {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        return (int) res;
    }

    private long modPow(long base, long exp) {
        long result = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```cpp
class Solution {
public:
    int waysToDistribute(int n, int k) {
        const long long MOD = 1000000007LL;
        auto modPow = [&](long long base, long long exp) -> long long {
            long long result = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) {
                    result = result * base % MOD;
                }
                base = base * base % MOD;
                exp >>= 1;
            }
            return result;
        };

        long long factK = 1;
        for (int i = 2; i <= k; i++) {
            factK = factK * i % MOD;
        }

        vector<long long> invFact(k + 1, 1);
        invFact[k] = modPow(factK, MOD - 2);
        for (int j = k; j >= 1; j--) {
            invFact[j - 1] = invFact[j] * j % MOD;
        }

        long long res = 0;
        for (int j = 1; j <= k; j++) {
            long long term = invFact[j] * invFact[k - j] % MOD * modPow(j, n) % MOD;
            if ((k - j) & 1) {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n, k) {
        const MOD = 1000000007n;
        const modPow = (base, exp) => {
            let result = 1n;
            base %= MOD;
            while (exp > 0n) {
                if ((exp & 1n) === 1n) {
                    result = (result * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return result;
        };

        let factK = 1n;
        for (let i = 2; i <= k; i++) {
            factK = (factK * BigInt(i)) % MOD;
        }

        const invFact = new Array(k + 1).fill(1n);
        invFact[k] = modPow(factK, MOD - 2n);
        for (let j = k; j >= 1; j--) {
            invFact[j - 1] = (invFact[j] * BigInt(j)) % MOD;
        }

        let res = 0n;
        const bigN = BigInt(n);
        for (let j = 1; j <= k; j++) {
            const term =
                (((invFact[j] * invFact[k - j]) % MOD) *
                    modPow(BigInt(j), bigN)) %
                MOD;
            if ((k - j) & 1) {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        return Number(res);
    }
}
```

```csharp
public class Solution {
    private const long MOD = 1000000007L;

    public int WaysToDistribute(int n, int k) {
        long factK = 1;
        for (int i = 2; i <= k; i++) {
            factK = factK * i % MOD;
        }

        long[] invFact = new long[k + 1];
        invFact[k] = ModPow(factK, MOD - 2);
        for (int j = k; j >= 1; j--) {
            invFact[j - 1] = invFact[j] * j % MOD;
        }

        long res = 0;
        for (int j = 1; j <= k; j++) {
            long term = invFact[j] * invFact[k - j] % MOD * ModPow(j, n) % MOD;
            if (((k - j) & 1) == 1) {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        return (int)res;
    }

    private long ModPow(long baseVal, long exp) {
        long result = 1;
        baseVal %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) {
                result = result * baseVal % MOD;
            }
            baseVal = baseVal * baseVal % MOD;
            exp >>= 1;
        }
        return result;
    }
}
```

```go
func waysToDistribute(n int, k int) int {
    const mod int64 = 1000000007
    modPow := func(base, exp int64) int64 {
        result := int64(1)
        base %= mod
        for exp > 0 {
            if exp&1 == 1 {
                result = result * base % mod
            }
            base = base * base % mod
            exp >>= 1
        }
        return result
    }

    factK := int64(1)
    for i := 2; i <= k; i++ {
        factK = factK * int64(i) % mod
    }

    invFact := make([]int64, k+1)
    invFact[k] = modPow(factK, mod-2)
    for j := k; j >= 1; j-- {
        invFact[j-1] = invFact[j] * int64(j) % mod
    }

    var res int64 = 0
    for j := 1; j <= k; j++ {
        term := invFact[j] * invFact[k-j] % mod * modPow(int64(j), int64(n)) % mod
        if (k-j)&1 == 1 {
            res = (res - term + mod) % mod
        } else {
            res = (res + term) % mod
        }
    }

    return int(res)
}
```

```kotlin
class Solution {
    fun waysToDistribute(n: Int, k: Int): Int {
        val mod = 1_000_000_007L
        fun modPow(baseInit: Long, expInit: Long): Long {
            var result = 1L
            var base = baseInit % mod
            var exp = expInit
            while (exp > 0L) {
                if ((exp and 1L) == 1L) {
                    result = result * base % mod
                }
                base = base * base % mod
                exp = exp shr 1
            }
            return result
        }

        var factK = 1L
        for (i in 2..k) {
            factK = factK * i % mod
        }

        val invFact = LongArray(k + 1)
        invFact[k] = modPow(factK, mod - 2L)
        for (j in k downTo 1) {
            invFact[j - 1] = invFact[j] * j % mod
        }

        var res = 0L
        for (j in 1..k) {
            val term = invFact[j] * invFact[k - j] % mod * modPow(j.toLong(), n.toLong()) % mod
            res = if (((k - j) and 1) == 1) {
                (res - term + mod) % mod
            } else {
                (res + term) % mod
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func waysToDistribute(_ n: Int, _ k: Int) -> Int {
        let mod = 1_000_000_007
        func modPow(_ baseInit: Int, _ expInit: Int) -> Int {
            var result = 1
            var base = baseInit % mod
            var exp = expInit
            while exp > 0 {
                if (exp & 1) == 1 {
                    result = result * base % mod
                }
                base = base * base % mod
                exp >>= 1
            }
            return result
        }

        var factK = 1
        if k >= 2 {
            for i in 2...k {
                factK = factK * i % mod
            }
        }

        var invFact = Array(repeating: 1, count: k + 1)
        invFact[k] = modPow(factK, mod - 2)
        for j in stride(from: k, through: 1, by: -1) {
            invFact[j - 1] = invFact[j] * j % mod
        }

        var res = 0
        for j in 1...k {
            let term = invFact[j] * invFact[k - j] % mod * modPow(j, n) % mod
            if ((k - j) & 1) == 1 {
                res = (res - term + mod) % mod
            } else {
                res = (res + term) % mod
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn ways_to_distribute(n: i32, k: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        fn mod_pow(mut base: i64, mut exp: i64) -> i64 {
            let mut result = 1i64;
            base %= MOD;
            while exp > 0 {
                if (exp & 1) == 1 {
                    result = result * base % MOD;
                }
                base = base * base % MOD;
                exp >>= 1;
            }
            result
        }

        let k_usize = k as usize;
        let mut fact_k = 1i64;
        for i in 2..=k_usize {
            fact_k = fact_k * i as i64 % MOD;
        }

        let mut inv_fact = vec![1i64; k_usize + 1];
        inv_fact[k_usize] = mod_pow(fact_k, MOD - 2);
        for j in (1..=k_usize).rev() {
            inv_fact[j - 1] = inv_fact[j] * j as i64 % MOD;
        }

        let mut res = 0i64;
        for j in 1..=k_usize {
            let term =
                inv_fact[j] * inv_fact[k_usize - j] % MOD * mod_pow(j as i64, n as i64) % MOD;
            if ((k_usize - j) & 1) == 1 {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    waysToDistribute(n: number, k: number): number {
        const MOD = 1000000007n;
        const modPow = (base: bigint, exp: bigint): bigint => {
            let result = 1n;
            base %= MOD;
            while (exp > 0n) {
                if ((exp & 1n) === 1n) {
                    result = (result * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1n;
            }
            return result;
        };

        let factK = 1n;
        for (let i = 2; i <= k; i++) {
            factK = (factK * BigInt(i)) % MOD;
        }

        const invFact: bigint[] = new Array(k + 1).fill(1n);
        invFact[k] = modPow(factK, MOD - 2n);
        for (let j = k; j >= 1; j--) {
            invFact[j - 1] = (invFact[j] * BigInt(j)) % MOD;
        }

        let res = 0n;
        const bigN = BigInt(n);
        for (let j = 1; j <= k; j++) {
            const term =
                (((invFact[j] * invFact[k - j]) % MOD) *
                    modPow(BigInt(j), bigN)) %
                MOD;
            if ((k - j) & 1) {
                res = (res - term + MOD) % MOD;
            } else {
                res = (res + term) % MOD;
            }
        }

        return Number(res);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k \log n)$
- Space complexity: $O(k)$

> Where $n$ is the number of candies and $k$ is the number of bags.

---

## Common Pitfalls

### 32-Bit Integer Overflow in `j * dp[i - 1][j]`

Since `j` can be up to `1000` and `dp[i - 1][j]` can be up to $10^9 + 6$, their product reaches $10^{12}$, overflowing 32-bit signed integers in Java, C++, C#, Kotlin, and Rust. Always perform the multiplication in 64-bit integers (`long`, `long long`, `int64`, `i64`), and use `BigInt` in JavaScript/TypeScript when multiplying two values modulo $10^9 + 7$.

### Iterating Left-to-Right in the 1D Space-Optimized DP

Updating `dp[j]` from `j = 1` up to `k` overwrites `dp[j - 1]` with the new row's value before `dp[j]` reads it, turning the recurrence into an unbounded transition. Always iterate `j` downwards from `min(i, k)` to `1`, and reset `dp[0] = 0` after each row.

### Forgetting to Reset `dp[0] = 0` After `i = 1`

Initializing `dp[0] = 1` seeds `dp[1] = 1` on the first iteration (`i = 1`), but leaving `dp[0] = 1` for `i >= 2` incorrectly allows placing multiple candies into `0` bags before starting a first bag. Resetting `dp[0] = 0` after each iteration keeps `dp[1] = 1` for all `i >= 1`.
