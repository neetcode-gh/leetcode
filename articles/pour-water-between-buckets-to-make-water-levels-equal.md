## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on Answer** - Searching over a continuous monotonic range of candidate values and validating feasibility at each midpoint
- **Greedy Algorithms** - Identifying which buckets donate water and which receive water for a fixed target level
- **Prefix Sums and Sorting** - Ordering values and tracking cumulative sums to solve piecewise-linear balance equations

---

## 1. Sorting and Prefix Sum

### Intuition

For any common final water level $x$, every bucket with less than $x$ water must receive water, while every bucket with at least $x$ water donates its excess. If we sort the buckets in nondecreasing order $a_0 \le a_1 \le \dots \le a_{n-1}$, there is a split index $k$ separating the $k$ receivers ($a_0, \dots, a_{k-1} < x$) from the $n - k$ donors ($a_k, \dots, a_{n-1} \ge x$).

Let $r = (100 - \text{loss}) / 100$ be the fraction of transferred water retained. Setting usable donated water equal to needed water gives $r \cdot ((\text{total} - \text{prefix}_k) - (n - k)x) = kx - \text{prefix}_k$, where $\text{prefix}_k = \sum_{i=0}^{k-1} a_i$. Solving for $x$ and clearing the factor of $100$ yields the exact closed-form candidate $x_k = ((100 - \text{loss}) \cdot \text{total} + \text{loss} \cdot \text{prefix}_k) / ((100 - \text{loss}) \cdot n + \text{loss} \cdot k)$. Since the net surplus strictly decreases as the target level rises, the first index $k$ where $x_k \le a_k$ gives the exact optimal water level.

### Algorithm

1. Copy and sort `buckets` in nondecreasing order into `a`, and compute the total water `total`.
2. Initialize `keep = 100 - loss` and `prefix = 0`.
3. For each index `k` from `0` to `n - 1`:
    - Compute numerator `num = keep * total + loss * prefix` and denominator `den = keep * n + loss * k`.
    - If `num <= a[k] * den`, the balance point lies at or before `a[k]`, so return `num / den`.
    - Otherwise, add `a[k]` to `prefix` and continue.
4. Return `total / n` as a fallback.

::tabs-start

```python
class Solution:
    def equalizeWater(self, buckets: List[int], loss: int) -> float:
        a = sorted(buckets)
        n = len(a)
        total = float(sum(a))
        keep = 100 - loss
        prefix = 0.0

        for k in range(n):
            num = keep * total + loss * prefix
            den = keep * n + loss * k
            if num <= a[k] * den:
                return num / den
            prefix += a[k]

        return total / n
```

```java
public class Solution {
    public double equalizeWater(int[] buckets, int loss) {
        int[] a = buckets.clone();
        Arrays.sort(a);
        int n = a.length;
        double total = 0.0;
        for (int v : a) {
            total += v;
        }

        double keep = 100 - loss;
        double prefix = 0.0;
        for (int k = 0; k < n; k++) {
            double num = keep * total + loss * prefix;
            double den = keep * n + (double) loss * k;
            if (num <= a[k] * den) {
                return num / den;
            }
            prefix += a[k];
        }

        return total / n;
    }
}
```

```cpp
class Solution {
public:
    double equalizeWater(vector<int>& buckets, int loss) {
        vector<int> a = buckets;
        sort(a.begin(), a.end());
        int n = a.size();
        double total = accumulate(a.begin(), a.end(), 0.0);

        double keep = 100 - loss;
        double prefix = 0.0;
        for (int k = 0; k < n; k++) {
            double num = keep * total + loss * prefix;
            double den = keep * n + (double)loss * k;
            if (num <= a[k] * den) {
                return num / den;
            }
            prefix += a[k];
        }

        return total / n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} buckets
     * @param {number} loss
     * @return {number}
     */
    equalizeWater(buckets, loss) {
        const a = [...buckets].sort((x, y) => x - y);
        const n = a.length;
        let total = 0;
        for (const v of a) {
            total += v;
        }

        const keep = 100 - loss;
        let prefix = 0;
        for (let k = 0; k < n; k++) {
            const num = keep * total + loss * prefix;
            const den = keep * n + loss * k;
            if (num <= a[k] * den) {
                return num / den;
            }
            prefix += a[k];
        }

        return total / n;
    }
}
```

