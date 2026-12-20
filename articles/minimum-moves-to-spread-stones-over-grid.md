## Prerequisites

- **Manhattan Distance** — Finding the shortest path length when each move changes one coordinate by one
- **Bitmask Dynamic Programming** — Recording a subset of positions with an integer

---

## 1. Bitmask Dynamic Programming

### Intuition

We have nine stones and nine cells. A cell with three stones can supply two others, and a cell with no stones needs exactly one. Make a list of extra stones, repeating the same coordinates for each extra copy, and a list of empty cells. These lists have the same length.

Why can we leave one stone in every occupied cell? Suppose a stone moves from cell A to an occupied cell B, while the original stone at B moves to C. We could leave B's stone in place and send the stone from A straight to C. The shortest path from A to C costs at most as much as the route through B. Repeating this shortcut leaves only trips from surplus cells to empty cells.

Each trip costs the Manhattan distance between its endpoints. Stones may pass through occupied cells, so one trip never blocks another. All that remains is choosing where to send each extra stone.

For `[[2,1,0],[1,1,1],[0,1,2]]`, the extras start at opposite corners, and the other two corners are empty. Either assignment costs two moves per stone, so the answer is four.

### Algorithm

1. Collect the coordinates of the extra stones and the empty cells. Let $h$ be the number of empty cells.
2. Store the minimum cost of filling a given subset of cells in `dp[mask]`. Initialize `dp[0]` to zero and all other entries to a value larger than any possible cost.
3. Process masks in increasing order, stopping before the full mask. If a mask has $t$ set bits, we have already placed the first $t$ extras. Take the next one, `extras[t]`.
4. For each empty cell whose bit is clear, set that bit and minimize the new state's cost using the current cost plus the trip's Manhattan distance.
5. Return the value for the full mask.

::tabs-start

```python
class Solution:
    def minimumMoves(self, grid: List[List[int]]) -> int:
        extras, holes = [], []
        for i in range(3):
            for j in range(3):
                if grid[i][j] == 0:
                    holes.append((i, j))
                extras.extend([(i, j)] * (grid[i][j] - 1))

        size = 1 << len(holes)
        dp = [100] * size
        dp[0] = 0
        for mask in range(size - 1):
            x, y = extras[mask.bit_count()]
            for j, (u, v) in enumerate(holes):
                if mask & (1 << j):
                    continue
                nxt = mask | (1 << j)
                dp[nxt] = min(dp[nxt], dp[mask] + abs(x - u) + abs(y - v))
        return dp[-1]
```

```java
class Solution {
    public int minimumMoves(int[][] grid) {
        List<Integer> extras = new ArrayList<>();
        List<Integer> holes = new ArrayList<>();
        for (int i = 0; i < 9; ++i) {
            int stones = grid[i / 3][i % 3];
            if (stones == 0) holes.add(i);
            for (int k = 1; k < stones; ++k) extras.add(i);
        }
        int size = 1 << holes.size();
        int[] dp = new int[size];
        Arrays.fill(dp, 100);
        dp[0] = 0;
        for (int mask = 0; mask < size - 1; ++mask) {
            int a = extras.get(Integer.bitCount(mask));
            for (int j = 0; j < holes.size(); ++j) {
                if ((mask & (1 << j)) != 0) continue;
                int b = holes.get(j);
                int dist = Math.abs(a / 3 - b / 3) + Math.abs(a % 3 - b % 3);
                int next = mask | (1 << j);
                dp[next] = Math.min(dp[next], dp[mask] + dist);
            }
        }
        return dp[size - 1];
    }
}
```

