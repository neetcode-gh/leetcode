## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Manhattan Distance** - Measuring grid spread distance as $|x - x_i| + |y - y_i|$
- **Binary Search on the Answer** - Searching for the smallest feasible day $t$ using a monotonic feasibility predicate
- **45-Degree Coordinate Rotation & Sweep Line** - Converting Manhattan diamonds into Chebyshev squares via $(u, v) = (x + y, x - y)$ and counting overlapping intervals with events

---

## 1. Bounding Box Enumeration + Sorting

### Intuition

After $t$ days, a virus starting at $(x_i, y_i)$ infects every integer cell $(x, y)$ whose Manhattan distance $|x - x_i| + |y - y_i|$ is at most $t$. Therefore, a cell $(x, y)$ contains at least $k$ variants on day $t$ if and only if its $k$-th smallest Manhattan distance to the origins is at most $t$.

Notice that an optimal meeting cell $(x, y)$ must lie inside the bounding box $[\min x, \max x] \times [\min y, \max y]$ of the input points—moving any coordinate outside that range strictly increases its distance to every virus origin. Because $1 \le x_i, y_i \le 100$ and $n \le 50$, the bounding box contains at most $10{,}000$ cells, so we can evaluate every cell directly and track the minimum $k$-th smallest distance.

### Algorithm

1. Find the bounding box `[minX, maxX]` and `[minY, maxY]` across all `points`.
2. Initialize `answer = (maxX - minX) + (maxY - minY)`.
3. For every integer cell `(x, y)` with `minX <= x <= maxX` and `minY <= y <= maxY`:
   - Compute `distances[i] = |x - points[i][0]| + |y - points[i][1]|` for all origins.
   - Sort `distances` (or partially select the `(k - 1)`-th element).
   - Update `answer = min(answer, distances[k - 1])`.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def minDayskVariants(self, points: List[List[int]], k: int) -> int:
        min_x = min(p[0] for p in points)
        max_x = max(p[0] for p in points)
        min_y = min(p[1] for p in points)
        max_y = max(p[1] for p in points)

        answer = (max_x - min_x) + (max_y - min_y)
        for x in range(min_x, max_x + 1):
            for y in range(min_y, max_y + 1):
                distances = sorted(abs(x - px) + abs(y - py) for px, py in points)
                if distances[k - 1] < answer:
                    answer = distances[k - 1]
        return answer
