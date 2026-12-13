## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Vectors & Cross Product** - Determining whether three consecutive points turn counterclockwise, clockwise, or are collinear
- **Modular Arithmetic** - Wrapping indices around a cyclic polygon with `(i + 1) % n` and `(i + 2) % n`
- **Convex Hull (Monotone Chain)** - Building the lower and upper hull boundaries by sorting points lexicographically

---

## 1. Convex Hull (Monotone Chain)

### Intuition

Because the input is guaranteed to form a simple polygon with distinct vertices, the polygon is convex if and only if every one of its vertices lies on the boundary of its convex hull. If the polygon has any inward indentation (a reflex vertex), that vertex lies strictly inside the convex hull and will be excluded from the hull boundary.

Using Andrew's Monotone Chain algorithm, we sort the vertex indices by `(x, y)` and build the lower and upper hulls. By popping only on strict right turns (`cross < 0`), we keep collinear vertices that sit along the boundary edges, which are allowed in a convex polygon. Finally, we verify that all `n` vertices belong to either the lower or upper hull.

### Algorithm

1. Create an array `order` containing indices `0` through `n - 1`, sorted lexicographically by `(points[i][0], points[i][1])`.
2. Define `cross(a, b, c)` using 64-bit integer arithmetic to compute $(x_b - x_a)(y_c - y_a) - (y_b - y_a)(x_c - x_a)$.
3. Build `lower` by scanning `order` from left to right: while `lower` has at least two points and `cross(lower[-2], lower[-1], idx) < 0`, pop from `lower`; then push `idx`.
4. Build `upper` by scanning `order` from right to left using the same popping rule `cross < 0`.
5. Mark every vertex index appearing in `lower` or `upper` in a boolean array `onHull`. Return `true` if all `n` vertices are marked, and `false` otherwise.

::tabs-start

```python
class Solution:
    def isConvex(self, points: List[List[int]]) -> bool:
        n = len(points)
        order = sorted(range(n), key=lambda i: (points[i][0], points[i][1]))

        def cross(a: int, b: int, c: int) -> int:
            return (
                (points[b][0] - points[a][0]) * (points[c][1] - points[a][1])
                - (points[b][1] - points[a][1]) * (points[c][0] - points[a][0])
            )

        lower = []
        for idx in order:
            while len(lower) >= 2 and cross(lower[-2], lower[-1], idx) < 0:
                lower.pop()
            lower.append(idx)

        upper = []
        for idx in reversed(order):
            while len(upper) >= 2 and cross(upper[-2], upper[-1], idx) < 0:
                upper.pop()
            upper.append(idx)

        on_hull = [False] * n
        for idx in lower:
            on_hull[idx] = True
        for idx in upper:
            on_hull[idx] = True

        return all(on_hull)
```

```java
public class Solution {
    public boolean isConvex(int[][] points) {
        int n = points.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (i, j) -> {
            if (points[i][0] != points[j][0]) {
                return Integer.compare(points[i][0], points[j][0]);
            }
            return Integer.compare(points[i][1], points[j][1]);
        });

        int[] lower = new int[n];
        int lSize = 0;
        for (int idx : order) {
            while (lSize >= 2 && cross(points, lower[lSize - 2], lower[lSize - 1], idx) < 0) {
                lSize--;
            }
            lower[lSize++] = idx;
        }

        int[] upper = new int[n];
        int uSize = 0;
        for (int i = n - 1; i >= 0; i--) {
            int idx = order[i];
            while (uSize >= 2 && cross(points, upper[uSize - 2], upper[uSize - 1], idx) < 0) {
                uSize--;
            }
            upper[uSize++] = idx;
        }

        boolean[] onHull = new boolean[n];
        for (int i = 0; i < lSize; i++) onHull[lower[i]] = true;
        for (int i = 0; i < uSize; i++) onHull[upper[i]] = true;

        for (boolean ok : onHull) {
            if (!ok) return false;
        }
        return true;
    }

    private long cross(int[][] points, int a, int b, int c) {
        return (long) (points[b][0] - points[a][0]) * (points[c][1] - points[a][1])
             - (long) (points[b][1] - points[a][1]) * (points[c][0] - points[a][0]);
    }
}
```

