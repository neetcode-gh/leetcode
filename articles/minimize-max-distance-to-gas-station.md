## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on Floating-Point Answer** - Converging on a continuous real-valued optimum within a required precision tolerance
- **Greedy Algorithms & Max-Heaps** - Repeatedly subdividing the currently largest segment to minimize the maximum gap
- **64-Bit Integer Arithmetic** - Preventing overflow when computing station counts or cross-multiplied ratios

---

## 1. Binary Search

### Intuition

If we can achieve a maximum adjacent distance of at most $D$ using at most $k$ added stations, then any larger threshold $D' > D$ is also achievable. For a single gap of length $g = \text{stations}[i + 1] - \text{stations}[i]$, ensuring every sub-segment is at most $D$ requires adding $\lceil g / D \rceil - 1$ stations (or $\lfloor g / D \rfloor$, which differs only when $g / D$ is an exact integer and still converges to the exact same infimum $D$ as the interval shrinks). Because feasibility is monotonic in $D$, we can binary search over $[0, \max_i g_i]$ until the interval width is within $10^{-7}$.

### Algorithm

1. Find `hi`, the largest gap `stations[i + 1] - stations[i]` between consecutive stations, and initialize `lo = 0.0`.
2. While `hi - lo > 1e-7`:
    - Compute `mid = (lo + hi) / 2.0`.
    - Sum `floor((stations[i + 1] - stations[i]) / mid)` across all adjacent gaps using a 64-bit counter `used`, stopping early if `used > k`.
    - If `used <= k`, `mid` is feasible, so set `hi = mid`; otherwise set `lo = mid`.
3. Return `hi`.

::tabs-start

```python
class Solution:
    def minmaxGasDist(self, stations: List[int], k: int) -> float:
        def possible(dist: float) -> bool:
            used = 0
            for i in range(len(stations) - 1):
                used += int((stations[i + 1] - stations[i]) / dist)
                if used > k:
                    return False
            return True

        lo = 0.0
        hi = float(max(stations[i + 1] - stations[i] for i in range(len(stations) - 1)))

        while hi - lo > 1e-7:
            mid = (lo + hi) / 2.0
            if possible(mid):
                hi = mid
            else:
                lo = mid

        return hi
```

```java
class Solution {
    public double minmaxGasDist(int[] stations, int k) {
        double lo = 0.0, hi = 0.0;
        for (int i = 0; i < stations.length - 1; i++) {
            hi = Math.max(hi, stations[i + 1] - stations[i]);
        }

        while (hi - lo > 1e-7) {
            double mid = (lo + hi) / 2.0;
            if (possible(stations, mid, k)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        return hi;
    }

    private boolean possible(int[] stations, double dist, int k) {
        long used = 0;
        for (int i = 0; i < stations.length - 1; i++) {
            used += (long) ((stations[i + 1] - stations[i]) / dist);
            if (used > k) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    double minmaxGasDist(vector<int>& stations, int k) {
        double lo = 0.0, hi = 0.0;
        for (int i = 0; i < (int)stations.size() - 1; i++) {
            hi = max(hi, (double)(stations[i + 1] - stations[i]));
        }

        while (hi - lo > 1e-7) {
            double mid = (lo + hi) / 2.0;
            if (possible(stations, mid, k)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        return hi;
    }

private:
    bool possible(vector<int>& stations, double dist, int k) {
        long long used = 0;
        for (int i = 0; i < (int)stations.size() - 1; i++) {
            used += (long long)((stations[i + 1] - stations[i]) / dist);
            if (used > k) {
                return false;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} stations
     * @param {number} k
     * @return {number}
     */
    minmaxGasDist(stations, k) {
        let lo = 0.0,
            hi = 0.0;
        for (let i = 0; i < stations.length - 1; i++) {
            hi = Math.max(hi, stations[i + 1] - stations[i]);
        }

        while (hi - lo > 1e-7) {
            const mid = (lo + hi) / 2.0;
            if (this.possible(stations, mid, k)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        return hi;
    }

    /**
     * @param {number[]} stations
     * @param {number} dist
     * @param {number} k
     * @return {boolean}
     */
    possible(stations, dist, k) {
        let used = 0;
        for (let i = 0; i < stations.length - 1; i++) {
            used += Math.floor((stations[i + 1] - stations[i]) / dist);
            if (used > k) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public double MinmaxGasDist(int[] stations, int k) {
        double lo = 0.0, hi = 0.0;
        for (int i = 0; i < stations.Length - 1; i++) {
            hi = Math.Max(hi, stations[i + 1] - stations[i]);
        }

        while (hi - lo > 1e-7) {
            double mid = (lo + hi) / 2.0;
            if (Possible(stations, mid, k)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        return hi;
    }

    private bool Possible(int[] stations, double dist, int k) {
        long used = 0;
        for (int i = 0; i < stations.Length - 1; i++) {
            used += (long)((stations[i + 1] - stations[i]) / dist);
            if (used > k) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func minmaxGasDist(stations []int, k int) float64 {
    lo, hi := 0.0, 0.0
    for i := 0; i < len(stations)-1; i++ {
        gap := float64(stations[i+1] - stations[i])
        if gap > hi {
            hi = gap
        }
    }

    possible := func(dist float64) bool {
        var used int64 = 0
        for i := 0; i < len(stations)-1; i++ {
            used += int64(float64(stations[i+1]-stations[i]) / dist)
            if used > int64(k) {
                return false
            }
        }
        return true
    }

    for hi-lo > 1e-7 {
        mid := (lo + hi) / 2.0
        if possible(mid) {
            hi = mid
        } else {
            lo = mid
        }
    }

    return hi
}
```

