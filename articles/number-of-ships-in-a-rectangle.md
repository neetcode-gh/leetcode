## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Divide and Conquer** - Recursively partitioning a 2D search space into smaller non-overlapping sub-rectangles
- **Binary Search / 2D Space Partitioning (Quadtrees)** - Halving coordinate ranges cleanly without overlapping boundaries
- **Recursion & Pruning** - Terminating empty branches early to stay within strict API call budgets

---

## 1. Divide and Conquer (4-Way Quadrant Split)

### Intuition

A $1001 \times 1001$ grid has over a million integer points, so checking points one by one would far exceed the limit of `400` calls to `hasShips`. However, there are at most `10` ships in the entire rectangle, which means almost every sub-rectangle is empty. Using a quadtree-style divide and conquer, we first check if the current rectangle contains any ship at all; if not, we prune the entire region immediately. Otherwise, if the rectangle has shrunk to a single point, we found `1` ship; if not, we split it into four disjoint quadrants and sum their counts.

### Algorithm

1. If `bottomLeft.x > topRight.x` or `bottomLeft.y > topRight.y`, the rectangle is invalid, so return `0`.
2. Call `sea.hasShips(topRight, bottomLeft)`. If it returns `false`, prune this branch and return `0`.
3. If `bottomLeft.x == topRight.x` and `bottomLeft.y == topRight.y`, the rectangle is a single integer point confirmed to contain a ship, so return `1`.
4. Compute midpoints `midX = (bottomLeft.x + topRight.x) / 2` and `midY = (bottomLeft.y + topRight.y) / 2`.
5. Recursively count ships in the four disjoint quadrants and return their sum:
   - Bottom-left: `(bottomLeft.x, bottomLeft.y)` to `(midX, midY)`
   - Top-right: `(midX + 1, midY + 1)` to `(topRight.x, topRight.y)`
   - Top-left: `(bottomLeft.x, midY + 1)` to `(midX, topRight.y)`
   - Bottom-right: `(midX + 1, bottomLeft.y)` to `(topRight.x, midY)`

::tabs-start

```python
class Solution:
    def countShips(self, sea: 'Sea', topRight: 'Point', bottomLeft: 'Point') -> int:
        if bottomLeft.x > topRight.x or bottomLeft.y > topRight.y:
            return 0
        if not sea.hasShips(topRight, bottomLeft):
            return 0
        if bottomLeft.x == topRight.x and bottomLeft.y == topRight.y:
            return 1

        mid_x = (bottomLeft.x + topRight.x) // 2
        mid_y = (bottomLeft.y + topRight.y) // 2

        return (
            self.countShips(sea, Point(mid_x, mid_y), bottomLeft)
            + self.countShips(sea, topRight, Point(mid_x + 1, mid_y + 1))
            + self.countShips(sea, Point(mid_x, topRight.y), Point(bottomLeft.x, mid_y + 1))
            + self.countShips(sea, Point(topRight.x, mid_y), Point(mid_x + 1, bottomLeft.y))
        )
```

```java
public class Solution {
    public int countShips(Sea sea, int[] topRight, int[] bottomLeft) {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0;
        }
        if (!sea.hasShips(topRight, bottomLeft)) {
            return 0;
        }
        if (bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1]) {
            return 1;
        }

        int midX = (bottomLeft[0] + topRight[0]) / 2;
        int midY = (bottomLeft[1] + topRight[1]) / 2;

        return countShips(sea, new int[] {midX, midY}, bottomLeft)
            + countShips(sea, topRight, new int[] {midX + 1, midY + 1})
            + countShips(sea, new int[] {midX, topRight[1]}, new int[] {bottomLeft[0], midY + 1})
            + countShips(sea, new int[] {topRight[0], midY}, new int[] {midX + 1, bottomLeft[1]});
    }
}
```