```cpp
class Solution {
public:
    bool isConvex(vector<vector<int>>& points) {
        int n = points.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) {
            if (points[i][0] != points[j][0]) return points[i][0] < points[j][0];
            return points[i][1] < points[j][1];
        });

        auto cross = [&](int a, int b, int c) -> long long {
            return 1LL * (points[b][0] - points[a][0]) * (points[c][1] - points[a][1])
                 - 1LL * (points[b][1] - points[a][1]) * (points[c][0] - points[a][0]);
        };

        vector<int> lower;
        for (int idx : order) {
            while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), idx) < 0) {
                lower.pop_back();
            }
            lower.push_back(idx);
        }

        vector<int> upper;
        for (int i = n - 1; i >= 0; i--) {
            int idx = order[i];
            while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), idx) < 0) {
                upper.pop_back();
            }
            upper.push_back(idx);
        }

        vector<bool> onHull(n, false);
        for (int idx : lower) onHull[idx] = true;
        for (int idx : upper) onHull[idx] = true;

        for (bool ok : onHull) {
            if (!ok) return false;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {boolean}
     */
    isConvex(points) {
        const n = points.length;
        const order = Array.from({ length: n }, (_, i) => i);
        order.sort((i, j) =>
            points[i][0] !== points[j][0]
                ? points[i][0] - points[j][0]
                : points[i][1] - points[j][1],
        );

        const cross = (a, b, c) =>
            (points[b][0] - points[a][0]) * (points[c][1] - points[a][1]) -
            (points[b][1] - points[a][1]) * (points[c][0] - points[a][0]);

        const lower = [];
        for (const idx of order) {
            while (
                lower.length >= 2 &&
                cross(lower[lower.length - 2], lower[lower.length - 1], idx) < 0
            ) {
                lower.pop();
            }
            lower.push(idx);
        }

        const upper = [];
        for (let i = n - 1; i >= 0; i--) {
            const idx = order[i];
            while (
                upper.length >= 2 &&
                cross(upper[upper.length - 2], upper[upper.length - 1], idx) < 0
            ) {
                upper.pop();
            }
            upper.push(idx);
        }

        const onHull = new Array(n).fill(false);
        for (const idx of lower) onHull[idx] = true;
        for (const idx of upper) onHull[idx] = true;

        return onHull.every(Boolean);
    }
}
```

```csharp
public class Solution {
    public bool IsConvex(int[][] points) {
        int n = points.Length;
        int[] order = new int[n];
        for (int i = 0; i < n; i++) order[i] = i;
        Array.Sort(order, (i, j) => {
            if (points[i][0] != points[j][0]) {
                return points[i][0].CompareTo(points[j][0]);
            }
            return points[i][1].CompareTo(points[j][1]);
        });

        int[] lower = new int[n];
        int lSize = 0;
        foreach (int idx in order) {
            while (lSize >= 2 && Cross(points, lower[lSize - 2], lower[lSize - 1], idx) < 0) {
                lSize--;
            }
            lower[lSize++] = idx;
        }

        int[] upper = new int[n];
        int uSize = 0;
        for (int i = n - 1; i >= 0; i--) {
            int idx = order[i];
            while (uSize >= 2 && Cross(points, upper[uSize - 2], upper[uSize - 1], idx) < 0) {
                uSize--;
            }
            upper[uSize++] = idx;
        }

        bool[] onHull = new bool[n];
        for (int i = 0; i < lSize; i++) onHull[lower[i]] = true;
        for (int i = 0; i < uSize; i++) onHull[upper[i]] = true;

        foreach (bool ok in onHull) {
            if (!ok) return false;
        }
        return true;
    }

    private long Cross(int[][] points, int a, int b, int c) {
        return (long)(points[b][0] - points[a][0]) * (points[c][1] - points[a][1])
             - (long)(points[b][1] - points[a][1]) * (points[c][0] - points[a][0]);
    }
}
```

