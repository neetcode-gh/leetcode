## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Precomputing cumulative row sums for fast range queries
- **Inclusion-Exclusion Principle** - Computing 2D submatrix sums from four prefix rectangles
- **Binary Indexed Tree (Fenwick Tree)** - Using `i & -i` bit manipulation for $O(\log n)$ point updates and prefix sums

---

## 1. Row Prefix Sums

### Intuition

Unlike the immutable version of this problem, updating a cell invalidates any precomputed 2D prefix sums in the entire bottom-right quadrant, which would cost $O(m \cdot n)$ per update. A simple middle ground is to maintain a 1D prefix sum independently for each row. Updating a single cell only affects the prefix sums to its right in that single row ($O(n)$), and answering a region query sums one $O(1)$ slice per row in the query range ($O(m)$).

### Algorithm

1. In the constructor, allocate a `prefix` table of size $m \times (n + 1)$ where `prefix[r][c + 1]` holds the sum of `matrix[r][0..c]`.
2. For `update(row, col, val)`:
   - Compute the current cell value `oldVal = prefix[row][col + 1] - prefix[row][col]`.
   - Compute `diff = val - oldVal`.
   - Add `diff` to `prefix[row][c]` for every column `c` from `col + 1` to `n`.
3. For `sumRegion(row1, col1, row2, col2)`:
   - Initialize `res = 0`.
   - For each row `r` from `row1` to `row2`, add `prefix[r][col2 + 1] - prefix[r][col1]` to `res`.
   - Return `res`.

::tabs-start

```python
class NumMatrix:

    def __init__(self, matrix: List[List[int]]):
        self.rows = len(matrix)
        self.cols = len(matrix[0]) if self.rows else 0
        self.prefix = [[0] * (self.cols + 1) for _ in range(self.rows)]
        for r in range(self.rows):
            for c in range(self.cols):
                self.prefix[r][c + 1] = self.prefix[r][c] + matrix[r][c]

    def update(self, row: int, col: int, val: int) -> None:
        old_val = self.prefix[row][col + 1] - self.prefix[row][col]
        diff = val - old_val
        for c in range(col + 1, self.cols + 1):
            self.prefix[row][c] += diff

    def sumRegion(self, row1: int, col1: int, row2: int, col2: int) -> int:
        res = 0
        for r in range(row1, row2 + 1):
            res += self.prefix[r][col2 + 1] - self.prefix[r][col1]
        return res
```

```java
public class NumMatrix {
    private int rows;
    private int cols;
    private int[][] prefix;

    public NumMatrix(int[][] matrix) {
        rows = matrix.length;
        cols = rows > 0 ? matrix[0].length : 0;
        prefix = new int[rows][cols + 1];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                prefix[r][c + 1] = prefix[r][c] + matrix[r][c];
            }
        }
    }

    public void update(int row, int col, int val) {
        int oldVal = prefix[row][col + 1] - prefix[row][col];
        int diff = val - oldVal;
        for (int c = col + 1; c <= cols; c++) {
            prefix[row][c] += diff;
        }
    }

    public int sumRegion(int row1, int col1, int row2, int col2) {
        int res = 0;
        for (int r = row1; r <= row2; r++) {
            res += prefix[r][col2 + 1] - prefix[r][col1];
        }
        return res;
    }
}
```

```cpp
class NumMatrix {
private:
    int rows, cols;
    vector<vector<int>> prefix;

public:
    NumMatrix(vector<vector<int>>& matrix) {
        rows = matrix.size();
        cols = rows > 0 ? matrix[0].size() : 0;
        prefix.assign(rows, vector<int>(cols + 1, 0));
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                prefix[r][c + 1] = prefix[r][c] + matrix[r][c];
            }
        }
    }

    void update(int row, int col, int val) {
        int oldVal = prefix[row][col + 1] - prefix[row][col];
        int diff = val - oldVal;
        for (int c = col + 1; c <= cols; c++) {
            prefix[row][c] += diff;
        }
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        int res = 0;
        for (int r = row1; r <= row2; r++) {
            res += prefix[r][col2 + 1] - prefix[r][col1];
        }
        return res;
    }
};
```

