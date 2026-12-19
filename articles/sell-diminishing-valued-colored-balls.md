## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Always selling the ball with the highest current price is optimal
- **Sorting** - Processing colors from the largest inventory to the smallest
- **Arithmetic Series** - Summing a run of consecutive integers in $O(1)$ instead of one term at a time
- **Binary Search on the Answer** - Searching for a price threshold using a monotonic counting function
- **Modular Arithmetic** - Keeping large totals within the modulus without overflowing

---

## 1. Brute Force (Sell the Most Valuable Ball Each Time)

### Intuition

A ball is worth the number of balls of its color that remain, so the best ball to sell right now is the one from the color with the largest inventory. Selling it lowers that color's inventory by one, which may make a different color the new best choice. Repeating this greedy choice `orders` times gives the maximum total, because selling a high-priced ball never hurts a later sale: prices only fall as a color is used up.

This simulates every single sale, so it is far too slow when `orders` can reach $10^9$, but it shows the greedy idea clearly.

### Algorithm

1. Initialize `res = 0`.
2. Repeat `orders` times:
    - Find the index `best` of the color with the largest remaining inventory.
    - Add `inventory[best]` to `res` (modulo $10^9 + 7$).
    - Decrease `inventory[best]` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxProfit(self, inventory: List[int], orders: int) -> int:
        MOD = 10**9 + 7
        res = 0

        for _ in range(orders):
            best = 0
            for i in range(1, len(inventory)):
                if inventory[i] > inventory[best]:
                    best = i
            res = (res + inventory[best]) % MOD
            inventory[best] -= 1

        return res