```go
func isConvex(points [][]int) bool {
    n := len(points)
    order := make([]int, n)
    for i := 0; i < n; i++ {
        order[i] = i
    }
    tmp := make([]int, n)
    var mergeSort func(l, r int)
    mergeSort = func(l, r int) {
        if r-l <= 1 {
            return
        }
        mid := l + (r-l)/2
        mergeSort(l, mid)
        mergeSort(mid, r)
        i, j, k := l, mid, l
        for i < mid && j < r {
            pi, pj := points[order[i]], points[order[j]]
            if pi[0] < pj[0] || (pi[0] == pj[0] && pi[1] <= pj[1]) {
                tmp[k] = order[i]
                i++
            } else {
                tmp[k] = order[j]
                j++
            }
            k++
        }
        for i < mid {
            tmp[k] = order[i]
            i++
            k++
        }
        for j < r {
            tmp[k] = order[j]
            j++
            k++
        }
        copy(order[l:r], tmp[l:r])
    }
    mergeSort(0, n)

    cross := func(a, b, c int) int64 {
        return int64(points[b][0]-points[a][0])*int64(points[c][1]-points[a][1]) -
            int64(points[b][1]-points[a][1])*int64(points[c][0]-points[a][0])
    }

    lower := make([]int, 0, n)
    for _, idx := range order {
        for len(lower) >= 2 && cross(lower[len(lower)-2], lower[len(lower)-1], idx) < 0 {
            lower = lower[:len(lower)-1]
        }
        lower = append(lower, idx)
    }

    upper := make([]int, 0, n)
    for i := n - 1; i >= 0; i-- {
        idx := order[i]
        for len(upper) >= 2 && cross(upper[len(upper)-2], upper[len(upper)-1], idx) < 0 {
            upper = upper[:len(upper)-1]
        }
        upper = append(upper, idx)
    }

    onHull := make([]bool, n)
    for _, idx := range lower {
        onHull[idx] = true
    }
    for _, idx := range upper {
        onHull[idx] = true
    }

    for _, ok := range onHull {
        if !ok {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun isConvex(points: Array<IntArray>): Boolean {
        val n = points.size
        val order = (0 until n).sortedWith(compareBy({ points[it][0] }, { points[it][1] }))

        fun cross(a: Int, b: Int, c: Int): Long {
            return (points[b][0] - points[a][0]).toLong() * (points[c][1] - points[a][1]) -
                (points[b][1] - points[a][1]).toLong() * (points[c][0] - points[a][0])
        }

        val lower = IntArray(n)
        var lSize = 0
        for (idx in order) {
            while (lSize >= 2 && cross(lower[lSize - 2], lower[lSize - 1], idx) < 0L) {
                lSize--
            }
            lower[lSize++] = idx
        }

        val upper = IntArray(n)
        var uSize = 0
        for (i in n - 1 downTo 0) {
            val idx = order[i]
            while (uSize >= 2 && cross(upper[uSize - 2], upper[uSize - 1], idx) < 0L) {
                uSize--
            }
            upper[uSize++] = idx
        }

        val onHull = BooleanArray(n)
        for (i in 0 until lSize) onHull[lower[i]] = true
        for (i in 0 until uSize) onHull[upper[i]] = true

        return onHull.all { it }
    }
}
```

```swift
class Solution {
    func isConvex(_ points: [[Int]]) -> Bool {
        let n = points.count
        let order = (0..<n).sorted { i, j in
            if points[i][0] != points[j][0] {
                return points[i][0] < points[j][0]
            }
            return points[i][1] < points[j][1]
        }

        func cross(_ a: Int, _ b: Int, _ c: Int) -> Int {
            return (points[b][0] - points[a][0]) * (points[c][1] - points[a][1]) -
                (points[b][1] - points[a][1]) * (points[c][0] - points[a][0])
        }

        var lower = [Int]()
        for idx in order {
            while lower.count >= 2 && cross(lower[lower.count - 2], lower[lower.count - 1], idx) < 0 {
                lower.removeLast()
            }
            lower.append(idx)
        }

        var upper = [Int]()
        for idx in order.reversed() {
            while upper.count >= 2 && cross(upper[upper.count - 2], upper[upper.count - 1], idx) < 0 {
                upper.removeLast()
            }
            upper.append(idx)
        }

        var onHull = Array(repeating: false, count: n)
        for idx in lower { onHull[idx] = true }
        for idx in upper { onHull[idx] = true }

        return onHull.allSatisfy { $0 }
    }
}
```

