## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Coordinate Geometry** - Reflecting a point $(x, y)$ across a vertical line $x = c$ gives $(2c - x, y)$
- **Hash Maps & Hash Sets** - Grouping coordinates and performing $O(1)$ average-time membership lookups
- **Handling Duplicate Points** - Recognizing that reflection checks the set of distinct points rather than point multiplicities

---

## 1. Hash Map (Group by Y-Coordinate)

### Intuition

Reflecting a point $(x, y)$ across a vertical line $x = c$ keeps its $y$-coordinate unchanged and maps its $x$-coordinate to $2c - x$. Therefore, if a valid reflection line exists, the leftmost point with minimum $x$-coordinate `minX` must reflect onto the rightmost point with maximum $x$-coordinate `maxX`, which uniquely forces $c = (\text{minX} + \text{maxX}) / 2$, so $2c = \text{minX} + \text{maxX}$.

We never even need to divide by `2` or use floating-point numbers: working directly with the integer sum `sumX = minX + maxX`, the reflection of `(x, y)` is simply `(sumX - x, y)`. Because reflection preserves `y`, we can group all unique `x`-coordinates by their `y`-coordinate in a hash map and verify that every `x` in each `y`-group has its mirror `sumX - x` in the same group.

### Algorithm

1. Initialize `minX = points[0][0]`, `maxX = points[0][0]`, and a hash map `yToXs` mapping each `y` to a set of `x`-coordinates.
2. Iterate through all `[x, y]` in `points`:
   - Update `minX` and `maxX`.
   - Insert `x` into `yToXs[y]`.
3. Compute `sumX = minX + maxX`.
4. For each set `xs` in `yToXs.values()`:
   - For each `x` in `xs`, if `sumX - x` is not in `xs`, return `false`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def isReflected(self, points: List[List[int]]) -> bool:
        min_x = max_x = points[0][0]
        y_to_xs = defaultdict(set)

        for x, y in points:
            if x < min_x:
                min_x = x
            if x > max_x:
                max_x = x
            y_to_xs[y].add(x)

        sum_x = min_x + max_x
        for xs in y_to_xs.values():
            for x in xs:
                if sum_x - x not in xs:
                    return False

        return True