```javascript
class NumMatrix {
    /**
     * @param {number[][]} matrix
     */
    constructor(matrix) {
        this.rows = matrix.length;
        this.cols = this.rows > 0 ? matrix[0].length : 0;
        this.prefix = Array.from({ length: this.rows }, () =>
            new Array(this.cols + 1).fill(0),
        );
        for (let r = 0; r < this.rows; r++) {
            for (let c = 0; c < this.cols; c++) {
                this.prefix[r][c + 1] = this.prefix[r][c] + matrix[r][c];
            }
        }
    }

    /**
     * @param {number} row
     * @param {number} col
     * @param {number} val
     * @return {void}
     */
    update(row, col, val) {
        const oldVal = this.prefix[row][col + 1] - this.prefix[row][col];
        const diff = val - oldVal;
        for (let c = col + 1; c <= this.cols; c++) {
            this.prefix[row][c] += diff;
        }
    }

    /**
     * @param {number} row1
     * @param {number} col1
     * @param {number} row2
     * @param {number} col2
     * @return {number}
     */
    sumRegion(row1, col1, row2, col2) {
        let res = 0;
        for (let r = row1; r <= row2; r++) {
            res += this.prefix[r][col2 + 1] - this.prefix[r][col1];
        }
        return res;
    }
}
```

```csharp
public class NumMatrix {
    private int rows;
    private int cols;
    private int[,] prefix;

    public NumMatrix(int[][] matrix) {
        rows = matrix.Length;
        cols = rows > 0 ? matrix[0].Length : 0;
        prefix = new int[rows, cols + 1];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                prefix[r, c + 1] = prefix[r, c] + matrix[r][c];
            }
        }
    }

    public void Update(int row, int col, int val) {
        int oldVal = prefix[row, col + 1] - prefix[row, col];
        int diff = val - oldVal;
        for (int c = col + 1; c <= cols; c++) {
            prefix[row, c] += diff;
        }
    }

    public int SumRegion(int row1, int col1, int row2, int col2) {
        int res = 0;
        for (int r = row1; r <= row2; r++) {
            res += prefix[r, col2 + 1] - prefix[r, col1];
        }
        return res;
    }
}
```

```go
type NumMatrix struct {
    rows   int
    cols   int
    prefix [][]int
}

func Constructor(matrix [][]int) NumMatrix {
    rows := len(matrix)
    cols := 0
    if rows > 0 {
        cols = len(matrix[0])
    }
    prefix := make([][]int, rows)
    for r := 0; r < rows; r++ {
        prefix[r] = make([]int, cols+1)
        for c := 0; c < cols; c++ {
            prefix[r][c+1] = prefix[r][c] + matrix[r][c]
        }
    }
    return NumMatrix{rows: rows, cols: cols, prefix: prefix}
}

func (this *NumMatrix) Update(row int, col int, val int) {
    oldVal := this.prefix[row][col+1] - this.prefix[row][col]
    diff := val - oldVal
    for c := col + 1; c <= this.cols; c++ {
        this.prefix[row][c] += diff
    }
}

func (this *NumMatrix) SumRegion(row1 int, col1 int, row2 int, col2 int) int {
    res := 0
    for r := row1; r <= row2; r++ {
        res += this.prefix[r][col2+1] - this.prefix[r][col1]
    }
    return res
}
```

