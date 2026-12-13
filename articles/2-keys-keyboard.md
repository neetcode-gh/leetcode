## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Breaking a problem into overlapping subproblems and reusing their optimal results
- **Divisors & Prime Factorization** - Finding factors of an integer up to $\sqrt{n}$
- **Greedy Thinking** - Recognizing why factoring into smaller multipliers minimizes total operations

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

Every sequence of operations that produces `i` copies of `'A'` must have a final `Copy All` operation followed by one or more `Paste` operations. If the screen had `j` copies of `'A'` at that last `Copy All`, then pasting `k - 1` times produces `j * k = i` copies of `'A'`, meaning `j` must be a divisor of `i`.

The cost to go from `j` copies to `i` copies is `1` copy plus `(i / j) - 1` pastes, which simplifies to `i / j` operations. Therefore, for every proper divisor `j` of `i`, we can transition from `dp[j]` to `dp[i]` at a cost of `dp[j] + i / j`. Since divisors come in pairs `(j, i / j)`, we only need to check values of `j` up to $\sqrt{i}$.

### Algorithm

1. Create a DP array `dp` of size `n + 1`, where `dp[i]` stores the minimum operations to reach `i` copies of `'A'`.
2. Set `dp[1] = 0`.
3. For each `i` from `2` to `n`:
    - Initialize `dp[i] = i` (copying `'A'` once and pasting `i - 1` times).
    - Loop `j` from `2` while `j * j <= i`:
        - If `i % j == 0`, update `dp[i] = min(dp[i], dp[j] + i / j, dp[i / j] + j)`.
4. Return `dp[n]`.

::tabs-start

```python
class Solution:
    def minSteps(self, n: int) -> int:
        dp = [0] * (n + 1)
        for i in range(2, n + 1):
            dp[i] = i
            j = 2
            while j * j <= i:
                if i % j == 0:
                    dp[i] = min(dp[i], dp[j] + i // j, dp[i // j] + j)
                j += 1
        return dp[n]
```

```java
class Solution {
    public int minSteps(int n) {
        int[] dp = new int[n + 1];
        for (int i = 2; i <= n; i++) {
            dp[i] = i;
            for (int j = 2; j * j <= i; j++) {
                if (i % j == 0) {
                    dp[i] = Math.min(dp[i], Math.min(dp[j] + i / j, dp[i / j] + j));
                }
            }
        }
        return dp[n];
    }
}
```

```cpp
class Solution {
public:
    int minSteps(int n) {
        vector<int> dp(n + 1, 0);
        for (int i = 2; i <= n; i++) {
            dp[i] = i;
            for (int j = 2; j * j <= i; j++) {
                if (i % j == 0) {
                    dp[i] = min({dp[i], dp[j] + i / j, dp[i / j] + j});
                }
            }
        }
        return dp[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    minSteps(n) {
        const dp = new Array(n + 1).fill(0);
        for (let i = 2; i <= n; i++) {
            dp[i] = i;
            for (let j = 2; j * j <= i; j++) {
                if (i % j === 0) {
                    dp[i] = Math.min(dp[i], dp[j] + i / j, dp[i / j] + j);
                }
            }
        }
        return dp[n];
    }
}
```

```csharp
public class Solution {
    public int MinSteps(int n) {
        int[] dp = new int[n + 1];
        for (int i = 2; i <= n; i++) {
            dp[i] = i;
            for (int j = 2; j * j <= i; j++) {
                if (i % j == 0) {
                    dp[i] = Math.Min(dp[i], Math.Min(dp[j] + i / j, dp[i / j] + j));
                }
            }
        }
        return dp[n];
    }
}
```

```go
func minSteps(n int) int {
    dp := make([]int, n+1)
    for i := 2; i <= n; i++ {
        dp[i] = i
        for j := 2; j*j <= i; j++ {
            if i%j == 0 {
                if cand := dp[j] + i/j; cand < dp[i] {
                    dp[i] = cand
                }
                if cand := dp[i/j] + j; cand < dp[i] {
                    dp[i] = cand
                }
            }
        }
    }
    return dp[n]
}
```

```kotlin
class Solution {
    fun minSteps(n: Int): Int {
        val dp = IntArray(n + 1)
        for (i in 2..n) {
            dp[i] = i
            var j = 2
            while (j * j <= i) {
                if (i % j == 0) {
                    dp[i] = minOf(dp[i], dp[j] + i / j, dp[i / j] + j)
                }
                j++
            }
        }
        return dp[n]
    }
}
```

