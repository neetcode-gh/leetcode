## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays / Matrices** - Creating and indexing rows and columns in a two-dimensional array
- **Integer Division and Modulo Arithmetic** - Mapping a 1D index $i$ to 2D row-major coordinates $(\lfloor i / n \rfloor, i \bmod n)$
- **Dimension Validation** - Checking that the element count matches the target grid size $m \times n$ before allocating

---

## 1. Simulation

### Intuition

A 1D array can be reshaped into an $m \times n$ matrix if and only if its length equals $m \times n$; otherwise, we immediately return an empty matrix. When the sizes match, we simply walk through the matrix row by row and column by column, pulling the next element from `original` using a running index `idx`.

### Algorithm

1. If `m * n != len(original)`, return an empty 2D array.
2. Initialize the result matrix `res` and a linear pointer `idx = 0`.
3. For each row `r` from `0` to `m - 1`:
   - For each column `c` from `0` to `n - 1`:
     - Place `original[idx]` at `res[r][c]` and increment `idx`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def construct2DArray(self, original: List[int], m: int, n: int) -> List[List[int]]:
        if m * n != len(original):
            return []

        res = []
        idx = 0
        for r in range(m):
            row = []
            for c in range(n):
                row.append(original[idx])
                idx += 1
            res.append(row)
        return res