```csharp
public class Solution {
    public double EqualizeWater(int[] buckets, int loss) {
        int[] a = (int[])buckets.Clone();
        Array.Sort(a);
        int n = a.Length;
        double total = 0.0;
        foreach (int v in a) {
            total += v;
        }

        double keep = 100 - loss;
        double prefix = 0.0;
        for (int k = 0; k < n; k++) {
            double num = keep * total + loss * prefix;
            double den = keep * n + (double)loss * k;
            if (num <= a[k] * den) {
                return num / den;
            }
            prefix += a[k];
        }

        return total / n;
    }
}
```

```go
func equalizeWater(buckets []int, loss int) float64 {
    a := make([]int, len(buckets))
    copy(a, buckets)
    sort.Ints(a)

    n := len(a)
    total := 0.0
    for _, v := range a {
        total += float64(v)
    }

    keep := float64(100 - loss)
    lossF := float64(loss)
    prefix := 0.0
    for k := 0; k < n; k++ {
        num := keep*total + lossF*prefix
        den := keep*float64(n) + lossF*float64(k)
        if num <= float64(a[k])*den {
            return num / den
        }
        prefix += float64(a[k])
    }

    return total / float64(n)
}
```

```kotlin
class Solution {
    fun equalizeWater(buckets: IntArray, loss: Int): Double {
        val a = buckets.copyOf()
        a.sort()
        val n = a.size
        var total = 0.0
        for (v in a) {
            total += v
        }

        val keep = (100 - loss).toDouble()
        var prefix = 0.0
        for (k in 0 until n) {
            val num = keep * total + loss * prefix
            val den = keep * n + loss.toDouble() * k
            if (num <= a[k] * den) {
                return num / den
            }
            prefix += a[k]
        }

        return total / n
    }
}
```

```swift
class Solution {
    func equalizeWater(_ buckets: [Int], _ loss: Int) -> Double {
        let a = buckets.sorted()
        let n = a.count
        var total = 0.0
        for v in a {
            total += Double(v)
        }

        let keep = Double(100 - loss)
        let lossD = Double(loss)
        var prefix = 0.0
        for k in 0..<n {
            let num = keep * total + lossD * prefix
            let den = keep * Double(n) + lossD * Double(k)
            if num <= Double(a[k]) * den {
                return num / den
            }
            prefix += Double(a[k])
        }

        return total / Double(n)
    }
}
```