```swift
class Solution {
    func minSteps(_ n: Int) -> Int {
        var dp = Array(repeating: 0, count: n + 1)
        if n < 2 {
            return 0
        }
        for i in 2...n {
            dp[i] = i
            var j = 2
            while j * j <= i {
                if i % j == 0 {
                    dp[i] = min(dp[i], dp[j] + i / j, dp[i / j] + j)
                }
                j += 1
            }
        }
        return dp[n]
    }
}
```

```rust
impl Solution {
    pub fn min_steps(n: i32) -> i32 {
        let n = n as usize;
        let mut dp = vec![0; n + 1];
        for i in 2..=n {
            dp[i] = i;
            let mut j = 2;
            while j * j <= i {
                if i % j == 0 {
                    dp[i] = dp[i].min(dp[j] + i / j).min(dp[i / j] + j);
                }
                j += 1;
            }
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
    minSteps(n: number): number {
        const dp: number[] = new Array(n + 1).fill(0);
        for (let i = 2; i <= n; i++) {
            dp[i] = i;
            for (let j = 2; j * j <= i; j++) {
                if (i % j === 0) {
                    dp[i] = Math.min(dp[i], dp[j] + i / j, dp[i / j] + j);
                }
            }
        }
        return dp[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \sqrt{n})$
- Space complexity: $O(n)$

> Where $n$ is the target number of `'A'` characters.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

Instead of computing `dp[i]` for every integer from `2` to `n`, we can work top-down from `n` and only visit states that are actual divisors of `n`. Whenever we solve for `cur`, we check every divisor pair `(d, cur / d)` with $d \le \sqrt{\text{cur}}$ and take the minimum operations across both ways to split `cur`.

Because `cur` strictly decreases by at least a factor of `2` on every recursive call, the recursion depth is at most $O(\log n)$, and caching results in a hash map guarantees each divisor of `n` is evaluated at most once.

### Algorithm

1. Initialize a hash map `memo` to cache computed results for visited divisors.
2. Define a recursive function `dfs(cur)`:
    - If `cur == 1`, return `0`.
    - If `cur` is already in `memo`, return `memo[cur]`.
    - Initialize `res = cur`.
    - Loop `d` from `2` while `d * d <= cur`:
        - If `cur % d == 0`, update `res = min(res, dfs(d) + cur / d, dfs(cur / d) + d)`.
    - Store `memo[cur] = res` and return `res`.
3. Return `dfs(n)`.

::tabs-start

```python
class Solution:
    def minSteps(self, n: int) -> int:
        memo = {}

        def dfs(cur: int) -> int:
            if cur == 1:
                return 0
            if cur in memo:
                return memo[cur]

            res = cur
            d = 2
            while d * d <= cur:
                if cur % d == 0:
                    res = min(res, dfs(d) + cur // d, dfs(cur // d) + d)
                d += 1
            memo[cur] = res
            return res

        return dfs(n)
```

```java
class Solution {
    public int minSteps(int n) {
        Map<Integer, Integer> memo = new HashMap<>();
        return dfs(n, memo);
    }

    private int dfs(int cur, Map<Integer, Integer> memo) {
        if (cur == 1) {
            return 0;
        }
        if (memo.containsKey(cur)) {
            return memo.get(cur);
        }

        int res = cur;
        for (int d = 2; d * d <= cur; d++) {
            if (cur % d == 0) {
                res = Math.min(res, Math.min(dfs(d, memo) + cur / d, dfs(cur / d, memo) + d));
            }
        }
        memo.put(cur, res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minSteps(int n) {
        unordered_map<int, int> memo;
        return dfs(n, memo);
    }

private:
    int dfs(int cur, unordered_map<int, int>& memo) {
        if (cur == 1) {
            return 0;
        }
        if (memo.count(cur)) {
            return memo[cur];
        }

        int res = cur;
        for (int d = 2; d * d <= cur; d++) {
            if (cur % d == 0) {
                res = min({res, dfs(d, memo) + cur / d, dfs(cur / d, memo) + d});
            }
        }
        return memo[cur] = res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    minSteps(n) {
        const memo = new Map();

        const dfs = (cur) => {
            if (cur === 1) {
                return 0;
            }
            if (memo.has(cur)) {
                return memo.get(cur);
            }

            let res = cur;
            for (let d = 2; d * d <= cur; d++) {
                if (cur % d === 0) {
                    res = Math.min(res, dfs(d) + cur / d, dfs(cur / d) + d);
                }
            }
            memo.set(cur, res);
            return res;
        };

        return dfs(n);
    }
}
```

```csharp
public class Solution {
    public int MinSteps(int n) {
        var memo = new Dictionary<int, int>();
        return Dfs(n, memo);
    }

    private int Dfs(int cur, Dictionary<int, int> memo) {
        if (cur == 1) {
            return 0;
        }
        if (memo.ContainsKey(cur)) {
            return memo[cur];
        }

        int res = cur;
        for (int d = 2; d * d <= cur; d++) {
            if (cur % d == 0) {
                res = Math.Min(res, Math.Min(Dfs(d, memo) + cur / d, Dfs(cur / d, memo) + d));
            }
        }
        memo[cur] = res;
        return res;
    }
}
```

```go
func minSteps(n int) int {
    memo := make(map[int]int)

    var dfs func(cur int) int
    dfs = func(cur int) int {
        if cur == 1 {
            return 0
        }
        if val, ok := memo[cur]; ok {
            return val
        }

        res := cur
        for d := 2; d*d <= cur; d++ {
            if cur%d == 0 {
                if cand := dfs(d) + cur/d; cand < res {
                    res = cand
                }
                if cand := dfs(cur/d) + d; cand < res {
                    res = cand
                }
            }
        }
        memo[cur] = res
        return res
    }

    return dfs(n)
}
```

```kotlin
class Solution {
    fun minSteps(n: Int): Int {
        val memo = HashMap<Int, Int>()

        fun dfs(cur: Int): Int {
            if (cur == 1) {
                return 0
            }
            memo[cur]?.let { return it }

            var res = cur
            var d = 2
            while (d * d <= cur) {
                if (cur % d == 0) {
                    res = minOf(res, dfs(d) + cur / d, dfs(cur / d) + d)
                }
                d++
            }
            memo[cur] = res
            return res
        }

        return dfs(n)
    }
}
```

```swift
class Solution {
    func minSteps(_ n: Int) -> Int {
        var memo: [Int: Int] = [:]

        func dfs(_ cur: Int) -> Int {
            if cur == 1 {
                return 0
            }
            if let cached = memo[cur] {
                return cached
            }

            var res = cur
            var d = 2
            while d * d <= cur {
                if cur % d == 0 {
                    res = min(res, dfs(d) + cur / d, dfs(cur / d) + d)
                }
                d += 1
            }
            memo[cur] = res
            return res
        }

        return dfs(n)
    }
}
```

```rust
impl Solution {
    pub fn min_steps(n: i32) -> i32 {
        fn dfs(cur: i32, memo: &mut std::collections::HashMap<i32, i32>) -> i32 {
            if cur == 1 {
                return 0;
            }
            if let Some(&val) = memo.get(&cur) {
                return val;
            }

            let mut res = cur;
            let mut d = 2;
            while d * d <= cur {
                if cur % d == 0 {
                    res = res.min(dfs(d, memo) + cur / d).min(dfs(cur / d, memo) + d);
                }
                d += 1;
            }
            memo.insert(cur, res);
            res
        }

        let mut memo = std::collections::HashMap::new();
        dfs(n, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    minSteps(n: number): number {
        const memo = new Map<number, number>();

        const dfs = (cur: number): number => {
            if (cur === 1) {
                return 0;
            }
            if (memo.has(cur)) {
                return memo.get(cur)!;
            }

            let res = cur;
            for (let d = 2; d * d <= cur; d++) {
                if (cur % d === 0) {
                    res = Math.min(res, dfs(d) + cur / d, dfs(cur / d) + d);
                }
            }
            memo.set(cur, res);
            return res;
        };

        return dfs(n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(\sqrt{n})$

> Where $n$ is the target number of `'A'` characters. Only divisors of $n$ (at most $2\sqrt{n}$) are visited, and each checks up to $\sqrt{n}$ candidate factors.

---

## 3. Prime Factorization

### Intuition

Any sequence of operations can be divided into blocks starting with a `Copy All` followed by some number of `Paste` operations. A block of length $k$ multiplies the current count of `'A'`s by $k$ at a cost of $k$ operations.

If a multiplier is composite, say $k = a \cdot b$ with $a, b \ge 2$, then $(a - 1)(b - 1) \ge 1$ implies $a + b \le a \cdot b$. Thus splitting a composite block into two smaller blocks of lengths $a$ and $b$ never increases the total cost. Repeating this argument shows that the optimal total operations is simply the sum of the prime factors of `n` (counted with multiplicity).

### Algorithm

1. Initialize `res = 0` and `factor = 2`.
2. While `factor * factor <= n`:
    - While `n % factor == 0`:
        - Add `factor` to `res`.
        - Divide `n` by `factor`.
    - Increment `factor`.
3. After the loop, if `n > 1`, the remaining `n` is a prime factor, so add `n` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minSteps(self, n: int) -> int:
        res = 0
        factor = 2
        while factor * factor <= n:
            while n % factor == 0:
                res += factor
                n //= factor
            factor += 1
        if n > 1:
            res += n
        return res
```

```java
class Solution {
    public int minSteps(int n) {
        int res = 0;
        for (int factor = 2; factor * factor <= n; factor++) {
            while (n % factor == 0) {
                res += factor;
                n /= factor;
            }
        }
        if (n > 1) {
            res += n;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minSteps(int n) {
        int res = 0;
        for (int factor = 2; factor * factor <= n; factor++) {
            while (n % factor == 0) {
                res += factor;
                n /= factor;
            }
        }
        if (n > 1) {
            res += n;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    minSteps(n) {
        let res = 0;
        for (let factor = 2; factor * factor <= n; factor++) {
            while (n % factor === 0) {
                res += factor;
                n /= factor;
            }
        }
        if (n > 1) {
            res += n;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinSteps(int n) {
        int res = 0;
        for (int factor = 2; factor * factor <= n; factor++) {
            while (n % factor == 0) {
                res += factor;
                n /= factor;
            }
        }
        if (n > 1) {
            res += n;
        }
        return res;
    }
}
```

```go
func minSteps(n int) int {
    res := 0
    for factor := 2; factor*factor <= n; factor++ {
        for n%factor == 0 {
            res += factor
            n /= factor
        }
    }
    if n > 1 {
        res += n
    }
    return res
}
```

```kotlin
class Solution {
    fun minSteps(n: Int): Int {
        var remaining = n
        var res = 0
        var factor = 2
        while (factor * factor <= remaining) {
            while (remaining % factor == 0) {
                res += factor
                remaining /= factor
            }
            factor++
        }
        if (remaining > 1) {
            res += remaining
        }
        return res
    }
}
```

```swift
class Solution {
    func minSteps(_ n: Int) -> Int {
        var remaining = n
        var res = 0
        var factor = 2
        while factor * factor <= remaining {
            while remaining % factor == 0 {
                res += factor
                remaining /= factor
            }
            factor += 1
        }
        if remaining > 1 {
            res += remaining
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_steps(n: i32) -> i32 {
        let mut remaining = n;
        let mut res = 0;
        let mut factor = 2;
        while factor * factor <= remaining {
            while remaining % factor == 0 {
                res += factor;
                remaining /= factor;
            }
            factor += 1;
        }
        if remaining > 1 {
            res += remaining;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    minSteps(n: number): number {
        let res = 0;
        for (let factor = 2; factor * factor <= n; factor++) {
            while (n % factor === 0) {
                res += factor;
                n /= factor;
            }
        }
        if (n > 1) {
            res += n;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\sqrt{n})$
- Space complexity: $O(1)$

> Where $n$ is the target number of `'A'` characters.

---

## Common Pitfalls

### Forgetting the Remaining Prime Factor

In the prime factorization loop `while factor * factor <= n`, if `n` itself is prime (or has a prime factor greater than $\sqrt{n}$), the loop finishes with `n > 1`. Omitting the final `if n > 1: res += n` check produces `0` for prime inputs like `n = 7` or `n = 997`.

### Mishandling the Base Case `n = 1`

When `n = 1`, the editor already contains one `'A'`, so `0` operations are needed. Initializing `dp[1] = 1` or returning `n` directly for small values will return `1` instead of `0`.

### Allowing Infinite `Copy All` Loops in Recursion

If you model the state as `(count, clipboard)` and allow transitioning from `(count, clipboard)` to `(count, count)` via a standalone `Copy All`, the recursion will loop forever when `clipboard == count`. Either pair every `Copy All` with an immediate `Paste`, or recurse over divisors of `n`.