```kotlin
class NumMatrix(matrix: Array<IntArray>) {
    private val rows = matrix.size
    private val cols = if (rows > 0) matrix[0].size else 0
    private val prefix = Array(rows) { IntArray(cols + 1) }

    init {
        for (r in 0 until rows) {
            for (c in 0 until cols) {
                prefix[r][c + 1] = prefix[r][c] + matrix[r][c]
            }
        }
    }

    fun update(row: Int, col: Int, `val`: Int) {
        val oldVal = prefix[row][col + 1] - prefix[row][col]
        val diff = `val` - oldVal
        for (c in col + 1..cols) {
            prefix[row][c] += diff
        }
    }

    fun sumRegion(row1: Int, col1: Int, row2: Int, col2: Int): Int {
        var res = 0
        for (r in row1..row2) {
            res += prefix[r][col2 + 1] - prefix[r][col1]
        }
        return res
    }
}
```

```swift
class NumMatrix {
    private var rows: Int
    private var cols: Int
    private var prefix: [[Int]]

    init(_ matrix: [[Int]]) {
        self.rows = matrix.count
        self.cols = self.rows > 0 ? matrix[0].count : 0
        self.prefix = Array(repeating: Array(repeating: 0, count: self.cols + 1), count: self.rows)
        for r in 0..<self.rows {
            for c in 0..<self.cols {
                self.prefix[r][c + 1] = self.prefix[r][c] + matrix[r][c]
            }
        }
    }

    func update(_ row: Int, _ col: Int, _ val: Int) {
        let oldVal = prefix[row][col + 1] - prefix[row][col]
        let diff = val - oldVal
        for c in (col + 1)...cols {
            prefix[row][c] += diff
        }
    }

    func sumRegion(_ row1: Int, _ col1: Int, _ row2: Int, _ col2: Int) -> Int {
        var res = 0
        for r in row1...row2 {
            res += prefix[r][col2 + 1] - prefix[r][col1]
        }
        return res
    }
}
```

```rust
struct NumMatrix {
    cols: usize,
    prefix: Vec<Vec<i32>>,
}

impl NumMatrix {
    fn new(matrix: Vec<Vec<i32>>) -> Self {
        let rows = matrix.len();
        let cols = if rows > 0 { matrix[0].len() } else { 0 };
        let mut prefix = vec![vec![0; cols + 1]; rows];
        for r in 0..rows {
            for c in 0..cols {
                prefix[r][c + 1] = prefix[r][c] + matrix[r][c];
            }
        }
        NumMatrix { cols, prefix }
    }

    fn update(&mut self, row: i32, col: i32, val: i32) {
        let (r, c0) = (row as usize, col as usize);
        let old_val = self.prefix[r][c0 + 1] - self.prefix[r][c0];
        let diff = val - old_val;
        for c in (c0 + 1)..=self.cols {
            self.prefix[r][c] += diff;
        }
    }

    fn sum_region(&self, row1: i32, col1: i32, row2: i32, col2: i32) -> i32 {
        let mut res = 0;
        for r in row1 as usize..=row2 as usize {
            res += self.prefix[r][col2 as usize + 1] - self.prefix[r][col1 as usize];
        }
        res
    }
}
```