```rust
impl Solution {
    pub fn equalize_water(buckets: Vec<i32>, loss: i32) -> f64 {
        let mut a = buckets;
        a.sort_unstable();
        let n = a.len();
        let total: f64 = a.iter().map(|&v| v as f64).sum();

        let keep = (100 - loss) as f64;
        let loss_f = loss as f64;
        let mut prefix = 0.0;
        for k in 0..n {
            let num = keep * total + loss_f * prefix;
            let den = keep * n as f64 + loss_f * k as f64;
            if num <= a[k] as f64 * den {
                return num / den;
            }
            prefix += a[k] as f64;
        }

        total / n as f64
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} buckets
     * @param {number} loss
     * @return {number}
     */
    equalizeWater(buckets: number[], loss: number): number {
        const a = [...buckets].sort((x, y) => x - y);
        const n = a.length;
        let total = 0;
        for (const v of a) {
            total += v;
        }

        const keep = 100 - loss;
        let prefix = 0;
        for (let k = 0; k < n; k++) {
            const num = keep * total + loss * prefix;
            const den = keep * n + loss * k;
            if (num <= a[k] * den) {
                return num / den;
            }
            prefix += a[k];
        }

        return total / n;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of buckets.

---

## 2. Binary Search

### Intuition

Whether a target water level `mid` is achievable is monotonic: if we can bring every bucket up to `mid`, we can also achieve any lower level, and if we cannot reach `mid`, no higher level is possible either. Because of this monotonicity, we can binary search for the maximum feasible water level in the interval `[0, max(buckets)]`.

To test a candidate level `mid`, every bucket with $v \ge \text{mid}$ contributes $(v - \text{mid}) \cdot (100 - \text{loss}) / 100$ usable water, while every bucket with $v < \text{mid}$ has a deficit of $v - \text{mid}$. If the net balance across all buckets is nonnegative, `mid` is achievable and we raise the lower bound; otherwise we lower the upper bound. Running 60 fixed iterations shrinks an initial range of at most $10^5$ down to $10^5 / 2^{60} < 10^{-13}$, far tighter than the required $10^{-5}$ tolerance while avoiding floating-point loop termination issues.

### Algorithm

1. Initialize `low = 0.0`, `high = max(buckets)`, and `keep = (100 - loss) / 100.0`.
2. Repeat 60 times:
    - Set `mid = (low + high) / 2.0` and `balance = 0.0`.
    - For each bucket value `v` in `buckets`:
        - If `v >= mid`, add `(v - mid) * keep` to `balance`.
        - Otherwise, add `v - mid` to `balance`.
    - If `balance >= 0.0`, set `low = mid`; otherwise, set `high = mid`.
3. Return `low`.

::tabs-start

```python
class Solution:
    def equalizeWater(self, buckets: List[int], loss: int) -> float:
        low, high = 0.0, float(max(buckets))
        keep = (100 - loss) / 100.0

        for _ in range(60):
            mid = (low + high) / 2.0
            balance = 0.0
            for v in buckets:
                if v >= mid:
                    balance += (v - mid) * keep
                else:
                    balance += v - mid
            if balance >= 0.0:
                low = mid
            else:
                high = mid

        return low