```

```java
public class Solution {
    public int[][] construct2DArray(int[] original, int m, int n) {
        if (m * n != original.length) {
            return new int[0][];
        }

        int[][] res = new int[m][n];
        int idx = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                res[r][c] = original[idx++];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> construct2DArray(vector<int>& original, int m, int n) {
        if (m * n != original.size()) {
            return {};
        }

        vector<vector<int>> res(m, vector<int>(n));
        int idx = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                res[r][c] = original[idx++];
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} original
     * @param {number} m
     * @param {number} n
     * @return {number[][]}
     */
    construct2DArray(original, m, n) {
        if (m * n !== original.length) {
            return [];
        }

        const res = [];
        let idx = 0;
        for (let r = 0; r < m; r++) {
            const row = [];
            for (let c = 0; c < n; c++) {
                row.push(original[idx++]);
            }
            res.push(row);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] Construct2DArray(int[] original, int m, int n) {
        if (m * n != original.Length) {
            return new int[0][];
        }

        int[][] res = new int[m][];
        int idx = 0;
        for (int r = 0; r < m; r++) {
            res[r] = new int[n];
            for (int c = 0; c < n; c++) {
                res[r][c] = original[idx++];
            }
        }
        return res;
    }
}
```

```go
func construct2DArray(original []int, m int, n int) [][]int {
    if m*n != len(original) {
        return [][]int{}
    }

    res := make([][]int, m)
    idx := 0
    for r := 0; r < m; r++ {
        res[r] = make([]int, n)
        for c := 0; c < n; c++ {
            res[r][c] = original[idx]
            idx++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun construct2DArray(original: IntArray, m: Int, n: Int): Array<IntArray> {
        if (m * n != original.size) {
            return arrayOf()
        }

        val res = Array(m) { IntArray(n) }
        var idx = 0
        for (r in 0 until m) {
            for (c in 0 until n) {
                res[r][c] = original[idx++]
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func construct2DArray(_ original: [Int], _ m: Int, _ n: Int) -> [[Int]] {
        if m * n != original.count {
            return []
        }

        var res = [[Int]]()
        var idx = 0
        for _ in 0..<m {
            var row = [Int]()
            for _ in 0..<n {
                row.append(original[idx])
                idx += 1
            }
            res.append(row)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn construct2_d_array(original: Vec<i32>, m: i32, n: i32) -> Vec<Vec<i32>> {
        let (m, n) = (m as usize, n as usize);
        if m * n != original.len() {
            return vec![];
        }

        let mut res = Vec::with_capacity(m);
        let mut idx = 0;
        for _ in 0..m {
            let mut row = Vec::with_capacity(n);
            for _ in 0..n {
                row.push(original[idx]);
                idx += 1;
            }
            res.push(row);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} original
     * @param {number} m
     * @param {number} n
     * @return {number[][]}
     */
    construct2DArray(original: number[], m: number, n: number): number[][] {
        if (m * n !== original.length) {
            return [];
        }

        const res: number[][] = [];
        let idx = 0;
        for (let r = 0; r < m; r++) {
            const row: number[] = [];
            for (let c = 0; c < n; c++) {
                row.push(original[idx++]);
            }
            res.push(row);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$ for the output array.

> Where $m$ and $n$ are the number of rows and columns of the output matrix.

---

## 2. Math

### Intuition

Because the matrix is filled in row-major order with $n$ elements per row, every $n$ consecutive elements in `original` form one complete row. Therefore, the element at 1D index `i` belongs to row `i // n` and column `i % n`, allowing us to populate the entire matrix in a single loop over `original`.

### Algorithm

1. If `m * n != len(original)`, return an empty 2D array.
2. Allocate an $m \times n$ 2D array `res`.
3. For each index `i` from `0` to `len(original) - 1`:
   - Set `res[i // n][i % n] = original[i]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def construct2DArray(self, original: List[int], m: int, n: int) -> List[List[int]]:
        if m * n != len(original):
            return []

        res = [[0] * n for _ in range(m)]
        for i in range(len(original)):
            res[i // n][i % n] = original[i]
        return res
```

```java
public class Solution {
    public int[][] construct2DArray(int[] original, int m, int n) {
        if (m * n != original.length) {
            return new int[0][];
        }

        int[][] res = new int[m][n];
        for (int i = 0; i < original.length; i++) {
            res[i / n][i % n] = original[i];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> construct2DArray(vector<int>& original, int m, int n) {
        if (m * n != original.size()) {
            return {};
        }

        vector<vector<int>> res(m, vector<int>(n));
        for (int i = 0; i < original.size(); i++) {
            res[i / n][i % n] = original[i];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} original
     * @param {number} m
     * @param {number} n
     * @return {number[][]}
     */
    construct2DArray(original, m, n) {
        if (m * n !== original.length) {
            return [];
        }

        const res = Array.from({ length: m }, () => new Array(n).fill(0));
        for (let i = 0; i < original.length; i++) {
            res[Math.floor(i / n)][i % n] = original[i];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] Construct2DArray(int[] original, int m, int n) {
        if (m * n != original.Length) {
            return new int[0][];
        }

        int[][] res = new int[m][];
        for (int r = 0; r < m; r++) {
            res[r] = new int[n];
        }
        for (int i = 0; i < original.Length; i++) {
            res[i / n][i % n] = original[i];
        }
        return res;
    }
}
```

```go
func construct2DArray(original []int, m int, n int) [][]int {
    if m*n != len(original) {
        return [][]int{}
    }

    res := make([][]int, m)
    for r := range res {
        res[r] = make([]int, n)
    }
    for i, val := range original {
        res[i/n][i%n] = val
    }
    return res
}
```

```kotlin
class Solution {
    fun construct2DArray(original: IntArray, m: Int, n: Int): Array<IntArray> {
        if (m * n != original.size) {
            return arrayOf()
        }

        val res = Array(m) { IntArray(n) }
        for (i in original.indices) {
            res[i / n][i % n] = original[i]
        }
        return res
    }
}
```

```swift
class Solution {
    func construct2DArray(_ original: [Int], _ m: Int, _ n: Int) -> [[Int]] {
        if m * n != original.count {
            return []
        }

        var res = [[Int]](repeating: [Int](repeating: 0, count: n), count: m)
        for i in 0..<original.count {
            res[i / n][i % n] = original[i]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn construct2_d_array(original: Vec<i32>, m: i32, n: i32) -> Vec<Vec<i32>> {
        let (m, n) = (m as usize, n as usize);
        if m * n != original.len() {
            return vec![];
        }

        let mut res = vec![vec![0; n]; m];
        for i in 0..original.len() {
            res[i / n][i % n] = original[i];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} original
     * @param {number} m
     * @param {number} n
     * @return {number[][]}
     */
    construct2DArray(original: number[], m: number, n: number): number[][] {
        if (m * n !== original.length) {
            return [];
        }

        const res: number[][] = Array.from({ length: m }, () => new Array(n).fill(0));
        for (let i = 0; i < original.length; i++) {
            res[Math.floor(i / n)][i % n] = original[i];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$ for the output array.

> Where $m$ and $n$ are the number of rows and columns of the output matrix.

---

## Common Pitfalls

### Dividing and Taking Modulo by $m$ Instead of $n$

Each row contains $n$ columns, so a flat index `i` advances to the next row every $n$ elements, not every $m$ elements. Using `i // m` and `i % m` instead of `i // n` and `i % n` produces wrong placements or out-of-bounds errors whenever $m \neq n$.

### Using Floating-Point Division for the Row Index

In JavaScript and TypeScript, `i / n` evaluates to a floating-point number rather than an integer. Always apply `Math.floor(i / n)` so the row index is a valid integer.

### Allocating the Matrix Before Checking `m * n == len(original)`

If `original` has fewer or more than $m \times n$ elements, attempting to fill an already-allocated grid either reads past the end of `original` or wastes up to $O(m \times n)$ memory before discovering the mismatch. Validate `m * n != len(original)` at the very start of the function.
