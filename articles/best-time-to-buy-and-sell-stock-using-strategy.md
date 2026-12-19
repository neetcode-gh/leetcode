## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Answering "sum of a range" queries in constant time after one pass of preprocessing
- **Fixed-Size Windows** - Considering every contiguous block of exactly `k` elements
- **Integer Overflow** - Recognizing when sums of many large values need a 64-bit type

---

## 1. Brute Force

### Intuition

The profit without any change is `sum(strategy[i] * prices[i])`. A modification only affects one window of `k` consecutive days, so we can try every window and see how much the profit changes.

In a window starting at `l`, the first half becomes `0` (contributes nothing) and the second half becomes `1` (contributes `prices[i]`). The old contribution of the whole window was `sum(strategy[i] * prices[i])` over those days. So the change for this window is the new contribution minus the old one. We also allow not modifying anything, which is a change of `0`. The answer is the original profit plus the best change.

### Algorithm

1. Compute `total`, the sum of `strategy[i] * prices[i]` over all days.
2. Set `best = 0` (no modification).
3. For each start `l` from `0` to `n - k`:
    - Compute `old` as the sum of `strategy[i] * prices[i]` for `i` in `[l, l + k)`.
    - Compute `new` as the sum of `prices[i]` for `i` in `[l + k / 2, l + k)`.
    - Update `best = max(best, new - old)`.
4. Return `total + best`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int], strategy: List[int], k: int) -> int:
        n = len(prices)
        total = 0
        for i in range(n):
            total += strategy[i] * prices[i]

        best = 0
        half = k // 2
        for l in range(n - k + 1):
            old = 0
            for i in range(l, l + k):
                old += strategy[i] * prices[i]
            new = 0
            for i in range(l + half, l + k):
                new += prices[i]
            best = max(best, new - old)

        return total + best
```

```java
public class Solution {
    public long maxProfit(int[] prices, int[] strategy, int k) {
        int n = prices.length;
        long total = 0;
        for (int i = 0; i < n; i++) {
            total += (long) strategy[i] * prices[i];
        }

        long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long old = 0;
            for (int i = l; i < l + k; i++) {
                old += (long) strategy[i] * prices[i];
            }
            long updated = 0;
            for (int i = l + half; i < l + k; i++) {
                updated += prices[i];
            }
            best = Math.max(best, updated - old);
        }

        return total + best;
    }
}
```

```cpp
class Solution {
public:
    long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) {
        int n = prices.size();
        long long total = 0;
        for (int i = 0; i < n; i++) {
            total += (long long)strategy[i] * prices[i];
        }

        long long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long long old = 0;
            for (int i = l; i < l + k; i++) {
                old += (long long)strategy[i] * prices[i];
            }
            long long updated = 0;
            for (int i = l + half; i < l + k; i++) {
                updated += prices[i];
            }
            best = max(best, updated - old);
        }

        return total + best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number[]} strategy
     * @param {number} k
     * @return {number}
     */
    maxProfit(prices, strategy, k) {
        const n = prices.length;
        let total = 0;
        for (let i = 0; i < n; i++) {
            total += strategy[i] * prices[i];
        }

        let best = 0;
        const half = k / 2;
        for (let l = 0; l + k <= n; l++) {
            let old = 0;
            for (let i = l; i < l + k; i++) {
                old += strategy[i] * prices[i];
            }
            let updated = 0;
            for (let i = l + half; i < l + k; i++) {
                updated += prices[i];
            }
            best = Math.max(best, updated - old);
        }

        return total + best;
    }
}
```

```csharp
public class Solution {
    public long MaxProfit(int[] prices, int[] strategy, int k) {
        int n = prices.Length;
        long total = 0;
        for (int i = 0; i < n; i++) {
            total += (long)strategy[i] * prices[i];
        }

        long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long old = 0;
            for (int i = l; i < l + k; i++) {
                old += (long)strategy[i] * prices[i];
            }
            long updated = 0;
            for (int i = l + half; i < l + k; i++) {
                updated += prices[i];
            }
            best = Math.Max(best, updated - old);
        }