```rust
impl Solution {
    pub fn is_convex(points: Vec<Vec<i32>>) -> bool {
        let n = points.len();
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_by_key(|&i| (points[i][0], points[i][1]));

        let cross = |a: usize, b: usize, c: usize| -> i64 {
            (points[b][0] - points[a][0]) as i64 * (points[c][1] - points[a][1]) as i64
                - (points[b][1] - points[a][1]) as i64 * (points[c][0] - points[a][0]) as i64
        };

        let mut lower: Vec<usize> = Vec::with_capacity(n);
        for &idx in &order {
            while lower.len() >= 2 && cross(lower[lower.len() - 2], lower[lower.len() - 1], idx) < 0
            {
                lower.pop();
            }
            lower.push(idx);
        }

        let mut upper: Vec<usize> = Vec::with_capacity(n);
        for &idx in order.iter().rev() {
            while upper.len() >= 2 && cross(upper[upper.len() - 2], upper[upper.len() - 1], idx) < 0
            {
                upper.pop();
            }
            upper.push(idx);
        }

        let mut on_hull = vec![false; n];
        for idx in lower {
            on_hull[idx] = true;
        }
        for idx in upper {
            on_hull[idx] = true;
        }

        on_hull.into_iter().all(|ok| ok)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {boolean}
     */
    isConvex(points: number[][]): boolean {
        const n = points.length;
        const order: number[] = Array.from({ length: n }, (_, i) => i);
        order.sort((i, j) =>
            points[i][0] !== points[j][0]
                ? points[i][0] - points[j][0]
                : points[i][1] - points[j][1],
        );

        const cross = (a: number, b: number, c: number): number =>
            (points[b][0] - points[a][0]) * (points[c][1] - points[a][1]) -
            (points[b][1] - points[a][1]) * (points[c][0] - points[a][0]);

        const lower: number[] = [];
        for (const idx of order) {
            while (
                lower.length >= 2 &&
                cross(lower[lower.length - 2], lower[lower.length - 1], idx) < 0
            ) {
                lower.pop();
            }
            lower.push(idx);
        }

        const upper: number[] = [];
        for (let i = n - 1; i >= 0; i--) {
            const idx = order[i];
            while (
                upper.length >= 2 &&
                cross(upper[upper.length - 2], upper[upper.length - 1], idx) < 0
            ) {
                upper.pop();
            }
            upper.push(idx);
        }

        const onHull: boolean[] = new Array(n).fill(false);
        for (const idx of lower) onHull[idx] = true;
        for (const idx of upper) onHull[idx] = true;

        return onHull.every(Boolean);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of vertices in `points`.

---

## 2. Cross Product Orientation Check

### Intuition

We do not need to sort the vertices because they are already provided in traversal order around the polygon's perimeter. As we walk around a convex simple polygon, every non-collinear turn from one edge to the next must bend in the exact same direction — either all counterclockwise (positive 2D cross product) or all clockwise (negative 2D cross product).

For any three consecutive vertices `a`, `b`, and `c`, the 2D cross product of vectors $\vec{ab} = (b_x - a_x, b_y - a_y)$ and $\vec{bc} = (c_x - b_x, c_y - b_y)$ is $\text{cross} = (b_x - a_x)(c_y - b_y) - (b_y - a_y)(c_x - b_x)$.

If `cross == 0`, the three vertices are collinear, which is allowed and does not establish or contradict a turn direction. Otherwise, we record the sign of the first non-zero cross product and return `false` immediately if any later turn has the opposite sign.

### Algorithm

1. Initialize `sign = 0` to remember the orientation (`1` or `-1`) of the first non-collinear turn, and let `n = len(points)`.
2. For `i` from `0` to `n - 1`:
    - Let `a = points[i]`, `b = points[(i + 1) % n]`, and `c = points[(i + 2) % n]`.
    - Compute `cross = (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0])` using 64-bit integers.
    - If `cross != 0`:
        - Let `cur = 1` if `cross > 0` else `-1`.
        - If `sign != 0` and `sign != cur`, return `false`.
        - Set `sign = cur`.
3. If the loop completes without conflicting turns, return `true`.

::tabs-start

```python
class Solution:
    def isConvex(self, points: List[List[int]]) -> bool:
        n = len(points)
        sign = 0

        for i in range(n):
            a = points[i]
            b = points[(i + 1) % n]
            c = points[(i + 2) % n]
            cross = (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0])
            if cross != 0:
                cur = 1 if cross > 0 else -1
                if sign != 0 and sign != cur:
                    return False
                sign = cur

        return True