```cpp
class Solution {
    int dfs(Sea& sea, vector<int> topRight, vector<int> bottomLeft) {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0;
        }
        if (!sea.hasShips(topRight, bottomLeft)) {
            return 0;
        }
        if (bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1]) {
            return 1;
        }

        int midX = (bottomLeft[0] + topRight[0]) / 2;
        int midY = (bottomLeft[1] + topRight[1]) / 2;

        return dfs(sea, {midX, midY}, bottomLeft)
            + dfs(sea, topRight, {midX + 1, midY + 1})
            + dfs(sea, {midX, topRight[1]}, {bottomLeft[0], midY + 1})
            + dfs(sea, {topRight[0], midY}, {midX + 1, bottomLeft[1]});
    }

public:
    int countShips(Sea sea, vector<int> topRight, vector<int> bottomLeft) {
        return dfs(sea, topRight, bottomLeft);
    }
};
```

```javascript
class Solution {
    /**
     * @param {Sea} sea
     * @param {integer[]} topRight
     * @param {integer[]} bottomLeft
     * @return {integer}
     */
    countShips(sea, topRight, bottomLeft) {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0;
        }
        if (!sea.hasShips(topRight, bottomLeft)) {
            return 0;
        }
        if (bottomLeft[0] === topRight[0] && bottomLeft[1] === topRight[1]) {
            return 1;
        }

        const midX = Math.floor((bottomLeft[0] + topRight[0]) / 2);
        const midY = Math.floor((bottomLeft[1] + topRight[1]) / 2);

        return (
            this.countShips(sea, [midX, midY], bottomLeft) +
            this.countShips(sea, topRight, [midX + 1, midY + 1]) +
            this.countShips(sea, [midX, topRight[1]], [bottomLeft[0], midY + 1]) +
            this.countShips(sea, [topRight[0], midY], [midX + 1, bottomLeft[1]])
        );
    }
}
```

```csharp
public class Solution {
    public int CountShips(Sea sea, int[] topRight, int[] bottomLeft) {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0;
        }
        if (!sea.HasShips(topRight, bottomLeft)) {
            return 0;
        }
        if (bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1]) {
            return 1;
        }

        int midX = (bottomLeft[0] + topRight[0]) / 2;
        int midY = (bottomLeft[1] + topRight[1]) / 2;

        return CountShips(sea, new int[] { midX, midY }, bottomLeft)
            + CountShips(sea, topRight, new int[] { midX + 1, midY + 1 })
            + CountShips(sea, new int[] { midX, topRight[1] }, new int[] { bottomLeft[0], midY + 1 })
            + CountShips(sea, new int[] { topRight[0], midY }, new int[] { midX + 1, bottomLeft[1] });
    }
}
```

```go
func countShips(sea *Sea, topRight, bottomLeft []int) int {
    if bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1] {
        return 0
    }
    if !sea.HasShips(topRight, bottomLeft) {
        return 0
    }
    if bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1] {
        return 1
    }

    midX := (bottomLeft[0] + topRight[0]) / 2
    midY := (bottomLeft[1] + topRight[1]) / 2

    return countShips(sea, []int{midX, midY}, bottomLeft) +
        countShips(sea, topRight, []int{midX + 1, midY + 1}) +
        countShips(sea, []int{midX, topRight[1]}, []int{bottomLeft[0], midY + 1}) +
        countShips(sea, []int{topRight[0], midY}, []int{midX + 1, bottomLeft[1]})
}
```

```kotlin
class Solution {
    fun countShips(sea: Sea, topRight: IntArray, bottomLeft: IntArray): Int {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0
        }
        if (!sea.hasShips(topRight, bottomLeft)) {
            return 0
        }
        if (bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1]) {
            return 1
        }

        val midX = (bottomLeft[0] + topRight[0]) / 2
        val midY = (bottomLeft[1] + topRight[1]) / 2

        return countShips(sea, intArrayOf(midX, midY), bottomLeft) +
            countShips(sea, topRight, intArrayOf(midX + 1, midY + 1)) +
            countShips(sea, intArrayOf(midX, topRight[1]), intArrayOf(bottomLeft[0], midY + 1)) +
            countShips(sea, intArrayOf(topRight[0], midY), intArrayOf(midX + 1, bottomLeft[1]))
    }
}
```

