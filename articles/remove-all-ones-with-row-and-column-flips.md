## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR Properties** - Understanding that toggling is XOR with `1`, XOR is commutative and associative, and flipping twice cancels out
- **2D Matrix Traversal** - Iterating over rows and columns to verify structural invariants

---

## 1. Row Pattern Matching

### Intuition

Flipping the same row or column twice has no net effect, and the order of flips does not matter because toggling is just bitwise XOR. Therefore, any valid sequence of operations applies at most one flip to each row and at most one flip to each column.

Suppose we can turn the entire matrix into all `0`s. After performing the necessary column flips so that row `0` becomes all `0`s (or all `1`s), every other row must also become either all `0`s or all `1`s so that a single optional row flip can clear it. Reversing those column flips means that in the original matrix, every row must be either **identical** to `grid[0]` or the **exact bitwise complement** of `grid[0]`.

### Algorithm

1. Construct `inverted`, the bitwise complement of `grid[0]` where `inverted[j] = 1 - grid[0][j]`.
2. Iterate through each `row` in `grid`:
    - Check whether `row` matches `grid[0]` at every column, or matches `inverted` at every column.
    - If neither matches, return `false`.
3. If every row matches one of the two patterns, return `true`.

::tabs-start

```python
class Solution:
    def removeOnes(self, grid: List[List[int]]) -> bool:
        pattern = grid[0]
        inverted = [1 - val for val in pattern]

        for row in grid:
            if row != pattern and row != inverted:
                return False

        return True
```

```java
class Solution {
    public boolean removeOnes(int[][] grid) {
        int n = grid[0].length;
        int[] pattern = grid[0];
        int[] inverted = new int[n];
        for (int j = 0; j < n; j++) {
            inverted[j] = 1 - pattern[j];
        }

        for (int[] row : grid) {
            if (!Arrays.equals(row, pattern) && !Arrays.equals(row, inverted)) {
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
    bool removeOnes(vector<vector<int>>& grid) {
        int n = grid[0].size();
        const vector<int>& pattern = grid[0];
        vector<int> inverted(n);
        for (int j = 0; j < n; j++) {
            inverted[j] = 1 - pattern[j];
        }

        for (const auto& row : grid) {
            if (row != pattern && row != inverted) {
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
     * @param {number[][]} grid
     * @return {boolean}
     */
    removeOnes(grid) {
        const n = grid[0].length;
        const pattern = grid[0];
        const inverted = pattern.map((val) => 1 - val);

        for (const row of grid) {
            let same = true;
            let opposite = true;
            for (let j = 0; j < n; j++) {
                if (row[j] !== pattern[j]) same = false;
                if (row[j] !== inverted[j]) opposite = false;
            }
            if (!same && !opposite) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool RemoveOnes(int[][] grid) {
        int n = grid[0].Length;
        int[] pattern = grid[0];
        int[] inverted = new int[n];
        for (int j = 0; j < n; j++) {
            inverted[j] = 1 - pattern[j];
        }

        foreach (int[] row in grid) {
            bool same = true, opposite = true;
            for (int j = 0; j < n; j++) {
                if (row[j] != pattern[j]) same = false;
                if (row[j] != inverted[j]) opposite = false;
            }
            if (!same && !opposite) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func removeOnes(grid [][]int) bool {
    n := len(grid[0])
    pattern := grid[0]
    inverted := make([]int, n)
    for j := 0; j < n; j++ {
        inverted[j] = 1 - pattern[j]
    }

    for _, row := range grid {
        same, opposite := true, true
        for j := 0; j < n; j++ {
            if row[j] != pattern[j] {
                same = false
            }
            if row[j] != inverted[j] {
                opposite = false
            }
        }
        if !same && !opposite {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun removeOnes(grid: Array<IntArray>): Boolean {
        val pattern = grid[0]
        val inverted = IntArray(pattern.size) { 1 - pattern[it] }

        for (row in grid) {
            if (!row.contentEquals(pattern) && !row.contentEquals(inverted)) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func removeOnes(_ grid: [[Int]]) -> Bool {
        let pattern = grid[0]
        let inverted = pattern.map { 1 - $0 }

        for row in grid {
            if row != pattern && row != inverted {
                return false
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn remove_ones(grid: Vec<Vec<i32>>) -> bool {
        let pattern = &grid[0];
        let inverted: Vec<i32> = pattern.iter().map(|&val| 1 - val).collect();

        for row in &grid {
            if row != pattern && row != &inverted {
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
     * @param {number[][]} grid
     * @return {boolean}
     */
    removeOnes(grid: number[][]): boolean {
        const n = grid[0].length;
        const pattern = grid[0];
        const inverted = pattern.map((val) => 1 - val);

        for (const row of grid) {
            let same = true;
            let opposite = true;
            for (let j = 0; j < n; j++) {
                if (row[j] !== pattern[j]) same = false;
                if (row[j] !== inverted[j]) opposite = false;
            }
            if (!same && !opposite) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. XOR Invariant (Space Optimized)

### Intuition

We do not need to allocate an auxiliary `inverted` array. For any row `row`, comparing its first element `row[0]` with `grid[0][0]` immediately tells us whether `row` must match `grid[0]` (`flipped = 0`) or its complement (`flipped = 1`):

`flipped = row[0] ^ grid[0][0]`

Every subsequent entry `row[j]` must then equal `grid[0][j] ^ flipped`. Equivalently, `row[j] ^ row[0] ^ grid[0][j] ^ grid[0][0] == 0` for all cells, which verifies the condition in $O(1)$ extra space without mutating the input matrix.

### Algorithm

1. Iterate through each `row` in `grid` (starting from index `1`, since row `0` always matches itself):
    - Compute `flipped = row[0] ^ grid[0][0]`.
    - For each column `j` from `1` to `n - 1`:
        - If `row[j] != (grid[0][j] ^ flipped)`, return `false`.
2. Return `true`.

::tabs-start

```python
class Solution:
    def removeOnes(self, grid: List[List[int]]) -> bool:
        for i in range(1, len(grid)):
            flipped = grid[i][0] ^ grid[0][0]
            for j in range(1, len(grid[0])):
                if grid[i][j] != (grid[0][j] ^ flipped):
                    return False
        return True