```

```java
class Solution {
    public boolean isReflected(int[][] points) {
        int minX = points[0][0], maxX = points[0][0];
        Map<Integer, Set<Integer>> yToXs = new HashMap<>();

        for (int[] p : points) {
            minX = Math.min(minX, p[0]);
            maxX = Math.max(maxX, p[0]);
            yToXs.computeIfAbsent(p[1], k -> new HashSet<>()).add(p[0]);
        }

        int sumX = minX + maxX;
        for (Set<Integer> xs : yToXs.values()) {
            for (int x : xs) {
                if (!xs.contains(sumX - x)) {
                    return false;
                }
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool isReflected(vector<vector<int>>& points) {
        int minX = points[0][0], maxX = points[0][0];
        unordered_map<int, unordered_set<int>> yToXs;

        for (const auto& p : points) {
            minX = min(minX, p[0]);
            maxX = max(maxX, p[0]);
            yToXs[p[1]].insert(p[0]);
        }

        int sumX = minX + maxX;
        for (const auto& [y, xs] : yToXs) {
            for (int x : xs) {
                if (!xs.count(sumX - x)) {
                    return false;
                }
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
    isReflected(points) {
        let minX = points[0][0],
            maxX = points[0][0];
        const yToXs = new Map();

        for (const [x, y] of points) {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (!yToXs.has(y)) {
                yToXs.set(y, new Set());
            }
            yToXs.get(y).add(x);
        }

        const sumX = minX + maxX;
        for (const xs of yToXs.values()) {
            for (const x of xs) {
                if (!xs.has(sumX - x)) {
                    return false;
                }
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool IsReflected(int[][] points) {
        int minX = points[0][0], maxX = points[0][0];
        var yToXs = new Dictionary<int, HashSet<int>>();

        foreach (int[] p in points) {
            if (p[0] < minX) minX = p[0];
            if (p[0] > maxX) maxX = p[0];
            if (!yToXs.ContainsKey(p[1])) {
                yToXs[p[1]] = new HashSet<int>();
            }
            yToXs[p[1]].Add(p[0]);
        }

        int sumX = minX + maxX;
        foreach (var xs in yToXs.Values) {
            foreach (int x in xs) {
                if (!xs.Contains(sumX - x)) {
                    return false;
                }
            }
        }

        return true;
    }
}
```

```go
func isReflected(points [][]int) bool {
    minX, maxX := points[0][0], points[0][0]
    yToXs := make(map[int]map[int]bool)

    for _, p := range points {
        x, y := p[0], p[1]
        if x < minX {
            minX = x
        }
        if x > maxX {
            maxX = x
        }
        if yToXs[y] == nil {
            yToXs[y] = make(map[int]bool)
        }
        yToXs[y][x] = true
    }

    sumX := minX + maxX
    for _, xs := range yToXs {
        for x := range xs {
            if !xs[sumX-x] {
                return false
            }
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun isReflected(points: Array<IntArray>): Boolean {
        var minX = points[0][0]
        var maxX = points[0][0]
        val yToXs = HashMap<Int, HashSet<Int>>()

        for (p in points) {
            val x = p[0]
            val y = p[1]
            if (x < minX) minX = x
            if (x > maxX) maxX = x
            yToXs.getOrPut(y) { HashSet() }.add(x)
        }

        val sumX = minX + maxX
        for (xs in yToXs.values) {
            for (x in xs) {
                if ((sumX - x) !in xs) {
                    return false
                }
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func isReflected(_ points: [[Int]]) -> Bool {
        var minX = points[0][0]
        var maxX = points[0][0]
        var yToXs = [Int: Set<Int>]()

        for p in points {
            let x = p[0], y = p[1]
            if x < minX { minX = x }
            if x > maxX { maxX = x }
            yToXs[y, default: []].insert(x)
        }

        let sumX = minX + maxX
        for xs in yToXs.values {
            for x in xs {
                if !xs.contains(sumX - x) {
                    return false
                }
            }
        }

        return true
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn is_reflected(points: Vec<Vec<i32>>) -> bool {
        let mut min_x = points[0][0];
        let mut max_x = points[0][0];
        let mut y_to_xs: HashMap<i32, HashSet<i32>> = HashMap::new();

        for p in &points {
            let (x, y) = (p[0], p[1]);
            min_x = min_x.min(x);
            max_x = max_x.max(x);
            y_to_xs.entry(y).or_default().insert(x);
        }

        let sum_x = min_x + max_x;
        for xs in y_to_xs.values() {
            for &x in xs {
                if !xs.contains(&(sum_x - x)) {
                    return false;
                }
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
    isReflected(points: number[][]): boolean {
        let minX = points[0][0],
            maxX = points[0][0];
        const yToXs = new Map<number, Set<number>>();

        for (const [x, y] of points) {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (!yToXs.has(y)) {
                yToXs.set(y, new Set<number>());
            }
            yToXs.get(y)!.add(x);
        }

        const sumX = minX + maxX;
        for (const xs of yToXs.values()) {
            for (const x of xs) {
                if (!xs.has(sumX - x)) {
                    return false;
                }
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of points in `points`.

---

## 2. Hash Set

### Intuition

Instead of maintaining a nested hash map of sets per `y`-coordinate, we can store every distinct point `(x, y)` directly in a single flat hash set while finding `minX` and `maxX`.

With `sumX = minX + maxX`, we then iterate over the points and verify that `(sumX - x, y)` exists in the set. Packing `(x, y)` into a tuple, fixed-size array, string, or 64-bit integer (`((long) x << 32) | (y & 0xffffffffL)`) avoids any key collisions across the full coordinate range $[-10^8, 10^8]$ while keeping allocation overhead minimal.

### Algorithm

1. Initialize `minX = points[0][0]`, `maxX = points[0][0]`, and an empty hash set `seen`.
2. For each `[x, y]` in `points`:
   - Update `minX` and `maxX`.
   - Add `(x, y)` to `seen`.
3. Compute `sumX = minX + maxX`.
4. For each `[x, y]` in `points`:
   - If `(sumX - x, y)` is not in `seen`, return `false`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def isReflected(self, points: List[List[int]]) -> bool:
        min_x = max_x = points[0][0]
        seen = set()

        for x, y in points:
            if x < min_x:
                min_x = x
            if x > max_x:
                max_x = x
            seen.add((x, y))

        sum_x = min_x + max_x
        for x, y in seen:
            if (sum_x - x, y) not in seen:
                return False

        return True
```

```java
class Solution {
    private long encode(int x, int y) {
        return (((long) x) << 32) | (y & 0xffffffffL);
    }

    public boolean isReflected(int[][] points) {
        int minX = points[0][0], maxX = points[0][0];
        Set<Long> seen = new HashSet<>();

        for (int[] p : points) {
            minX = Math.min(minX, p[0]);
            maxX = Math.max(maxX, p[0]);
            seen.add(encode(p[0], p[1]));
        }

        int sumX = minX + maxX;
        for (int[] p : points) {
            if (!seen.contains(encode(sumX - p[0], p[1]))) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
private:
    long long encode(int x, int y) {
        return (static_cast<long long>(x) << 32) | static_cast<unsigned int>(y);
    }

public:
    bool isReflected(vector<vector<int>>& points) {
        int minX = points[0][0], maxX = points[0][0];
        unordered_set<long long> seen;

        for (const auto& p : points) {
            minX = min(minX, p[0]);
            maxX = max(maxX, p[0]);
            seen.insert(encode(p[0], p[1]));
        }

        int sumX = minX + maxX;
        for (const auto& p : points) {
            if (!seen.count(encode(sumX - p[0], p[1]))) {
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
     * @param {number[][]} points
     * @return {boolean}
     */
    isReflected(points) {
        let minX = points[0][0],
            maxX = points[0][0];
        const seen = new Set();

        for (const [x, y] of points) {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            seen.add(`${x},${y}`);
        }

        const sumX = minX + maxX;
        for (const [x, y] of points) {
            if (!seen.has(`${sumX - x},${y}`)) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool IsReflected(int[][] points) {
        int minX = points[0][0], maxX = points[0][0];
        var seen = new HashSet<(int, int)>();

        foreach (int[] p in points) {
            if (p[0] < minX) minX = p[0];
            if (p[0] > maxX) maxX = p[0];
            seen.Add((p[0], p[1]));
        }

        int sumX = minX + maxX;
        foreach (var (x, y) in seen) {
            if (!seen.Contains((sumX - x, y))) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func isReflected(points [][]int) bool {
    minX, maxX := points[0][0], points[0][0]
    seen := make(map[[2]int]bool)

    for _, p := range points {
        x, y := p[0], p[1]
        if x < minX {
            minX = x
        }
        if x > maxX {
            maxX = x
        }
        seen[[2]int{x, y}] = true
    }

    sumX := minX + maxX
    for pt := range seen {
        if !seen[[2]int{sumX - pt[0], pt[1]}] {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun isReflected(points: Array<IntArray>): Boolean {
        var minX = points[0][0]
        var maxX = points[0][0]
        val seen = HashSet<Pair<Int, Int>>()

        for (p in points) {
            if (p[0] < minX) minX = p[0]
            if (p[0] > maxX) maxX = p[0]
            seen.add(Pair(p[0], p[1]))
        }

        val sumX = minX + maxX
        for ((x, y) in seen) {
            if (Pair(sumX - x, y) !in seen) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func isReflected(_ points: [[Int]]) -> Bool {
        var minX = points[0][0]
        var maxX = points[0][0]
        var seen = Set<[Int]>()

        for p in points {
            if p[0] < minX { minX = p[0] }
            if p[0] > maxX { maxX = p[0] }
            seen.insert(p)
        }

        let sumX = minX + maxX
        for p in seen {
            if !seen.contains([sumX - p[0], p[1]]) {
                return false
            }
        }

        return true
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn is_reflected(points: Vec<Vec<i32>>) -> bool {
        let mut min_x = points[0][0];
        let mut max_x = points[0][0];
        let mut seen: HashSet<(i32, i32)> = HashSet::new();

        for p in &points {
            let (x, y) = (p[0], p[1]);
            min_x = min_x.min(x);
            max_x = max_x.max(x);
            seen.insert((x, y));
        }

        let sum_x = min_x + max_x;
        for &(x, y) in &seen {
            if !seen.contains(&(sum_x - x, y)) {
                return false;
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
    isReflected(points: number[][]): boolean {
        let minX = points[0][0],
            maxX = points[0][0];
        const seen = new Set<string>();

        for (const [x, y] of points) {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            seen.add(`${x},${y}`);
        }

        const sumX = minX + maxX;
        for (const [x, y] of points) {
            if (!seen.has(`${sumX - x},${y}`)) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of points in `points`.

---

## Common Pitfalls

### Counting Duplicate Point Multiplicities

The problem asks whether the **set** of original points matches the reflected set, so duplicate points like `[[1, 0], [-1, 0], [1, 0]]` should return `true`. Using a hash set (instead of matching counts in a multiset) handles duplicates automatically.

### Using Integer Division for the Axis Line

Computing `axis = (minX + maxX) / 2` with integer division truncates half-integer axes such as $x = 0.5$ (for points `[0, 0]` and `[1, 0]`). Keeping `sumX = minX + maxX` as an integer and checking `sumX - x` avoids both truncation and floating-point precision issues.

### Hash Collisions From Naive Coordinate Packing

Packing `(x, y)` as `x * 100001 + y` fails when `y` can range from $-10^8$ to $10^8$, because distinct points can collide to the same integer. Use a collision-free encoding such as 64-bit bit packing (`((long) x << 32) | (y & 0xffffffffL)`), tuples, or comma-delimited strings.