        return total + best;
    }
}
```

```go
func maxProfit(prices []int, strategy []int, k int) int64 {
    n := len(prices)
    var total int64 = 0
    for i := 0; i < n; i++ {
        total += int64(strategy[i]) * int64(prices[i])
    }

    var best int64 = 0
    half := k / 2
    for l := 0; l+k <= n; l++ {
        var old int64 = 0
        for i := l; i < l+k; i++ {
            old += int64(strategy[i]) * int64(prices[i])
        }
        var updated int64 = 0
        for i := l + half; i < l+k; i++ {
            updated += int64(prices[i])
        }
        if updated-old > best {
            best = updated - old
        }
    }

    return total + best
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray, strategy: IntArray, k: Int): Long {
        val n = prices.size
        var total = 0L
        for (i in 0 until n) {
            total += strategy[i].toLong() * prices[i]
        }

        var best = 0L
        val half = k / 2
        for (l in 0..n - k) {
            var old = 0L
            for (i in l until l + k) {
                old += strategy[i].toLong() * prices[i]
            }
            var updated = 0L
            for (i in l + half until l + k) {
                updated += prices[i]
            }
            best = maxOf(best, updated - old)
        }

        return total + best
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int], _ strategy: [Int], _ k: Int) -> Int {
        let n = prices.count
        var total = 0
        for i in 0..<n {
            total += strategy[i] * prices[i]
        }

        var best = 0
        let half = k / 2
        for l in 0...(n - k) {
            var old = 0
            for i in l..<(l + k) {
                old += strategy[i] * prices[i]
            }
            var updated = 0
            for i in (l + half)..<(l + k) {
                updated += prices[i]
            }
            best = max(best, updated - old)
        }

        return total + best
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>, strategy: Vec<i32>, k: i32) -> i64 {
        let n = prices.len();
        let k = k as usize;
        let half = k / 2;
        let mut total: i64 = 0;
        for i in 0..n {
            total += strategy[i] as i64 * prices[i] as i64;
        }

        let mut best: i64 = 0;
        for l in 0..=(n - k) {
            let mut old: i64 = 0;
            for i in l..l + k {
                old += strategy[i] as i64 * prices[i] as i64;
            }
            let mut updated: i64 = 0;
            for i in l + half..l + k {
                updated += prices[i] as i64;
            }
            best = best.max(updated - old);
        }

        total + best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number[]} strategy
     * @param {number} k
     * @return {number}
     */
    maxProfit(prices: number[], strategy: number[], k: number): number {
        const n = prices.length;
        let total = 0;
        for (let i = 0; i < n; i++) {
            total += strategy[i] * prices[i];
        }

        let best = 0;
        const half = k / 2;
        for (let l = 0; l + k <= n; l++) {
            let old = 0;
            for (let i = l; i < l + k; i++) {
                old += strategy[i] * prices[i];
            }
            let updated = 0;
            for (let i = l + half; i < l + k; i++) {
                updated += prices[i];
            }
            best = Math.max(best, updated - old);
        }

        return total + best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot k)$
- Space complexity: $O(1)$

> Where $n$ is the length of `prices` and $k$ is the window size.

---

## 2. Prefix Sums

### Intuition

The brute force recomputes two range sums for every window. Both sums are over contiguous ranges, so prefix sums answer them in constant time:

- `profit[i]`: the sum of `strategy[j] * prices[j]` for `j < i`.
- `pricePrefix[i]`: the sum of `prices[j]` for `j < i`.

For the window `[l, l + k)`, the old contribution is `profit[l + k] - profit[l]`, and the new contribution is `pricePrefix[l + k] - pricePrefix[l + k / 2]`. The best change over all windows, floored at `0`, plus the original profit gives the answer. All sums can reach about $10^{10}$, so they need a 64-bit type.

### Algorithm

