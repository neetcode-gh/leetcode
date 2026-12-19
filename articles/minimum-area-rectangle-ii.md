## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets** - Checking in constant time whether a point exists in the input
- **Vectors and Dot Products** - Two sides meet at a right angle exactly when their dot product is zero
- **Cross Products** - The absolute value of the cross product of two side vectors is the area of the rectangle they span

---

## 1. Brute Force (Right-Angle Corners)

### Intuition

A rectangle has four right angles, and three corners determine the fourth. Pick a point `p` as a corner and two other points `a` and `b` as its neighbors. Let `u = a - p` and `v = b - p`. If `u` and `v` are perpendicular (their dot product is `0`), then the fourth corner must be `p + u + v`. If that point is in the input, we have a rectangle, and its area is the length of `u` times the length of `v`, which equals `|u.x * v.y - u.y * v.x|`.

Trying every corner and every pair of neighbors covers every rectangle, so we take the smallest area found. We store all points in a set so the fourth corner can be looked up in $O(1)$. The coordinates reach `40000`, so products reach about $1.6 \cdot 10^9$ and sums of two products about $3.2 \cdot 10^9$. Use 64-bit integers for the arithmetic.

### Algorithm

1. Put every point into a hash set `seen`, and set `best = 0`.
2. For each point `p` (index `i`), and each pair of other points `a` (index `j`) and `b` (index `k > j`):
    - Compute `u = a - p` and `v = b - p`.
    - If `u.x * v.x + u.y * v.y != 0`, skip the pair.
    - If `p + u + v` is not in `seen`, skip the pair.
    - Compute `area = |u.x * v.y - u.y * v.x|`. If `best == 0` or `area < best`, set `best = area`.
3. Return `best` as a floating point number.

::tabs-start

```python
class Solution:
    def minAreaFreeRect(self, points: List[List[int]]) -> float:
        seen = {(x, y) for x, y in points}
        n = len(points)
        best = 0

        for i in range(n):
            px, py = points[i]
            for j in range(n):
                if j == i:
                    continue
                ux, uy = points[j][0] - px, points[j][1] - py
                for k in range(j + 1, n):
                    if k == i:
                        continue
                    vx, vy = points[k][0] - px, points[k][1] - py
                    if ux * vx + uy * vy != 0:
                        continue
                    if (px + ux + vx, py + uy + vy) in seen:
                        area = abs(ux * vy - uy * vx)
                        if best == 0 or area < best:
                            best = area

        return float(best)
```

```java
public class Solution {
    public double minAreaFreeRect(int[][] points) {
        Set<Long> seen = new HashSet<>();
        for (int[] p : points) {
            seen.add(p[0] * 1000003L + p[1]);
        }
        int n = points.length;
        long best = 0;

        for (int i = 0; i < n; i++) {
            long px = points[i][0], py = points[i][1];
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                long ux = points[j][0] - px, uy = points[j][1] - py;
                for (int k = j + 1; k < n; k++) {
                    if (k == i) continue;
                    long vx = points[k][0] - px, vy = points[k][1] - py;
                    if (ux * vx + uy * vy != 0) continue;
                    if (seen.contains((px + ux + vx) * 1000003L + (py + uy + vy))) {
                        long area = Math.abs(ux * vy - uy * vx);
                        if (best == 0 || area < best) {
                            best = area;
                        }
                    }
                }
            }
        }

        return (double) best;
    }
}
```