```typescript
class NumMatrix {
    private rows: number;
    private cols: number;
    private prefix: number[][];

    /**
     * @param {number[][]} matrix
     */
    constructor(matrix: number[][]) {
        this.rows = matrix.length;
        this.cols = this.rows > 0 ? matrix[0].length : 0;
        this.prefix = Array.from({ length: this.rows }, () =>
            new Array(this.cols + 1).fill(0),
        );
        for (let r = 0; r < this.rows; r++) {
            for (let c = 0; c < this.cols; c++) {
                this.prefix[r][c + 1] = this.prefix[r][c] + matrix[r][c];
            }
        }
    }

    /**
     * @param {number} row
     * @param {number} col
     * @param {number} val
     * @return {void}
     */
    update(row: number, col: number, val: number): void {
        const oldVal = this.prefix[row][col + 1] - this.prefix[row][col];
        const diff = val - oldVal;
        for (let c = col + 1; c <= this.cols; c++) {
            this.prefix[row][c] += diff;
        }
    }

    /**
     * @param {number} row1
     * @param {number} col1
     * @param {number} row2
     * @param {number} col2
     * @return {number}
     */
    sumRegion(row1: number, col1: number, row2: number, col2: number): number {
        let res = 0;
        for (let r = row1; r <= row2; r++) {
            res += this.prefix[r][col2 + 1] - this.prefix[r][col1];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(m \cdot n)$ for initialization.
  - $O(n)$ for `update`.
  - $O(m)$ for `sumRegion`.
- Space complexity: $O(m \cdot n)$ for the row prefix sum table.

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## 2. 2D Binary Indexed Tree (Fenwick Tree)

### Intuition

A 1D Binary Indexed Tree (Fenwick Tree) supports point updates and prefix sums in $O(\log n)$ time by storing partial sums over power-of-two ranges determined by the lowest set bit (`i & -i`). Extending this structure to two dimensions gives a 2D Fenwick Tree where each cell `bit[i][j]` aggregates a sub-rectangle of height `i & -i` and width `j & -j`. Both point updates and 2D prefix sums take $O(\log m \cdot \log n)$ time, and any arbitrary submatrix sum is recovered via four prefix queries using inclusion-exclusion.

### Algorithm

1. Maintain a 1-indexed 2D Fenwick Tree `bit` of size $(m + 1) \times (n + 1)$ and a copy `nums` of size $m \times n$ initialized to zeros.
2. Define two helper operations on `bit`:
   - `add(r, c, diff)`: Starting from `(r, c)`, advance `i += i & -i` up to `m` and inside that loop advance `j += j & -j` up to `n`, adding `diff` to `bit[i][j]`.
   - `query(r, c)`: Starting from `(r, c)`, decrease `i -= i & -i` while `i > 0` and inside that loop decrease `j -= j & -j` while `j > 0`, summing `bit[i][j]`.
3. In the constructor, call `update(r, c, matrix[r][c])` for every cell `(r, c)`.
4. For `update(row, col, val)`:
   - Compute `diff = val - nums[row][col]`.
   - Update `nums[row][col] = val` and call `add(row + 1, col + 1, diff)`.
5. For `sumRegion(row1, col1, row2, col2)`:
   - Return `query(row2 + 1, col2 + 1) - query(row1, col2 + 1) - query(row2 + 1, col1) + query(row1, col1)`.

::tabs-start

```python
class NumMatrix:

    def __init__(self, matrix: List[List[int]]):
        self.rows = len(matrix)
        self.cols = len(matrix[0]) if self.rows else 0
        self.nums = [[0] * self.cols for _ in range(self.rows)]
        self.bit = [[0] * (self.cols + 1) for _ in range(self.rows + 1)]
        for r in range(self.rows):
            for c in range(self.cols):
                self.update(r, c, matrix[r][c])

    def _add(self, r: int, c: int, diff: int) -> None:
        i = r
        while i <= self.rows:
            j = c
            while j <= self.cols:
                self.bit[i][j] += diff
                j += j & -j
            i += i & -i

    def _query(self, r: int, c: int) -> int:
        total = 0
        i = r
        while i > 0:
            j = c
            while j > 0:
                total += self.bit[i][j]
                j -= j & -j
            i -= i & -i
        return total

    def update(self, row: int, col: int, val: int) -> None:
        diff = val - self.nums[row][col]
        if diff == 0:
            return
        self.nums[row][col] = val
        self._add(row + 1, col + 1, diff)

    def sumRegion(self, row1: int, col1: int, row2: int, col2: int) -> int:
        return (
            self._query(row2 + 1, col2 + 1)
            - self._query(row1, col2 + 1)
            - self._query(row2 + 1, col1)
            + self._query(row1, col1)
        )
```

```java
public class NumMatrix {
    private int rows;
    private int cols;
    private int[][] nums;
    private int[][] bit;