```

```java
class Solution {
    public boolean removeOnes(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        for (int i = 1; i < m; i++) {
            int flipped = grid[i][0] ^ grid[0][0];
            for (int j = 1; j < n; j++) {
                if (grid[i][j] != (grid[0][j] ^ flipped)) {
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
    bool removeOnes(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        for (int i = 1; i < m; i++) {
            int flipped = grid[i][0] ^ grid[0][0];
            for (int j = 1; j < n; j++) {
                if (grid[i][j] != (grid[0][j] ^ flipped)) {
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
     * @param {number[][]} grid
     * @return {boolean}
     */
    removeOnes(grid) {
        const m = grid.length;
        const n = grid[0].length;
        for (let i = 1; i < m; i++) {
            const flipped = grid[i][0] ^ grid[0][0];
            for (let j = 1; j < n; j++) {
                if (grid[i][j] !== (grid[0][j] ^ flipped)) {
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
    public bool RemoveOnes(int[][] grid) {
        int m = grid.Length, n = grid[0].Length;
        for (int i = 1; i < m; i++) {
            int flipped = grid[i][0] ^ grid[0][0];
            for (int j = 1; j < n; j++) {
                if (grid[i][j] != (grid[0][j] ^ flipped)) {
                    return false;
                }
            }
        }
        return true;
    }
}
```

```go
func removeOnes(grid [][]int) bool {
    m, n := len(grid), len(grid[0])
    for i := 1; i < m; i++ {
        flipped := grid[i][0] ^ grid[0][0]
        for j := 1; j < n; j++ {
            if grid[i][j] != (grid[0][j] ^ flipped) {
                return false
            }
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun removeOnes(grid: Array<IntArray>): Boolean {
        val m = grid.size
        val n = grid[0].size
        for (i in 1 until m) {
            val flipped = grid[i][0] xor grid[0][0]
            for (j in 1 until n) {
                if (grid[i][j] != (grid[0][j] xor flipped)) {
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
    func removeOnes(_ grid: [[Int]]) -> Bool {
        let m = grid.count
        let n = grid[0].count
        for i in 1..<m {
            let flipped = grid[i][0] ^ grid[0][0]
            for j in 1..<n {
                if grid[i][j] != (grid[0][j] ^ flipped) {
                    return false
                }
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn remove_ones(grid: Vec<Vec<i32>>) -> bool {
        let m = grid.len();
        let n = grid[0].len();
        for i in 1..m {
            let flipped = grid[i][0] ^ grid[0][0];
            for j in 1..n {
                if grid[i][j] != (grid[0][j] ^ flipped) {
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
     * @param {number[][]} grid
     * @return {boolean}
     */
    removeOnes(grid: number[][]): boolean {
        const m = grid.length;
        const n = grid[0].length;
        for (let i = 1; i < m; i++) {
            const flipped = grid[i][0] ^ grid[0][0];
            for (let j = 1; j < n; j++) {
                if (grid[i][j] !== (grid[0][j] ^ flipped)) {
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

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## Common Pitfalls

### Operator Precedence Between `!=` and `^`

In Java, C++, C#, JavaScript, TypeScript, and Rust, `!=` has higher precedence than bitwise XOR `^`. Writing `grid[i][j] != grid[0][j] ^ flipped` parses as `(grid[i][j] != grid[0][j]) ^ flipped`, which either fails to compile or produces wrong results. Always parenthesize the XOR expression: `grid[i][j] != (grid[0][j] ^ flipped)`.

### Assuming Even Total Ones Is Sufficient

While a $2 \times 2$ matrix with one `1` fails parity, an even count of `1`s does not guarantee a solution. For example, `[[1, 0, 0], [0, 1, 0]]` has an even number of `1`s, yet row `1` is neither equal to nor the complement of row `0`, so it cannot be cleared.

### Comparing Array References Instead of Contents

In Java, JavaScript, TypeScript, C#, and Kotlin, comparing two row arrays directly with `==` or `!=` checks object reference equality rather than element-by-element equality. Use `Arrays.equals`, `contentEquals`, or an explicit column loop instead.
