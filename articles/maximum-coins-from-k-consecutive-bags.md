## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering the non-overlapping segments by their left endpoint so they can be processed left to right
- **Prefix Sums** - Turning range totals into a difference of two cumulative values
- **Binary Search** - Locating the segment that contains a given coordinate in a sorted list
- **Sliding Window / Two Pointers** - Expanding and shrinking a window while maintaining a running total

---

## 1. Prefix Sums + Binary Search

### Intuition

Coordinates go up to $10^9$, so we cannot look at every possible window start. But the total inside a window of fixed length $k$ only changes shape when an edge of the window crosses an edge of a segment. Between two such crossings, sliding the window by one position adds one cell on the right and drops one on the left, so the total changes by the same amount at every step: it moves steadily up, down or not at all. A best window can therefore be slid in the non-decreasing direction until an edge meets a segment edge, which means some best window either **starts exactly at the left end of a segment** or **ends exactly at the right end of a segment**. Those two kinds of windows are the only candidates.

To score a candidate quickly, sort the segments by left end and store `prefix[i]`, the coins held by the first `i` segments. Then define `upto(x)` as the number of coins at coordinates `<= x`: binary search for the last segment whose left end is `<= x`, take the prefix before it, and add the covered part of that segment, `min(x, r) - l + 1` bags times `c`. The coins in the window `[a, b]` are `upto(b) - upto(a - 1)`.

### Algorithm

1. Sort `coins` by left endpoint and build `prefix` where `prefix[i + 1] = prefix[i] + (r - l + 1) * c` for the `i`-th segment.
2. Define `upto(x)`:
    - Binary search for `idx`, the number of segments with left end `<= x`.
    - If `idx == 0`, return `0`.
    - Otherwise let `(l, r, c)` be segment `idx - 1` and return `prefix[idx - 1] + (min(x, r) - l + 1) * c`.
3. Set `res = 0`. For every segment `(l, r, c)`:
    - Window starting at `l`: `res = max(res, upto(l + k - 1) - upto(l - 1))`.
    - Window ending at `r`: `res = max(res, upto(r) - upto(r - k))`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumCoins(self, coins: List[List[int]], k: int) -> int:
        segs = sorted(coins)
        n = len(segs)
        prefix = [0] * (n + 1)
        for i, (l, r, c) in enumerate(segs):
            prefix[i + 1] = prefix[i] + (r - l + 1) * c

        def upto(x):
            lo, hi = 0, n
            while lo < hi:
                mid = (lo + hi) // 2
                if segs[mid][0] <= x:
                    lo = mid + 1
                else:
                    hi = mid
            if lo == 0:
                return 0
            l, r, c = segs[lo - 1]
            return prefix[lo - 1] + (min(x, r) - l + 1) * c

        res = 0
        for l, r, c in segs:
            res = max(res, upto(l + k - 1) - upto(l - 1))
            res = max(res, upto(r) - upto(r - k))
        return res
```

```java
public class Solution {
    private int[][] segs;
    private long[] prefix;

    public long maximumCoins(int[][] coins, int k) {
        segs = coins.clone();
        Arrays.sort(segs, (a, b) -> Integer.compare(a[0], b[0]));
        int n = segs.length;
        prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + (long) (segs[i][1] - segs[i][0] + 1) * segs[i][2];
        }