```

```java
public class Solution {
    public int minDayskVariants(int[][] points, int k) {
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        for (int[] p : points) {
            minX = Math.min(minX, p[0]);
            maxX = Math.max(maxX, p[0]);
            minY = Math.min(minY, p[1]);
            maxY = Math.max(maxY, p[1]);
        }

        int n = points.length;
        int answer = (maxX - minX) + (maxY - minY);
        int[] distances = new int[n];
        for (int x = minX; x <= maxX; x++) {
            for (int y = minY; y <= maxY; y++) {
                for (int i = 0; i < n; i++) {
                    distances[i] = Math.abs(x - points[i][0]) + Math.abs(y - points[i][1]);
                }
                Arrays.sort(distances);
                answer = Math.min(answer, distances[k - 1]);
            }
        }
        return answer;
    }
}
```

```cpp
class Solution {
public:
    int minDayskVariants(vector<vector<int>>& points, int k) {
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        for (const auto& p : points) {
            minX = min(minX, p[0]);
            maxX = max(maxX, p[0]);
            minY = min(minY, p[1]);
            maxY = max(maxY, p[1]);
        }

        int n = points.size();
        int answer = (maxX - minX) + (maxY - minY);
        vector<int> distances(n);
        for (int x = minX; x <= maxX; x++) {
            for (int y = minY; y <= maxY; y++) {
                for (int i = 0; i < n; i++) {
                    distances[i] = abs(x - points[i][0]) + abs(y - points[i][1]);
                }
                nth_element(distances.begin(), distances.begin() + k - 1, distances.end());
                answer = min(answer, distances[k - 1]);
            }
        }
        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @param {number} k
     * @return {number}
     */
    minDayskVariants(points, k) {
        let minX = points[0][0], maxX = points[0][0];
        let minY = points[0][1], maxY = points[0][1];
        for (const [px, py] of points) {
            minX = Math.min(minX, px);
            maxX = Math.max(maxX, px);
            minY = Math.min(minY, py);
            maxY = Math.max(maxY, py);
        }

        let answer = (maxX - minX) + (maxY - minY);
        for (let x = minX; x <= maxX; x++) {
            for (let y = minY; y <= maxY; y++) {
                const distances = points
                    .map(([px, py]) => Math.abs(x - px) + Math.abs(y - py))
                    .sort((a, b) => a - b);
                answer = Math.min(answer, distances[k - 1]);
            }
        }
        return answer;
    }
}
```

```csharp
public class Solution {
    public int MinDayskVariants(int[][] points, int k) {
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        foreach (var p in points) {
            minX = Math.Min(minX, p[0]);
            maxX = Math.Max(maxX, p[0]);
            minY = Math.Min(minY, p[1]);
            maxY = Math.Max(maxY, p[1]);
        }

        int n = points.Length;
        int answer = (maxX - minX) + (maxY - minY);
        int[] distances = new int[n];
        for (int x = minX; x <= maxX; x++) {
            for (int y = minY; y <= maxY; y++) {
                for (int i = 0; i < n; i++) {
                    distances[i] = Math.Abs(x - points[i][0]) + Math.Abs(y - points[i][1]);
                }
                Array.Sort(distances);
                answer = Math.Min(answer, distances[k - 1]);
            }
        }
        return answer;
    }
}
```

```go
func minDayskVariants(points [][]int, k int) int {
    minX, maxX := points[0][0], points[0][0]
    minY, maxY := points[0][1], points[0][1]
    for _, p := range points {
        if p[0] < minX {
            minX = p[0]
        }
        if p[0] > maxX {
            maxX = p[0]
        }
        if p[1] < minY {
            minY = p[1]
        }
        if p[1] > maxY {
            maxY = p[1]
        }
    }

    answer := (maxX - minX) + (maxY - minY)
    distances := make([]int, len(points))
    for x := minX; x <= maxX; x++ {
        for y := minY; y <= maxY; y++ {
            for i, p := range points {
                dx := x - p[0]
                if dx < 0 {
                    dx = -dx
                }
                dy := y - p[1]
                if dy < 0 {
                    dy = -dy
                }
                distances[i] = dx + dy
            }
            sort.Ints(distances)
            if distances[k-1] < answer {
                answer = distances[k-1]
            }
        }
    }
    return answer
}
```

```kotlin
class Solution {
    fun minDayskVariants(points: Array<IntArray>, k: Int): Int {
        var minX = points[0][0]
        var maxX = points[0][0]
        var minY = points[0][1]
        var maxY = points[0][1]
        for (p in points) {
            minX = minOf(minX, p[0])
            maxX = maxOf(maxX, p[0])
            minY = minOf(minY, p[1])
            maxY = maxOf(maxY, p[1])
        }

        val n = points.size
        var answer = (maxX - minX) + (maxY - minY)
        val distances = IntArray(n)
        for (x in minX..maxX) {
            for (y in minY..maxY) {
                for (i in 0 until n) {
                    distances[i] = kotlin.math.abs(x - points[i][0]) + kotlin.math.abs(y - points[i][1])
                }
                distances.sort()
                answer = minOf(answer, distances[k - 1])
            }
        }
        return answer
    }
}
```

```swift
class Solution {
    func minDayskVariants(_ points: [[Int]], _ k: Int) -> Int {
        var minX = points[0][0], maxX = points[0][0]
        var minY = points[0][1], maxY = points[0][1]
        for p in points {
            minX = min(minX, p[0])
            maxX = max(maxX, p[0])
            minY = min(minY, p[1])
            maxY = max(maxY, p[1])
        }

        var answer = (maxX - minX) + (maxY - minY)
        for x in minX...maxX {
            for y in minY...maxY {
                let distances = points.map { abs(x - $0[0]) + abs(y - $0[1]) }.sorted()
                answer = min(answer, distances[k - 1])
            }
        }
        return answer
    }
}
```

```rust
impl Solution {
    pub fn min_days_k_variants(points: Vec<Vec<i32>>, k: i32) -> i32 {
        let mut min_x = points[0][0];
        let mut max_x = points[0][0];
        let mut min_y = points[0][1];
        let mut max_y = points[0][1];
        for p in &points {
            min_x = min_x.min(p[0]);
            max_x = max_x.max(p[0]);
            min_y = min_y.min(p[1]);
            max_y = max_y.max(p[1]);
        }

        let k = k as usize;
        let mut answer = (max_x - min_x) + (max_y - min_y);
        let mut distances = vec![0; points.len()];
        for x in min_x..=max_x {
            for y in min_y..=max_y {
                for (i, p) in points.iter().enumerate() {
                    distances[i] = (x - p[0]).abs() + (y - p[1]).abs();
                }
                distances.sort_unstable();
                answer = answer.min(distances[k - 1]);
            }
        }
        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @param {number} k
     * @return {number}
     */
    minDayskVariants(points: number[][], k: number): number {
        let minX = points[0][0], maxX = points[0][0];
        let minY = points[0][1], maxY = points[0][1];
        for (const [px, py] of points) {
            minX = Math.min(minX, px);
            maxX = Math.max(maxX, px);
            minY = Math.min(minY, py);
            maxY = Math.max(maxY, py);
        }

        let answer = (maxX - minX) + (maxY - minY);
        for (let x = minX; x <= maxX; x++) {
            for (let y = minY; y <= maxY; y++) {
                const distances = points
                    .map(([px, py]) => Math.abs(x - px) + Math.abs(y - py))
                    .sort((a, b) => a - b);
                answer = Math.min(answer, distances[k - 1]);
            }
        }
        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(W \cdot H \cdot n \log n)$ (or $O(W \cdot H \cdot n)$ average time with quickselect / `nth_element`)
- Space complexity: $O(n)$

> Where $n$ is `points.length`, $W = \max x - \min x + 1$, and $H = \max y - \min y + 1$.

---

## 2. Binary Search + 45-Degree Rotation & Sweep Line

### Intuition

Grid enumeration depends on the coordinate range $W \cdot H$, which does not scale if coordinates are large. Instead, notice that feasibility is monotonic in day $t$: if some cell holds $k$ variants on day $t$, it still holds them on every day $> t$. We can therefore binary search for the smallest feasible $t$.

To test whether a given day $t$ is feasible, rotate the coordinate plane by 45 degrees: $(u, v) = (x + y, x - y)$. Under this transformation, Manhattan distance becomes Chebyshev distance: $|x - x_i| + |y - y_i| = \max(|u - u_i|, |v - v_i|)$, so each virus's diamond becomes an axis-aligned square $[u_i - t, u_i + t] \times [v_i - t, v_i + t]$. However, $(u, v)$ maps back to an integer cell $(x, y) = ((u + v)/2, (u - v)/2)$ **if and only if $u$ and $v$ have the same parity**. Splitting into two parity cases—$u = 2a + p, v = 2b + p$ for $p \in \{0, 1\}$—converts every square into an exact integer rectangle $[a_1, a_2] \times [b_1, b_2]$ where every integer pair $(a, b)$ is a valid grid cell. We then run a 2D sweep line across the at most $n$ candidate left edges $a_1$ to check whether any integer point $(a, b)$ is covered by at least $k$ rectangles.

### Algorithm

1. Precompute rotated coordinates `u[i] = points[i][0] + points[i][1]` and `v[i] = points[i][0] - points[i][1]`, plus the binary search bounds `lo = 0` and `hi = (maxX - minX) + (maxY - minY)`.
2. Define a feasibility check `canReach(t)`:
   - For each parity `p` in `{0, 1}`:
     - For each origin `(ui, vi)`, compute the exact integer bounds of valid $(a, b)$ points with $u = 2a + p$ and $v = 2b + p$:
       `a1 = floor((ui - t - p + 1) / 2)`, `a2 = floor((ui + t - p) / 2)`,
       `b1 = floor((vi - t - p + 1) / 2)`, `b2 = floor((vi + t - p) / 2)`.
     - Keep only non-empty rectangles (`a1 <= a2` and `b1 <= b2`).
     - For each candidate `a = a1` among those rectangles:
       - Collect sweep events `(b1, +1)` and `(b2 + 1, -1)` for every rectangle with `a1 <= a <= a2`.
       - Sort events by `(coord, delta)` ascending (so `-1` leaves before `+1` enters at the same coordinate) and scan the running count; if it reaches `k`, return `true`.
   - Return `false` if neither parity yields $k$ overlapping rectangles.
3. Binary search on `[lo, hi]` using `canReach(mid)` and return `lo`.

::tabs-start

```python
class Solution:
    def minDayskVariants(self, points: List[List[int]], k: int) -> int:
        min_x = min(p[0] for p in points)
        max_x = max(p[0] for p in points)
        min_y = min(p[1] for p in points)
        max_y = max(p[1] for p in points)

        rotated = [(x + y, x - y) for x, y in points]

        def can_reach(t: int) -> bool:
            for p in (0, 1):
                rects = []
                for u, v in rotated:
                    a1 = (u - t - p + 1) // 2
                    a2 = (u + t - p) // 2
                    b1 = (v - t - p + 1) // 2
                    b2 = (v + t - p) // 2
                    if a1 <= a2 and b1 <= b2:
                        rects.append((a1, a2, b1, b2))

                for a, _, _, _ in rects:
                    events = []
                    for a1, a2, b1, b2 in rects:
                        if a1 <= a <= a2:
                            events.append((b1, 1))
                            events.append((b2 + 1, -1))
                    if len(events) < 2 * k:
                        continue
                    events.sort()
                    active = 0
                    for _, delta in events:
                        active += delta
                        if active >= k:
                            return True
            return False

        lo, hi = 0, (max_x - min_x) + (max_y - min_y)
        while lo < hi:
            mid = (lo + hi) // 2
            if can_reach(mid):
                hi = mid
            else:
                lo = mid + 1
        return lo
```

```java
public class Solution {
    public int minDayskVariants(int[][] points, int k) {
        int n = points.length;
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        int[] u = new int[n];
        int[] v = new int[n];
        for (int i = 0; i < n; i++) {
            int x = points[i][0], y = points[i][1];
            minX = Math.min(minX, x);
            maxX = Math.max(maxX, x);
            minY = Math.min(minY, y);
            maxY = Math.max(maxY, y);
            u[i] = x + y;
            v[i] = x - y;
        }

        int lo = 0, hi = (maxX - minX) + (maxY - minY);
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canReach(u, v, k, mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    private boolean canReach(int[] u, int[] v, int k, int t) {
        int n = u.length;
        int[][] rects = new int[n][4];
        int[][] events = new int[2 * n][2];

        for (int p = 0; p <= 1; p++) {
            int count = 0;
            for (int i = 0; i < n; i++) {
                int a1 = Math.floorDiv(u[i] - t - p + 1, 2);
                int a2 = Math.floorDiv(u[i] + t - p, 2);
                int b1 = Math.floorDiv(v[i] - t - p + 1, 2);
                int b2 = Math.floorDiv(v[i] + t - p, 2);
                if (a1 <= a2 && b1 <= b2) {
                    rects[count][0] = a1;
                    rects[count][1] = a2;
                    rects[count][2] = b1;
                    rects[count][3] = b2;
                    count++;
                }
            }

            for (int i = 0; i < count; i++) {
                int a = rects[i][0];
                int ev = 0;
                for (int j = 0; j < count; j++) {
                    if (rects[j][0] <= a && a <= rects[j][1]) {
                        events[ev][0] = rects[j][2];
                        events[ev][1] = 1;
                        ev++;
                        events[ev][0] = rects[j][3] + 1;
                        events[ev][1] = -1;
                        ev++;
                    }
                }
                if (ev < 2 * k) {
                    continue;
                }
                Arrays.sort(events, 0, ev, (e1, e2) -> e1[0] != e2[0] ? Integer.compare(e1[0], e2[0]) : Integer.compare(e1[1], e2[1]));
                int active = 0;
                for (int e = 0; e < ev; e++) {
                    active += events[e][1];
                    if (active >= k) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
    static int floorDiv2(int x) {
        return x >= 0 ? x / 2 : (x - 1) / 2;
    }

    bool canReach(const vector<pair<int, int>>& rotated, int k, int t) {
        vector<array<int, 4>> rects;
        vector<pair<int, int>> events;

        for (int p = 0; p <= 1; p++) {
            rects.clear();
            for (const auto& [u, v] : rotated) {
                int a1 = floorDiv2(u - t - p + 1);
                int a2 = floorDiv2(u + t - p);
                int b1 = floorDiv2(v - t - p + 1);
                int b2 = floorDiv2(v + t - p);
                if (a1 <= a2 && b1 <= b2) {
                    rects.push_back({a1, a2, b1, b2});
                }
            }

            for (const auto& r : rects) {
                int a = r[0];
                events.clear();
                for (const auto& q : rects) {
                    if (q[0] <= a && a <= q[1]) {
                        events.push_back({q[2], 1});
                        events.push_back({q[3] + 1, -1});
                    }
                }
                if ((int)events.size() < 2 * k) {
                    continue;
                }
                sort(events.begin(), events.end());
                int active = 0;
                for (const auto& [coord, delta] : events) {
                    active += delta;
                    if (active >= k) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

public:
    int minDayskVariants(vector<vector<int>>& points, int k) {
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        vector<pair<int, int>> rotated;
        rotated.reserve(points.size());
        for (const auto& p : points) {
            minX = min(minX, p[0]);
            maxX = max(maxX, p[0]);
            minY = min(minY, p[1]);
            maxY = max(maxY, p[1]);
            rotated.push_back({p[0] + p[1], p[0] - p[1]});
        }

        int lo = 0, hi = (maxX - minX) + (maxY - minY);
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (canReach(rotated, k, mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @param {number} k
     * @return {number}
     */
    minDayskVariants(points, k) {
        let minX = points[0][0], maxX = points[0][0];
        let minY = points[0][1], maxY = points[0][1];
        const rotated = [];
        for (const [x, y] of points) {
            minX = Math.min(minX, x);
            maxX = Math.max(maxX, x);
            minY = Math.min(minY, y);
            maxY = Math.max(maxY, y);
            rotated.push([x + y, x - y]);
        }

        const canReach = (t) => {
            for (let p = 0; p <= 1; p++) {
                const rects = [];
                for (const [u, v] of rotated) {
                    const a1 = Math.floor((u - t - p + 1) / 2);
                    const a2 = Math.floor((u + t - p) / 2);
                    const b1 = Math.floor((v - t - p + 1) / 2);
                    const b2 = Math.floor((v + t - p) / 2);
                    if (a1 <= a2 && b1 <= b2) {
                        rects.push([a1, a2, b1, b2]);
                    }
                }

                for (const [a] of rects) {
                    const events = [];
                    for (const [a1, a2, b1, b2] of rects) {
                        if (a1 <= a && a <= a2) {
                            events.push([b1, 1]);
                            events.push([b2 + 1, -1]);
                        }
                    }
                    if (events.length < 2 * k) {
                        continue;
                    }
                    events.sort((e1, e2) => (e1[0] !== e2[0] ? e1[0] - e2[0] : e1[1] - e2[1]));
                    let active = 0;
                    for (const [, delta] of events) {
                        active += delta;
                        if (active >= k) {
                            return true;
                        }
                    }
                }
            }
            return false;
        };

        let lo = 0;
        let hi = (maxX - minX) + (maxY - minY);
        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (canReach(mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
}
```

```csharp
public class Solution {
    public int MinDayskVariants(int[][] points, int k) {
        int n = points.Length;
        int minX = points[0][0], maxX = points[0][0];
        int minY = points[0][1], maxY = points[0][1];
        int[] u = new int[n];
        int[] v = new int[n];
        for (int i = 0; i < n; i++) {
            int x = points[i][0], y = points[i][1];
            minX = Math.Min(minX, x);
            maxX = Math.Max(maxX, x);
            minY = Math.Min(minY, y);
            maxY = Math.Max(maxY, y);
            u[i] = x + y;
            v[i] = x - y;
        }

        int lo = 0, hi = (maxX - minX) + (maxY - minY);
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CanReach(u, v, k, mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    private int FloorDiv2(int x) {
        return x >= 0 ? x / 2 : (x - 1) / 2;
    }

    private bool CanReach(int[] u, int[] v, int k, int t) {
        int n = u.Length;
        var rects = new List<(int a1, int a2, int b1, int b2)>(n);
        var events = new List<(int coord, int delta)>(2 * n);

        for (int p = 0; p <= 1; p++) {
            rects.Clear();
            for (int i = 0; i < n; i++) {
                int a1 = FloorDiv2(u[i] - t - p + 1);
                int a2 = FloorDiv2(u[i] + t - p);
                int b1 = FloorDiv2(v[i] - t - p + 1);
                int b2 = FloorDiv2(v[i] + t - p);
                if (a1 <= a2 && b1 <= b2) {
                    rects.Add((a1, a2, b1, b2));
                }
            }

            foreach (var r in rects) {
                int a = r.a1;
                events.Clear();
                foreach (var q in rects) {
                    if (q.a1 <= a && a <= q.a2) {
                        events.Add((q.b1, 1));
                        events.Add((q.b2 + 1, -1));
                    }
                }
                if (events.Count < 2 * k) {
                    continue;
                }
                events.Sort((e1, e2) => e1.coord != e2.coord ? e1.coord.CompareTo(e2.coord) : e1.delta.CompareTo(e2.delta));
                int active = 0;
                foreach (var ev in events) {
                    active += ev.delta;
                    if (active >= k) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
}
```

```go
func minDayskVariants(points [][]int, k int) int {
    n := len(points)
    minX, maxX := points[0][0], points[0][0]
    minY, maxY := points[0][1], points[0][1]
    u := make([]int, n)
    v := make([]int, n)
    for i, p := range points {
        x, y := p[0], p[1]
        if x < minX {
            minX = x
        }
        if x > maxX {
            maxX = x
        }
        if y < minY {
            minY = y
        }
        if y > maxY {
            maxY = y
        }
        u[i] = x + y
        v[i] = x - y
    }

    floorDiv2 := func(x int) int {
        if x >= 0 {
            return x / 2
        }
        return (x - 1) / 2
    }

    type rect struct{ a1, a2, b1, b2 int }
    type event struct{ coord, delta int }

    canReach := func(t int) bool {
        rects := make([]rect, 0, n)
        events := make([]event, 0, 2*n)
        for p := 0; p <= 1; p++ {
            rects = rects[:0]
            for i := 0; i < n; i++ {
                a1 := floorDiv2(u[i] - t - p + 1)
                a2 := floorDiv2(u[i] + t - p)
                b1 := floorDiv2(v[i] - t - p + 1)
                b2 := floorDiv2(v[i] + t - p)
                if a1 <= a2 && b1 <= b2 {
                    rects = append(rects, rect{a1, a2, b1, b2})
                }
            }

            for _, r := range rects {
                a := r.a1
                events = events[:0]
                for _, q := range rects {
                    if q.a1 <= a && a <= q.a2 {
                        events = append(events, event{q.b1, 1}, event{q.b2 + 1, -1})
                    }
                }
                if len(events) < 2*k {
                    continue
                }
                sort.Slice(events, func(i, j int) bool {
                    if events[i].coord != events[j].coord {
                        return events[i].coord < events[j].coord
                    }
                    return events[i].delta < events[j].delta
                })
                active := 0
                for _, ev := range events {
                    active += ev.delta
                    if active >= k {
                        return true
                    }
                }
            }
        }
        return false
    }

    lo, hi := 0, (maxX-minX)+(maxY-minY)
    for lo < hi {
        mid := lo + (hi-lo)/2
        if canReach(mid) {
            hi = mid
        } else {
            lo = mid + 1
        }
    }
    return lo
}
```

```kotlin
class Solution {
    fun minDayskVariants(points: Array<IntArray>, k: Int): Int {
        val n = points.size
        var minX = points[0][0]
        var maxX = points[0][0]
        var minY = points[0][1]
        var maxY = points[0][1]
        val u = IntArray(n)
        val v = IntArray(n)
        for (i in 0 until n) {
            val x = points[i][0]
            val y = points[i][1]
            minX = minOf(minX, x)
            maxX = maxOf(maxX, x)
            minY = minOf(minY, y)
            maxY = maxOf(maxY, y)
            u[i] = x + y
            v[i] = x - y
        }

        var lo = 0
        var hi = (maxX - minX) + (maxY - minY)
        while (lo < hi) {
            val mid = lo + (hi - lo) / 2
            if (canReach(u, v, k, mid)) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        return lo
    }

    private fun floorDiv2(x: Int): Int = if (x >= 0) x / 2 else (x - 1) / 2

    private fun canReach(u: IntArray, v: IntArray, k: Int, t: Int): Boolean {
        val n = u.size
        val rects = ArrayList<IntArray>(n)
        val events = ArrayList<IntArray>(2 * n)

        for (p in 0..1) {
            rects.clear()
            for (i in 0 until n) {
                val a1 = floorDiv2(u[i] - t - p + 1)
                val a2 = floorDiv2(u[i] + t - p)
                val b1 = floorDiv2(v[i] - t - p + 1)
                val b2 = floorDiv2(v[i] + t - p)
                if (a1 <= a2 && b1 <= b2) {
                    rects.add(intArrayOf(a1, a2, b1, b2))
                }
            }

            for (r in rects) {
                val a = r[0]
                events.clear()
                for (q in rects) {
                    if (q[0] <= a && a <= q[1]) {
                        events.add(intArrayOf(q[2], 1))
                        events.add(intArrayOf(q[3] + 1, -1))
                    }
                }
                if (events.size < 2 * k) {
                    continue
                }
                events.sortWith(compareBy<IntArray> { it[0] }.thenBy { it[1] })
                var active = 0
                for (ev in events) {
                    active += ev[1]
                    if (active >= k) {
                        return true
                    }
                }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func minDayskVariants(_ points: [[Int]], _ k: Int) -> Int {
        var minX = points[0][0], maxX = points[0][0]
        var minY = points[0][1], maxY = points[0][1]
        var rotated: [(Int, Int)] = []
        rotated.reserveCapacity(points.count)
        for p in points {
            minX = min(minX, p[0])
            maxX = max(maxX, p[0])
            minY = min(minY, p[1])
            maxY = max(maxY, p[1])
            rotated.append((p[0] + p[1], p[0] - p[1]))
        }

        func floorDiv2(_ x: Int) -> Int {
            return x >= 0 ? x / 2 : (x - 1) / 2
        }

        func canReach(_ t: Int) -> Bool {
            for p in 0...1 {
                var rects: [(Int, Int, Int, Int)] = []
                for (u, v) in rotated {
                    let a1 = floorDiv2(u - t - p + 1)
                    let a2 = floorDiv2(u + t - p)
                    let b1 = floorDiv2(v - t - p + 1)
                    let b2 = floorDiv2(v + t - p)
                    if a1 <= a2 && b1 <= b2 {
                        rects.append((a1, a2, b1, b2))
                    }
                }

                for r in rects {
                    let a = r.0
                    var events: [(Int, Int)] = []
                    for q in rects {
                        if q.0 <= a && a <= q.1 {
                            events.append((q.2, 1))
                            events.append((q.3 + 1, -1))
                        }
                    }
                    if events.count < 2 * k {
                        continue
                    }
                    events.sort { $0.0 != $1.0 ? $0.0 < $1.0 : $0.1 < $1.1 }
                    var active = 0
                    for (_, delta) in events {
                        active += delta
                        if active >= k {
                            return true
                        }
                    }
                }
            }
            return false
        }

        var lo = 0
        var hi = (maxX - minX) + (maxY - minY)
        while lo < hi {
            let mid = lo + (hi - lo) / 2
            if canReach(mid) {
                hi = mid
            } else {
                lo = mid + 1
            }
        }
        return lo
    }
}
```

```rust
impl Solution {
    pub fn min_days_k_variants(points: Vec<Vec<i32>>, k: i32) -> i32 {
        let mut min_x = points[0][0];
        let mut max_x = points[0][0];
        let mut min_y = points[0][1];
        let mut max_y = points[0][1];
        let mut rotated = Vec::with_capacity(points.len());
        for p in &points {
            min_x = min_x.min(p[0]);
            max_x = max_x.max(p[0]);
            min_y = min_y.min(p[1]);
            max_y = max_y.max(p[1]);
            rotated.push((p[0] + p[1], p[0] - p[1]));
        }

        let mut lo = 0;
        let mut hi = (max_x - min_x) + (max_y - min_y);
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if Self::can_reach(&rotated, k, mid) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        lo
    }

    fn can_reach(rotated: &[(i32, i32)], k: i32, t: i32) -> bool {
        let mut rects = Vec::with_capacity(rotated.len());
        let mut events = Vec::with_capacity(rotated.len() * 2);

        for p in 0..=1 {
            rects.clear();
            for &(u, v) in rotated {
                let a1 = (u - t - p + 1).div_euclid(2);
                let a2 = (u + t - p).div_euclid(2);
                let b1 = (v - t - p + 1).div_euclid(2);
                let b2 = (v + t - p).div_euclid(2);
                if a1 <= a2 && b1 <= b2 {
                    rects.push((a1, a2, b1, b2));
                }
            }

            for &(a, _, _, _) in &rects {
                events.clear();
                for &(a1, a2, b1, b2) in &rects {
                    if a1 <= a && a <= a2 {
                        events.push((b1, 1));
                        events.push((b2 + 1, -1));
                    }
                }
                if (events.len() as i32) < 2 * k {
                    continue;
                }
                events.sort_unstable();
                let mut active = 0;
                for &(_, delta) in &events {
                    active += delta;
                    if active >= k {
                        return true;
                    }
                }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @param {number} k
     * @return {number}
     */
    minDayskVariants(points: number[][], k: number): number {
        let minX = points[0][0], maxX = points[0][0];
        let minY = points[0][1], maxY = points[0][1];
        const rotated: [number, number][] = [];
        for (const [x, y] of points) {
            minX = Math.min(minX, x);
            maxX = Math.max(maxX, x);
            minY = Math.min(minY, y);
            maxY = Math.max(maxY, y);
            rotated.push([x + y, x - y]);
        }

        const canReach = (t: number): boolean => {
            for (let p = 0; p <= 1; p++) {
                const rects: [number, number, number, number][] = [];
                for (const [u, v] of rotated) {
                    const a1 = Math.floor((u - t - p + 1) / 2);
                    const a2 = Math.floor((u + t - p) / 2);
                    const b1 = Math.floor((v - t - p + 1) / 2);
                    const b2 = Math.floor((v + t - p) / 2);
                    if (a1 <= a2 && b1 <= b2) {
                        rects.push([a1, a2, b1, b2]);
                    }
                }

                for (const [a] of rects) {
                    const events: [number, number][] = [];
                    for (const [a1, a2, b1, b2] of rects) {
                        if (a1 <= a && a <= a2) {
                            events.push([b1, 1]);
                            events.push([b2 + 1, -1]);
                        }
                    }
                    if (events.length < 2 * k) {
                        continue;
                    }
                    events.sort((e1, e2) => (e1[0] !== e2[0] ? e1[0] - e2[0] : e1[1] - e2[1]));
                    let active = 0;
                    for (const [, delta] of events) {
                        active += delta;
                        if (active >= k) {
                            return true;
                        }
                    }
                }
            }
            return false;
        };

        let lo = 0;
        let hi = (maxX - minX) + (maxY - minY);
        while (lo < hi) {
            const mid = Math.floor((lo + hi) / 2);
            if (canReach(mid)) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log n \log D)$
- Space complexity: $O(n)$

> Where $n$ is `points.length` and $D = (\max x - \min x) + (\max y - \min y)$ is the coordinate span of the bounding box.

---

## Common Pitfalls

### Ignoring Parity After the 45-Degree Rotation

In rotated coordinates $(u, v) = (x + y, x - y)$, two rotated squares can intersect only at an integer point where $u$ and $v$ have opposite parities—for example, `points = [[1, 1], [2, 2], [2, 1], [1, 2]]` with `k = 4` and `t = 1` intersect solely at $(u, v) = (3, 0)$, which corresponds to the non-integer point $(1.5, 1.5)$. Checking both same-parity subgrids ($u \equiv v \equiv 0 \pmod 2$ and $u \equiv v \equiv 1 \pmod 2$) separately prevents false positives.

### Using Truncating Division Instead of Floor Division on Negative Coordinates

Because $v = x - y$ can be negative, standard integer division `/` in C++, Java, C#, Go, Kotlin, Swift, and Rust rounds toward zero instead of $-\infty$ (e.g., `-1 / 2 == 0` instead of `-1`). Using true floor division (`floorDiv2` / `Math.floorDiv` / `div_euclid`) ensures the converted $(a, b)$ rectangle bounds remain exact for negative $v$.

### Treating Coincident Origins as a Single Variant

Different virus variants are allowed to start at the same cell, so when $k$ variants start at identical coordinates, the answer is `0`. Never deduplicate `points` into a set, and always start the binary search lower bound at `lo = 0`.
