## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Manhattan Distance** - Computing shortest path distances on an unobstructed 2D grid as `|r1 - r2| + |c1 - c2|`
- **Greedy Algorithms** - Identifying the single choice that optimizes a global sum
- **Array Traversal** - Computing aggregates in linear time and constant space

---

## 1. Two-Pass Enumeration

### Intuition

Since the squirrel can carry only one nut at a time and must deliver each nut to the tree before collecting the next, the order of all nuts after the first one does not matter. Once the squirrel finishes delivering the first nut, it is standing at the tree, so every remaining nut `j` requires a round trip of length `2 * dist(tree, nut_j)`.

Only the very first nut `i` has a different cost: the squirrel travels from `squirrel` to `nut_i` and then to `tree`, costing `dist(squirrel, nut_i) + dist(nut_i, tree)` instead of `2 * dist(tree, nut_i)`. Therefore, if we first sum all round-trip distances `total = sum(2 * dist(tree, nut))`, we can test each nut as the first nut in $O(1)$ time using `total - dist(tree, nut) + dist(squirrel, nut)` and take the minimum.

### Algorithm

1. Define a helper `dist(a, b)` returning Manhattan distance `|a[0] - b[0]| + |a[1] - b[1]|`.
2. In the first pass, compute `total = sum(2 * dist(tree, nut))` over all nuts.
3. Initialize `res` to infinity.
4. In the second pass, for each `nut` in `nuts`:
    - Compute the total moves if `nut` is collected first: `total - dist(tree, nut) + dist(squirrel, nut)`.
    - Update `res = min(res, candidate)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minDistance(
        self,
        height: int,
        width: int,
        tree: List[int],
        squirrel: List[int],
        nuts: List[List[int]],
    ) -> int:
        def dist(a: List[int], b: List[int]) -> int:
            return abs(a[0] - b[0]) + abs(a[1] - b[1])

        total = 0
        for nut in nuts:
            total += 2 * dist(tree, nut)

        res = 10**9
        for nut in nuts:
            candidate = total - dist(tree, nut) + dist(squirrel, nut)
            if candidate < res:
                res = candidate
        return res
```

```java
public class Solution {
    public int minDistance(
        int height,
        int width,
        int[] tree,
        int[] squirrel,
        int[][] nuts
    ) {
        int total = 0;
        for (int[] nut : nuts) {
            total += 2 * dist(tree, nut);
        }

        int res = Integer.MAX_VALUE;
        for (int[] nut : nuts) {
            int candidate = total - dist(tree, nut) + dist(squirrel, nut);
            res = Math.min(res, candidate);
        }
        return res;
    }

    private int dist(int[] a, int[] b) {
        return Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]);
    }
}
```

```cpp
class Solution {
public:
    int minDistance(
        int height,
        int width,
        vector<int>& tree,
        vector<int>& squirrel,
        vector<vector<int>>& nuts
    ) {
        auto dist = [](const vector<int>& a, const vector<int>& b) {
            return abs(a[0] - b[0]) + abs(a[1] - b[1]);
        };

        int total = 0;
        for (const auto& nut : nuts) {
            total += 2 * dist(tree, nut);
        }

        int res = INT_MAX;
        for (const auto& nut : nuts) {
            int candidate = total - dist(tree, nut) + dist(squirrel, nut);
            res = min(res, candidate);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} tree
     * @param {number[]} squirrel
     * @param {number[][]} nuts
     * @return {number}
     */
    minDistance(height, width, tree, squirrel, nuts) {
        const dist = (a, b) => Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]);

        let total = 0;
        for (const nut of nuts) {
            total += 2 * dist(tree, nut);
        }

        let res = Infinity;
        for (const nut of nuts) {
            const candidate = total - dist(tree, nut) + dist(squirrel, nut);
            res = Math.min(res, candidate);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinDistance(
        int height,
        int width,
        int[] tree,
        int[] squirrel,
        int[][] nuts
    ) {
        int total = 0;
        foreach (int[] nut in nuts) {
            total += 2 * Dist(tree, nut);
        }

        int res = int.MaxValue;
        foreach (int[] nut in nuts) {
            int candidate = total - Dist(tree, nut) + Dist(squirrel, nut);
            res = Math.Min(res, candidate);
        }
        return res;
    }

    private int Dist(int[] a, int[] b) {
        return Math.Abs(a[0] - b[0]) + Math.Abs(a[1] - b[1]);
    }
}
```