```

```java
public class Solution {
    public double equalizeWater(int[] buckets, int loss) {
        double low = 0.0, high = 0.0;
        for (int v : buckets) {
            high = Math.max(high, v);
        }
        double keep = (100 - loss) / 100.0;

        for (int step = 0; step < 60; step++) {
            double mid = (low + high) / 2.0;
            double balance = 0.0;
            for (int v : buckets) {
                balance += v >= mid ? (v - mid) * keep : v - mid;
            }
            if (balance >= 0.0) {
                low = mid;
            } else {
                high = mid;
            }
        }

        return low;
    }
}
```

```cpp
class Solution {
public:
    double equalizeWater(vector<int>& buckets, int loss) {
        double low = 0.0;
        double high = *max_element(buckets.begin(), buckets.end());
        double keep = (100 - loss) / 100.0;

        for (int step = 0; step < 60; step++) {
            double mid = (low + high) / 2.0;
            double balance = 0.0;
            for (int v : buckets) {
                balance += v >= mid ? (v - mid) * keep : v - mid;
            }
            if (balance >= 0.0) {
                low = mid;
            } else {
                high = mid;
            }
        }

        return low;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} buckets
     * @param {number} loss
     * @return {number}
     */
    equalizeWater(buckets, loss) {
        let low = 0;
        let high = 0;
        for (const v of buckets) {
            high = Math.max(high, v);
        }
        const keep = (100 - loss) / 100;

        for (let step = 0; step < 60; step++) {
            const mid = (low + high) / 2;
            let balance = 0;
            for (const v of buckets) {
                balance += v >= mid ? (v - mid) * keep : v - mid;
            }
            if (balance >= 0) {
                low = mid;
            } else {
                high = mid;
            }
        }

        return low;
    }
}
```

```csharp
public class Solution {
    public double EqualizeWater(int[] buckets, int loss) {
        double low = 0.0, high = 0.0;
        foreach (int v in buckets) {
            high = Math.Max(high, v);
        }
        double keep = (100 - loss) / 100.0;

        for (int step = 0; step < 60; step++) {
            double mid = (low + high) / 2.0;
            double balance = 0.0;
            foreach (int v in buckets) {
                balance += v >= mid ? (v - mid) * keep : v - mid;
            }
            if (balance >= 0.0) {
                low = mid;
            } else {
                high = mid;
            }
        }

        return low;
    }
}
```

```go
func equalizeWater(buckets []int, loss int) float64 {
    low, high := 0.0, 0.0
    for _, v := range buckets {
        if float64(v) > high {
            high = float64(v)
        }
    }
    keep := float64(100-loss) / 100.0

    for step := 0; step < 60; step++ {
        mid := (low + high) / 2.0
        balance := 0.0
        for _, v := range buckets {
            d := float64(v) - mid
            if d >= 0.0 {
                balance += d * keep
            } else {
                balance += d
            }
        }
        if balance >= 0.0 {
            low = mid
        } else {
            high = mid
        }
    }

    return low
}
```

```kotlin
class Solution {
    fun equalizeWater(buckets: IntArray, loss: Int): Double {
        var low = 0.0
        var high = 0.0
        for (v in buckets) {
            if (v > high) high = v.toDouble()
        }
        val keep = (100 - loss) / 100.0

        repeat(60) {
            val mid = (low + high) / 2.0
            var balance = 0.0
            for (v in buckets) {
                val d = v - mid
                balance += if (d >= 0.0) d * keep else d
            }
            if (balance >= 0.0) {
                low = mid
            } else {
                high = mid
            }
        }

        return low
    }
}
```

```swift
class Solution {
    func equalizeWater(_ buckets: [Int], _ loss: Int) -> Double {
        var low = 0.0
        var high = Double(buckets.max()!)
        let keep = Double(100 - loss) / 100.0

        for _ in 0..<60 {
            let mid = (low + high) / 2.0
            var balance = 0.0
            for v in buckets {
                let d = Double(v) - mid
                balance += d >= 0.0 ? d * keep : d
            }
            if balance >= 0.0 {
                low = mid
            } else {
                high = mid
            }
        }

        return low
    }
}
```

```rust
impl Solution {
    pub fn equalize_water(buckets: Vec<i32>, loss: i32) -> f64 {
        let mut low = 0.0;
        let mut high = *buckets.iter().max().unwrap() as f64;
        let keep = (100 - loss) as f64 / 100.0;

        for _ in 0..60 {
            let mid = (low + high) / 2.0;
            let mut balance = 0.0;
            for &v in &buckets {
                let d = v as f64 - mid;
                balance += if d >= 0.0 { d * keep } else { d };
            }
            if balance >= 0.0 {
                low = mid;
            } else {
                high = mid;
            }
        }

        low
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} buckets
     * @param {number} loss
     * @return {number}
     */
    equalizeWater(buckets: number[], loss: number): number {
        let low = 0;
        let high = 0;
        for (const v of buckets) {
            high = Math.max(high, v);
        }
        const keep = (100 - loss) / 100;

        for (let step = 0; step < 60; step++) {
            const mid = (low + high) / 2;
            let balance = 0;
            for (const v of buckets) {
                balance += v >= mid ? (v - mid) * keep : v - mid;
            }
            if (balance >= 0) {
                low = mid;
            } else {
                high = mid;
            }
        }

        return low;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(M / \epsilon))$
- Space complexity: $O(1)$

> Where $n$ is the number of buckets, $M$ is the maximum bucket value, and $\epsilon$ is the precision tolerance. With 60 fixed iterations, the loop count is constant.

---

## Common Pitfalls

### Applying the Loss Percentage to the Deficit Instead of the Surplus

The problem states that `loss` percent of water leaving a source bucket is spilled, so only donated water is multiplied by $(100 - \text{loss}) / 100$. Multiplying the receiving buckets' deficit instead, or using `loss / 100.0` as the retention factor instead of `(100 - loss) / 100.0`, produces incorrect levels whenever `loss != 50`.

### Unsafe Floating-Point Loop Termination

Using `while (low < high)` on floating-point numbers can cause an infinite loop once `mid` rounds to `low` or `high`, and using a loose tolerance like `while (high - low > 1e-5)` can leave rounding error right at the boundary of the `10^-5` threshold. Running a fixed number of iterations (such as 60) guarantees both termination and accuracy well beyond $10^{-5}$.

### Integer Division When Computing the Retention Ratio

In statically typed languages like Java, C++, C#, Go, Kotlin, and Rust, writing `(100 - loss) / 100` performs integer division and evaluates to `0` for every `loss > 0`. Always cast to a floating-point type or divide by `100.0` so the retention ratio is preserved.