```cpp
class Solution {
public:
    double minAreaFreeRect(vector<vector<int>>& points) {
        unordered_set<long long> seen;
        for (auto& p : points) {
            seen.insert(p[0] * 1000003LL + p[1]);
        }
        int n = points.size();
        long long best = 0;

        for (int i = 0; i < n; i++) {
            long long px = points[i][0], py = points[i][1];
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                long long ux = points[j][0] - px, uy = points[j][1] - py;
                for (int k = j + 1; k < n; k++) {
                    if (k == i) continue;
                    long long vx = points[k][0] - px, vy = points[k][1] - py;
                    if (ux * vx + uy * vy != 0) continue;
                    if (seen.count((px + ux + vx) * 1000003LL + (py + uy + vy))) {
                        long long area = llabs(ux * vy - uy * vx);
                        if (best == 0 || area < best) {
                            best = area;
                        }
                    }
                }
            }
        }

        return (double) best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minAreaFreeRect(points) {
        const seen = new Set();
        for (const [x, y] of points) {
            seen.add(x * 1000003 + y);
        }
        const n = points.length;
        let best = 0;

        for (let i = 0; i < n; i++) {
            const [px, py] = points[i];
            for (let j = 0; j < n; j++) {
                if (j === i) continue;
                const ux = points[j][0] - px, uy = points[j][1] - py;
                for (let k = j + 1; k < n; k++) {
                    if (k === i) continue;
                    const vx = points[k][0] - px, vy = points[k][1] - py;
                    if (ux * vx + uy * vy !== 0) continue;
                    if (seen.has((px + ux + vx) * 1000003 + (py + uy + vy))) {
                        const area = Math.abs(ux * vy - uy * vx);
                        if (best === 0 || area < best) {
                            best = area;
                        }
                    }
                }
            }
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public double MinAreaFreeRect(int[][] points) {
        var seen = new HashSet<long>();
        foreach (var p in points) {
            seen.Add(p[0] * 1000003L + p[1]);
        }
        int n = points.Length;
        long best = 0;

        for (int i = 0; i < n; i++) {
            long px = points[i][0], py = points[i][1];
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                long ux = points[j][0] - px, uy = points[j][1] - py;
                for (int k = j + 1; k < n; k++) {
                    if (k == i) continue;
                    long vx = points[k][0] - px, vy = points[k][1] - py;
                    if (ux * vx + uy * vy != 0) continue;
                    if (seen.Contains((px + ux + vx) * 1000003L + (py + uy + vy))) {
                        long area = Math.Abs(ux * vy - uy * vx);
                        if (best == 0 || area < best) {
                            best = area;
                        }
                    }
                }
            }
        }

        return (double) best;
    }
}
```

```go
func minAreaFreeRect(points [][]int) float64 {
    seen := make(map[[2]int]bool)
    for _, p := range points {
        seen[[2]int{p[0], p[1]}] = true
    }
    n := len(points)
    best := 0

    for i := 0; i < n; i++ {
        px, py := points[i][0], points[i][1]
        for j := 0; j < n; j++ {
            if j == i {
                continue
            }
            ux, uy := points[j][0]-px, points[j][1]-py
            for k := j + 1; k < n; k++ {
                if k == i {
                    continue
                }
                vx, vy := points[k][0]-px, points[k][1]-py
                if ux*vx+uy*vy != 0 {
                    continue
                }
                if seen[[2]int{px + ux + vx, py + uy + vy}] {
                    area := ux*vy - uy*vx
                    if area < 0 {
                        area = -area
                    }
                    if best == 0 || area < best {
                        best = area
                    }
                }
            }
        }
    }

    return float64(best)
}
```

```kotlin
class Solution {
    fun minAreaFreeRect(points: Array<IntArray>): Double {
        val seen = HashSet<Long>()
        for (p in points) {
            seen.add(p[0] * 1000003L + p[1])
        }
        val n = points.size
        var best = 0L

        for (i in 0 until n) {
            val px = points[i][0].toLong()
            val py = points[i][1].toLong()
            for (j in 0 until n) {
                if (j == i) continue
                val ux = points[j][0] - px
                val uy = points[j][1] - py
                for (k in j + 1 until n) {
                    if (k == i) continue
                    val vx = points[k][0] - px
                    val vy = points[k][1] - py
                    if (ux * vx + uy * vy != 0L) continue
                    if (seen.contains((px + ux + vx) * 1000003L + (py + uy + vy))) {
                        val area = Math.abs(ux * vy - uy * vx)
                        if (best == 0L || area < best) {
                            best = area
                        }
                    }
                }
            }
        }

        return best.toDouble()
    }
}
```

```swift
class Solution {
    func minAreaFreeRect(_ points: [[Int]]) -> Double {
        var seen = Set<Int>()
        for p in points {
            seen.insert(p[0] * 1000003 + p[1])
        }
        let n = points.count
        var best = 0

        for i in 0..<n {
            let px = points[i][0], py = points[i][1]
            for j in 0..<n {
                if j == i { continue }
                let ux = points[j][0] - px, uy = points[j][1] - py
                for k in stride(from: j + 1, to: n, by: 1) {
                    if k == i { continue }
                    let vx = points[k][0] - px, vy = points[k][1] - py
                    if ux * vx + uy * vy != 0 { continue }
                    if seen.contains((px + ux + vx) * 1000003 + (py + uy + vy)) {
                        let area = abs(ux * vy - uy * vx)
                        if best == 0 || area < best {
                            best = area
                        }
                    }
                }
            }
        }

        return Double(best)
    }
}
```