```swift
class Solution {
    func countShips(_ sea: Sea, _ topRight: [Int], _ bottomLeft: [Int]) -> Int {
        if bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1] {
            return 0
        }
        if !sea.hasShips(topRight, bottomLeft) {
            return 0
        }
        if bottomLeft[0] == topRight[0] && bottomLeft[1] == topRight[1] {
            return 1
        }

        let midX = (bottomLeft[0] + topRight[0]) / 2
        let midY = (bottomLeft[1] + topRight[1]) / 2

        return countShips(sea, [midX, midY], bottomLeft)
            + countShips(sea, topRight, [midX + 1, midY + 1])
            + countShips(sea, [midX, topRight[1]], [bottomLeft[0], midY + 1])
            + countShips(sea, [topRight[0], midY], [midX + 1, bottomLeft[1]])
    }
}
```

```rust
impl Solution {
    pub fn count_ships(sea: &Sea, top_right: Vec<i32>, bottom_left: Vec<i32>) -> i32 {
        if bottom_left[0] > top_right[0] || bottom_left[1] > top_right[1] {
            return 0;
        }
        if !sea.has_ships(&top_right, &bottom_left) {
            return 0;
        }
        if bottom_left[0] == top_right[0] && bottom_left[1] == top_right[1] {
            return 1;
        }

        let mid_x = (bottom_left[0] + top_right[0]) / 2;
        let mid_y = (bottom_left[1] + top_right[1]) / 2;

        Self::count_ships(sea, vec![mid_x, mid_y], bottom_left.clone())
            + Self::count_ships(sea, top_right.clone(), vec![mid_x + 1, mid_y + 1])
            + Self::count_ships(sea, vec![mid_x, top_right[1]], vec![bottom_left[0], mid_y + 1])
            + Self::count_ships(sea, vec![top_right[0], mid_y], vec![mid_x + 1, bottom_left[1]])
    }
}
```

```typescript
class Solution {
    /**
     * @param {Sea} sea
     * @param {number[]} topRight
     * @param {number[]} bottomLeft
     * @return {number}
     */
    countShips(sea: Sea, topRight: number[], bottomLeft: number[]): number {
        if (bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]) {
            return 0;
        }
        if (!sea.hasShips(topRight, bottomLeft)) {
            return 0;
        }
        if (bottomLeft[0] === topRight[0] && bottomLeft[1] === topRight[1]) {
            return 1;
        }

        const midX = Math.floor((bottomLeft[0] + topRight[0]) / 2);
        const midY = Math.floor((bottomLeft[1] + topRight[1]) / 2);

        return (
            this.countShips(sea, [midX, midY], bottomLeft) +
            this.countShips(sea, topRight, [midX + 1, midY + 1]) +
            this.countShips(sea, [midX, topRight[1]], [bottomLeft[0], midY + 1]) +
            this.countShips(sea, [topRight[0], midY], [midX + 1, bottomLeft[1]])
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S \cdot \log(\max(M, N)))$
- Space complexity: $O(\log(\max(M, N)))$ for the recursion stack.

> Where $S$ is the number of ships in the rectangle ($S \le 10$), $M$ is the width of the rectangle, and $N$ is the height of the rectangle.

---

## 2. Divide and Conquer (2-Way Binary Split with Pruning)

### Intuition

Instead of splitting every region into four quadrants, we can bisect the rectangle along its longer dimension into two guaranteed non-empty halves. This enables an important API-call optimization: whenever we enter a split, we already know the parent rectangle contains at least one ship. If the first half turns out to contain `0` ships, then the second half is mathematically guaranteed to contain at least one ship, so we can skip calling `hasShips` on the second half completely.

### Algorithm

1. Define a helper `dfs(x1, y1, x2, y2, knownHasShip)` that counts ships in the rectangle from `(x1, y1)` to `(x2, y2)`:
   - If `knownHasShip` is `false` and `sea.hasShips([x2, y2], [x1, y1])` is `false`, return `0`.
   - If `x1 == x2` and `y1 == y2`, return `1` (the single cell is guaranteed to hold a ship).
   - If `x2 - x1 >= y2 - y1`, split vertically at `midX = (x1 + x2) / 2`:
     - Compute `left = dfs(x1, y1, midX, y2, false)`.
     - Compute `right = dfs(midX + 1, y1, x2, y2, left == 0)`.
     - Return `left + right`.
   - Otherwise, split horizontally at `midY = (y1 + y2) / 2`:
     - Compute `bottom = dfs(x1, y1, x2, midY, false)`.
     - Compute `top = dfs(x1, midY + 1, x2, y2, bottom == 0)`.
     - Return `bottom + top`.
2. Return `dfs(bottomLeft.x, bottomLeft.y, topRight.x, topRight.y, false)`.

::tabs-start

```python
class Solution:
    def countShips(self, sea: 'Sea', topRight: 'Point', bottomLeft: 'Point') -> int:
        def dfs(x1: int, y1: int, x2: int, y2: int, known_has_ship: bool) -> int:
            if not known_has_ship and not sea.hasShips(Point(x2, y2), Point(x1, y1)):
                return 0
            if x1 == x2 and y1 == y2:
                return 1

            if x2 - x1 >= y2 - y1:
                mid_x = (x1 + x2) // 2
                left = dfs(x1, y1, mid_x, y2, False)
                right = dfs(mid_x + 1, y1, x2, y2, left == 0)
                return left + right
            else:
                mid_y = (y1 + y2) // 2
                bottom = dfs(x1, y1, x2, mid_y, False)
                top = dfs(x1, mid_y + 1, x2, y2, bottom == 0)
                return bottom + top

        return dfs(bottomLeft.x, bottomLeft.y, topRight.x, topRight.y, False)