    public NumMatrix(int[][] matrix) {
        rows = matrix.length;
        cols = rows > 0 ? matrix[0].length : 0;
        nums = new int[rows][cols];
        bit = new int[rows + 1][cols + 1];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                update(r, c, matrix[r][c]);
            }
        }
    }

    private void add(int r, int c, int diff) {
        for (int i = r; i <= rows; i += i & -i) {
            for (int j = c; j <= cols; j += j & -j) {
                bit[i][j] += diff;
            }
        }
    }

    private int query(int r, int c) {
        int total = 0;
        for (int i = r; i > 0; i -= i & -i) {
            for (int j = c; j > 0; j -= j & -j) {
                total += bit[i][j];
            }
        }
        return total;
    }

    public void update(int row, int col, int val) {
        int diff = val - nums[row][col];
        if (diff == 0) {
            return;
        }
        nums[row][col] = val;
        add(row + 1, col + 1, diff);
    }

    public int sumRegion(int row1, int col1, int row2, int col2) {
        return query(row2 + 1, col2 + 1)
            - query(row1, col2 + 1)
            - query(row2 + 1, col1)
            + query(row1, col1);
    }
}
```

```cpp
class NumMatrix {
private:
    int rows, cols;
    vector<vector<int>> nums;
    vector<vector<int>> bit;

    void add(int r, int c, int diff) {
        for (int i = r; i <= rows; i += i & -i) {
            for (int j = c; j <= cols; j += j & -j) {
                bit[i][j] += diff;
            }
        }
    }

    int query(int r, int c) {
        int total = 0;
        for (int i = r; i > 0; i -= i & -i) {
            for (int j = c; j > 0; j -= j & -j) {
                total += bit[i][j];
            }
        }
        return total;
    }

public:
    NumMatrix(vector<vector<int>>& matrix) {
        rows = matrix.size();
        cols = rows > 0 ? matrix[0].size() : 0;
        nums.assign(rows, vector<int>(cols, 0));
        bit.assign(rows + 1, vector<int>(cols + 1, 0));
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                update(r, c, matrix[r][c]);
            }
        }
    }

    void update(int row, int col, int val) {
        int diff = val - nums[row][col];
        if (diff == 0) {
            return;
        }
        nums[row][col] = val;
        add(row + 1, col + 1, diff);
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        return query(row2 + 1, col2 + 1)
            - query(row1, col2 + 1)
            - query(row2 + 1, col1)
            + query(row1, col1);
    }
};
```

```javascript
class NumMatrix {
    /**
     * @param {number[][]} matrix
     */
    constructor(matrix) {
        this.rows = matrix.length;
        this.cols = this.rows > 0 ? matrix[0].length : 0;
        this.nums = Array.from({ length: this.rows }, () =>
            new Array(this.cols).fill(0),
        );
        this.bit = Array.from({ length: this.rows + 1 }, () =>
            new Array(this.cols + 1).fill(0),
        );
        for (let r = 0; r < this.rows; r++) {
            for (let c = 0; c < this.cols; c++) {
                this.update(r, c, matrix[r][c]);
            }
        }
    }

    add(r, c, diff) {
        for (let i = r; i <= this.rows; i += i & -i) {
            for (let j = c; j <= this.cols; j += j & -j) {
                this.bit[i][j] += diff;
            }
        }
    }

    query(r, c) {
        let total = 0;
        for (let i = r; i > 0; i -= i & -i) {
            for (let j = c; j > 0; j -= j & -j) {
                total += this.bit[i][j];
            }
        }
        return total;
    }

    /**
     * @param {number} row
     * @param {number} col
     * @param {number} val
     * @return {void}
     */
    update(row, col, val) {
        const diff = val - this.nums[row][col];
        if (diff === 0) return;
        this.nums[row][col] = val;
        this.add(row + 1, col + 1, diff);
    }