```kotlin
class Solution {
    fun minmaxGasDist(stations: IntArray, k: Int): Double {
        var lo = 0.0
        var hi = 0.0
        for (i in 0 until stations.size - 1) {
            hi = maxOf(hi, (stations[i + 1] - stations[i]).toDouble())
        }

        while (hi - lo > 1e-7) {
            val mid = (lo + hi) / 2.0
            if (possible(stations, mid, k)) {
                hi = mid
            } else {
                lo = mid
            }
        }

        return hi
    }

    private fun possible(stations: IntArray, dist: Double, k: Int): Boolean {
        var used = 0L
        for (i in 0 until stations.size - 1) {
            used += ((stations[i + 1] - stations[i]) / dist).toLong()
            if (used > k) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func minmaxGasDist(_ stations: [Int], _ k: Int) -> Double {
        var lo = 0.0
        var hi = 0.0
        for i in 0..<(stations.count - 1) {
            hi = max(hi, Double(stations[i + 1] - stations[i]))
        }

        func possible(_ dist: Double) -> Bool {
            var used = 0
            for i in 0..<(stations.count - 1) {
                used += Int(Double(stations[i + 1] - stations[i]) / dist)
                if used > k {
                    return false
                }
            }
            return true
        }

        while hi - lo > 1e-7 {
            let mid = (lo + hi) / 2.0
            if possible(mid) {
                hi = mid
            } else {
                lo = mid
            }
        }

        return hi
    }
}
```