1. Build `profit` and `pricePrefix` arrays of size `n + 1`, where `profit[i + 1] = profit[i] + strategy[i] * prices[i]` and `pricePrefix[i + 1] = pricePrefix[i] + prices[i]`.
2. Set `best = 0`.
3. For each start `l` from `0` to `n - k`:
    - `old = profit[l + k] - profit[l]`.
    - `new = pricePrefix[l + k] - pricePrefix[l + k / 2]`.
    - `best = max(best, new - old)`.
4. Return `profit[n] + best`.

::tabs-start

```python
class Solution:
    def maxProfit(self, prices: List[int], strategy: List[int], k: int) -> int:
        n = len(prices)
        profit = [0] * (n + 1)
        price_prefix = [0] * (n + 1)
        for i in range(n):
            profit[i + 1] = profit[i] + strategy[i] * prices[i]
            price_prefix[i + 1] = price_prefix[i] + prices[i]

        best = 0
        half = k // 2
        for l in range(n - k + 1):
            old = profit[l + k] - profit[l]
            new = price_prefix[l + k] - price_prefix[l + half]
            best = max(best, new - old)

        return profit[n] + best
```

```java
public class Solution {
    public long maxProfit(int[] prices, int[] strategy, int k) {
        int n = prices.length;
        long[] profit = new long[n + 1];
        long[] pricePrefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            profit[i + 1] = profit[i] + (long) strategy[i] * prices[i];
            pricePrefix[i + 1] = pricePrefix[i] + prices[i];
        }

        long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long old = profit[l + k] - profit[l];
            long updated = pricePrefix[l + k] - pricePrefix[l + half];
            best = Math.max(best, updated - old);
        }

        return profit[n] + best;
    }
}
```

```cpp
class Solution {
public:
    long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) {
        int n = prices.size();
        vector<long long> profit(n + 1, 0), pricePrefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            profit[i + 1] = profit[i] + (long long)strategy[i] * prices[i];
            pricePrefix[i + 1] = pricePrefix[i] + prices[i];
        }

        long long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long long old = profit[l + k] - profit[l];
            long long updated = pricePrefix[l + k] - pricePrefix[l + half];
            best = max(best, updated - old);
        }

        return profit[n] + best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number[]} strategy
     * @param {number} k
     * @return {number}
     */
    maxProfit(prices, strategy, k) {
        const n = prices.length;
        const profit = new Array(n + 1).fill(0);
        const pricePrefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            profit[i + 1] = profit[i] + strategy[i] * prices[i];
            pricePrefix[i + 1] = pricePrefix[i] + prices[i];
        }

        let best = 0;
        const half = k / 2;
        for (let l = 0; l + k <= n; l++) {
            const old = profit[l + k] - profit[l];
            const updated = pricePrefix[l + k] - pricePrefix[l + half];
            best = Math.max(best, updated - old);
        }

        return profit[n] + best;
    }
}
```

```csharp
public class Solution {
    public long MaxProfit(int[] prices, int[] strategy, int k) {
        int n = prices.Length;
        long[] profit = new long[n + 1];
        long[] pricePrefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            profit[i + 1] = profit[i] + (long)strategy[i] * prices[i];
            pricePrefix[i + 1] = pricePrefix[i] + prices[i];
        }

        long best = 0;
        int half = k / 2;
        for (int l = 0; l + k <= n; l++) {
            long old = profit[l + k] - profit[l];
            long updated = pricePrefix[l + k] - pricePrefix[l + half];
            best = Math.Max(best, updated - old);
        }

        return profit[n] + best;
    }
}
```

```go
func maxProfit(prices []int, strategy []int, k int) int64 {
    n := len(prices)
    profit := make([]int64, n+1)
    pricePrefix := make([]int64, n+1)
    for i := 0; i < n; i++ {
        profit[i+1] = profit[i] + int64(strategy[i])*int64(prices[i])
        pricePrefix[i+1] = pricePrefix[i] + int64(prices[i])
    }

    var best int64 = 0
    half := k / 2
    for l := 0; l+k <= n; l++ {
        old := profit[l+k] - profit[l]
        updated := pricePrefix[l+k] - pricePrefix[l+half]
        if updated-old > best {
            best = updated - old
        }
    }

    return profit[n] + best
}
```

