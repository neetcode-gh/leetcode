## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Intervals** - Treating each chart segment as a range of heights that a horizontal line can cross
- **Sweep Line Algorithm** - Counting how many ranges overlap at each height using `+1` / `-1` events
- **Sorting / Ordered Maps** - Processing event heights in increasing order
- **Handling Boundary Points** - Making sure a shared vertex between two segments is counted exactly once

---

## 1. Brute Force

### Intuition

A horizontal line at height `c` meets the chart once for every segment whose range of heights contains `c`, except that a vertex shared by two segments must not be counted twice. We can fix this by giving each segment a half-open range: it includes the height of its left point and excludes the height of its right point. The only exception is the last segment, which includes both of its ends because the final point has no segment after it.

To avoid fractions (the best line may sit at a height such as `1.5`), double every height. Then a segment from `a` to `b` covers the doubled heights between `2a` and `2b`, and pulling the right end one step toward the left end removes the shared vertex. Every doubled range is a pair of whole numbers, so "contains" is a plain comparison.

Take a height where the count is highest and lower it to the largest low end among the ranges covering it. Every one of those ranges still covers the new height, so the count does not drop, and the answer is reached at the low end of one of the ranges. For each range, count how many ranges contain that low end and keep the best count.

### Algorithm

1. For every segment `i` from `0` to `n - 2`, set `start = 2 * y[i]` and `end = 2 * y[i + 1]`.
2. If the segment is not the last one, move `end` one step toward `start` so the right vertex is excluded.
3. Store `lo[i] = min(start, end)` and `hi[i] = max(start, end)`.
4. For each `i`, count the segments `j` with `lo[j] <= lo[i] <= hi[j]`.
5. Return the largest count.

::tabs-start

```python
class Solution:
    def maxIntersectionCount(self, y: List[int]) -> int:
        n = len(y)
        lo = []
        hi = []
        for i in range(n - 1):
            start, end = 2 * y[i], 2 * y[i + 1]
            if i < n - 2:
                end += -1 if end > start else 1
            lo.append(min(start, end))
            hi.append(max(start, end))

        res = 0
        for level in lo:
            count = 0
            for j in range(n - 1):
                if lo[j] <= level <= hi[j]:
                    count += 1
            res = max(res, count)

        return res
```

```java
public class Solution {
    public int maxIntersectionCount(int[] y) {
        int n = y.length;
        long[] lo = new long[n - 1];
        long[] hi = new long[n - 1];
        for (int i = 0; i + 1 < n; i++) {
            long start = 2L * y[i];
            long end = 2L * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            lo[i] = Math.min(start, end);
            hi[i] = Math.max(start, end);
        }

        int res = 0;
        for (int i = 0; i < n - 1; i++) {
            int count = 0;
            for (int j = 0; j < n - 1; j++) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxIntersectionCount(vector<int>& y) {
        int n = y.size();
        vector<long long> lo(n - 1), hi(n - 1);
        for (int i = 0; i + 1 < n; i++) {
            long long start = 2LL * y[i];
            long long end = 2LL * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            lo[i] = min(start, end);
            hi[i] = max(start, end);
        }

        int res = 0;
        for (int i = 0; i < n - 1; i++) {
            int count = 0;
            for (int j = 0; j < n - 1; j++) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++;
                }
            }
            res = max(res, count);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} y
     * @return {number}
     */
    maxIntersectionCount(y) {
        const n = y.length;
        const lo = [];
        const hi = [];
        for (let i = 0; i + 1 < n; i++) {
            const start = 2 * y[i];
            let end = 2 * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            lo.push(Math.min(start, end));
            hi.push(Math.max(start, end));
        }

        let res = 0;
        for (let i = 0; i < n - 1; i++) {
            let count = 0;
            for (let j = 0; j < n - 1; j++) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxIntersectionCount(int[] y) {
        int n = y.Length;
        long[] lo = new long[n - 1];
        long[] hi = new long[n - 1];
        for (int i = 0; i + 1 < n; i++) {
            long start = 2L * y[i];
            long end = 2L * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            lo[i] = Math.Min(start, end);
            hi[i] = Math.Max(start, end);
        }

        int res = 0;
        for (int i = 0; i < n - 1; i++) {
            int count = 0;
            for (int j = 0; j < n - 1; j++) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++;
                }
            }
            res = Math.Max(res, count);
        }

        return res;
    }
}
```

