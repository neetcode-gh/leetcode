## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays (Matrices)** - Sliding a fixed-size $3 \times 3$ window across a grid
- **Hash Sets / Bitmasks** - Checking that a set of $9$ integers contains every number from `1` to `9` exactly once
- **Basic Algebra & Symmetry** - Deriving invariant properties of $3 \times 3$ magic squares (line sum = $15$, center = $5$)

---

## 1. Brute Force (Direct Validation)

### Intuition

A $3 \times 3$ magic square must satisfy two conditions: it must contain every integer from `1` to `9` exactly once, and all three rows, all three columns, and both diagonals must have the same sum. Since $1 + 2 + \dots + 9 = 45$ is split equally across three rows, that common sum is always $45 / 3 = 15$.

Because each candidate window has a fixed size of $3 \times 3$, validating a single window takes constant time. We can simply slide a $3 \times 3$ window over every valid top-left corner `(r, c)` and check both conditions directly.

### Algorithm

1. If `grid` has fewer than `3` rows or fewer than `3` columns, return `0`.
2. For each top-left corner `(r, c)` with `0 <= r <= rows - 3` and `0 <= c <= cols - 3`:
    - Scan all 9 cells in the $3 \times 3$ subgrid and verify each value is in `[1, 9]` and not previously seen (using a boolean array or bitmask).
    - Verify that all 3 row sums, all 3 column sums, and both diagonal sums equal `15`.
    - If all checks pass, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numMagicSquaresInside(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])

        def is_magic(r: int, c: int) -> bool:
            seen = [False] * 10
            for i in range(3):
                for j in range(3):
                    v = grid[r + i][c + j]
                    if v < 1 or v > 9 or seen[v]:
                        return False
                    seen[v] = True

            for i in range(3):
                if grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15:
                    return False
                if grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15:
                    return False

            if grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15:
                return False
            if grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15:
                return False

            return True

        res = 0
        for r in range(rows - 2):
            for c in range(cols - 2):
                if is_magic(r, c):
                    res += 1
        return res
```

```java
public class Solution {
    public int numMagicSquaresInside(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (isMagic(grid, r, c)) {
                    res++;
                }
            }
        }
        return res;
    }

    private boolean isMagic(int[][] grid, int r, int c) {
        boolean[] seen = new boolean[10];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int v = grid[r + i][c + j];
                if (v < 1 || v > 9 || seen[v]) {
                    return false;
                }
                seen[v] = true;
            }
        }

        for (int i = 0; i < 3; i++) {
            if (grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15) {
                return false;
            }
            if (grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15) {
                return false;
            }
        }

        if (grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15) {
            return false;
        }
        if (grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15) {
            return false;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    int numMagicSquaresInside(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (isMagic(grid, r, c)) {
                    res++;
                }
            }
        }
        return res;
    }