```rust
impl Solution {
    pub fn minmax_gas_dist(stations: Vec<i32>, k: i32) -> f64 {
        let mut lo = 0.0_f64;
        let mut hi = 0.0_f64;
        for i in 0..stations.len() - 1 {
            hi = hi.max((stations[i + 1] - stations[i]) as f64);
        }

        while hi - lo > 1e-7 {
            let mid = (lo + hi) / 2.0;
            let mut used: i64 = 0;
            for i in 0..stations.len() - 1 {
                used += ((stations[i + 1] - stations[i]) as f64 / mid) as i64;
                if used > k as i64 {
                    break;
                }
            }
            if used <= k as i64 {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        hi
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} stations
     * @param {number} k
     * @return {number}
     */
    minmaxGasDist(stations: number[], k: number): number {
        let lo = 0.0,
            hi = 0.0;
        for (let i = 0; i < stations.length - 1; i++) {
            hi = Math.max(hi, stations[i + 1] - stations[i]);
        }

        while (hi - lo > 1e-7) {
            const mid = (lo + hi) / 2.0;
            if (this.possible(stations, mid, k)) {
                hi = mid;
            } else {
                lo = mid;
            }
        }

        return hi;
    }

    /**
     * @param {number[]} stations
     * @param {number} dist
     * @param {number} k
     * @return {boolean}
     */
    possible(stations: number[], dist: number, k: number): boolean {
        let used = 0;
        for (let i = 0; i < stations.length - 1; i++) {
            used += Math.floor((stations[i + 1] - stations[i]) / dist);
            if (used > k) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(M / \epsilon))$
- Space complexity: $O(1)$

> Where $n$ is the length of `stations`, $M$ is the maximum initial gap between consecutive stations, and $\epsilon = 10^{-7}$ is the precision threshold.

---

## 2. Max-Heap with Proportional Pre-Allocation

### Intuition

Adding $c$ stations evenly inside a gap of length $g$ creates $c + 1$ equal sub-segments of length $g / (c + 1)$. Greedily adding one station at a time to the largest current sub-segment using a max-heap finds the exact optimal penalty, but takes $O(k \log n)$ time when $k$ is up to $10^6$.

We can eliminate the dependence on $k$ with a proportional pre-allocation bound. Let $T = \text{stations}[n - 1] - \text{stations}[0]$ and $D_0 = T / k$. Placing $c_i = \lfloor k \cdot g_i / T \rfloor$ stations in each gap $i$ uses $\sum c_i \le k$ stations and makes every sub-segment $g_i / (c_i + 1) < D_0$. Hence the optimal penalty is strictly less than $D_0$, which proves that every gap $i$ must receive at least $c_i$ stations in any optimal solution. Because $\sum c_i > k - (n - 1)$, fewer than $n$ stations remain, and assigning them with a max-heap takes $O(n \log n)$ time regardless of how large $k$ is.

### Algorithm

1. Compute the total span `total = stations[n - 1] - stations[0]` and track `remaining = k`.
2. For each adjacent gap `gap = stations[i + 1] - stations[i]`:
    - Pre-allocate `added = (k * gap) // total` stations (using 64-bit integer multiplication) so the gap is divided into `parts = added + 1` equal segments.
    - Subtract `added` from `remaining` and push `(gap, parts)` into a max-heap ordered by `gap / parts`.
3. Repeat `remaining` times (at most $n - 2$ iterations):
    - Pop the segment `(gap, parts)` with the largest `gap / parts`.
    - Push `(gap, parts + 1)` back into the max-heap.
4. Pop the top segment `(gap, parts)` and return `gap / parts`.

::tabs-start

```python
class Solution:
    def minmaxGasDist(self, stations: List[int], k: int) -> float:
        total = stations[-1] - stations[0]
        remaining = k
        max_heap = []

        for i in range(len(stations) - 1):
            gap = stations[i + 1] - stations[i]
            added = (k * gap) // total
            remaining -= added
            parts = added + 1
            max_heap.append((-gap / parts, gap, parts))

        heapq.heapify(max_heap)

        while remaining > 0:
            _, gap, parts = heapq.heappop(max_heap)
            parts += 1
            heapq.heappush(max_heap, (-gap / parts, gap, parts))
            remaining -= 1

        return -max_heap[0][0]
```

```java
class Solution {
    public double minmaxGasDist(int[] stations, int k) {
        int n = stations.length;
        long total = stations[n - 1] - stations[0];
        int remaining = k;

        PriorityQueue<long[]> maxHeap = new PriorityQueue<>(
            (a, b) -> Long.compare(b[0] * a[1], a[0] * b[1])
        );

        for (int i = 0; i < n - 1; i++) {
            long gap = stations[i + 1] - stations[i];
            long added = ((long) k * gap) / total;
            remaining -= (int) added;
            maxHeap.offer(new long[]{gap, added + 1});
        }

        while (remaining > 0) {
            long[] top = maxHeap.poll();
            top[1]++;
            maxHeap.offer(top);
            remaining--;
        }

        long[] best = maxHeap.peek();
        return (double) best[0] / best[1];
    }
}
```