```

```java
public class Solution {
    public boolean isConvex(int[][] points) {
        int n = points.length;
        int sign = 0;

        for (int i = 0; i < n; i++) {
            int[] a = points[i];
            int[] b = points[(i + 1) % n];
            int[] c = points[(i + 2) % n];
            long cross = (long) (b[0] - a[0]) * (c[1] - b[1])
                       - (long) (b[1] - a[1]) * (c[0] - b[0]);
            if (cross != 0) {
                int cur = cross > 0 ? 1 : -1;
                if (sign != 0 && sign != cur) {
                    return false;
                }
                sign = cur;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool isConvex(vector<vector<int>>& points) {
        int n = points.size();
        int sign = 0;

        for (int i = 0; i < n; i++) {
            const auto& a = points[i];
            const auto& b = points[(i + 1) % n];
            const auto& c = points[(i + 2) % n];
            long long cross = 1LL * (b[0] - a[0]) * (c[1] - b[1])
                            - 1LL * (b[1] - a[1]) * (c[0] - b[0]);
            if (cross != 0) {
                int cur = cross > 0 ? 1 : -1;
                if (sign != 0 && sign != cur) {
                    return false;
                }
                sign = cur;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} points
     * @return {boolean}
     */
    isConvex(points) {
        const n = points.length;
        let sign = 0;

        for (let i = 0; i < n; i++) {
            const a = points[i];
            const b = points[(i + 1) % n];
            const c = points[(i + 2) % n];
            const cross =
                (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0]);
            if (cross !== 0) {
                const cur = cross > 0 ? 1 : -1;
                if (sign !== 0 && sign !== cur) {
                    return false;
                }
                sign = cur;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool IsConvex(int[][] points) {
        int n = points.Length;
        int sign = 0;

        for (int i = 0; i < n; i++) {
            int[] a = points[i];
            int[] b = points[(i + 1) % n];
            int[] c = points[(i + 2) % n];
            long cross = (long)(b[0] - a[0]) * (c[1] - b[1])
                       - (long)(b[1] - a[1]) * (c[0] - b[0]);
            if (cross != 0) {
                int cur = cross > 0 ? 1 : -1;
                if (sign != 0 && sign != cur) {
                    return false;
                }
                sign = cur;
            }
        }
        return true;
    }
}
```

```go
func isConvex(points [][]int) bool {
    n := len(points)
    sign := 0

    for i := 0; i < n; i++ {
        a, b, c := points[i], points[(i+1)%n], points[(i+2)%n]
        cross := int64(b[0]-a[0])*int64(c[1]-b[1]) - int64(b[1]-a[1])*int64(c[0]-b[0])
        if cross != 0 {
            cur := -1
            if cross > 0 {
                cur = 1
            }
            if sign != 0 && sign != cur {
                return false
            }
            sign = cur
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun isConvex(points: Array<IntArray>): Boolean {
        val n = points.size
        var sign = 0

        for (i in 0 until n) {
            val a = points[i]
            val b = points[(i + 1) % n]
            val c = points[(i + 2) % n]
            val cross = (b[0] - a[0]).toLong() * (c[1] - b[1]) -
                (b[1] - a[1]).toLong() * (c[0] - b[0])
            if (cross != 0L) {
                val cur = if (cross > 0L) 1 else -1
                if (sign != 0 && sign != cur) {
                    return false
                }
                sign = cur
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func isConvex(_ points: [[Int]]) -> Bool {
        let n = points.count
        var sign = 0

        for i in 0..<n {
            let a = points[i]
            let b = points[(i + 1) % n]
            let c = points[(i + 2) % n]
            let cross = (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0])
            if cross != 0 {
                let cur = cross > 0 ? 1 : -1
                if sign != 0 && sign != cur {
                    return false
                }
                sign = cur
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn is_convex(points: Vec<Vec<i32>>) -> bool {
        let n = points.len();
        let mut sign = 0;

        for i in 0..n {
            let a = &points[i];
            let b = &points[(i + 1) % n];
            let c = &points[(i + 2) % n];
            let cross = (b[0] - a[0]) as i64 * (c[1] - b[1]) as i64
                - (b[1] - a[1]) as i64 * (c[0] - b[0]) as i64;
            if cross != 0 {
                let cur = if cross > 0 { 1 } else { -1 };
                if sign != 0 && sign != cur {
                    return false;
                }
                sign = cur;
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} points
     * @return {boolean}
     */
    isConvex(points: number[][]): boolean {
        const n = points.length;
        let sign = 0;

        for (let i = 0; i < n; i++) {
            const a = points[i];
            const b = points[(i + 1) % n];
            const c = points[(i + 2) % n];
            const cross =
                (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0]);
            if (cross !== 0) {
                const cur = cross > 0 ? 1 : -1;
                if (sign !== 0 && sign !== cur) {
                    return false;
                }
                sign = cur;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of vertices in `points`.

---

## Common Pitfalls

### Overwriting the Saved Sign on Collinear Vertices

Consecutive collinear vertices produce `cross == 0`. If you unconditionally overwrite `sign = cur` (setting it to `0`) whenever `cross == 0`, you erase the previously observed turn direction and may miss a conflicting turn after a flat edge. Always skip updates when `cross == 0`.

### Multiplying Two Cross Products Instead of Comparing Signs

Checking `prevCross * curCross < 0` can overflow even 64-bit integers when coordinate differences are large, and fails if `prevCross` was `0`. Normalize each non-zero cross product to `+1` or `-1` before comparing with `sign`.

### Assuming Only Counterclockwise Ordering

Input polygons may be given in either clockwise or counterclockwise order, and both are valid convex polygons. Never require `cross >= 0` unconditionally; instead, learn the expected orientation from the first non-zero cross product.