```rust
impl Solution {
    pub fn min_area_free_rect(points: Vec<Vec<i32>>) -> f64 {
        let pts: Vec<(i64, i64)> = points.iter().map(|p| (p[0] as i64, p[1] as i64)).collect();
        let seen: HashSet<(i64, i64)> = pts.iter().cloned().collect();
        let n = pts.len();
        let mut best: i64 = 0;

        for i in 0..n {
            let (px, py) = pts[i];
            for j in 0..n {
                if j == i {
                    continue;
                }
                let (ux, uy) = (pts[j].0 - px, pts[j].1 - py);
                for k in (j + 1)..n {
                    if k == i {
                        continue;
                    }
                    let (vx, vy) = (pts[k].0 - px, pts[k].1 - py);
                    if ux * vx + uy * vy != 0 {
                        continue;
                    }
                    if seen.contains(&(px + ux + vx, py + uy + vy)) {
                        let area = (ux * vy - uy * vx).abs();
                        if best == 0 || area < best {
                            best = area;
                        }
                    }
                }
            }
        }

        best as f64
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minAreaFreeRect(points: number[][]): number {
        const seen = new Set<number>();
        for (const [x, y] of points) {
            seen.add(x * 1000003 + y);
        }
        const n = points.length;
        let best = 0;

        for (let i = 0; i < n; i++) {
            const [px, py] = points[i];
            for (let j = 0; j < n; j++) {
                if (j === i) continue;
                const ux = points[j][0] - px, uy = points[j][1] - py;
                for (let k = j + 1; k < n; k++) {
                    if (k === i) continue;
                    const vx = points[k][0] - px, vy = points[k][1] - py;
                    if (ux * vx + uy * vy !== 0) continue;
                    if (seen.has((px + ux + vx) * 1000003 + (py + uy + vy))) {
                        const area = Math.abs(ux * vy - uy * vx);
                        if (best === 0 || area < best) {
                            best = area;
                        }
                    }
                }
            }
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(n)$

> Where $n$ is the length of `points`.

---

## 2. Hash Map (Diagonals With the Same Center and Length)

### Intuition

In a rectangle, the two diagonals have the same midpoint and the same length. The reverse also holds: any two segments that share a midpoint and have equal length are the diagonals of a rectangle (the four endpoints form a parallelogram whose diagonals are equal, which forces right angles).

So instead of testing triples, look at every pair of points as a potential diagonal. Describe a pair by the sum of its endpoints (twice the midpoint, which avoids fractions) and its squared length. Pairs with the same description are the diagonals of rectangles. When a new diagonal `(i, j)` arrives, every earlier diagonal `(a, b)` stored under the same key forms a rectangle with corners `a`, `i`, `b`, `j`, whose area is `|cross(points[i] - points[a], points[j] - points[a])|`. Only `a` is needed from the stored diagonal.

### Algorithm

1. Create a map `groups` from `(sum x, sum y, squared length)` to a list of first endpoints, and set `best = 0`.
2. For each pair of indices `i < j`:
    - Build the key from `points[i] + points[j]` and the squared distance between them.
    - For each stored endpoint `a` under this key, compute the area `|(x_i - x_a) * (y_j - y_a) - (y_i - y_a) * (x_j - x_a)|` and update `best` if it is smaller (or `best` is still `0`).
    - Append `i` to the list for this key.
3. Return `best` as a floating point number.

::tabs-start

```python
class Solution:
    def minAreaFreeRect(self, points: List[List[int]]) -> float:
        groups = defaultdict(list)
        n = len(points)
        best = 0

        for i in range(n):
            xi, yi = points[i]
            for j in range(i + 1, n):
                xj, yj = points[j]
                key = (xi + xj, yi + yj, (xi - xj) ** 2 + (yi - yj) ** 2)
                for a in groups[key]:
                    xa, ya = points[a]
                    area = abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa))
                    if best == 0 or area < best:
                        best = area
                groups[key].append(i)

        return float(best)