```go
func minDistance(height int, width int, tree []int, squirrel []int, nuts [][]int) int {
    abs := func(v int) int {
        if v < 0 {
            return -v
        }
        return v
    }
    dist := func(a, b []int) int {
        return abs(a[0]-b[0]) + abs(a[1]-b[1])
    }

    total := 0
    for _, nut := range nuts {
        total += 2 * dist(tree, nut)
    }

    res := math.MaxInt32
    for _, nut := range nuts {
        candidate := total - dist(tree, nut) + dist(squirrel, nut)
        if candidate < res {
            res = candidate
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minDistance(
        height: Int,
        width: Int,
        tree: IntArray,
        squirrel: IntArray,
        nuts: Array<IntArray>,
    ): Int {
        fun dist(a: IntArray, b: IntArray): Int {
            return abs(a[0] - b[0]) + abs(a[1] - b[1])
        }

        var total = 0
        for (nut in nuts) {
            total += 2 * dist(tree, nut)
        }

        var res = Int.MAX_VALUE
        for (nut in nuts) {
            val candidate = total - dist(tree, nut) + dist(squirrel, nut)
            res = minOf(res, candidate)
        }
        return res
    }
}
```

```swift
class Solution {
    func minDistance(
        _ height: Int,
        _ width: Int,
        _ tree: [Int],
        _ squirrel: [Int],
        _ nuts: [[Int]]
    ) -> Int {
        func dist(_ a: [Int], _ b: [Int]) -> Int {
            return abs(a[0] - b[0]) + abs(a[1] - b[1])
        }

        var total = 0
        for nut in nuts {
            total += 2 * dist(tree, nut)
        }

        var res = Int.max
        for nut in nuts {
            let candidate = total - dist(tree, nut) + dist(squirrel, nut)
            res = min(res, candidate)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_distance(
        height: i32,
        width: i32,
        tree: Vec<i32>,
        squirrel: Vec<i32>,
        nuts: Vec<Vec<i32>>,
    ) -> i32 {
        let dist = |a: &[i32], b: &[i32]| -> i32 {
            (a[0] - b[0]).abs() + (a[1] - b[1]).abs()
        };

        let mut total = 0;
        for nut in &nuts {
            total += 2 * dist(&tree, nut);
        }

        let mut res = i32::MAX;
        for nut in &nuts {
            let candidate = total - dist(&tree, nut) + dist(&squirrel, nut);
            res = res.min(candidate);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} tree
     * @param {number[]} squirrel
     * @param {number[][]} nuts
     * @return {number}
     */
    minDistance(
        height: number,
        width: number,
        tree: number[],
        squirrel: number[],
        nuts: number[][],
    ): number {
        const dist = (a: number[], b: number[]): number =>
            Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]);

        let total = 0;
        for (const nut of nuts) {
            total += 2 * dist(tree, nut);
        }

        let res = Infinity;
        for (const nut of nuts) {
            const candidate = total - dist(tree, nut) + dist(squirrel, nut);
            res = Math.min(res, candidate);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nuts.

---

## 2. Greedy Single Pass

### Intuition

Rewriting the total move count when picking `nut` first gives `total - (dist(tree, nut) - dist(squirrel, nut))`. Here, `dist(tree, nut) - dist(squirrel, nut)` is the **saving** achieved by starting at `squirrel` instead of `tree` for that nut.

Because `total` is independent of which nut is chosen first, minimizing the total distance is identical to maximizing this saving across all nuts. We can accumulate `total` and track `maxSaving` together in a single pass. Note that `maxSaving` can be negative (when the tree lies between the squirrel and every nut), so it must be initialized to $-\infty$ rather than `0`.

### Algorithm

1. Initialize `total = 0` and `maxSaving` to negative infinity.
2. For each `nut` in `nuts`:
    - Compute `treeDist = |tree[0] - nut[0]| + |tree[1] - nut[1]|`.
    - Compute `squirrelDist = |squirrel[0] - nut[0]| + |squirrel[1] - nut[1]|`.
    - Add `2 * treeDist` to `total`.
    - Update `maxSaving = max(maxSaving, treeDist - squirrelDist)`.
3. Return `total - maxSaving`.

::tabs-start

```python
class Solution:
    def minDistance(
        self,
        height: int,
        width: int,
        tree: List[int],
        squirrel: List[int],
        nuts: List[List[int]],
    ) -> int:
        total = 0
        max_saving = -10**9

        for nut in nuts:
            tree_dist = abs(tree[0] - nut[0]) + abs(tree[1] - nut[1])
            squirrel_dist = abs(squirrel[0] - nut[0]) + abs(squirrel[1] - nut[1])
            total += 2 * tree_dist
            max_saving = max(max_saving, tree_dist - squirrel_dist)

        return total - max_saving