```cpp
class Solution {
public:
    double minmaxGasDist(vector<int>& stations, int k) {
        int n = stations.size();
        long long total = stations[n - 1] - stations[0];
        int remaining = k;

        priority_queue<pair<double, pair<int, int>>> maxHeap;
        for (int i = 0; i < n - 1; i++) {
            int gap = stations[i + 1] - stations[i];
            int added = (int)((1LL * k * gap) / total);
            remaining -= added;
            int parts = added + 1;
            maxHeap.push({(double)gap / parts, {gap, parts}});
        }

        while (remaining > 0) {
            auto [len, info] = maxHeap.top();
            maxHeap.pop();
            int gap = info.first;
            int parts = info.second + 1;
            maxHeap.push({(double)gap / parts, {gap, parts}});
            remaining--;
        }

        return maxHeap.top().first;
    }
};
```

```javascript
/**
 * const { PriorityQueue } = require('@datastructures-js/priority-queue');
 */

class Solution {
    /**
     * @param {number[]} stations
     * @param {number} k
     * @return {number}
     */
    minmaxGasDist(stations, k) {
        const n = stations.length;
        const total = stations[n - 1] - stations[0];
        let remaining = k;

        const maxHeap = new PriorityQueue(
            (a, b) => b[0] * a[1] - a[0] * b[1]
        );

        for (let i = 0; i < n - 1; i++) {
            const gap = stations[i + 1] - stations[i];
            const added = Math.floor((k * gap) / total);
            remaining -= added;
            maxHeap.enqueue([gap, added + 1]);
        }

        while (remaining > 0) {
            const [gap, parts] = maxHeap.dequeue();
            maxHeap.enqueue([gap, parts + 1]);
            remaining--;
        }

        const [gap, parts] = maxHeap.dequeue();
        return gap / parts;
    }
}
```

```csharp
public class Solution {
    public double MinmaxGasDist(int[] stations, int k) {
        int n = stations.Length;
        long total = stations[n - 1] - stations[0];
        int remaining = k;

        var maxHeap = new PriorityQueue<(int gap, int parts), double>();
        for (int i = 0; i < n - 1; i++) {
            int gap = stations[i + 1] - stations[i];
            int added = (int)((long)k * gap / total);
            remaining -= added;
            int parts = added + 1;
            maxHeap.Enqueue((gap, parts), -(double)gap / parts);
        }

        while (remaining > 0) {
            var (gap, parts) = maxHeap.Dequeue();
            parts++;
            maxHeap.Enqueue((gap, parts), -(double)gap / parts);
            remaining--;
        }

        var top = maxHeap.Peek();
        return (double)top.gap / top.parts;
    }
}
```

```go
type gasSegment struct {
    gap   int64
    parts int64
}

type gasMaxHeap []gasSegment

func (h gasMaxHeap) Len() int { return len(h) }
func (h gasMaxHeap) Less(i, j int) bool {
    return h[i].gap*h[j].parts > h[j].gap*h[i].parts
}
func (h gasMaxHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *gasMaxHeap) Push(x interface{}) { *h = append(*h, x.(gasSegment)) }
func (h *gasMaxHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func minmaxGasDist(stations []int, k int) float64 {
    n := len(stations)
    total := int64(stations[n-1] - stations[0])
    remaining := k

    pq := &gasMaxHeap{}
    for i := 0; i < n-1; i++ {
        gap := int64(stations[i+1] - stations[i])
        added := int((int64(k) * gap) / total)
        remaining -= added
        *pq = append(*pq, gasSegment{gap: gap, parts: int64(added + 1)})
    }
    heap.Init(pq)

    for remaining > 0 {
        top := heap.Pop(pq).(gasSegment)
        top.parts++
        heap.Push(pq, top)
        remaining--
    }

    best := (*pq)[0]
    return float64(best.gap) / float64(best.parts)
}
```

```kotlin
class Solution {
    fun minmaxGasDist(stations: IntArray, k: Int): Double {
        val n = stations.size
        val total = (stations[n - 1] - stations[0]).toLong()
        var remaining = k

        val maxHeap = PriorityQueue<LongArray> { a, b ->
            (b[0] * a[1]).compareTo(a[0] * b[1])
        }

        for (i in 0 until n - 1) {
            val gap = (stations[i + 1] - stations[i]).toLong()
            val added = (k.toLong() * gap) / total
            remaining -= added.toInt()
            maxHeap.offer(longArrayOf(gap, added + 1))
        }

        while (remaining > 0) {
            val top = maxHeap.poll()
            top[1]++
            maxHeap.offer(top)
            remaining--
        }

        val best = maxHeap.peek()
        return best[0].toDouble() / best[1].toDouble()
    }
}
```