```go
func maxIntersectionCount(y []int) int {
    n := len(y)
    lo := make([]int, n-1)
    hi := make([]int, n-1)
    for i := 0; i+1 < n; i++ {
        start, end := 2*y[i], 2*y[i+1]
        if i < n-2 {
            if end > start {
                end--
            } else {
                end++
            }
        }
        lo[i] = min(start, end)
        hi[i] = max(start, end)
    }

    res := 0
    for i := 0; i < n-1; i++ {
        count := 0
        for j := 0; j < n-1; j++ {
            if lo[j] <= lo[i] && lo[i] <= hi[j] {
                count++
            }
        }
        res = max(res, count)
    }

    return res
}
```

```kotlin
class Solution {
    fun maxIntersectionCount(y: IntArray): Int {
        val n = y.size
        val lo = LongArray(n - 1)
        val hi = LongArray(n - 1)
        for (i in 0 until n - 1) {
            val start = 2L * y[i]
            var end = 2L * y[i + 1]
            if (i < n - 2) {
                end += if (end > start) -1 else 1
            }
            lo[i] = minOf(start, end)
            hi[i] = maxOf(start, end)
        }

        var res = 0
        for (i in 0 until n - 1) {
            var count = 0
            for (j in 0 until n - 1) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++
                }
            }
            res = maxOf(res, count)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxIntersectionCount(_ y: [Int]) -> Int {
        let n = y.count
        var lo = [Int](repeating: 0, count: n - 1)
        var hi = [Int](repeating: 0, count: n - 1)
        for i in 0..<(n - 1) {
            let start = 2 * y[i]
            var end = 2 * y[i + 1]
            if i < n - 2 {
                end += end > start ? -1 : 1
            }
            lo[i] = min(start, end)
            hi[i] = max(start, end)
        }

        var res = 0
        for i in 0..<(n - 1) {
            var count = 0
            for j in 0..<(n - 1) {
                if lo[j] <= lo[i] && lo[i] <= hi[j] {
                    count += 1
                }
            }
            res = max(res, count)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_intersection_count(y: Vec<i32>) -> i32 {
        let n = y.len();
        let mut lo = vec![0i64; n - 1];
        let mut hi = vec![0i64; n - 1];
        for i in 0..n - 1 {
            let start = 2 * y[i] as i64;
            let mut end = 2 * y[i + 1] as i64;
            if i < n - 2 {
                end += if end > start { -1 } else { 1 };
            }
            lo[i] = start.min(end);
            hi[i] = start.max(end);
        }

        let mut res = 0;
        for i in 0..n - 1 {
            let mut count = 0;
            for j in 0..n - 1 {
                if lo[j] <= lo[i] && lo[i] <= hi[j] {
                    count += 1;
                }
            }
            res = res.max(count);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} y
     * @return {number}
     */
    maxIntersectionCount(y: number[]): number {
        const n = y.length;
        const lo: number[] = [];
        const hi: number[] = [];
        for (let i = 0; i + 1 < n; i++) {
            const start = 2 * y[i];
            let end = 2 * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            lo.push(Math.min(start, end));
            hi.push(Math.max(start, end));
        }

        let res = 0;
        for (let i = 0; i < n - 1; i++) {
            let count = 0;
            for (let j = 0; j < n - 1; j++) {
                if (lo[j] <= lo[i] && lo[i] <= hi[j]) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `y`.

---

## 2. Sweep Line (Ordered Difference Map)

### Intuition

The brute force rescans every range for each candidate height. Instead, record only where the count of covering ranges changes. A range `[lo, hi]` adds one to the count at height `lo` and removes one just after `hi`, at height `hi + 1`. Store these changes in a map from height to net change.

Walking through the heights in increasing order and keeping a running total gives the number of ranges covering each height, so the largest running total is the answer. Processing the changes at one height together is safe, because a height's net change is already combined into a single entry.

### Algorithm

1. Create an ordered map `diff` from doubled height to net change.
2. For each segment, build its doubled range exactly as before: `start = 2 * y[i]`, `end = 2 * y[i + 1]`, with `end` moved one step toward `start` unless this is the last segment.
3. Add `1` to `diff[min(start, end)]` and subtract `1` from `diff[max(start, end) + 1]`.
4. Visit the heights in increasing order, adding each net change to `count` and updating `best = max(best, count)`.
5. Return `best`.

::tabs-start

```python
class Solution:
    def maxIntersectionCount(self, y: List[int]) -> int:
        n = len(y)
        diff = defaultdict(int)
        for i in range(n - 1):
            start, end = 2 * y[i], 2 * y[i + 1]
            if i < n - 2:
                end += -1 if end > start else 1
            diff[min(start, end)] += 1
            diff[max(start, end) + 1] -= 1

        best = count = 0
        for level in sorted(diff):
            count += diff[level]
            best = max(best, count)

        return best