```cpp
class Solution {
public:
    int minimumMoves(vector<vector<int>>& grid) {
        vector<int> extras, holes;
        for (int i = 0; i < 9; ++i) {
            int stones = grid[i / 3][i % 3];
            if (stones == 0) holes.push_back(i);
            for (int k = 1; k < stones; ++k) extras.push_back(i);
        }
        int size = 1 << holes.size();
        vector<int> dp(size, 100);
        dp[0] = 0;
        for (int mask = 0; mask < size - 1; ++mask) {
            int a = extras[__builtin_popcount(mask)];
            for (int j = 0; j < holes.size(); ++j) {
                if ((mask & (1 << j)) != 0) continue;
                int b = holes[j];
                int dist = abs(a / 3 - b / 3) + abs(a % 3 - b % 3);
                int next = mask | (1 << j);
                dp[next] = min(dp[next], dp[mask] + dist);
            }
        }
        return dp[size - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumMoves(grid) {
        const extras = [],
            holes = [];
        for (let i = 0; i < 9; i++) {
            const stones = grid[Math.floor(i / 3)][i % 3];
            if (stones === 0) holes.push(i);
            for (let k = 1; k < stones; k++) extras.push(i);
        }
        const size = 1 << holes.length;
        const dp = Array(size).fill(100);
        dp[0] = 0;
        for (let mask = 0; mask < size - 1; mask++) {
            let used = 0;
            for (let k = mask; k; k &= k - 1) used++;
            const a = extras[used];
            for (let j = 0; j < holes.length; j++) {
                if (mask & (1 << j)) continue;
                const b = holes[j];
                const dist =
                    Math.abs(Math.floor(a / 3) - Math.floor(b / 3)) +
                    Math.abs((a % 3) - (b % 3));
                const next = mask | (1 << j);
                dp[next] = Math.min(dp[next], dp[mask] + dist);
            }
        }
        return dp[size - 1];
    }
}
```

```csharp
public class Solution {
    public int MinimumMoves(int[][] grid) {
        List<int> extras = new List<int>();
        List<int> holes = new List<int>();
        for (int i = 0; i < 9; ++i) {
            int stones = grid[i / 3][i % 3];
            if (stones == 0) holes.Add(i);
            for (int k = 1; k < stones; ++k) extras.Add(i);
        }
        int size = 1 << holes.Count;
        int[] dp = new int[size];
        for (int i = 0; i < size; i++) dp[i] = 100;
        dp[0] = 0;
        for (int mask = 0; mask < size - 1; ++mask) {
            int used = 0;
            for (int k = mask; k != 0; k &= k - 1) used++;
            int a = extras[used];
            for (int j = 0; j < holes.Count; ++j) {
                if ((mask & (1 << j)) != 0) continue;
                int b = holes[j];
                int dist = Math.Abs(a / 3 - b / 3) + Math.Abs(a % 3 - b % 3);
                int next = mask | (1 << j);
                dp[next] = Math.Min(dp[next], dp[mask] + dist);
            }
        }
        return dp[size - 1];
    }
}
```

```go
func minimumMoves(grid [][]int) int {
    extras, holes := []int{}, []int{}
    for i := 0; i < 9; i++ {
        stones := grid[i/3][i%3]
        if stones == 0 { holes = append(holes, i) }
        for k := 1; k < stones; k++ { extras = append(extras, i) }
    }
    abs := func(x int) int {
        if x < 0 { return -x }
        return x
    }
    size := 1 << len(holes)
    dp := make([]int, size)
    for i := 1; i < size; i++ { dp[i] = 100 }
    for mask := 0; mask < size-1; mask++ {
        a := extras[bits.OnesCount(uint(mask))]
        for j, b := range holes {
            if mask & (1 << j) != 0 { continue }
            dist := abs(a/3-b/3) + abs(a%3-b%3)
            next := mask | (1 << j)
            if dp[mask] + dist < dp[next] {
                dp[next] = dp[mask] + dist
            }
        }
    }
    return dp[size-1]
}
```