```

```java
public class Solution {
    public int countShips(Sea sea, int[] topRight, int[] bottomLeft) {
        return dfs(sea, bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false);
    }

    private int dfs(Sea sea, int x1, int y1, int x2, int y2, boolean knownHasShip) {
        if (!knownHasShip && !sea.hasShips(new int[] {x2, y2}, new int[] {x1, y1})) {
            return 0;
        }
        if (x1 == x2 && y1 == y2) {
            return 1;
        }

        if (x2 - x1 >= y2 - y1) {
            int midX = (x1 + x2) / 2;
            int left = dfs(sea, x1, y1, midX, y2, false);
            int right = dfs(sea, midX + 1, y1, x2, y2, left == 0);
            return left + right;
        } else {
            int midY = (y1 + y2) / 2;
            int bottom = dfs(sea, x1, y1, x2, midY, false);
            int top = dfs(sea, x1, midY + 1, x2, y2, bottom == 0);
            return bottom + top;
        }
    }
}
```

```cpp
class Solution {
    int dfs(Sea& sea, int x1, int y1, int x2, int y2, bool knownHasShip) {
        if (!knownHasShip && !sea.hasShips({x2, y2}, {x1, y1})) {
            return 0;
        }
        if (x1 == x2 && y1 == y2) {
            return 1;
        }

        if (x2 - x1 >= y2 - y1) {
            int midX = (x1 + x2) / 2;
            int left = dfs(sea, x1, y1, midX, y2, false);
            int right = dfs(sea, midX + 1, y1, x2, y2, left == 0);
            return left + right;
        } else {
            int midY = (y1 + y2) / 2;
            int bottom = dfs(sea, x1, y1, x2, midY, false);
            int top = dfs(sea, x1, midY + 1, x2, y2, bottom == 0);
            return bottom + top;
        }
    }

public:
    int countShips(Sea sea, vector<int> topRight, vector<int> bottomLeft) {
        return dfs(sea, bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false);
    }
};
```

```javascript
class Solution {
    /**
     * @param {Sea} sea
     * @param {integer[]} topRight
     * @param {integer[]} bottomLeft
     * @return {integer}
     */
    countShips(sea, topRight, bottomLeft) {
        const dfs = (x1, y1, x2, y2, knownHasShip) => {
            if (!knownHasShip && !sea.hasShips([x2, y2], [x1, y1])) {
                return 0;
            }
            if (x1 === x2 && y1 === y2) {
                return 1;
            }

            if (x2 - x1 >= y2 - y1) {
                const midX = Math.floor((x1 + x2) / 2);
                const left = dfs(x1, y1, midX, y2, false);
                const right = dfs(midX + 1, y1, x2, y2, left === 0);
                return left + right;
            } else {
                const midY = Math.floor((y1 + y2) / 2);
                const bottom = dfs(x1, y1, x2, midY, false);
                const top = dfs(x1, midY + 1, x2, y2, bottom === 0);
                return bottom + top;
            }
        };

        return dfs(bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false);
    }
}
```

```csharp
public class Solution {
    public int CountShips(Sea sea, int[] topRight, int[] bottomLeft) {
        return Dfs(sea, bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false);
    }