```

```java
public class Solution {
    public int maxIntersectionCount(int[] y) {
        int n = y.length;
        TreeMap<Long, Integer> diff = new TreeMap<>();
        for (int i = 0; i + 1 < n; i++) {
            long start = 2L * y[i];
            long end = 2L * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            diff.merge(Math.min(start, end), 1, Integer::sum);
            diff.merge(Math.max(start, end) + 1, -1, Integer::sum);
        }

        int best = 0, count = 0;
        for (int delta : diff.values()) {
            count += delta;
            best = Math.max(best, count);
        }

        return best;
    }
}
```

```cpp
class Solution {
public:
    int maxIntersectionCount(vector<int>& y) {
        int n = y.size();
        map<long long, int> diff;
        for (int i = 0; i + 1 < n; i++) {
            long long start = 2LL * y[i];
            long long end = 2LL * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            diff[min(start, end)]++;
            diff[max(start, end) + 1]--;
        }

        int best = 0, count = 0;
        for (auto& [level, delta] : diff) {
            count += delta;
            best = max(best, count);
        }

        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} y
     * @return {number}
     */
    maxIntersectionCount(y) {
        const n = y.length;
        const diff = new Map();
        const add = (level, delta) =>
            diff.set(level, (diff.get(level) || 0) + delta);
        for (let i = 0; i + 1 < n; i++) {
            const start = 2 * y[i];
            let end = 2 * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            add(Math.min(start, end), 1);
            add(Math.max(start, end) + 1, -1);
        }

        const levels = [...diff.keys()].sort((a, b) => a - b);
        let best = 0;
        let count = 0;
        for (const level of levels) {
            count += diff.get(level);
            best = Math.max(best, count);
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public int MaxIntersectionCount(int[] y) {
        int n = y.Length;
        var diff = new SortedDictionary<long, int>();
        void Add(long level, int delta) {
            diff.TryGetValue(level, out int current);
            diff[level] = current + delta;
        }
        for (int i = 0; i + 1 < n; i++) {
            long start = 2L * y[i];
            long end = 2L * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            Add(Math.Min(start, end), 1);
            Add(Math.Max(start, end) + 1, -1);
        }

        int best = 0, count = 0;
        foreach (int delta in diff.Values) {
            count += delta;
            best = Math.Max(best, count);
        }

        return best;
    }
}
```

```go
func maxIntersectionCount(y []int) int {
    n := len(y)
    diff := map[int]int{}
    for i := 0; i+1 < n; i++ {
        start, end := 2*y[i], 2*y[i+1]
        if i < n-2 {
            if end > start {
                end--
            } else {
                end++
            }
        }
        diff[min(start, end)]++
        diff[max(start, end)+1]--
    }

    levels := make([]int, 0, len(diff))
    for level := range diff {
        levels = append(levels, level)
    }
    sort.Ints(levels)

    best, count := 0, 0
    for _, level := range levels {
        count += diff[level]
        best = max(best, count)
    }

    return best
}
```

```kotlin
class Solution {
    fun maxIntersectionCount(y: IntArray): Int {
        val n = y.size
        val diff = TreeMap<Long, Int>()
        for (i in 0 until n - 1) {
            val start = 2L * y[i]
            var end = 2L * y[i + 1]
            if (i < n - 2) {
                end += if (end > start) -1 else 1
            }
            diff.merge(minOf(start, end), 1, Int::plus)
            diff.merge(maxOf(start, end) + 1, -1, Int::plus)
        }

        var best = 0
        var count = 0
        for (delta in diff.values) {
            count += delta
            best = maxOf(best, count)
        }

        return best
    }
}
```

```swift
class Solution {
    func maxIntersectionCount(_ y: [Int]) -> Int {
        let n = y.count
        var diff: [Int: Int] = [:]
        for i in 0..<(n - 1) {
            let start = 2 * y[i]
            var end = 2 * y[i + 1]
            if i < n - 2 {
                end += end > start ? -1 : 1
            }
            diff[min(start, end), default: 0] += 1
            diff[max(start, end) + 1, default: 0] -= 1
        }

        var best = 0
        var count = 0
        for level in diff.keys.sorted() {
            count += diff[level]!
            best = max(best, count)
        }

        return best
    }
}
```

```rust
use std::collections::BTreeMap;

impl Solution {
    pub fn max_intersection_count(y: Vec<i32>) -> i32 {
        let n = y.len();
        let mut diff: BTreeMap<i64, i32> = BTreeMap::new();
        for i in 0..n - 1 {
            let start = 2 * y[i] as i64;
            let mut end = 2 * y[i + 1] as i64;
            if i < n - 2 {
                end += if end > start { -1 } else { 1 };
            }
            *diff.entry(start.min(end)).or_insert(0) += 1;
            *diff.entry(start.max(end) + 1).or_insert(0) -= 1;
        }

        let mut best = 0;
        let mut count = 0;
        for &delta in diff.values() {
            count += delta;
            best = best.max(count);
        }

        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} y
     * @return {number}
     */
    maxIntersectionCount(y: number[]): number {
        const n = y.length;
        const diff = new Map<number, number>();
        const add = (level: number, delta: number) =>
            diff.set(level, (diff.get(level) ?? 0) + delta);
        for (let i = 0; i + 1 < n; i++) {
            const start = 2 * y[i];
            let end = 2 * y[i + 1];
            if (i < n - 2) {
                end += end > start ? -1 : 1;
            }
            add(Math.min(start, end), 1);
            add(Math.max(start, end) + 1, -1);
        }

        const levels = [...diff.keys()].sort((a, b) => a - b);
        let best = 0;
        let count = 0;
        for (const level of levels) {
            count += diff.get(level)!;
            best = Math.max(best, count);
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `y`.

---

## Common Pitfalls

### Counting a Shared Vertex Twice

A chart point between two segments belongs to both of them. If both ranges include the height of that point, a line through it is counted twice. Excluding the right end of every segment except the last keeps each vertex counted once, and the last segment keeps both ends so the final point is not lost.

### Ignoring Lines Between Integer Heights

The best line is often not at an integer height. In Example 1, `y = [1,2,1,2,1,3,2]`, the line at height `1.5` meets the chart five times, while the lines at heights `1` and `2` meet it only three and four times. Doubling the heights lets the sweep treat in-between heights and exact heights uniformly with whole numbers.

### Applying a Start Before an End at the Same Height

If you keep the changes in a list of events instead of a map, a range that ends just below some height and a range that starts at that height produce a `-1` and a `+1` at the same position. Applying the `+1` first briefly counts both ranges, so the maximum can come out one too high. Combine all changes at a height before updating the maximum, as the map does, or sort `-1` events before `+1` events at equal heights.