private:
    bool isMagic(const vector<vector<int>>& grid, int r, int c) {
        bool seen[10] = {};
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int v = grid[r + i][c + j];
                if (v < 1 || v > 9 || seen[v]) {
                    return false;
                }
                seen[v] = true;
            }
        }

        for (int i = 0; i < 3; i++) {
            if (grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15) {
                return false;
            }
            if (grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15) {
                return false;
            }
        }

        if (grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15) {
            return false;
        }
        if (grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15) {
            return false;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numMagicSquaresInside(grid) {
        const rows = grid.length;
        const cols = grid[0].length;

        const isMagic = (r, c) => {
            const seen = new Array(10).fill(false);
            for (let i = 0; i < 3; i++) {
                for (let j = 0; j < 3; j++) {
                    const v = grid[r + i][c + j];
                    if (v < 1 || v > 9 || seen[v]) {
                        return false;
                    }
                    seen[v] = true;
                }
            }

            for (let i = 0; i < 3; i++) {
                if (
                    grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] !==
                    15
                ) {
                    return false;
                }
                if (
                    grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] !==
                    15
                ) {
                    return false;
                }
            }

            if (
                grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] !== 15 ||
                grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] !== 15
            ) {
                return false;
            }
            return true;
        };

        let res = 0;
        for (let r = 0; r + 2 < rows; r++) {
            for (let c = 0; c + 2 < cols; c++) {
                if (isMagic(r, c)) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int NumMagicSquaresInside(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (IsMagic(grid, r, c)) {
                    res++;
                }
            }
        }
        return res;
    }

    private bool IsMagic(int[][] grid, int r, int c) {
        bool[] seen = new bool[10];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int v = grid[r + i][c + j];
                if (v < 1 || v > 9 || seen[v]) {
                    return false;
                }
                seen[v] = true;
            }
        }

        for (int i = 0; i < 3; i++) {
            if (grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15) {
                return false;
            }
            if (grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15) {
                return false;
            }
        }

        if (grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15) {
            return false;
        }
        if (grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15) {
            return false;
        }
        return true;
    }
}
```

```go
func numMagicSquaresInside(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])

    isMagic := func(r, c int) bool {
        var seen [10]bool
        for i := 0; i < 3; i++ {
            for j := 0; j < 3; j++ {
                v := grid[r+i][c+j]
                if v < 1 || v > 9 || seen[v] {
                    return false
                }
                seen[v] = true
            }
        }

        for i := 0; i < 3; i++ {
            if grid[r+i][c]+grid[r+i][c+1]+grid[r+i][c+2] != 15 {
                return false
            }
            if grid[r][c+i]+grid[r+1][c+i]+grid[r+2][c+i] != 15 {
                return false
            }
        }

        if grid[r][c]+grid[r+1][c+1]+grid[r+2][c+2] != 15 {
            return false
        }
        if grid[r][c+2]+grid[r+1][c+1]+grid[r+2][c] != 15 {
            return false
        }
        return true
    }

    res := 0
    for r := 0; r+2 < rows; r++ {
        for c := 0; c+2 < cols; c++ {
            if isMagic(r, c) {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun numMagicSquaresInside(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size

        fun isMagic(r: Int, c: Int): Boolean {
            val seen = BooleanArray(10)
            for (i in 0 until 3) {
                for (j in 0 until 3) {
                    val v = grid[r + i][c + j]
                    if (v < 1 || v > 9 || seen[v]) return false
                    seen[v] = true
                }
            }

            for (i in 0 until 3) {
                if (grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15) {
                    return false
                }
                if (grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15) {
                    return false
                }
            }

            if (grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15) return false
            if (grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15) return false
            return true
        }

        var res = 0
        for (r in 0 until rows - 2) {
            for (c in 0 until cols - 2) {
                if (isMagic(r, c)) res++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func numMagicSquaresInside(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        if rows < 3 || cols < 3 { return 0 }

        func isMagic(_ r: Int, _ c: Int) -> Bool {
            var seen = Array(repeating: false, count: 10)
            for i in 0..<3 {
                for j in 0..<3 {
                    let v = grid[r + i][c + j]
                    if v < 1 || v > 9 || seen[v] { return false }
                    seen[v] = true
                }
            }

            for i in 0..<3 {
                if grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15 {
                    return false
                }
                if grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15 {
                    return false
                }
            }

            if grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15 { return false }
            if grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15 { return false }
            return true
        }

        var res = 0
        for r in 0..<(rows - 2) {
            for c in 0..<(cols - 2) {
                if isMagic(r, c) { res += 1 }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn num_magic_squares_inside(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        if rows < 3 || cols < 3 {
            return 0;
        }

        let is_magic = |r: usize, c: usize| -> bool {
            let mut seen = [false; 10];
            for i in 0..3 {
                for j in 0..3 {
                    let v = grid[r + i][c + j];
                    if !(1..=9).contains(&v) || seen[v as usize] {
                        return false;
                    }
                    seen[v as usize] = true;
                }
            }

            for i in 0..3 {
                if grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] != 15 {
                    return false;
                }
                if grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] != 15 {
                    return false;
                }
            }

            if grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] != 15 {
                return false;
            }
            if grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] != 15 {
                return false;
            }
            true
        };

        let mut res = 0;
        for r in 0..=(rows - 3) {
            for c in 0..=(cols - 3) {
                if is_magic(r, c) {
                    res += 1;
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numMagicSquaresInside(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;

        const isMagic = (r: number, c: number): boolean => {
            const seen: boolean[] = new Array(10).fill(false);
            for (let i = 0; i < 3; i++) {
                for (let j = 0; j < 3; j++) {
                    const v = grid[r + i][c + j];
                    if (v < 1 || v > 9 || seen[v]) {
                        return false;
                    }
                    seen[v] = true;
                }
            }

            for (let i = 0; i < 3; i++) {
                if (
                    grid[r + i][c] + grid[r + i][c + 1] + grid[r + i][c + 2] !==
                    15
                ) {
                    return false;
                }
                if (
                    grid[r][c + i] + grid[r + 1][c + i] + grid[r + 2][c + i] !==
                    15
                ) {
                    return false;
                }
            }

            if (
                grid[r][c] + grid[r + 1][c + 1] + grid[r + 2][c + 2] !== 15 ||
                grid[r][c + 2] + grid[r + 1][c + 1] + grid[r + 2][c] !== 15
            ) {
                return false;
            }
            return true;
        };

        let res = 0;
        for (let r = 0; r + 2 < rows; r++) {
            for (let c = 0; c + 2 < cols; c++) {
                if (isMagic(r, c)) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`. Each $3 \times 3$ subgrid check inspects a constant $9$ cells.

---

## 2. Center Pruning & Border Pattern

### Intuition

Every $3 \times 3$ magic square using `1` through `9` has strong mathematical invariants:
1. Summing the four lines passing through the center cell (middle row, middle column, and both diagonals) gives $4 \times 15 = 60$, which equals the sum of all nine numbers ($45$) plus $3 \times \text{center}$. Therefore, the center cell must always be `5`.
2. Up to rotation and reflection, there is only one $3 \times 3$ magic square (the Lo Shu square), giving $8$ valid configurations in total. Every valid configuration places even numbers (`2, 4, 6, 8`) at the four corners and odd numbers (`1, 3, 7, 9`) at the four edge midpoints.
3. Reading the $8$ border cells clockwise around the center `5` always produces an $8$-digit cyclic shift of `"81672943"` (for rotations) or `"83492761"` (for reflections), starting at an even corner digit.

This allows us to immediately reject any subgrid whose center is not `5` or whose top-left corner is odd, and validate the remaining candidates with a single border string match.

### Algorithm

1. If `rows < 3` or `cols < 3`, return `0`.
2. Define the 8 clockwise border offsets starting from the top-left corner: `(0,0), (0,1), (0,2), (1,2), (2,2), (2,1), (2,0), (1,0)`.
3. For each $3 \times 3$ top-left corner `(r, c)`:
    - If `grid[r + 1][c + 1] != 5` or `grid[r][c] % 2 != 0`, continue immediately.
    - Read the 8 border cells in clockwise order. If any value is outside `[1, 9]`, mark the subgrid invalid.
    - Otherwise, form the 8-character border string `s` and increment `res` if `s` is a substring of `"8167294381672943"` or `"8349276183492761"`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numMagicSquaresInside(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        offsets = ((0, 0), (0, 1), (0, 2), (1, 2), (2, 2), (2, 1), (2, 0), (1, 0))
        fwd = "8167294381672943"
        rev = "8349276183492761"
        res = 0

        for r in range(rows - 2):
            for c in range(cols - 2):
                if grid[r + 1][c + 1] != 5 or grid[r][c] % 2 != 0:
                    continue
                border = []
                valid = True
                for dr, dc in offsets:
                    v = grid[r + dr][c + dc]
                    if v < 1 or v > 9:
                        valid = False
                        break
                    border.append(str(v))
                if valid:
                    s = "".join(border)
                    if s in fwd or s in rev:
                        res += 1

        return res
```

```java
public class Solution {
    public int numMagicSquaresInside(int[][] grid) {
        int rows = grid.length, cols = grid[0].length;
        int[][] offsets = {
            {0, 0}, {0, 1}, {0, 2}, {1, 2},
            {2, 2}, {2, 1}, {2, 0}, {1, 0}
        };
        String fwd = "8167294381672943";
        String rev = "8349276183492761";
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0) {
                    continue;
                }
                char[] border = new char[8];
                boolean valid = true;
                for (int i = 0; i < 8; i++) {
                    int v = grid[r + offsets[i][0]][c + offsets[i][1]];
                    if (v < 1 || v > 9) {
                        valid = false;
                        break;
                    }
                    border[i] = (char) ('0' + v);
                }
                if (valid) {
                    String s = new String(border);
                    if (fwd.contains(s) || rev.contains(s)) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int numMagicSquaresInside(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size();
        const int offsets[8][2] = {
            {0, 0}, {0, 1}, {0, 2}, {1, 2},
            {2, 2}, {2, 1}, {2, 0}, {1, 0}
        };
        const string fwd = "8167294381672943";
        const string rev = "8349276183492761";
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0) {
                    continue;
                }
                string s(8, '0');
                bool valid = true;
                for (int i = 0; i < 8; i++) {
                    int v = grid[r + offsets[i][0]][c + offsets[i][1]];
                    if (v < 1 || v > 9) {
                        valid = false;
                        break;
                    }
                    s[i] = char('0' + v);
                }
                if (valid && (fwd.find(s) != string::npos || rev.find(s) != string::npos)) {
                    res++;
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numMagicSquaresInside(grid) {
        const rows = grid.length;
        const cols = grid[0].length;
        const offsets = [
            [0, 0],
            [0, 1],
            [0, 2],
            [1, 2],
            [2, 2],
            [2, 1],
            [2, 0],
            [1, 0],
        ];
        const fwd = '8167294381672943';
        const rev = '8349276183492761';
        let res = 0;

        for (let r = 0; r + 2 < rows; r++) {
            for (let c = 0; c + 2 < cols; c++) {
                if (grid[r + 1][c + 1] !== 5 || grid[r][c] % 2 !== 0) {
                    continue;
                }
                let s = '';
                let valid = true;
                for (const [dr, dc] of offsets) {
                    const v = grid[r + dr][c + dc];
                    if (v < 1 || v > 9) {
                        valid = false;
                        break;
                    }
                    s += v;
                }
                if (valid && (fwd.includes(s) || rev.includes(s))) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int NumMagicSquaresInside(int[][] grid) {
        int rows = grid.Length, cols = grid[0].Length;
        int[,] offsets = {
            {0, 0}, {0, 1}, {0, 2}, {1, 2},
            {2, 2}, {2, 1}, {2, 0}, {1, 0}
        };
        string fwd = "8167294381672943";
        string rev = "8349276183492761";
        int res = 0;

        for (int r = 0; r + 2 < rows; r++) {
            for (int c = 0; c + 2 < cols; c++) {
                if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0) {
                    continue;
                }
                char[] border = new char[8];
                bool valid = true;
                for (int i = 0; i < 8; i++) {
                    int v = grid[r + offsets[i, 0]][c + offsets[i, 1]];
                    if (v < 1 || v > 9) {
                        valid = false;
                        break;
                    }
                    border[i] = (char)('0' + v);
                }
                if (valid) {
                    string s = new string(border);
                    if (fwd.Contains(s) || rev.Contains(s)) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func numMagicSquaresInside(grid [][]int) int {
    rows, cols := len(grid), len(grid[0])
    offsets := [8][2]int{
        {0, 0}, {0, 1}, {0, 2}, {1, 2},
        {2, 2}, {2, 1}, {2, 0}, {1, 0},
    }
    fwd := "8167294381672943"
    rev := "8349276183492761"
    res := 0

    for r := 0; r+2 < rows; r++ {
        for c := 0; c+2 < cols; c++ {
            if grid[r+1][c+1] != 5 || grid[r][c]%2 != 0 {
                continue
            }
            var border [8]byte
            valid := true
            for i := 0; i < 8; i++ {
                v := grid[r+offsets[i][0]][c+offsets[i][1]]
                if v < 1 || v > 9 {
                    valid = false
                    break
                }
                border[i] = byte('0' + v)
            }
            if valid {
                s := string(border[:])
                if strings.Contains(fwd, s) || strings.Contains(rev, s) {
                    res++
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun numMagicSquaresInside(grid: Array<IntArray>): Int {
        val rows = grid.size
        val cols = grid[0].size
        val offsets = arrayOf(
            intArrayOf(0, 0), intArrayOf(0, 1), intArrayOf(0, 2), intArrayOf(1, 2),
            intArrayOf(2, 2), intArrayOf(2, 1), intArrayOf(2, 0), intArrayOf(1, 0)
        )
        val fwd = "8167294381672943"
        val rev = "8349276183492761"
        var res = 0

        for (r in 0 until rows - 2) {
            for (c in 0 until cols - 2) {
                if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0) continue
                val border = CharArray(8)
                var valid = true
                for (i in 0 until 8) {
                    val v = grid[r + offsets[i][0]][c + offsets[i][1]]
                    if (v < 1 || v > 9) {
                        valid = false
                        break
                    }
                    border[i] = '0' + v
                }
                if (valid) {
                    val s = String(border)
                    if (fwd.contains(s) || rev.contains(s)) {
                        res++
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func numMagicSquaresInside(_ grid: [[Int]]) -> Int {
        let rows = grid.count
        let cols = grid[0].count
        if rows < 3 || cols < 3 { return 0 }

        let offsets = [
            (0, 0), (0, 1), (0, 2), (1, 2),
            (2, 2), (2, 1), (2, 0), (1, 0)
        ]
        let fwd = "8167294381672943"
        let rev = "8349276183492761"
        var res = 0

        for r in 0..<(rows - 2) {
            for c in 0..<(cols - 2) {
                if grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0 {
                    continue
                }
                var s = ""
                var valid = true
                for (dr, dc) in offsets {
                    let v = grid[r + dr][c + dc]
                    if v < 1 || v > 9 {
                        valid = false
                        break
                    }
                    s.append(String(v))
                }
                if valid && (fwd.contains(s) || rev.contains(s)) {
                    res += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn num_magic_squares_inside(grid: Vec<Vec<i32>>) -> i32 {
        let rows = grid.len();
        let cols = grid[0].len();
        if rows < 3 || cols < 3 {
            return 0;
        }

        let offsets = [
            (0, 0), (0, 1), (0, 2), (1, 2),
            (2, 2), (2, 1), (2, 0), (1, 0),
        ];
        let fwd = "8167294381672943";
        let rev = "8349276183492761";
        let mut res = 0;

        for r in 0..=(rows - 3) {
            for c in 0..=(cols - 3) {
                if grid[r + 1][c + 1] != 5 || grid[r][c] % 2 != 0 {
                    continue;
                }
                let mut border = [0u8; 8];
                let mut valid = true;
                for (i, &(dr, dc)) in offsets.iter().enumerate() {
                    let v = grid[r + dr][c + dc];
                    if !(1..=9).contains(&v) {
                        valid = false;
                        break;
                    }
                    border[i] = b'0' + v as u8;
                }
                if valid {
                    if let Ok(s) = std::str::from_utf8(&border) {
                        if fwd.contains(s) || rev.contains(s) {
                            res += 1;
                        }
                    }
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @return {number}
     */
    numMagicSquaresInside(grid: number[][]): number {
        const rows = grid.length;
        const cols = grid[0].length;
        const offsets: [number, number][] = [
            [0, 0],
            [0, 1],
            [0, 2],
            [1, 2],
            [2, 2],
            [2, 1],
            [2, 0],
            [1, 0],
        ];
        const fwd = '8167294381672943';
        const rev = '8349276183492761';
        let res = 0;

        for (let r = 0; r + 2 < rows; r++) {
            for (let c = 0; c + 2 < cols; c++) {
                if (grid[r + 1][c + 1] !== 5 || grid[r][c] % 2 !== 0) {
                    continue;
                }
                let s = '';
                let valid = true;
                for (const [dr, dc] of offsets) {
                    const v = grid[r + dr][c + dc];
                    if (v < 1 || v > 9) {
                        valid = false;
                        break;
                    }
                    s += v;
                }
                if (valid && (fwd.includes(s) || rev.includes(s))) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`. Checking `grid[r + 1][c + 1] == 5` skips most subgrids in a single comparison.

---

## Common Pitfalls

### Forgetting to Verify Distinct Values in `1..9`

Checking only that all rows, columns, and diagonals sum to `15` is not enough. For example, a $3 \times 3$ subgrid filled entirely with `5`s satisfies every sum check, and a grid containing `0` or `10` can also have matching line sums while violating the `1` through `9` distinctness rule.

### Omitting the Even-Corner Check in the Border Pattern

Substrings of `"8167294381672943"` that start at an odd digit (such as `"16729438"`) place odd numbers at the four corners, which does not form a valid magic square. You must verify that the starting corner `grid[r][c]` is even before accepting a border match.

### Underflowing Loop Bounds on Small Grids

When `grid` has fewer than `3` rows or columns, computing `rows - 2` with unsigned integers (such as `usize` in Rust) or creating a half-open range `0..<(rows - 2)` in Swift will underflow or trap at runtime. Always guard with `if rows < 3 || cols < 3` or loop with `r + 2 < rows`.