```

```java
public class Solution {
    public int maxProfit(int[] inventory, int orders) {
        final long MOD = 1_000_000_007L;
        long res = 0;

        for (int o = 0; o < orders; o++) {
            int best = 0;
            for (int i = 1; i < inventory.length; i++) {
                if (inventory[i] > inventory[best]) {
                    best = i;
                }
            }
            res = (res + inventory[best]) % MOD;
            inventory[best]--;
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007;
        long long res = 0;

        for (int o = 0; o < orders; o++) {
            int best = 0;
            for (int i = 1; i < (int)inventory.size(); i++) {
                if (inventory[i] > inventory[best]) {
                    best = i;
                }
            }
            res = (res + inventory[best]) % MOD;
            inventory[best]--;
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory, orders) {
        const MOD = 1000000007;
        let res = 0;

        for (let o = 0; o < orders; o++) {
            let best = 0;
            for (let i = 1; i < inventory.length; i++) {
                if (inventory[i] > inventory[best]) {
                    best = i;
                }
            }
            res = (res + inventory[best]) % MOD;
            inventory[best]--;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] inventory, int orders) {
        const long MOD = 1_000_000_007L;
        long res = 0;

        for (int o = 0; o < orders; o++) {
            int best = 0;
            for (int i = 1; i < inventory.Length; i++) {
                if (inventory[i] > inventory[best]) {
                    best = i;
                }
            }
            res = (res + inventory[best]) % MOD;
            inventory[best]--;
        }

        return (int)res;
    }
}
```

```go
func maxProfit(inventory []int, orders int) int {
    const MOD = 1_000_000_007
    res := 0

    for o := 0; o < orders; o++ {
        best := 0
        for i := 1; i < len(inventory); i++ {
            if inventory[i] > inventory[best] {
                best = i
            }
        }
        res = (res + inventory[best]) % MOD
        inventory[best]--
    }

    return res
}
```

```kotlin
class Solution {
    fun maxProfit(inventory: IntArray, orders: Int): Int {
        val MOD = 1_000_000_007L
        var res = 0L

        repeat(orders) {
            var best = 0
            for (i in 1 until inventory.size) {
                if (inventory[i] > inventory[best]) {
                    best = i
                }
            }
            res = (res + inventory[best]) % MOD
            inventory[best]--
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func maxProfit(_ inventory: [Int], _ orders: Int) -> Int {
        let mod = 1_000_000_007
        var stock = inventory
        var res = 0

        for _ in 0..<orders {
            var best = 0
            for i in 1..<stock.count where stock[i] > stock[best] {
                best = i
            }
            res = (res + stock[best]) % mod
            stock[best] -= 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_profit(inventory: Vec<i32>, orders: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut inventory = inventory;
        let mut res: i64 = 0;

        for _ in 0..orders {
            let mut best = 0;
            for i in 1..inventory.len() {
                if inventory[i] > inventory[best] {
                    best = i;
                }
            }
            res = (res + inventory[best] as i64) % MOD;
            inventory[best] -= 1;
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory: number[], orders: number): number {
        const MOD = 1000000007;
        let res = 0;

        for (let o = 0; o < orders; o++) {
            let best = 0;
            for (let i = 1; i < inventory.length; i++) {
                if (inventory[i] > inventory[best]) {
                    best = i;
                }
            }
            res = (res + inventory[best]) % MOD;
            inventory[best]--;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \text{orders})$
- Space complexity: $O(1)$

> Where $n$ is the length of `inventory` and $\text{orders}$ is the number of balls to sell.

---

## 2. Binary Search on the Price Threshold

### Intuition

The optimal strategy sells balls from the top price downward: every ball priced above some threshold `t` gets sold, and then a few balls priced exactly `t` fill the remaining orders. So instead of simulating sales, find that threshold.

Define `countAbove(t)` as the number of balls priced strictly above `t`, which is the sum of `max(0, inventory[i] - t)` over all colors. This count shrinks as `t` grows, so we can binary search for the smallest `t` with `countAbove(t) <= orders`.

With that `t`, a color with `a > t` balls sells the prices `t + 1, t + 2, ..., a`, whose sum is `(a + t + 1) * (a - t) / 2`. The `orders - countAbove(t)` sales that are left over each earn exactly `t`. This works because `countAbove(t - 1) > orders`, so the leftover is smaller than the number of colors that still have a ball priced `t`, and every leftover sale really can be priced at `t`.

For the first example, `inventory = [2,5]` and `orders = 4`: `countAbove(2) = 3 <= 4` but `countAbove(1) = 5 > 4`, so `t = 2`. The color with `5` earns `3 + 4 + 5 = 12`, and the one leftover order earns `2`, for a total of `14`.

### Algorithm

1. Binary search `t` over `[0, max(inventory)]` for the smallest value with `countAbove(t) <= orders`.
2. For each `a` in `inventory` with `a > t`:
    - Add `(a + t + 1) * (a - t) / 2` to `res` and add `a - t` to `sold`.
    - Take the modulus of each term before adding it to `res`.
3. Add `(orders - sold) * t` to `res`.
4. Return `res` modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def maxProfit(self, inventory: List[int], orders: int) -> int:
        MOD = 10**9 + 7

        def count_above(t):
            return sum(max(0, a - t) for a in inventory)

        lo, hi = 0, max(inventory)
        while lo < hi:
            mid = (lo + hi) // 2
            if count_above(mid) <= orders:
                hi = mid
            else:
                lo = mid + 1

        res = 0
        sold = 0
        for a in inventory:
            if a > lo:
                res += (a + lo + 1) * (a - lo) // 2
                sold += a - lo
        res += (orders - sold) * lo

        return res % MOD
```

```java
public class Solution {
    public int maxProfit(int[] inventory, int orders) {
        final long MOD = 1_000_000_007L;
        int lo = 0, hi = 0;
        for (int a : inventory) {
            hi = Math.max(hi, a);
        }

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAbove(inventory, mid) <= orders) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        long res = 0;
        long sold = 0;
        for (int a : inventory) {
            if (a > lo) {
                long sum = ((long) a + lo + 1) * (a - lo) / 2;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + (orders - sold) * lo) % MOD;

        return (int) res;
    }

    private long countAbove(int[] inventory, int t) {
        long total = 0;
        for (int a : inventory) {
            if (a > t) {
                total += a - t;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007;
        int lo = 0, hi = *max_element(inventory.begin(), inventory.end());

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (countAbove(inventory, mid) <= orders) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        long long res = 0;
        long long sold = 0;
        for (int a : inventory) {
            if (a > lo) {
                long long sum = ((long long)a + lo + 1) * (a - lo) / 2;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + (orders - sold) * lo) % MOD;

        return (int)res;
    }

private:
    long long countAbove(vector<int>& inventory, int t) {
        long long total = 0;
        for (int a : inventory) {
            if (a > t) {
                total += a - t;
            }
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory, orders) {
        const MOD = 1000000007n;

        const countAbove = (t) => {
            let total = 0;
            for (const a of inventory) {
                if (a > t) {
                    total += a - t;
                }
            }
            return total;
        };

        let lo = 0, hi = Math.max(...inventory);
        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (countAbove(mid) <= orders) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        let res = 0n;
        let sold = 0;
        for (const a of inventory) {
            if (a > lo) {
                const sum = ((BigInt(a) + BigInt(lo) + 1n) * BigInt(a - lo)) / 2n;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + BigInt(orders - sold) * BigInt(lo)) % MOD;

        return Number(res);
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] inventory, int orders) {
        const long MOD = 1_000_000_007L;
        int lo = 0, hi = inventory.Max();

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CountAbove(inventory, mid) <= orders) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        long res = 0;
        long sold = 0;
        foreach (int a in inventory) {
            if (a > lo) {
                long sum = ((long)a + lo + 1) * (a - lo) / 2;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + (orders - sold) * lo) % MOD;

        return (int)res;
    }

    private long CountAbove(int[] inventory, int t) {
        long total = 0;
        foreach (int a in inventory) {
            if (a > t) {
                total += a - t;
            }
        }
        return total;
    }
}
```

```go
func maxProfit(inventory []int, orders int) int {
    const MOD = 1_000_000_007

    countAbove := func(t int) int {
        total := 0
        for _, a := range inventory {
            if a > t {
                total += a - t
            }
        }
        return total
    }

    lo, hi := 0, 0
    for _, a := range inventory {
        if a > hi {
            hi = a
        }
    }

    for lo < hi {
        mid := lo + (hi-lo)/2
        if countAbove(mid) <= orders {
            hi = mid
        } else {
            lo = mid + 1
        }
    }

    res := 0
    sold := 0
    for _, a := range inventory {
        if a > lo {
            sum := (a + lo + 1) * (a - lo) / 2
            res = (res + sum) % MOD
            sold += a - lo
        }
    }
    res = (res + (orders-sold)*lo) % MOD

    return res
}
```

```kotlin
class Solution {
    fun maxProfit(inventory: IntArray, orders: Int): Int {
        val MOD = 1_000_000_007L

        fun countAbove(t: Int): Long {
            var total = 0L
            for (a in inventory) {
                if (a > t) {
                    total += a - t
                }
            }
            return total
        }

        var lo = 0
        var hi = inventory.max()
        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (countAbove(mid) <= orders) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }

        var res = 0L
        var sold = 0L
        for (a in inventory) {
            if (a > lo) {
                val sum = (a.toLong() + lo + 1) * (a - lo) / 2
                res = (res + sum) % MOD
                sold += a - lo
            }
        }
        res = (res + (orders - sold) * lo) % MOD

        return res.toInt()
    }
}
```

```swift
class Solution {
    func maxProfit(_ inventory: [Int], _ orders: Int) -> Int {
        let mod = 1_000_000_007

        func countAbove(_ t: Int) -> Int {
            var total = 0
            for a in inventory where a > t {
                total += a - t
            }
            return total
        }

        var lo = 0
        var hi = inventory.max()!
        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if countAbove(mid) <= orders {
                hi = mid
            } else {
                lo = mid + 1
            }
        }

        var res = 0
        var sold = 0
        for a in inventory where a > lo {
            let sum = (a + lo + 1) * (a - lo) / 2
            res = (res + sum) % mod
            sold += a - lo
        }
        res = (res + (orders - sold) * lo) % mod

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_profit(inventory: Vec<i32>, orders: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let orders = orders as i64;

        let count_above = |t: i64| -> i64 {
            inventory
                .iter()
                .map(|&a| (a as i64 - t).max(0))
                .sum()
        };

        let mut lo: i64 = 0;
        let mut hi: i64 = *inventory.iter().max().unwrap() as i64;
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if count_above(mid) <= orders {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        let mut res: i64 = 0;
        let mut sold: i64 = 0;
        for &a in &inventory {
            let a = a as i64;
            if a > lo {
                let sum = (a + lo + 1) * (a - lo) / 2;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + (orders - sold) * lo) % MOD;

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory: number[], orders: number): number {
        const MOD = 1000000007n;

        const countAbove = (t: number): number => {
            let total = 0;
            for (const a of inventory) {
                if (a > t) {
                    total += a - t;
                }
            }
            return total;
        };

        let lo = 0, hi = Math.max(...inventory);
        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (countAbove(mid) <= orders) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        let res = 0n;
        let sold = 0;
        for (const a of inventory) {
            if (a > lo) {
                const sum = ((BigInt(a) + BigInt(lo) + 1n) * BigInt(a - lo)) / 2n;
                res = (res + sum) % MOD;
                sold += a - lo;
            }
        }
        res = (res + BigInt(orders - sold) * BigInt(lo)) % MOD;

        return Number(res);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `inventory` and $m$ is the largest value in `inventory`.

---

## 3. Sorting and Greedy by Price Level

### Intuition

Sort the colors from the largest inventory to the smallest. The best prices all come from the largest color, so first sell it down until it ties with the second largest. From then on, two colors share the top price, so sell both down together to the third, and so on. At each stage `width` colors are tied at the same height, and lowering all of them from `hi` to the next distinct height `lo` sells `width * (hi - lo)` balls.

If `orders` covers that whole block, we add the full block's earnings in $O(1)$ using the arithmetic series `lo + 1, ..., hi` for each of the `width` colors. Otherwise this is the last stage. Selling `levels = orders / width` full layers from the top earns `width` copies of the series `hi - levels + 1, ..., hi`, and the `extra = orders % width` remaining balls each sell at the next price `hi - levels`.

### Algorithm

1. Sort `inventory` in descending order and treat the value after the last color as `0`.
2. Walk `i` through the sorted colors with `width = i + 1`, `hi = counts[i]` and `lo = counts[i + 1]`. Skip the stage if `hi == lo`.
3. If `orders >= width * (hi - lo)`:
    - Add `width * (lo + 1 + ... + hi)` to `res`.
    - Subtract `width * (hi - lo)` from `orders`.
4. Otherwise:
    - Let `levels = orders / width` and `extra = orders % width`.
    - Add `width * ((hi - levels + 1) + ... + hi)` and `extra * (hi - levels)` to `res`.
    - Set `orders = 0` and stop.
5. Return `res` modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def maxProfit(self, inventory: List[int], orders: int) -> int:
        MOD = 10**9 + 7
        counts = sorted(inventory, reverse=True) + [0]
        res = 0
        width = 0

        for i in range(len(counts) - 1):
            width += 1
            hi, lo = counts[i], counts[i + 1]
            if hi == lo:
                continue
            if orders >= width * (hi - lo):
                res += width * (hi + lo + 1) * (hi - lo) // 2
                orders -= width * (hi - lo)
            else:
                levels, extra = divmod(orders, width)
                res += width * (2 * hi - levels + 1) * levels // 2
                res += extra * (hi - levels)
                orders = 0
            if orders == 0:
                break

        return res % MOD
```

```java
public class Solution {
    public int maxProfit(int[] inventory, int orders) {
        final long MOD = 1_000_000_007L;
        int n = inventory.length;
        Arrays.sort(inventory);

        long res = 0;
        long left = orders;
        long width = 0;

        for (int i = n - 1; i >= 0 && left > 0; i--) {
            width++;
            long hi = inventory[i];
            long lo = i > 0 ? inventory[i - 1] : 0;
            if (hi == lo) {
                continue;
            }
            if (left >= width * (hi - lo)) {
                res = (res + width * (rangeSum(lo + 1, hi) % MOD)) % MOD;
                left -= width * (hi - lo);
            } else {
                long levels = left / width;
                long extra = left % width;
                res = (res + width * (rangeSum(hi - levels + 1, hi) % MOD)) % MOD;
                res = (res + extra * (hi - levels)) % MOD;
                left = 0;
            }
        }

        return (int) res;
    }

    private long rangeSum(long from, long to) {
        return (from + to) * (to - from + 1) / 2;
    }
}
```

```cpp
class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007;
        int n = inventory.size();
        sort(inventory.begin(), inventory.end());

        long long res = 0;
        long long left = orders;
        long long width = 0;

        for (int i = n - 1; i >= 0 && left > 0; i--) {
            width++;
            long long hi = inventory[i];
            long long lo = i > 0 ? inventory[i - 1] : 0;
            if (hi == lo) {
                continue;
            }
            if (left >= width * (hi - lo)) {
                res = (res + width * (rangeSum(lo + 1, hi) % MOD)) % MOD;
                left -= width * (hi - lo);
            } else {
                long long levels = left / width;
                long long extra = left % width;
                res = (res + width * (rangeSum(hi - levels + 1, hi) % MOD)) % MOD;
                res = (res + extra * (hi - levels)) % MOD;
                left = 0;
            }
        }

        return (int)res;
    }

private:
    long long rangeSum(long long from, long long to) {
        return (from + to) * (to - from + 1) / 2;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory, orders) {
        const MOD = 1000000007n;
        const rangeSum = (from, to) =>
            ((BigInt(from) + BigInt(to)) * BigInt(to - from + 1)) / 2n;
        const counts = [...inventory].sort((a, b) => b - a);
        counts.push(0);

        let res = 0n;
        let width = 0;
        for (let i = 0; i + 1 < counts.length && orders > 0; i++) {
            width++;
            const hi = counts[i];
            const lo = counts[i + 1];
            if (hi === lo) {
                continue;
            }
            if (orders >= width * (hi - lo)) {
                res += BigInt(width) * rangeSum(lo + 1, hi);
                orders -= width * (hi - lo);
            } else {
                const levels = Math.floor(orders / width);
                const extra = orders % width;
                res += BigInt(width) * rangeSum(hi - levels + 1, hi);
                res += BigInt(extra) * BigInt(hi - levels);
                orders = 0;
            }
        }

        return Number(res % MOD);
    }
}
```

```csharp
public class Solution {
    public int MaxProfit(int[] inventory, int orders) {
        const long MOD = 1_000_000_007L;
        int n = inventory.Length;
        Array.Sort(inventory);

        long res = 0;
        long left = orders;
        long width = 0;

        for (int i = n - 1; i >= 0 && left > 0; i--) {
            width++;
            long hi = inventory[i];
            long lo = i > 0 ? inventory[i - 1] : 0;
            if (hi == lo) {
                continue;
            }
            if (left >= width * (hi - lo)) {
                res = (res + width * (RangeSum(lo + 1, hi) % MOD)) % MOD;
                left -= width * (hi - lo);
            } else {
                long levels = left / width;
                long extra = left % width;
                res = (res + width * (RangeSum(hi - levels + 1, hi) % MOD)) % MOD;
                res = (res + extra * (hi - levels)) % MOD;
                left = 0;
            }
        }

        return (int)res;
    }

    private long RangeSum(long from, long to) {
        return (from + to) * (to - from + 1) / 2;
    }
}
```

```go
func maxProfit(inventory []int, orders int) int {
    const MOD = 1_000_000_007
    rangeSum := func(from, to int) int {
        return (from + to) * (to - from + 1) / 2
    }

    sort.Ints(inventory)
    n := len(inventory)
    res := 0
    left := orders
    width := 0

    for i := n - 1; i >= 0 && left > 0; i-- {
        width++
        hi := inventory[i]
        lo := 0
        if i > 0 {
            lo = inventory[i-1]
        }
        if hi == lo {
            continue
        }
        if left >= width*(hi-lo) {
            res = (res + width*(rangeSum(lo+1, hi)%MOD)) % MOD
            left -= width * (hi - lo)
        } else {
            levels := left / width
            extra := left % width
            res = (res + width*(rangeSum(hi-levels+1, hi)%MOD)) % MOD
            res = (res + extra*(hi-levels)) % MOD
            left = 0
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxProfit(inventory: IntArray, orders: Int): Int {
        val MOD = 1_000_000_007L
        fun rangeSum(from: Long, to: Long): Long = (from + to) * (to - from + 1) / 2

        inventory.sort()
        val n = inventory.size
        var res = 0L
        var left = orders.toLong()
        var width = 0L

        var i = n - 1
        while (i >= 0 && left > 0) {
            width++
            val hi = inventory[i].toLong()
            val lo = if (i > 0) inventory[i - 1].toLong() else 0L
            i--
            if (hi == lo) {
                continue
            }
            if (left >= width * (hi - lo)) {
                res = (res + width * (rangeSum(lo + 1, hi) % MOD)) % MOD
                left -= width * (hi - lo)
            } else {
                val levels = left / width
                val extra = left % width
                res = (res + width * (rangeSum(hi - levels + 1, hi) % MOD)) % MOD
                res = (res + extra * (hi - levels)) % MOD
                left = 0
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func maxProfit(_ inventory: [Int], _ orders: Int) -> Int {
        let mod = 1_000_000_007
        let counts = inventory.sorted(by: >) + [0]
        var res = 0
        var left = orders
        var width = 0
        var i = 0

        while i + 1 < counts.count && left > 0 {
            width += 1
            let hi = counts[i]
            let lo = counts[i + 1]
            i += 1
            if hi == lo {
                continue
            }
            if left >= width * (hi - lo) {
                res = (res + width * (rangeSum(lo + 1, hi) % mod)) % mod
                left -= width * (hi - lo)
            } else {
                let levels = left / width
                let extra = left % width
                res = (res + width * (rangeSum(hi - levels + 1, hi) % mod)) % mod
                res = (res + extra * (hi - levels)) % mod
                left = 0
            }
        }

        return res
    }

    private func rangeSum(_ from: Int, _ to: Int) -> Int {
        return (from + to) * (to - from + 1) / 2
    }
}
```

```rust
impl Solution {
    pub fn max_profit(inventory: Vec<i32>, orders: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let range_sum = |from: i64, to: i64| (from + to) * (to - from + 1) / 2;
        let mut counts: Vec<i64> = inventory.iter().map(|&x| x as i64).collect();
        counts.sort_unstable_by(|a, b| b.cmp(a));
        counts.push(0);

        let mut res = 0i64;
        let mut left = orders as i64;
        let mut width = 0i64;

        for i in 0..counts.len() - 1 {
            if left == 0 {
                break;
            }
            width += 1;
            let (hi, lo) = (counts[i], counts[i + 1]);
            if hi == lo {
                continue;
            }
            if left >= width * (hi - lo) {
                res = (res + width * (range_sum(lo + 1, hi) % MOD)) % MOD;
                left -= width * (hi - lo);
            } else {
                let levels = left / width;
                let extra = left % width;
                res = (res + width * (range_sum(hi - levels + 1, hi) % MOD)) % MOD;
                res = (res + extra * (hi - levels)) % MOD;
                left = 0;
            }
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} inventory
     * @param {number} orders
     * @return {number}
     */
    maxProfit(inventory: number[], orders: number): number {
        const MOD = 1000000007n;
        const rangeSum = (from: number, to: number): bigint =>
            ((BigInt(from) + BigInt(to)) * BigInt(to - from + 1)) / 2n;
        const counts = [...inventory].sort((a, b) => b - a);
        counts.push(0);

        let res = 0n;
        let width = 0;
        for (let i = 0; i + 1 < counts.length && orders > 0; i++) {
            width++;
            const hi = counts[i];
            const lo = counts[i + 1];
            if (hi === lo) {
                continue;
            }
            if (orders >= width * (hi - lo)) {
                res += BigInt(width) * rangeSum(lo + 1, hi);
                orders -= width * (hi - lo);
            } else {
                const levels = Math.floor(orders / width);
                const extra = orders % width;
                res += BigInt(width) * rangeSum(hi - levels + 1, hi);
                res += BigInt(extra) * BigInt(hi - levels);
                orders = 0;
            }
        }

        return Number(res % MOD);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `inventory`.

---

## Common Pitfalls

### Overflow in the Arithmetic Series

One stage's earnings can reach about $10^{18}$ before the modulus: a color's series sum is at most about $5 \cdot 10^{17}$, and `width * (hi - lo)` never exceeds `orders`. That fits in a 64-bit integer but not in a 32-bit one, so do this arithmetic in 64 bits. Reducing the series sum modulo $10^9 + 7$ before multiplying by `width` keeps every product small. In JavaScript and TypeScript, numbers lose precision past $2^{53}$, so use `BigInt` for these sums.

### Dividing Before the Product Is Even

The formula `(a + t + 1) * (a - t) / 2` is only exact because one of the two factors is always even. Divide the full product by `2` rather than dividing one factor first, otherwise an odd factor gets rounded down and the total is wrong.

### Dropping the Partial Last Layer

When `orders` runs out in the middle of a stage, only `orders / width` full layers are sold and the leftover `orders % width` balls each sell at the next price down. Forgetting those leftover balls, or pricing them at the wrong level, undercounts the answer.

### Simulating One Sale at a Time

With `orders` up to $10^9$, even a heap-based simulation that sells one ball per step runs far too long. Group balls by price level, or binary search the price threshold, so the work depends on `n` rather than on `orders`.