    /**
     * @param {number} row1
     * @param {number} col1
     * @param {number} row2
     * @param {number} col2
     * @return {number}
     */
    sumRegion(row1, col1, row2, col2) {
        return (
            this.query(row2 + 1, col2 + 1) -
            this.query(row1, col2 + 1) -
            this.query(row2 + 1, col1) +
            this.query(row1, col1)
        );
    }
}
```

```csharp
public class NumMatrix {
    private int rows;
    private int cols;
    private int[,] nums;
    private int[,] bit;

    public NumMatrix(int[][] matrix) {
        rows = matrix.Length;
        cols = rows > 0 ? matrix[0].Length : 0;
        nums = new int[rows, cols];
        bit = new int[rows + 1, cols + 1];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                Update(r, c, matrix[r][c]);
            }
        }
    }

    private void Add(int r, int c, int diff) {
        for (int i = r; i <= rows; i += i & -i) {
            for (int j = c; j <= cols; j += j & -j) {
                bit[i, j] += diff;
            }
        }
    }

    private int Query(int r, int c) {
        int total = 0;
        for (int i = r; i > 0; i -= i & -i) {
            for (int j = c; j > 0; j -= j & -j) {
                total += bit[i, j];
            }
        }
        return total;
    }

    public void Update(int row, int col, int val) {
        int diff = val - nums[row, col];
        if (diff == 0) {
            return;
        }
        nums[row, col] = val;
        Add(row + 1, col + 1, diff);
    }

    public int SumRegion(int row1, int col1, int row2, int col2) {
        return Query(row2 + 1, col2 + 1)
            - Query(row1, col2 + 1)
            - Query(row2 + 1, col1)
            + Query(row1, col1);
    }
}
```

```go
type NumMatrix struct {
    rows int
    cols int
    nums [][]int
    bit  [][]int
}

func Constructor(matrix [][]int) NumMatrix {
    rows := len(matrix)
    cols := 0
    if rows > 0 {
        cols = len(matrix[0])
    }
    nums := make([][]int, rows)
    for r := 0; r < rows; r++ {
        nums[r] = make([]int, cols)
    }
    bit := make([][]int, rows+1)
    for r := 0; r <= rows; r++ {
        bit[r] = make([]int, cols+1)
    }
    nm := NumMatrix{rows: rows, cols: cols, nums: nums, bit: bit}
    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            nm.Update(r, c, matrix[r][c])
        }
    }
    return nm
}

func (this *NumMatrix) add(r, c, diff int) {
    for i := r; i <= this.rows; i += i & -i {
        for j := c; j <= this.cols; j += j & -j {
            this.bit[i][j] += diff
        }
    }
}

func (this *NumMatrix) query(r, c int) int {
    total := 0
    for i := r; i > 0; i -= i & -i {
        for j := c; j > 0; j -= j & -j {
            total += this.bit[i][j]
        }
    }
    return total
}

func (this *NumMatrix) Update(row int, col int, val int) {
    diff := val - this.nums[row][col]
    if diff == 0 {
        return
    }
    this.nums[row][col] = val
    this.add(row+1, col+1, diff)
}

func (this *NumMatrix) SumRegion(row1 int, col1 int, row2 int, col2 int) int {
    return this.query(row2+1, col2+1) -
        this.query(row1, col2+1) -
        this.query(row2+1, col1) +
        this.query(row1, col1)
}
```

```kotlin
class NumMatrix(matrix: Array<IntArray>) {
    private val rows = matrix.size
    private val cols = if (rows > 0) matrix[0].size else 0
    private val nums = Array(rows) { IntArray(cols) }
    private val bit = Array(rows + 1) { IntArray(cols + 1) }

    init {
        for (r in 0 until rows) {
            for (c in 0 until cols) {
                update(r, c, matrix[r][c])
            }
        }
    }

    private fun add(r: Int, c: Int, diff: Int) {
        var i = r
        while (i <= rows) {
            var j = c
            while (j <= cols) {
                bit[i][j] += diff
                j += j and -j
            }
            i += i and -i
        }
    }