```

```java
public class Solution {
    public int minDistance(
        int height,
        int width,
        int[] tree,
        int[] squirrel,
        int[][] nuts
    ) {
        int total = 0;
        int maxSaving = Integer.MIN_VALUE;

        for (int[] nut : nuts) {
            int treeDist = Math.abs(tree[0] - nut[0]) + Math.abs(tree[1] - nut[1]);
            int squirrelDist = Math.abs(squirrel[0] - nut[0]) + Math.abs(squirrel[1] - nut[1]);
            total += 2 * treeDist;
            maxSaving = Math.max(maxSaving, treeDist - squirrelDist);
        }

        return total - maxSaving;
    }
}
```

```cpp
class Solution {
public:
    int minDistance(
        int height,
        int width,
        vector<int>& tree,
        vector<int>& squirrel,
        vector<vector<int>>& nuts
    ) {
        int total = 0;
        int maxSaving = INT_MIN;

        for (const auto& nut : nuts) {
            int treeDist = abs(tree[0] - nut[0]) + abs(tree[1] - nut[1]);
            int squirrelDist = abs(squirrel[0] - nut[0]) + abs(squirrel[1] - nut[1]);
            total += 2 * treeDist;
            maxSaving = max(maxSaving, treeDist - squirrelDist);
        }

        return total - maxSaving;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} tree
     * @param {number[]} squirrel
     * @param {number[][]} nuts
     * @return {number}
     */
    minDistance(height, width, tree, squirrel, nuts) {
        let total = 0;
        let maxSaving = -Infinity;

        for (const nut of nuts) {
            const treeDist =
                Math.abs(tree[0] - nut[0]) + Math.abs(tree[1] - nut[1]);
            const squirrelDist =
                Math.abs(squirrel[0] - nut[0]) + Math.abs(squirrel[1] - nut[1]);
            total += 2 * treeDist;
            maxSaving = Math.max(maxSaving, treeDist - squirrelDist);
        }

        return total - maxSaving;
    }
}
```

```csharp
public class Solution {
    public int MinDistance(
        int height,
        int width,
        int[] tree,
        int[] squirrel,
        int[][] nuts
    ) {
        int total = 0;
        int maxSaving = int.MinValue;

        foreach (int[] nut in nuts) {
            int treeDist = Math.Abs(tree[0] - nut[0]) + Math.Abs(tree[1] - nut[1]);
            int squirrelDist = Math.Abs(squirrel[0] - nut[0]) + Math.Abs(squirrel[1] - nut[1]);
            total += 2 * treeDist;
            maxSaving = Math.Max(maxSaving, treeDist - squirrelDist);
        }

        return total - maxSaving;
    }
}
```

```go
func minDistance(height int, width int, tree []int, squirrel []int, nuts [][]int) int {
    abs := func(v int) int {
        if v < 0 {
            return -v
        }
        return v
    }

    total := 0
    maxSaving := math.MinInt32

    for _, nut := range nuts {
        treeDist := abs(tree[0]-nut[0]) + abs(tree[1]-nut[1])
        squirrelDist := abs(squirrel[0]-nut[0]) + abs(squirrel[1]-nut[1])
        total += 2 * treeDist
        if treeDist-squirrelDist > maxSaving {
            maxSaving = treeDist - squirrelDist
        }
    }

    return total - maxSaving
}
```

```kotlin
class Solution {
    fun minDistance(
        height: Int,
        width: Int,
        tree: IntArray,
        squirrel: IntArray,
        nuts: Array<IntArray>,
    ): Int {
        var total = 0
        var maxSaving = Int.MIN_VALUE

        for (nut in nuts) {
            val treeDist = abs(tree[0] - nut[0]) + abs(tree[1] - nut[1])
            val squirrelDist = abs(squirrel[0] - nut[0]) + abs(squirrel[1] - nut[1])
            total += 2 * treeDist
            maxSaving = maxOf(maxSaving, treeDist - squirrelDist)
        }

        return total - maxSaving
    }
}
```

```swift
class Solution {
    func minDistance(
        _ height: Int,
        _ width: Int,
        _ tree: [Int],
        _ squirrel: [Int],
        _ nuts: [[Int]]
    ) -> Int {
        var total = 0
        var maxSaving = Int.min

        for nut in nuts {
            let treeDist = abs(tree[0] - nut[0]) + abs(tree[1] - nut[1])
            let squirrelDist = abs(squirrel[0] - nut[0]) + abs(squirrel[1] - nut[1])
            total += 2 * treeDist
            maxSaving = max(maxSaving, treeDist - squirrelDist)
        }

        return total - maxSaving
    }
}
```

```rust
impl Solution {
    pub fn min_distance(
        height: i32,
        width: i32,
        tree: Vec<i32>,
        squirrel: Vec<i32>,
        nuts: Vec<Vec<i32>>,
    ) -> i32 {
        let mut total = 0;
        let mut max_saving = i32::MIN;

        for nut in nuts {
            let tree_dist = (tree[0] - nut[0]).abs() + (tree[1] - nut[1]).abs();
            let squirrel_dist = (squirrel[0] - nut[0]).abs() + (squirrel[1] - nut[1]).abs();
            total += 2 * tree_dist;
            max_saving = max_saving.max(tree_dist - squirrel_dist);
        }

        total - max_saving
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} tree
     * @param {number[]} squirrel
     * @param {number[][]} nuts
     * @return {number}
     */
    minDistance(
        height: number,
        width: number,
        tree: number[],
        squirrel: number[],
        nuts: number[][],
    ): number {
        let total = 0;
        let maxSaving = -Infinity;

        for (const nut of nuts) {
            const treeDist =
                Math.abs(tree[0] - nut[0]) + Math.abs(tree[1] - nut[1]);
            const squirrelDist =
                Math.abs(squirrel[0] - nut[0]) + Math.abs(squirrel[1] - nut[1]);
            total += 2 * treeDist;
            maxSaving = Math.max(maxSaving, treeDist - squirrelDist);
        }

        return total - maxSaving;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nuts.

---

## Common Pitfalls

### Picking the Nut Closest to the Squirrel

Minimizing `dist(squirrel, nut)` alone is suboptimal because it ignores how much of the tree round trip is saved. A slightly farther nut from the squirrel that is much farther from the tree can yield a larger net saving `dist(tree, nut) - dist(squirrel, nut)`.

### Initializing `maxSaving` to `0`

When the squirrel starts farther from every nut than the tree does, every nut has a negative saving `dist(tree, nut) - dist(squirrel, nut) < 0`. Initializing `maxSaving = 0` would ignore those negative values and undercount the required moves; always initialize `maxSaving` to negative infinity.