```

```java
public class Solution {
    public double minAreaFreeRect(int[][] points) {
        Map<String, List<Integer>> groups = new HashMap<>();
        int n = points.length;
        long best = 0;

        for (int i = 0; i < n; i++) {
            long xi = points[i][0], yi = points[i][1];
            for (int j = i + 1; j < n; j++) {
                long xj = points[j][0], yj = points[j][1];
                long dx = xi - xj, dy = yi - yj;
                String key = (xi + xj) + "," + (yi + yj) + "," + (dx * dx + dy * dy);
                List<Integer> list = groups.computeIfAbsent(key, k -> new ArrayList<>());
                for (int a : list) {
                    long xa = points[a][0], ya = points[a][1];
                    long area = Math.abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa));
                    if (best == 0 || area < best) {
                        best = area;
                    }
                }
                list.add(i);
            }
        }

        return (double) best;
    }
}
```

```cpp
class Solution {
public:
    double minAreaFreeRect(vector<vector<int>>& points) {
        unordered_map<string, vector<int>> groups;
        int n = points.size();
        long long best = 0;

        for (int i = 0; i < n; i++) {
            long long xi = points[i][0], yi = points[i][1];
            for (int j = i + 1; j < n; j++) {
                long long xj = points[j][0], yj = points[j][1];
                long long dx = xi - xj, dy = yi - yj;
                string key = to_string(xi + xj) + "," + to_string(yi + yj) + "," + to_string(dx * dx + dy * dy);
                vector<int>& list = groups[key];
                for (int a : list) {
                    long long xa = points[a][0], ya = points[a][1];
                    long long area = llabs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa));
                    if (best == 0 || area < best) {
                        best = area;
                    }
                }
                list.push_back(i);
            }
        }

        return (double) best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minAreaFreeRect(points) {
        const groups = new Map();
        const n = points.length;
        let best = 0;

        for (let i = 0; i < n; i++) {
            const [xi, yi] = points[i];
            for (let j = i + 1; j < n; j++) {
                const [xj, yj] = points[j];
                const key = `${xi + xj},${yi + yj},${(xi - xj) ** 2 + (yi - yj) ** 2}`;
                if (!groups.has(key)) groups.set(key, []);
                const list = groups.get(key);
                for (const a of list) {
                    const [xa, ya] = points[a];
                    const area = Math.abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa));
                    if (best === 0 || area < best) {
                        best = area;
                    }
                }
                list.push(i);
            }
        }

        return best;
    }
}
```

```csharp
public class Solution {
    public double MinAreaFreeRect(int[][] points) {
        var groups = new Dictionary<string, List<int>>();
        int n = points.Length;
        long best = 0;

        for (int i = 0; i < n; i++) {
            long xi = points[i][0], yi = points[i][1];
            for (int j = i + 1; j < n; j++) {
                long xj = points[j][0], yj = points[j][1];
                long dx = xi - xj, dy = yi - yj;
                string key = (xi + xj) + "," + (yi + yj) + "," + (dx * dx + dy * dy);
                if (!groups.ContainsKey(key)) groups[key] = new List<int>();
                var list = groups[key];
                foreach (int a in list) {
                    long xa = points[a][0], ya = points[a][1];
                    long area = Math.Abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa));
                    if (best == 0 || area < best) {
                        best = area;
                    }
                }
                list.Add(i);
            }
        }

        return (double) best;
    }
}
```

```go
func minAreaFreeRect(points [][]int) float64 {
    type key struct{ sx, sy, d int }
    groups := make(map[key][]int)
    n := len(points)
    best := 0

    for i := 0; i < n; i++ {
        xi, yi := points[i][0], points[i][1]
        for j := i + 1; j < n; j++ {
            xj, yj := points[j][0], points[j][1]
            dx, dy := xi-xj, yi-yj
            k := key{xi + xj, yi + yj, dx*dx + dy*dy}
            for _, a := range groups[k] {
                xa, ya := points[a][0], points[a][1]
                area := (xi-xa)*(yj-ya) - (yi-ya)*(xj-xa)
                if area < 0 {
                    area = -area
                }
                if best == 0 || area < best {
                    best = area
                }
            }
            groups[k] = append(groups[k], i)
        }
    }

    return float64(best)
}
```

```kotlin
class Solution {
    fun minAreaFreeRect(points: Array<IntArray>): Double {
        val groups = HashMap<String, MutableList<Int>>()
        val n = points.size
        var best = 0L

        for (i in 0 until n) {
            val xi = points[i][0].toLong()
            val yi = points[i][1].toLong()
            for (j in i + 1 until n) {
                val xj = points[j][0].toLong()
                val yj = points[j][1].toLong()
                val dx = xi - xj
                val dy = yi - yj
                val key = "${xi + xj},${yi + yj},${dx * dx + dy * dy}"
                val list = groups.getOrPut(key) { mutableListOf() }
                for (a in list) {
                    val xa = points[a][0].toLong()
                    val ya = points[a][1].toLong()
                    val area = Math.abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa))
                    if (best == 0L || area < best) {
                        best = area
                    }
                }
                list.add(i)
            }
        }

        return best.toDouble()
    }
}
```

```swift
class Solution {
    func minAreaFreeRect(_ points: [[Int]]) -> Double {
        var groups = [String: [Int]]()
        let n = points.count
        var best = 0

        for i in 0..<n {
            let xi = points[i][0], yi = points[i][1]
            var j = i + 1
            while j < n {
                let xj = points[j][0], yj = points[j][1]
                let dx = xi - xj, dy = yi - yj
                let key = "\(xi + xj),\(yi + yj),\(dx * dx + dy * dy)"
                for a in groups[key, default: []] {
                    let xa = points[a][0], ya = points[a][1]
                    let area = abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa))
                    if best == 0 || area < best {
                        best = area
                    }
                }
                groups[key, default: []].append(i)
                j += 1
            }
        }

        return Double(best)
    }
}
```

```rust
impl Solution {
    pub fn min_area_free_rect(points: Vec<Vec<i32>>) -> f64 {
        let pts: Vec<(i64, i64)> = points.iter().map(|p| (p[0] as i64, p[1] as i64)).collect();
        let n = pts.len();
        let mut groups: HashMap<(i64, i64, i64), Vec<usize>> = HashMap::new();
        let mut best: i64 = 0;

        for i in 0..n {
            let (xi, yi) = pts[i];
            for j in (i + 1)..n {
                let (xj, yj) = pts[j];
                let (dx, dy) = (xi - xj, yi - yj);
                let list = groups.entry((xi + xj, yi + yj, dx * dx + dy * dy)).or_default();
                for &a in list.iter() {
                    let (xa, ya) = pts[a];
                    let area = ((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa)).abs();
                    if best == 0 || area < best {
                        best = area;
                    }
                }
                list.push(i);
            }
        }

        best as f64
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {number}
     */
    minAreaFreeRect(points: number[][]): number {
        const groups = new Map<string, number[]>();
        const n = points.length;
        let best = 0;

        for (let i = 0; i < n; i++) {
            const [xi, yi] = points[i];
            for (let j = i + 1; j < n; j++) {
                const [xj, yj] = points[j];
                const key = `${xi + xj},${yi + yj},${(xi - xj) ** 2 + (yi - yj) ** 2}`;
                if (!groups.has(key)) groups.set(key, []);
                const list = groups.get(key)!;
                for (const a of list) {
                    const [xa, ya] = points[a];
                    const area = Math.abs((xi - xa) * (yj - ya) - (yi - ya) * (xj - xa));
                    if (best === 0 || area < best) {
                        best = area;
                    }
                }
                list.push(i);
            }
        }

        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 + r)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of `points` and $r$ is the number of rectangles the points form.

---

## Common Pitfalls

### Overflowing 32-Bit Integers

Coordinates go up to `40000`, so a single product like `ux * vx` can reach $1.6 \cdot 10^9$, and the dot product adds two of them. Squared distances reach $3.2 \cdot 10^9$. Both are past the 32-bit range, which is undefined behavior in C++, a panic in Rust debug builds and a silent wraparound in Java, C# and Kotlin. Do the arithmetic in 64-bit integers in all of them.

### Starting the Running Minimum at Zero

The answer is `0` when no rectangle exists, so a running minimum must not start at `0`. Track `best = 0` and only take an area when `best == 0` or the new area is smaller, or start at infinity and convert back to `0` at the end.

### Checking Only the Right Angle

Two vectors from a corner being perpendicular is not enough: the fourth corner `p + u + v` must also be in the input, as in Example 3 where it is missing. Likewise, when grouping diagonals, the midpoint alone is not enough. Two segments with the same midpoint but different lengths form a parallelogram that is not a rectangle, so the squared length must be part of the key.