        long res = 0;
        for (int[] s : segs) {
            long l = s[0], r = s[1];
            res = Math.max(res, upto(l + k - 1) - upto(l - 1));
            res = Math.max(res, upto(r) - upto(r - k));
        }
        return res;
    }

    private long upto(long x) {
        int lo = 0, hi = segs.length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (segs[mid][0] <= x) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        if (lo == 0) {
            return 0;
        }
        int[] s = segs[lo - 1];
        return prefix[lo - 1] + (Math.min(x, s[1]) - s[0] + 1) * s[2];
    }
}
```

```cpp
class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        vector<vector<int>> segs = coins;
        sort(segs.begin(), segs.end());
        int n = segs.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + (long long)(segs[i][1] - segs[i][0] + 1) * segs[i][2];
        }

        auto upto = [&](long long x) -> long long {
            int lo = 0, hi = n;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (segs[mid][0] <= x) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            if (lo == 0) {
                return 0;
            }
            const vector<int>& s = segs[lo - 1];
            return prefix[lo - 1] + (min(x, (long long)s[1]) - s[0] + 1) * s[2];
        };

        long long res = 0;
        for (auto& s : segs) {
            long long l = s[0], r = s[1];
            res = max(res, upto(l + k - 1) - upto(l - 1));
            res = max(res, upto(r) - upto(r - k));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} coins
     * @param {number} k
     * @return {number}
     */
    maximumCoins(coins, k) {
        const segs = [...coins].sort((a, b) => a[0] - b[0]);
        const n = segs.length;
        const prefix = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + (segs[i][1] - segs[i][0] + 1) * segs[i][2];
        }

        const upto = (x) => {
            let lo = 0, hi = n;
            while (lo < hi) {
                const mid = Math.floor((lo + hi) / 2);
                if (segs[mid][0] <= x) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            if (lo === 0) {
                return 0;
            }
            const [l, r, c] = segs[lo - 1];
            return prefix[lo - 1] + (Math.min(x, r) - l + 1) * c;
        };

        let res = 0;
        for (const [l, r] of segs) {
            res = Math.max(res, upto(l + k - 1) - upto(l - 1));
            res = Math.max(res, upto(r) - upto(r - k));
        }
        return res;
    }
}
```

```csharp
public class Solution {
    private int[][] segs;
    private long[] prefix;

    public long MaximumCoins(int[][] coins, int k) {
        segs = (int[][])coins.Clone();
        Array.Sort(segs, (a, b) => a[0].CompareTo(b[0]));
        int n = segs.Length;
        prefix = new long[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + (long)(segs[i][1] - segs[i][0] + 1) * segs[i][2];
        }

        long res = 0;
        foreach (int[] s in segs) {
            long l = s[0], r = s[1];
            res = Math.Max(res, Upto(l + k - 1) - Upto(l - 1));
            res = Math.Max(res, Upto(r) - Upto(r - k));
        }
        return res;
    }