    private fun query(r: Int, c: Int): Int {
        var total = 0
        var i = r
        while (i > 0) {
            var j = c
            while (j > 0) {
                total += bit[i][j]
                j -= j and -j
            }
            i -= i and -i
        }
        return total
    }

    fun update(row: Int, col: Int, `val`: Int) {
        val diff = `val` - nums[row][col]
        if (diff == 0) return
        nums[row][col] = `val`
        add(row + 1, col + 1, diff)
    }

    fun sumRegion(row1: Int, col1: Int, row2: Int, col2: Int): Int {
        return query(row2 + 1, col2 + 1) -
            query(row1, col2 + 1) -
            query(row2 + 1, col1) +
            query(row1, col1)
    }
}
```

```swift
class NumMatrix {
    private var rows: Int
    private var cols: Int
    private var nums: [[Int]]
    private var bit: [[Int]]

    init(_ matrix: [[Int]]) {
        self.rows = matrix.count
        self.cols = self.rows > 0 ? matrix[0].count : 0
        self.nums = Array(repeating: Array(repeating: 0, count: self.cols), count: self.rows)
        self.bit = Array(repeating: Array(repeating: 0, count: self.cols + 1), count: self.rows + 1)
        for r in 0..<self.rows {
            for c in 0..<self.cols {
                update(r, c, matrix[r][c])
            }
        }
    }

    private func add(_ r: Int, _ c: Int, _ diff: Int) {
        var i = r
        while i <= rows {
            var j = c
            while j <= cols {
                bit[i][j] += diff
                j += j & -j
            }
            i += i & -i
        }
    }

    private func query(_ r: Int, _ c: Int) -> Int {
        var total = 0
        var i = r
        while i > 0 {
            var j = c
            while j > 0 {
                total += bit[i][j]
                j -= j & -j
            }
            i -= i & -i
        }
        return total
    }

    func update(_ row: Int, _ col: Int, _ val: Int) {
        let diff = val - nums[row][col]
        if diff == 0 { return }
        nums[row][col] = val
        add(row + 1, col + 1, diff)
    }

    func sumRegion(_ row1: Int, _ col1: Int, _ row2: Int, _ col2: Int) -> Int {
        return query(row2 + 1, col2 + 1)
            - query(row1, col2 + 1)
            - query(row2 + 1, col1)
            + query(row1, col1)
    }
}
```

```rust
struct NumMatrix {
    rows: usize,
    cols: usize,
    nums: Vec<Vec<i32>>,
    bit: Vec<Vec<i32>>,
}

impl NumMatrix {
    fn new(matrix: Vec<Vec<i32>>) -> Self {
        let rows = matrix.len();
        let cols = if rows > 0 { matrix[0].len() } else { 0 };
        let mut nm = NumMatrix {
            rows,
            cols,
            nums: vec![vec![0; cols]; rows],
            bit: vec![vec![0; cols + 1]; rows + 1],
        };
        for r in 0..rows {
            for c in 0..cols {
                nm.update(r as i32, c as i32, matrix[r][c]);
            }
        }
        nm
    }

    fn add(&mut self, r: usize, c: usize, diff: i32) {
        let mut i = r;
        while i <= self.rows {
            let mut j = c;
            while j <= self.cols {
                self.bit[i][j] += diff;
                j += j & j.wrapping_neg();
            }
            i += i & i.wrapping_neg();
        }
    }

    fn query(&self, r: usize, c: usize) -> i32 {
        let mut total = 0;
        let mut i = r;
        while i > 0 {
            let mut j = c;
            while j > 0 {
                total += self.bit[i][j];
                j -= j & j.wrapping_neg();
            }
            i -= i & i.wrapping_neg();
        }
        total
    }

    fn update(&mut self, row: i32, col: i32, val: i32) {
        let (r, c) = (row as usize, col as usize);
        let diff = val - self.nums[r][c];
        if diff == 0 {
            return;
        }
        self.nums[r][c] = val;
        self.add(r + 1, c + 1, diff);
    }