    private int Dfs(Sea sea, int x1, int y1, int x2, int y2, bool knownHasShip) {
        if (!knownHasShip && !sea.HasShips(new int[] { x2, y2 }, new int[] { x1, y1 })) {
            return 0;
        }
        if (x1 == x2 && y1 == y2) {
            return 1;
        }

        if (x2 - x1 >= y2 - y1) {
            int midX = (x1 + x2) / 2;
            int left = Dfs(sea, x1, y1, midX, y2, false);
            int right = Dfs(sea, midX + 1, y1, x2, y2, left == 0);
            return left + right;
        } else {
            int midY = (y1 + y2) / 2;
            int bottom = Dfs(sea, x1, y1, x2, midY, false);
            int top = Dfs(sea, x1, midY + 1, x2, y2, bottom == 0);
            return bottom + top;
        }
    }
}
```

```go
func countShips(sea *Sea, topRight, bottomLeft []int) int {
    var dfs func(x1, y1, x2, y2 int, knownHasShip bool) int
    dfs = func(x1, y1, x2, y2 int, knownHasShip bool) int {
        if !knownHasShip && !sea.HasShips([]int{x2, y2}, []int{x1, y1}) {
            return 0
        }
        if x1 == x2 && y1 == y2 {
            return 1
        }

        if x2-x1 >= y2-y1 {
            midX := (x1 + x2) / 2
            left := dfs(x1, y1, midX, y2, false)
            right := dfs(midX+1, y1, x2, y2, left == 0)
            return left + right
        } else {
            midY := (y1 + y2) / 2
            bottom := dfs(x1, y1, x2, midY, false)
            top := dfs(x1, midY+1, x2, y2, bottom == 0)
            return bottom + top
        }
    }

    return dfs(bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false)
}
```

```kotlin
class Solution {
    fun countShips(sea: Sea, topRight: IntArray, bottomLeft: IntArray): Int {
        fun dfs(x1: Int, y1: Int, x2: Int, y2: Int, knownHasShip: Boolean): Int {
            if (!knownHasShip && !sea.hasShips(intArrayOf(x2, y2), intArrayOf(x1, y1))) {
                return 0
            }
            if (x1 == x2 && y1 == y2) {
                return 1
            }

            return if (x2 - x1 >= y2 - y1) {
                val midX = (x1 + x2) / 2
                val left = dfs(x1, y1, midX, y2, false)
                val right = dfs(midX + 1, y1, x2, y2, left == 0)
                left + right
            } else {
                val midY = (y1 + y2) / 2
                val bottom = dfs(x1, y1, x2, midY, false)
                val top = dfs(x1, midY + 1, x2, y2, bottom == 0)
                bottom + top
            }
        }

        return dfs(bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false)
    }
}
```

```swift
class Solution {
    func countShips(_ sea: Sea, _ topRight: [Int], _ bottomLeft: [Int]) -> Int {
        func dfs(_ x1: Int, _ y1: Int, _ x2: Int, _ y2: Int, _ knownHasShip: Bool) -> Int {
            if !knownHasShip && !sea.hasShips([x2, y2], [x1, y1]) {
                return 0
            }
            if x1 == x2 && y1 == y2 {
                return 1
            }

            if x2 - x1 >= y2 - y1 {
                let midX = (x1 + x2) / 2
                let left = dfs(x1, y1, midX, y2, false)
                let right = dfs(midX + 1, y1, x2, y2, left == 0)
                return left + right
            } else {
                let midY = (y1 + y2) / 2
                let bottom = dfs(x1, y1, x2, midY, false)
                let top = dfs(x1, midY + 1, x2, y2, bottom == 0)
                return bottom + top
            }
        }

        return dfs(bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false)
    }
}
```

```rust
impl Solution {
    pub fn count_ships(sea: &Sea, top_right: Vec<i32>, bottom_left: Vec<i32>) -> i32 {
        fn dfs(sea: &Sea, x1: i32, y1: i32, x2: i32, y2: i32, known_has_ship: bool) -> i32 {
            if !known_has_ship && !sea.has_ships(&[x2, y2], &[x1, y1]) {
                return 0;
            }
            if x1 == x2 && y1 == y2 {
                return 1;
            }

            if x2 - x1 >= y2 - y1 {
                let mid_x = (x1 + x2) / 2;
                let left = dfs(sea, x1, y1, mid_x, y2, false);
                let right = dfs(sea, mid_x + 1, y1, x2, y2, left == 0);
                left + right
            } else {
                let mid_y = (y1 + y2) / 2;
                let bottom = dfs(sea, x1, y1, x2, mid_y, false);
                let top = dfs(sea, x1, mid_y + 1, x2, y2, bottom == 0);
                bottom + top
            }
        }

        dfs(sea, bottom_left[0], bottom_left[1], top_right[0], top_right[1], false)
    }
}
```

```typescript
class Solution {
    /**
     * @param {Sea} sea
     * @param {number[]} topRight
     * @param {number[]} bottomLeft
     * @return {number}
     */
    countShips(sea: Sea, topRight: number[], bottomLeft: number[]): number {
        const dfs = (
            x1: number,
            y1: number,
            x2: number,
            y2: number,
            knownHasShip: boolean,
        ): number => {
            if (!knownHasShip && !sea.hasShips([x2, y2], [x1, y1])) {
                return 0;
            }
            if (x1 === x2 && y1 === y2) {
                return 1;
            }

            if (x2 - x1 >= y2 - y1) {
                const midX = Math.floor((x1 + x2) / 2);
                const left = dfs(x1, y1, midX, y2, false);
                const right = dfs(midX + 1, y1, x2, y2, left === 0);
                return left + right;
            } else {
                const midY = Math.floor((y1 + y2) / 2);
                const bottom = dfs(x1, y1, x2, midY, false);
                const top = dfs(x1, midY + 1, x2, y2, bottom === 0);
                return bottom + top;
            }
        };

        return dfs(bottomLeft[0], bottomLeft[1], topRight[0], topRight[1], false);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S \cdot \log(M \cdot N))$
- Space complexity: $O(\log(M \cdot N))$ for the recursion stack.

> Where $S$ is the number of ships in the rectangle ($S \le 10$), $M$ is the width of the rectangle, and $N$ is the height of the rectangle.

---

## Common Pitfalls

### Overlapping Sub-Rectangle Boundaries

Because `hasShips` includes ships on the boundary, using `midX` as both the right edge of the left sub-rectangle and the left edge of the right sub-rectangle double-counts any ship lying on `x = midX` (and can cause infinite recursion on width-2 rectangles). Always partition cleanly into `[x1, midX]` and `[midX + 1, x2]` (and `[y1, midY]` and `[midY + 1, y2]`).

### Swapping `topRight` and `bottomLeft` Arguments

`sea.hasShips(topRight, bottomLeft)` takes `topRight` as its **first** parameter and `bottomLeft` as its **second** parameter, which is the reverse of the typical `(min, max)` order. Passing `(bottomLeft, topRight)` causes every call to return `false` or throw an invalid-bounds error.

### Checking `hasShips` Before Checking Invalid Bounds

In the 4-way split, when `x1 == x2` or `y1 == y2`, `midX + 1 > x2` or `midY + 1 > y2` creates an empty/inverted sub-rectangle. Always guard with `bottomLeft[0] > topRight[0] || bottomLeft[1] > topRight[1]` **before** calling `sea.hasShips` so you neither waste API calls nor pass invalid coordinates.