    private long Upto(long x) {
        int lo = 0, hi = segs.Length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (segs[mid][0] <= x) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        if (lo == 0) {
            return 0;
        }
        int[] s = segs[lo - 1];
        return prefix[lo - 1] + (Math.Min(x, s[1]) - s[0] + 1) * s[2];
    }
}
```

```go
func maximumCoins(coins [][]int, k int) int64 {
    segs := make([][]int, len(coins))
    copy(segs, coins)
    sort.Slice(segs, func(i, j int) bool {
        return segs[i][0] < segs[j][0]
    })
    n := len(segs)
    prefix := make([]int, n+1)
    for i, s := range segs {
        prefix[i+1] = prefix[i] + (s[1]-s[0]+1)*s[2]
    }

    upto := func(x int) int {
        lo, hi := 0, n
        for lo < hi {
            mid := (lo + hi) / 2
            if segs[mid][0] <= x {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        if lo == 0 {
            return 0
        }
        s := segs[lo-1]
        end := s[1]
        if x < end {
            end = x
        }
        return prefix[lo-1] + (end-s[0]+1)*s[2]
    }

    res := 0
    for _, s := range segs {
        l, r := s[0], s[1]
        res = max(res, upto(l+k-1)-upto(l-1))
        res = max(res, upto(r)-upto(r-k))
    }
    return int64(res)
}
```

```kotlin
class Solution {
    fun maximumCoins(coins: Array<IntArray>, k: Int): Long {
        val segs = coins.sortedBy { it[0] }
        val n = segs.size
        val prefix = LongArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + (segs[i][1] - segs[i][0] + 1).toLong() * segs[i][2]
        }

        fun upto(x: Long): Long {
            var lo = 0
            var hi = n
            while (lo < hi) {
                val mid = (lo + hi) / 2
                if (segs[mid][0] <= x) {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            if (lo == 0) return 0
            val s = segs[lo - 1]
            return prefix[lo - 1] + (minOf(x, s[1].toLong()) - s[0] + 1) * s[2]
        }

        var res = 0L
        for (s in segs) {
            val l = s[0].toLong()
            val r = s[1].toLong()
            res = maxOf(res, upto(l + k - 1) - upto(l - 1))
            res = maxOf(res, upto(r) - upto(r - k))
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumCoins(_ coins: [[Int]], _ k: Int) -> Int {
        let segs = coins.sorted { $0[0] < $1[0] }
        let n = segs.count
        var prefix = [Int](repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + (segs[i][1] - segs[i][0] + 1) * segs[i][2]
        }

        func upto(_ x: Int) -> Int {
            var lo = 0
            var hi = n
            while lo < hi {
                let mid = (lo + hi) / 2
                if segs[mid][0] <= x {
                    lo = mid + 1
                } else {
                    hi = mid
                }
            }
            if lo == 0 {
                return 0
            }
            let s = segs[lo - 1]
            return prefix[lo - 1] + (min(x, s[1]) - s[0] + 1) * s[2]
        }

        var res = 0
        for s in segs {
            let l = s[0]
            let r = s[1]
            res = max(res, upto(l + k - 1) - upto(l - 1))
            res = max(res, upto(r) - upto(r - k))
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_coins(coins: Vec<Vec<i32>>, k: i32) -> i64 {
        let mut segs = coins;
        segs.sort();
        let n = segs.len();
        let mut prefix = vec![0i64; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + (segs[i][1] - segs[i][0] + 1) as i64 * segs[i][2] as i64;
        }

        let upto = |x: i64| -> i64 {
            let (mut lo, mut hi) = (0, n);
            while lo < hi {
                let mid = (lo + hi) / 2;
                if segs[mid][0] as i64 <= x {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            if lo == 0 {
                return 0;
            }
            let s = &segs[lo - 1];
            prefix[lo - 1] + (x.min(s[1] as i64) - s[0] as i64 + 1) * s[2] as i64
        };

        let k = k as i64;
        let mut res = 0i64;
        for s in &segs {
            let (l, r) = (s[0] as i64, s[1] as i64);
            res = res.max(upto(l + k - 1) - upto(l - 1));
            res = res.max(upto(r) - upto(r - k));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} coins
     * @param {number} k
     * @return {number}
     */
    maximumCoins(coins: number[][], k: number): number {
        const segs = [...coins].sort((a, b) => a[0] - b[0]);
        const n = segs.length;
        const prefix: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + (segs[i][1] - segs[i][0] + 1) * segs[i][2];
        }

        const upto = (x: number): number => {
            let lo = 0, hi = n;
            while (lo < hi) {
                const mid = Math.floor((lo + hi) / 2);
                if (segs[mid][0] <= x) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            if (lo === 0) {
                return 0;
            }
            const [l, r, c] = segs[lo - 1];
            return prefix[lo - 1] + (Math.min(x, r) - l + 1) * c;
        };

        let res = 0;
        for (const [l, r] of segs) {
            res = Math.max(res, upto(l + k - 1) - upto(l - 1));
            res = Math.max(res, upto(r) - upto(r - k));
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `coins`.

---

## 2. Sliding Window (Two Pointers, Both Directions)

### Intuition

The binary searches in the previous approach can be replaced by a pointer that only moves forward. Sort the segments and consider windows that **start at the left end of segment `i`**, covering `[l_i, l_i + k - 1]`. As `i` increases the window start moves right, so the right end `end` also only moves right.

Keep `j` as the first segment that is not fully inside the window and `window` as the coins of the fully contained segments `i..j-1`. If segment `j` starts inside the window, only a prefix of it fits, contributing `(end - l_j + 1) * c_j` extra coins. When moving from `i` to `i + 1`, subtract segment `i` from `window`.

That handles windows starting at a left end. Windows that end at a right end are the mirror image: reflect every segment `[l, r]` to `[-r, -l]` and run the same routine. The answer is the larger of the two passes.

### Algorithm

1. Define `slide(segments)` that sorts the segments by left end and keeps `j = 0`, `window = 0`, `res = 0`.
2. For each `i` in order, let `end = l_i + k - 1`:
    - While `j < n` and segment `j` ends at or before `end`, add its full coins to `window` and advance `j`.
    - If `j < n` and segment `j` starts at or before `end`, set `partial = (end - l_j + 1) * c_j`, otherwise `partial = 0`.
    - Update `res = max(res, window + partial)`.
    - If `j > i`, subtract segment `i` from `window`; otherwise set `j = i + 1` (the window held nothing complete).
3. Run `slide` on the original segments and on the mirrored segments `[-r, -l, c]`.
4. Return the larger of the two results.

::tabs-start

```python
class Solution:
    def maximumCoins(self, coins: List[List[int]], k: int) -> int:
        def slide(segments):
            segments.sort()
            n = len(segments)
            res = window = 0
            j = 0
            for i in range(n):
                end = segments[i][0] + k - 1
                while j < n and segments[j][1] <= end:
                    l, r, c = segments[j]
                    window += (r - l + 1) * c
                    j += 1
                partial = 0
                if j < n and segments[j][0] <= end:
                    partial = (end - segments[j][0] + 1) * segments[j][2]
                res = max(res, window + partial)
                if j > i:
                    l, r, c = segments[i]
                    window -= (r - l + 1) * c
                else:
                    j = i + 1
            return res

        forward = [[l, r, c] for l, r, c in coins]
        backward = [[-r, -l, c] for l, r, c in coins]
        return max(slide(forward), slide(backward))
```

```java
public class Solution {
    public long maximumCoins(int[][] coins, int k) {
        int n = coins.length;
        int[][] forward = new int[n][];
        int[][] backward = new int[n][];
        for (int i = 0; i < n; i++) {
            forward[i] = new int[]{coins[i][0], coins[i][1], coins[i][2]};
            backward[i] = new int[]{-coins[i][1], -coins[i][0], coins[i][2]};
        }
        return Math.max(slide(forward, k), slide(backward, k));
    }

    private long slide(int[][] segments, int k) {
        Arrays.sort(segments, (a, b) -> Integer.compare(a[0], b[0]));
        int n = segments.length;
        long res = 0, window = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            long end = (long) segments[i][0] + k - 1;
            while (j < n && segments[j][1] <= end) {
                window += (long) (segments[j][1] - segments[j][0] + 1) * segments[j][2];
                j++;
            }
            long partial = 0;
            if (j < n && segments[j][0] <= end) {
                partial = (end - segments[j][0] + 1) * segments[j][2];
            }
            res = Math.max(res, window + partial);
            if (j > i) {
                window -= (long) (segments[i][1] - segments[i][0] + 1) * segments[i][2];
            } else {
                j = i + 1;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        vector<vector<int>> forward = coins;
        vector<vector<int>> backward;
        for (auto& s : coins) {
            backward.push_back({-s[1], -s[0], s[2]});
        }
        return max(slide(forward, k), slide(backward, k));
    }

private:
    long long slide(vector<vector<int>>& segments, int k) {
        sort(segments.begin(), segments.end());
        int n = segments.size();
        long long res = 0, window = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            long long end = (long long)segments[i][0] + k - 1;
            while (j < n && segments[j][1] <= end) {
                window += (long long)(segments[j][1] - segments[j][0] + 1) * segments[j][2];
                j++;
            }
            long long partial = 0;
            if (j < n && segments[j][0] <= end) {
                partial = (end - segments[j][0] + 1) * segments[j][2];
            }
            res = max(res, window + partial);
            if (j > i) {
                window -= (long long)(segments[i][1] - segments[i][0] + 1) * segments[i][2];
            } else {
                j = i + 1;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} coins
     * @param {number} k
     * @return {number}
     */
    maximumCoins(coins, k) {
        const slide = (segments) => {
            segments.sort((a, b) => a[0] - b[0]);
            const n = segments.length;
            let res = 0, window = 0, j = 0;
            for (let i = 0; i < n; i++) {
                const end = segments[i][0] + k - 1;
                while (j < n && segments[j][1] <= end) {
                    const [l, r, c] = segments[j];
                    window += (r - l + 1) * c;
                    j++;
                }
                let partial = 0;
                if (j < n && segments[j][0] <= end) {
                    partial = (end - segments[j][0] + 1) * segments[j][2];
                }
                res = Math.max(res, window + partial);
                if (j > i) {
                    const [l, r, c] = segments[i];
                    window -= (r - l + 1) * c;
                } else {
                    j = i + 1;
                }
            }
            return res;
        };

        const forward = coins.map(([l, r, c]) => [l, r, c]);
        const backward = coins.map(([l, r, c]) => [-r, -l, c]);
        return Math.max(slide(forward), slide(backward));
    }
}
```

```csharp
public class Solution {
    public long MaximumCoins(int[][] coins, int k) {
        int n = coins.Length;
        int[][] forward = new int[n][];
        int[][] backward = new int[n][];
        for (int i = 0; i < n; i++) {
            forward[i] = new int[] { coins[i][0], coins[i][1], coins[i][2] };
            backward[i] = new int[] { -coins[i][1], -coins[i][0], coins[i][2] };
        }
        return Math.Max(Slide(forward, k), Slide(backward, k));
    }

    private long Slide(int[][] segments, int k) {
        Array.Sort(segments, (a, b) => a[0].CompareTo(b[0]));
        int n = segments.Length;
        long res = 0, window = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            long end = (long)segments[i][0] + k - 1;
            while (j < n && segments[j][1] <= end) {
                window += (long)(segments[j][1] - segments[j][0] + 1) * segments[j][2];
                j++;
            }
            long partial = 0;
            if (j < n && segments[j][0] <= end) {
                partial = (end - segments[j][0] + 1) * segments[j][2];
            }
            res = Math.Max(res, window + partial);
            if (j > i) {
                window -= (long)(segments[i][1] - segments[i][0] + 1) * segments[i][2];
            } else {
                j = i + 1;
            }
        }
        return res;
    }
}
```

```go
func maximumCoins(coins [][]int, k int) int64 {
    slide := func(segments [][]int) int {
        sort.Slice(segments, func(a, b int) bool {
            return segments[a][0] < segments[b][0]
        })
        n := len(segments)
        res, window, j := 0, 0, 0
        for i := 0; i < n; i++ {
            end := segments[i][0] + k - 1
            for j < n && segments[j][1] <= end {
                window += (segments[j][1] - segments[j][0] + 1) * segments[j][2]
                j++
            }
            partial := 0
            if j < n && segments[j][0] <= end {
                partial = (end - segments[j][0] + 1) * segments[j][2]
            }
            res = max(res, window+partial)
            if j > i {
                window -= (segments[i][1] - segments[i][0] + 1) * segments[i][2]
            } else {
                j = i + 1
            }
        }
        return res
    }

    forward := make([][]int, len(coins))
    backward := make([][]int, len(coins))
    for i, s := range coins {
        forward[i] = []int{s[0], s[1], s[2]}
        backward[i] = []int{-s[1], -s[0], s[2]}
    }
    return int64(max(slide(forward), slide(backward)))
}
```

```kotlin
class Solution {
    fun maximumCoins(coins: Array<IntArray>, k: Int): Long {
        val forward = coins.map { intArrayOf(it[0], it[1], it[2]) }
        val backward = coins.map { intArrayOf(-it[1], -it[0], it[2]) }
        return maxOf(slide(forward, k), slide(backward, k))
    }

    private fun slide(input: List<IntArray>, k: Int): Long {
        val segments = input.sortedBy { it[0] }
        val n = segments.size
        var res = 0L
        var window = 0L
        var j = 0
        for (i in 0 until n) {
            val end = segments[i][0].toLong() + k - 1
            while (j < n && segments[j][1] <= end) {
                window += (segments[j][1] - segments[j][0] + 1).toLong() * segments[j][2]
                j++
            }
            var partial = 0L
            if (j < n && segments[j][0] <= end) {
                partial = (end - segments[j][0] + 1) * segments[j][2]
            }
            res = maxOf(res, window + partial)
            if (j > i) {
                window -= (segments[i][1] - segments[i][0] + 1).toLong() * segments[i][2]
            } else {
                j = i + 1
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumCoins(_ coins: [[Int]], _ k: Int) -> Int {
        func slide(_ input: [[Int]]) -> Int {
            let segments = input.sorted { $0[0] < $1[0] }
            let n = segments.count
            var res = 0
            var window = 0
            var j = 0
            for i in 0..<n {
                let end = segments[i][0] + k - 1
                while j < n && segments[j][1] <= end {
                    window += (segments[j][1] - segments[j][0] + 1) * segments[j][2]
                    j += 1
                }
                var partial = 0
                if j < n && segments[j][0] <= end {
                    partial = (end - segments[j][0] + 1) * segments[j][2]
                }
                res = max(res, window + partial)
                if j > i {
                    window -= (segments[i][1] - segments[i][0] + 1) * segments[i][2]
                } else {
                    j = i + 1
                }
            }
            return res
        }

        let forward = coins
        let backward = coins.map { [-$0[1], -$0[0], $0[2]] }
        return max(slide(forward), slide(backward))
    }
}
```

```rust
impl Solution {
    pub fn maximum_coins(coins: Vec<Vec<i32>>, k: i32) -> i64 {
        let forward: Vec<[i64; 3]> = coins
            .iter()
            .map(|s| [s[0] as i64, s[1] as i64, s[2] as i64])
            .collect();
        let backward: Vec<[i64; 3]> = coins
            .iter()
            .map(|s| [-(s[1] as i64), -(s[0] as i64), s[2] as i64])
            .collect();
        Self::slide(forward, k as i64).max(Self::slide(backward, k as i64))
    }

    fn slide(mut segments: Vec<[i64; 3]>, k: i64) -> i64 {
        segments.sort();
        let n = segments.len();
        let (mut res, mut window) = (0i64, 0i64);
        let mut j = 0;
        for i in 0..n {
            let end = segments[i][0] + k - 1;
            while j < n && segments[j][1] <= end {
                window += (segments[j][1] - segments[j][0] + 1) * segments[j][2];
                j += 1;
            }
            let mut partial = 0;
            if j < n && segments[j][0] <= end {
                partial = (end - segments[j][0] + 1) * segments[j][2];
            }
            res = res.max(window + partial);
            if j > i {
                window -= (segments[i][1] - segments[i][0] + 1) * segments[i][2];
            } else {
                j = i + 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} coins
     * @param {number} k
     * @return {number}
     */
    maximumCoins(coins: number[][], k: number): number {
        const slide = (segments: number[][]): number => {
            segments.sort((a, b) => a[0] - b[0]);
            const n = segments.length;
            let res = 0, window = 0, j = 0;
            for (let i = 0; i < n; i++) {
                const end = segments[i][0] + k - 1;
                while (j < n && segments[j][1] <= end) {
                    const [l, r, c] = segments[j];
                    window += (r - l + 1) * c;
                    j++;
                }
                let partial = 0;
                if (j < n && segments[j][0] <= end) {
                    partial = (end - segments[j][0] + 1) * segments[j][2];
                }
                res = Math.max(res, window + partial);
                if (j > i) {
                    const [l, r, c] = segments[i];
                    window -= (r - l + 1) * c;
                } else {
                    j = i + 1;
                }
            }
            return res;
        };

        const forward = coins.map(([l, r, c]) => [l, r, c]);
        const backward = coins.map(([l, r, c]) => [-r, -l, c]);
        return Math.max(slide(forward), slide(backward));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `coins`.

---

## Common Pitfalls

### Overflowing 32-Bit Integers

A single segment can hold up to $10^9 \cdot 1000 = 10^{12}$ coins, and the total over many segments is larger still. Prefix sums, window totals and the multiplication `(r - l + 1) * c` must all use 64-bit integers. The coordinates themselves, such as `l + k - 1`, stay below $2 \cdot 10^9$ and fit in a 32-bit integer.

### Counting a Partially Covered Segment Fully

A window edge usually lands in the middle of a segment. Only the bags inside the window count, so the contribution is `(min(x, r) - l + 1) * c` rather than the whole segment total. Forgetting this clamp overcounts, and forgetting the segment altogether undercounts.

### Only Trying Windows That Start at a Segment

Checking just the windows that begin at some `l_i` misses cases where the best window ends exactly at a right edge, such as a short, rich segment preceded by other coins and followed by an empty gap. For `coins = [[1,10,1],[11,11,100]]` and `k = 5`, the best window is `[7, 11]` with `104` coins, but the windows that start at a segment give at most `100`. You need both kinds of candidates, either explicitly or by running the scan on the mirrored coordinates.