```swift
class Solution {
    struct Segment: Comparable {
        let gap: Int
        let parts: Int

        static func < (lhs: Segment, rhs: Segment) -> Bool {
            return lhs.gap * rhs.parts < rhs.gap * lhs.parts
        }
    }

    func minmaxGasDist(_ stations: [Int], _ k: Int) -> Double {
        let n = stations.count
        let total = stations[n - 1] - stations[0]
        var remaining = k
        var heap = Heap<Segment>()

        for i in 0..<(n - 1) {
            let gap = stations[i + 1] - stations[i]
            let added = (k * gap) / total
            remaining -= added
            heap.insert(Segment(gap: gap, parts: added + 1))
        }

        while remaining > 0 {
            let top = heap.popMax()!
            heap.insert(Segment(gap: top.gap, parts: top.parts + 1))
            remaining -= 1
        }

        let best = heap.max!
        return Double(best.gap) / Double(best.parts)
    }
}
```

```rust
#[derive(Eq, PartialEq)]
struct GasSegment {
    gap: i64,
    parts: i64,
}

impl Ord for GasSegment {
    fn cmp(&self, other: &Self) -> Ordering {
        (self.gap * other.parts).cmp(&(other.gap * self.parts))
    }
}

impl PartialOrd for GasSegment {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

impl Solution {
    pub fn minmax_gas_dist(stations: Vec<i32>, k: i32) -> f64 {
        let n = stations.len();
        let total = (stations[n - 1] - stations[0]) as i64;
        let mut remaining = k;
        let mut max_heap = BinaryHeap::new();

        for i in 0..n - 1 {
            let gap = (stations[i + 1] - stations[i]) as i64;
            let added = (k as i64 * gap) / total;
            remaining -= added as i32;
            max_heap.push(GasSegment {
                gap,
                parts: added + 1,
            });
        }

        while remaining > 0 {
            let mut top = max_heap.pop().unwrap();
            top.parts += 1;
            max_heap.push(top);
            remaining -= 1;
        }

        let best = max_heap.peek().unwrap();
        best.gap as f64 / best.parts as f64
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} stations
     * @param {number} k
     * @return {number}
     */
    minmaxGasDist(stations: number[], k: number): number {
        const n = stations.length;
        const total = stations[n - 1] - stations[0];
        let remaining = k;

        const maxHeap = new PriorityQueue(
            (a: number[], b: number[]) => b[0] * a[1] - a[0] * b[1]
        );

        for (let i = 0; i < n - 1; i++) {
            const gap = stations[i + 1] - stations[i];
            const added = Math.floor((k * gap) / total);
            remaining -= added;
            maxHeap.enqueue([gap, added + 1]);
        }

        while (remaining > 0) {
            const [gap, parts] = maxHeap.dequeue()!;
            maxHeap.enqueue([gap, parts + 1]);
            remaining--;
        }

        const [gap, parts] = maxHeap.dequeue()!;
        return gap / parts;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `stations`.

---

## Common Pitfalls

### Integer Overflow When Computing Station Counts or Pre-Allocation

In binary search, when `mid` becomes small (near $10^{-6}$), `(stations[i + 1] - stations[i]) / mid` can reach $10^{14}$, which overflows a 32-bit signed integer if cast to `int` before checking against `k`. Similarly, `k * gap` in proportional pre-allocation can reach $10^{14}$. Always use 64-bit integers (`long`, `long long`, `int64`, `i64`) and break early once `used > k`.

### Updating Bounds with `mid + 1` or Using Too Loose a Tolerance

Because the optimal penalty is a continuous floating-point number rather than an integer, updating `lo = mid + 1` skips valid fractional answers; always set `lo = mid` and `hi = mid`. In addition, stopping binary search with a loose tolerance can cause rounding drift at the 5th or 6th decimal place, so use a tight threshold such as `1e-7` (about 50 iterations for gaps up to $10^8$).