    fn sum_region(&self, row1: i32, col1: i32, row2: i32, col2: i32) -> i32 {
        let (r1, c1, r2, c2) = (row1 as usize, col1 as usize, row2 as usize, col2 as usize);
        self.query(r2 + 1, c2 + 1)
            - self.query(r1, c2 + 1)
            - self.query(r2 + 1, c1)
            + self.query(r1, c1)
    }
}
```

```typescript
class NumMatrix {
    private rows: number;
    private cols: number;
    private nums: number[][];
    private bit: number[][];

    /**
     * @param {number[][]} matrix
     */
    constructor(matrix: number[][]) {
        this.rows = matrix.length;
        this.cols = this.rows > 0 ? matrix[0].length : 0;
        this.nums = Array.from({ length: this.rows }, () =>
            new Array(this.cols).fill(0),
        );
        this.bit = Array.from({ length: this.rows + 1 }, () =>
            new Array(this.cols + 1).fill(0),
        );
        for (let r = 0; r < this.rows; r++) {
            for (let c = 0; c < this.cols; c++) {
                this.update(r, c, matrix[r][c]);
            }
        }
    }

    private add(r: number, c: number, diff: number): void {
        for (let i = r; i <= this.rows; i += i & -i) {
            for (let j = c; j <= this.cols; j += j & -j) {
                this.bit[i][j] += diff;
            }
        }
    }

    private query(r: number, c: number): number {
        let total = 0;
        for (let i = r; i > 0; i -= i & -i) {
            for (let j = c; j > 0; j -= j & -j) {
                total += this.bit[i][j];
            }
        }
        return total;
    }

    /**
     * @param {number} row
     * @param {number} col
     * @param {number} val
     * @return {void}
     */
    update(row: number, col: number, val: number): void {
        const diff = val - this.nums[row][col];
        if (diff === 0) return;
        this.nums[row][col] = val;
        this.add(row + 1, col + 1, diff);
    }

    /**
     * @param {number} row1
     * @param {number} col1
     * @param {number} row2
     * @param {number} col2
     * @return {number}
     */
    sumRegion(row1: number, col1: number, row2: number, col2: number): number {
        return (
            this.query(row2 + 1, col2 + 1) -
            this.query(row1, col2 + 1) -
            this.query(row2 + 1, col1) +
            this.query(row1, col1)
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(m \cdot n \cdot \log m \cdot \log n)$ for initialization.
  - $O(\log m \cdot \log n)$ for `update`.
  - $O(\log m \cdot \log n)$ for `sumRegion`.
- Space complexity: $O(m \cdot n)$ for the Fenwick Tree and stored cell values.

> Where $m$ is the number of rows and $n$ is the number of columns in `matrix`.

---

## Common Pitfalls

### Passing `val` Instead of the Delta to the Fenwick Tree

A Binary Indexed Tree applies additive deltas rather than overwriting a cell directly. Passing `val` instead of `val - nums[row][col]` corrupts every prefix sum covering `(row, col)`. Always track the previous cell value and propagate only the difference.

### Mixing 0-Based and 1-Based Indices

Fenwick Trees require 1-based indexing because `0 & -0 == 0` causes an infinite loop. Shifting `(row, col)` to `(row + 1, col + 1)` on updates while forgetting the offset in inclusion-exclusion (`query(row2 + 1, col2 + 1) - query(row1, col2 + 1) - query(row2 + 1, col1) + query(row1, col1)`) leads to off-by-one answers.

### Forgetting to Re-add the Top-Left Corner in Inclusion-Exclusion

Subtracting both the top strip `query(row1, col2 + 1)` and the left strip `query(row2 + 1, col1)` removes the overlapping top-left rectangle `query(row1, col1)` twice. You must add `query(row1, col1)` back once to get the exact region sum.