```kotlin
class Solution {
    fun maxProfit(prices: IntArray, strategy: IntArray, k: Int): Long {
        val n = prices.size
        val profit = LongArray(n + 1)
        val pricePrefix = LongArray(n + 1)
        for (i in 0 until n) {
            profit[i + 1] = profit[i] + strategy[i].toLong() * prices[i]
            pricePrefix[i + 1] = pricePrefix[i] + prices[i]
        }

        var best = 0L
        val half = k / 2
        for (l in 0..n - k) {
            val old = profit[l + k] - profit[l]
            val updated = pricePrefix[l + k] - pricePrefix[l + half]
            best = maxOf(best, updated - old)
        }

        return profit[n] + best
    }
}
```

```swift
class Solution {
    func maxProfit(_ prices: [Int], _ strategy: [Int], _ k: Int) -> Int {
        let n = prices.count
        var profit = Array(repeating: 0, count: n + 1)
        var pricePrefix = Array(repeating: 0, count: n + 1)
        for i in 0..<n {
            profit[i + 1] = profit[i] + strategy[i] * prices[i]
            pricePrefix[i + 1] = pricePrefix[i] + prices[i]
        }

        var best = 0
        let half = k / 2
        for l in 0...(n - k) {
            let old = profit[l + k] - profit[l]
            let updated = pricePrefix[l + k] - pricePrefix[l + half]
            best = max(best, updated - old)
        }

        return profit[n] + best
    }
}
```

```rust
impl Solution {
    pub fn max_profit(prices: Vec<i32>, strategy: Vec<i32>, k: i32) -> i64 {
        let n = prices.len();
        let k = k as usize;
        let half = k / 2;
        let mut profit = vec![0i64; n + 1];
        let mut price_prefix = vec![0i64; n + 1];
        for i in 0..n {
            profit[i + 1] = profit[i] + strategy[i] as i64 * prices[i] as i64;
            price_prefix[i + 1] = price_prefix[i] + prices[i] as i64;
        }

        let mut best: i64 = 0;
        for l in 0..=(n - k) {
            let old = profit[l + k] - profit[l];
            let updated = price_prefix[l + k] - price_prefix[l + half];
            best = best.max(updated - old);
        }

        profit[n] + best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} prices
     * @param {number[]} strategy
     * @param {number} k
     * @return {number}
     */
    maxProfit(prices: number[], strategy: number[], k: number): number {
        const n = prices.length;
        const profit: number[] = new Array(n + 1).fill(0);
        const pricePrefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            profit[i + 1] = profit[i] + strategy[i] * prices[i];
            pricePrefix[i + 1] = pricePrefix[i] + prices[i];
        }

        let best = 0;
        const half = k / 2;
        for (let l = 0; l + k <= n; l++) {
            const old = profit[l + k] - profit[l];
            const updated = pricePrefix[l + k] - pricePrefix[l + half];
            best = Math.max(best, updated - old);
        }

        return profit[n] + best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `prices`.

---

## Common Pitfalls

### Forgetting That Not Modifying Is Allowed

Modifying a window can make the profit worse, as in `prices = [5,4,3]` with `strategy = [1,1,0]`. Start the best change at `0` instead of at the first window's change, so an unhelpful modification is never forced.

### Integer Overflow

With up to $10^5$ days and prices up to $10^5$, the profit can reach $10^{10}$, which does not fit in a 32-bit integer. Use `long` (or the 64-bit type in your language) for the totals and prefix sums. A single product `strategy[i] * prices[i]` is at most $10^5$ in absolute value, so only the sums need the wider type.

### Mixing Up Which Half Becomes Sells

Only the last `k / 2` days of the window become `1` (sell), while the first `k / 2` days become `0` (hold) and contribute nothing. Summing prices over the whole window, or over the first half, gives the wrong new contribution.