```kotlin
class Solution {
    fun minimumMoves(grid: Array<IntArray>): Int {
        val extras = mutableListOf<Int>()
        val holes = mutableListOf<Int>()
        for (i in 0 until 9) {
            val stones = grid[i / 3][i % 3]
            if (stones == 0) holes.add(i)
            for (k in 1 until stones) extras.add(i)
        }
        val size = 1 shl holes.size
        val dp = IntArray(size) { 100 }
        dp[0] = 0
        for (mask in 0 until size - 1) {
            val a = extras[Integer.bitCount(mask)]
            for (j in holes.indices) {
                if ((mask and (1 shl j)) != 0) continue
                val b = holes[j]
                val distance = abs(a / 3 - b / 3) + abs(a % 3 - b % 3)
                val next = mask or (1 shl j)
                dp[next] = minOf(dp[next], dp[mask] + distance)
            }
        }
        return dp.last()
    }
}
```

```swift
class Solution {
    func minimumMoves(_ grid: [[Int]]) -> Int {
        var extras = [Int](), holes = [Int]()
        for i in 0..<9 {
            let stones = grid[i / 3][i % 3]
            if stones == 0 { holes.append(i) }
            if stones > 1 {
                extras.append(contentsOf: repeatElement(i, count: stones - 1))
            }
        }
        let size = 1 << holes.count
        var dp = Array(repeating: 100, count: size)
        dp[0] = 0
        for mask in 0..<(size - 1) {
            let a = extras[mask.nonzeroBitCount]
            for (j, b) in holes.enumerated() {
                if mask & (1 << j) != 0 { continue }
                let dist = abs(a / 3 - b / 3) + abs(a % 3 - b % 3)
                let next = mask | (1 << j)
                dp[next] = min(dp[next], dp[mask] + dist)
            }
        }
        return dp[size - 1]
    }
}
```

```rust
impl Solution {
    pub fn minimum_moves(grid: Vec<Vec<i32>>) -> i32 {
        let mut extras = Vec::new();
        let mut holes = Vec::new();
        for i in 0..9 {
            let stones = grid[i / 3][i % 3];
            if stones == 0 { holes.push(i as i32); }
            for _ in 1..stones { extras.push(i as i32); }
        }
        let size = 1_usize << holes.len();
        let mut dp = vec![100; size];
        dp[0] = 0;
        for mask in 0..size - 1 {
            let a = extras[mask.count_ones() as usize];
            for (j, &b) in holes.iter().enumerate() {
                if mask & (1 << j) != 0 { continue; }
                let dist = (a / 3 - b / 3).abs() + (a % 3 - b % 3).abs();
                let next = mask | (1 << j);
                dp[next] = dp[next].min(dp[mask] + dist);
            }
        }
        dp[size - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    minimumMoves(grid: number[][]): number {
        const extras: number[] = [],
            holes: number[] = [];
        for (let i = 0; i < 9; i++) {
            const stones = grid[Math.floor(i / 3)][i % 3];
            if (stones === 0) holes.push(i);
            for (let k = 1; k < stones; k++) extras.push(i);
        }
        const size = 1 << holes.length;
        const dp = Array(size).fill(100);
        dp[0] = 0;
        for (let mask = 0; mask < size - 1; mask++) {
            let used = 0;
            for (let k = mask; k; k &= k - 1) used++;
            const a = extras[used];
            for (let j = 0; j < holes.length; j++) {
                if (mask & (1 << j)) continue;
                const b = holes[j];
                const dist =
                    Math.abs(Math.floor(a / 3) - Math.floor(b / 3)) +
                    Math.abs((a % 3) - (b % 3));
                const next = mask | (1 << j);
                dp[next] = Math.min(dp[next], dp[mask] + dist);
            }
        }
        return dp[size - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- There are $2^h$ masks, each with up to $h$ choices. The DP takes $O(h 2^h)$ time.
- The table uses $O(2^h)$ space. On this grid, $h \leq 8$, so there are at most 256 entries.

---

## Common Pitfalls

### Recording Only One Extra per Cell

A cell holding nine stones contributes eight entries to `extras`. Record one coordinate per movable stone.

### Processing the Full Mask

At the full mask all extras have destinations. Looking up the next extra would be out of bounds. Skipping this transition also handles an already balanced grid, where the answer is `dp[0]`.
