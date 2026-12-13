## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays (Matrices)** - Traversing rows and columns by index in an $m \times n$ grid
- **Tracking Minima and Maxima** - Computing and caching minimum and maximum values across rows and columns
- **Minimax Reasoning** - Understanding why a matrix with distinct values can contain at most one lucky number

---

## 1. Brute Force

### Intuition

By definition, a cell `matrix[i][j]` is a lucky number if it is less than or equal to every element in row `i` and greater than or equal to every element in column `j`. The most direct approach tests each cell independently by scanning its entire row and its entire column to check both conditions.

### Algorithm

1. Let `m` and `n` be the number of rows and columns in `matrix`, and initialize an empty result list `res`.
2. For each cell `(i, j)` with value `val = matrix[i][j]`:
    - Scan all columns `k` in row `i` to verify `matrix[i][k] >= val`.
    - Scan all rows `k` in column `j` to verify `matrix[k][j] <= val`.
    - If both conditions hold, append `val` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def luckyNumbers(self, matrix: List[List[int]]) -> List[int]:
        m, n = len(matrix), len(matrix[0])
        res = []
        for i in range(m):
            for j in range(n):
                val = matrix[i][j]
                isRowMin = all(matrix[i][k] >= val for k in range(n))
                isColMax = all(matrix[k][j] <= val for k in range(m))
                if isRowMin and isColMax:
                    res.append(val)
        return res
```

```java
public class Solution {
    public int[] luckyNumbers(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = matrix[i][j];
                boolean isLucky = true;
                for (int k = 0; k < n; k++) {
                    if (matrix[i][k] < val) {
                        isLucky = false;
                    }
                }
                for (int k = 0; k < m; k++) {
                    if (matrix[k][j] > val) {
                        isLucky = false;
                    }
                }
                if (isLucky) {
                    res.add(val);
                }
            }
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> luckyNumbers(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> res;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = matrix[i][j];
                bool isLucky = true;
                for (int k = 0; k < n; k++) {
                    if (matrix[i][k] < val) {
                        isLucky = false;
                    }
                }
                for (int k = 0; k < m; k++) {
                    if (matrix[k][j] > val) {
                        isLucky = false;
                    }
                }
                if (isLucky) {
                    res.push_back(val);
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
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix) {
        const m = matrix.length,
            n = matrix[0].length;
        const res = [];
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                const val = matrix[i][j];
                let isLucky = true;
                for (let k = 0; k < n; k++) {
                    if (matrix[i][k] < val) {
                        isLucky = false;
                    }
                }
                for (let k = 0; k < m; k++) {
                    if (matrix[k][j] > val) {
                        isLucky = false;
                    }
                }
                if (isLucky) {
                    res.push(val);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LuckyNumbers(int[][] matrix) {
        int m = matrix.Length, n = matrix[0].Length;
        var res = new List<int>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = matrix[i][j];
                bool isLucky = true;
                for (int k = 0; k < n; k++) {
                    if (matrix[i][k] < val) {
                        isLucky = false;
                    }
                }
                for (int k = 0; k < m; k++) {
                    if (matrix[k][j] > val) {
                        isLucky = false;
                    }
                }
                if (isLucky) {
                    res.Add(val);
                }
            }
        }
        return res.ToArray();
    }
}
```

```go
func luckyNumbers(matrix [][]int) []int {
    m, n := len(matrix), len(matrix[0])
    res := []int{}
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            val := matrix[i][j]
            isLucky := true
            for k := 0; k < n; k++ {
                if matrix[i][k] < val {
                    isLucky = false
                }
            }
            for k := 0; k < m; k++ {
                if matrix[k][j] > val {
                    isLucky = false
                }
            }
            if isLucky {
                res = append(res, val)
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun luckyNumbers(matrix: Array<IntArray>): IntArray {
        val m = matrix.size
        val n = matrix[0].size
        val res = mutableListOf<Int>()
        for (i in 0 until m) {
            for (j in 0 until n) {
                val v = matrix[i][j]
                var isLucky = true
                for (k in 0 until n) {
                    if (matrix[i][k] < v) {
                        isLucky = false
                    }
                }
                for (k in 0 until m) {
                    if (matrix[k][j] > v) {
                        isLucky = false
                    }
                }
                if (isLucky) {
                    res.add(v)
                }
            }
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func luckyNumbers(_ matrix: [[Int]]) -> [Int] {
        let m = matrix.count, n = matrix[0].count
        var res = [Int]()
        for i in 0..<m {
            for j in 0..<n {
                let val = matrix[i][j]
                var isLucky = true
                for k in 0..<n {
                    if matrix[i][k] < val {
                        isLucky = false
                    }
                }
                for k in 0..<m {
                    if matrix[k][j] > val {
                        isLucky = false
                    }
                }
                if isLucky {
                    res.append(val)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn lucky_numbers(matrix: Vec<Vec<i32>>) -> Vec<i32> {
        let m = matrix.len();
        let n = matrix[0].len();
        let mut res = Vec::new();
        for i in 0..m {
            for j in 0..n {
                let val = matrix[i][j];
                let mut is_lucky = true;
                for k in 0..n {
                    if matrix[i][k] < val {
                        is_lucky = false;
                    }
                }
                for k in 0..m {
                    if matrix[k][j] > val {
                        is_lucky = false;
                    }
                }
                if is_lucky {
                    res.push(val);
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
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix: number[][]): number[] {
        const m = matrix.length,
            n = matrix[0].length;
        const res: number[] = [];
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                const val = matrix[i][j];
                let isLucky = true;
                for (let k = 0; k < n; k++) {
                    if (matrix[i][k] < val) {
                        isLucky = false;
                    }
                }
                for (let k = 0; k < m; k++) {
                    if (matrix[k][j] > val) {
                        isLucky = false;
                    }
                }
                if (isLucky) {
                    res.push(val);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n * (m + n))$
- Space complexity: $O(1)$ extra space.

> Where $m$ is the number of rows and $n$ is the number of columns of the matrix.

---

## 2. Simulation

### Intuition

The brute force approach repeatedly scans the same rows and columns for every cell. Instead, we can precompute the minimum value of each row in an array `rowMin` and the maximum value of each column in an array `colMax` in a single pass. A second pass over the matrix then checks in $O(1)$ time whether `matrix[i][j]` equals both `rowMin[i]` and `colMax[j]`.

### Algorithm

1. Initialize `rowMin` of size `m` (with infinity or each row's first value) and `colMax` of size `n` (with `0`).
2. Iterate through every cell `(i, j)` in `matrix`, updating `rowMin[i] = min(rowMin[i], matrix[i][j])` and `colMax[j] = max(colMax[j], matrix[i][j])`.
3. Initialize an empty result list `res` and traverse the matrix again: if `matrix[i][j] == rowMin[i]` and `matrix[i][j] == colMax[j]`, append `matrix[i][j]` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def luckyNumbers(self, matrix: List[List[int]]) -> List[int]:
        m, n = len(matrix), len(matrix[0])
        rowMin = [min(row) for row in matrix]
        colMax = [max(matrix[i][j] for i in range(m)) for j in range(n)]

        res = []
        for i in range(m):
            for j in range(n):
                if matrix[i][j] == rowMin[i] and matrix[i][j] == colMax[j]:
                    res.append(matrix[i][j])
        return res
```

```java
public class Solution {
    public int[] luckyNumbers(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        int[] rowMin = new int[m];
        int[] colMax = new int[n];
        Arrays.fill(rowMin, Integer.MAX_VALUE);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                rowMin[i] = Math.min(rowMin[i], matrix[i][j]);
                colMax[j] = Math.max(colMax[j], matrix[i][j]);
            }
        }

        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j]) {
                    res.add(matrix[i][j]);
                }
            }
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> luckyNumbers(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> rowMin(m, INT_MAX), colMax(n, 0);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                rowMin[i] = min(rowMin[i], matrix[i][j]);
                colMax[j] = max(colMax[j], matrix[i][j]);
            }
        }

        vector<int> res;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j]) {
                    res.push_back(matrix[i][j]);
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
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix) {
        const m = matrix.length,
            n = matrix[0].length;
        const rowMin = new Array(m).fill(Infinity);
        const colMax = new Array(n).fill(0);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                rowMin[i] = Math.min(rowMin[i], matrix[i][j]);
                colMax[j] = Math.max(colMax[j], matrix[i][j]);
            }
        }

        const res = [];
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (matrix[i][j] === rowMin[i] && matrix[i][j] === colMax[j]) {
                    res.push(matrix[i][j]);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LuckyNumbers(int[][] matrix) {
        int m = matrix.Length, n = matrix[0].Length;
        int[] rowMin = new int[m];
        int[] colMax = new int[n];
        Array.Fill(rowMin, int.MaxValue);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                rowMin[i] = Math.Min(rowMin[i], matrix[i][j]);
                colMax[j] = Math.Max(colMax[j], matrix[i][j]);
            }
        }

        var res = new List<int>();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j]) {
                    res.Add(matrix[i][j]);
                }
            }
        }
        return res.ToArray();
    }
}
```

```go
func luckyNumbers(matrix [][]int) []int {
    m, n := len(matrix), len(matrix[0])
    rowMin := make([]int, m)
    colMax := make([]int, n)
    for i := 0; i < m; i++ {
        rowMin[i] = matrix[i][0]
        for j := 0; j < n; j++ {
            rowMin[i] = min(rowMin[i], matrix[i][j])
            colMax[j] = max(colMax[j], matrix[i][j])
        }
    }

    res := []int{}
    for i := 0; i < m; i++ {
        for j := 0; j < n; j++ {
            if matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j] {
                res = append(res, matrix[i][j])
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun luckyNumbers(matrix: Array<IntArray>): IntArray {
        val m = matrix.size
        val n = matrix[0].size
        val rowMin = IntArray(m) { Int.MAX_VALUE }
        val colMax = IntArray(n)
        for (i in 0 until m) {
            for (j in 0 until n) {
                rowMin[i] = minOf(rowMin[i], matrix[i][j])
                colMax[j] = maxOf(colMax[j], matrix[i][j])
            }
        }

        val res = mutableListOf<Int>()
        for (i in 0 until m) {
            for (j in 0 until n) {
                if (matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j]) {
                    res.add(matrix[i][j])
                }
            }
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func luckyNumbers(_ matrix: [[Int]]) -> [Int] {
        let m = matrix.count, n = matrix[0].count
        var rowMin = [Int](repeating: Int.max, count: m)
        var colMax = [Int](repeating: 0, count: n)
        for i in 0..<m {
            for j in 0..<n {
                rowMin[i] = min(rowMin[i], matrix[i][j])
                colMax[j] = max(colMax[j], matrix[i][j])
            }
        }

        var res = [Int]()
        for i in 0..<m {
            for j in 0..<n {
                if matrix[i][j] == rowMin[i] && matrix[i][j] == colMax[j] {
                    res.append(matrix[i][j])
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn lucky_numbers(matrix: Vec<Vec<i32>>) -> Vec<i32> {
        let m = matrix.len();
        let n = matrix[0].len();
        let mut row_min = vec![i32::MAX; m];
        let mut col_max = vec![0; n];
        for i in 0..m {
            for j in 0..n {
                row_min[i] = row_min[i].min(matrix[i][j]);
                col_max[j] = col_max[j].max(matrix[i][j]);
            }
        }

        let mut res = Vec::new();
        for i in 0..m {
            for j in 0..n {
                if matrix[i][j] == row_min[i] && matrix[i][j] == col_max[j] {
                    res.push(matrix[i][j]);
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
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix: number[][]): number[] {
        const m = matrix.length,
            n = matrix[0].length;
        const rowMin: number[] = new Array(m).fill(Infinity);
        const colMax: number[] = new Array(n).fill(0);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                rowMin[i] = Math.min(rowMin[i], matrix[i][j]);
                colMax[j] = Math.max(colMax[j], matrix[i][j]);
            }
        }

        const res: number[] = [];
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < n; j++) {
                if (matrix[i][j] === rowMin[i] && matrix[i][j] === colMax[j]) {
                    res.push(matrix[i][j]);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m + n)$

> Where $m$ is the number of rows and $n$ is the number of columns of the matrix.

---

## 3. Greedy

### Intuition

Because all values in `matrix` are distinct, there can be at most one lucky number. If two cells $(r_1, c_1)$ and $(r_2, c_2)$ with values $x$ and $y$ were both lucky, then $x < \text{matrix}[r_1][c_2] < y$ and symmetrically $y < \text{matrix}[r_2][c_1] < x$, which is a contradiction. Furthermore, any lucky number must be greater than or equal to every row minimum (so it equals `maxRowMin`, the maximum of all row minima) and less than or equal to every column maximum (so it equals `minColMax`, the minimum of all column maxima). Therefore, a lucky number exists if and only if `maxRowMin == minColMax`.

### Algorithm

1. Initialize `maxRowMin = 0`. For each row `i`, compute its minimum value `rowMin` and update `maxRowMin = max(maxRowMin, rowMin)`.
2. Initialize `minColMax` to infinity (or the first column's maximum). For each column `j`, compute its maximum value `colMax` and update `minColMax = min(minColMax, colMax)`.
3. Initialize an empty list `res`. If `maxRowMin == minColMax`, append `maxRowMin` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def luckyNumbers(self, matrix: List[List[int]]) -> List[int]:
        m, n = len(matrix), len(matrix[0])
        maxRowMin = 0
        for i in range(m):
            maxRowMin = max(maxRowMin, min(matrix[i]))

        minColMax = float("inf")
        for j in range(n):
            colMax = 0
            for i in range(m):
                colMax = max(colMax, matrix[i][j])
            minColMax = min(minColMax, colMax)

        res = []
        if maxRowMin == minColMax:
            res.append(maxRowMin)
        return res
```

```java
public class Solution {
    public int[] luckyNumbers(int[][] matrix) {
        int m = matrix.length, n = matrix[0].length;
        int maxRowMin = 0;
        for (int i = 0; i < m; i++) {
            int rowMin = Integer.MAX_VALUE;
            for (int j = 0; j < n; j++) {
                rowMin = Math.min(rowMin, matrix[i][j]);
            }
            maxRowMin = Math.max(maxRowMin, rowMin);
        }

        int minColMax = Integer.MAX_VALUE;
        for (int j = 0; j < n; j++) {
            int colMax = 0;
            for (int i = 0; i < m; i++) {
                colMax = Math.max(colMax, matrix[i][j]);
            }
            minColMax = Math.min(minColMax, colMax);
        }

        List<Integer> res = new ArrayList<>();
        if (maxRowMin == minColMax) {
            res.add(maxRowMin);
        }
        return res.stream().mapToInt(Integer::intValue).toArray();
    }
}
```

```cpp
class Solution {
public:
    vector<int> luckyNumbers(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        int maxRowMin = 0;
        for (int i = 0; i < m; i++) {
            int rowMin = INT_MAX;
            for (int j = 0; j < n; j++) {
                rowMin = min(rowMin, matrix[i][j]);
            }
            maxRowMin = max(maxRowMin, rowMin);
        }

        int minColMax = INT_MAX;
        for (int j = 0; j < n; j++) {
            int colMax = 0;
            for (int i = 0; i < m; i++) {
                colMax = max(colMax, matrix[i][j]);
            }
            minColMax = min(minColMax, colMax);
        }

        vector<int> res;
        if (maxRowMin == minColMax) {
            res.push_back(maxRowMin);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix) {
        const m = matrix.length,
            n = matrix[0].length;
        let maxRowMin = 0;
        for (let i = 0; i < m; i++) {
            let rowMin = Infinity;
            for (let j = 0; j < n; j++) {
                rowMin = Math.min(rowMin, matrix[i][j]);
            }
            maxRowMin = Math.max(maxRowMin, rowMin);
        }

        let minColMax = Infinity;
        for (let j = 0; j < n; j++) {
            let colMax = 0;
            for (let i = 0; i < m; i++) {
                colMax = Math.max(colMax, matrix[i][j]);
            }
            minColMax = Math.min(minColMax, colMax);
        }

        const res = [];
        if (maxRowMin === minColMax) {
            res.push(maxRowMin);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LuckyNumbers(int[][] matrix) {
        int m = matrix.Length, n = matrix[0].Length;
        int maxRowMin = 0;
        for (int i = 0; i < m; i++) {
            int rowMin = int.MaxValue;
            for (int j = 0; j < n; j++) {
                rowMin = Math.Min(rowMin, matrix[i][j]);
            }
            maxRowMin = Math.Max(maxRowMin, rowMin);
        }

        int minColMax = int.MaxValue;
        for (int j = 0; j < n; j++) {
            int colMax = 0;
            for (int i = 0; i < m; i++) {
                colMax = Math.Max(colMax, matrix[i][j]);
            }
            minColMax = Math.Min(minColMax, colMax);
        }

        var res = new List<int>();
        if (maxRowMin == minColMax) {
            res.Add(maxRowMin);
        }
        return res.ToArray();
    }
}
```

```go
func luckyNumbers(matrix [][]int) []int {
    m, n := len(matrix), len(matrix[0])
    maxRowMin := 0
    for i := 0; i < m; i++ {
        rowMin := matrix[i][0]
        for j := 0; j < n; j++ {
            rowMin = min(rowMin, matrix[i][j])
        }
        maxRowMin = max(maxRowMin, rowMin)
    }

    minColMax := 0
    for j := 0; j < n; j++ {
        colMax := 0
        for i := 0; i < m; i++ {
            colMax = max(colMax, matrix[i][j])
        }
        if j == 0 || colMax < minColMax {
            minColMax = colMax
        }
    }

    res := []int{}
    if maxRowMin == minColMax {
        res = append(res, maxRowMin)
    }
    return res
}
```

```kotlin
class Solution {
    fun luckyNumbers(matrix: Array<IntArray>): IntArray {
        val m = matrix.size
        val n = matrix[0].size
        var maxRowMin = 0
        for (i in 0 until m) {
            var rowMin = Int.MAX_VALUE
            for (j in 0 until n) {
                rowMin = minOf(rowMin, matrix[i][j])
            }
            maxRowMin = maxOf(maxRowMin, rowMin)
        }

        var minColMax = Int.MAX_VALUE
        for (j in 0 until n) {
            var colMax = 0
            for (i in 0 until m) {
                colMax = maxOf(colMax, matrix[i][j])
            }
            minColMax = minOf(minColMax, colMax)
        }

        val res = mutableListOf<Int>()
        if (maxRowMin == minColMax) {
            res.add(maxRowMin)
        }
        return res.toIntArray()
    }
}
```

```swift
class Solution {
    func luckyNumbers(_ matrix: [[Int]]) -> [Int] {
        let m = matrix.count, n = matrix[0].count
        var maxRowMin = 0
        for i in 0..<m {
            var rowMin = Int.max
            for j in 0..<n {
                rowMin = min(rowMin, matrix[i][j])
            }
            maxRowMin = max(maxRowMin, rowMin)
        }

        var minColMax = Int.max
        for j in 0..<n {
            var colMax = 0
            for i in 0..<m {
                colMax = max(colMax, matrix[i][j])
            }
            minColMax = min(minColMax, colMax)
        }

        var res = [Int]()
        if maxRowMin == minColMax {
            res.append(maxRowMin)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn lucky_numbers(matrix: Vec<Vec<i32>>) -> Vec<i32> {
        let m = matrix.len();
        let n = matrix[0].len();
        let mut max_row_min = 0;
        for i in 0..m {
            let mut row_min = i32::MAX;
            for j in 0..n {
                row_min = row_min.min(matrix[i][j]);
            }
            max_row_min = max_row_min.max(row_min);
        }

        let mut min_col_max = i32::MAX;
        for j in 0..n {
            let mut col_max = 0;
            for i in 0..m {
                col_max = col_max.max(matrix[i][j]);
            }
            min_col_max = min_col_max.min(col_max);
        }

        let mut res = Vec::new();
        if max_row_min == min_col_max {
            res.push(max_row_min);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number[]}
     */
    luckyNumbers(matrix: number[][]): number[] {
        const m = matrix.length,
            n = matrix[0].length;
        let maxRowMin = 0;
        for (let i = 0; i < m; i++) {
            let rowMin = Infinity;
            for (let j = 0; j < n; j++) {
                rowMin = Math.min(rowMin, matrix[i][j]);
            }
            maxRowMin = Math.max(maxRowMin, rowMin);
        }

        let minColMax = Infinity;
        for (let j = 0; j < n; j++) {
            let colMax = 0;
            for (let i = 0; i < m; i++) {
                colMax = Math.max(colMax, matrix[i][j]);
            }
            minColMax = Math.min(minColMax, colMax);
        }

        const res: number[] = [];
        if (maxRowMin === minColMax) {
            res.push(maxRowMin);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(1)$ extra space.

> Where $m$ is the number of rows and $n$ is the number of columns of the matrix.

---

## Common Pitfalls

### Mixing Up Row and Column Dimensions

The matrix is not guaranteed to be square, so the number of rows $m$ and columns $n$ can differ. Swapping `m` and `n` when sizing `rowMin` / `colMax` or iterating along a column causes index-out-of-bounds errors on rectangular inputs.

### Initializing Row Minima to Zero

All matrix entries are positive ($1 \le \text{matrix}[i][j] \le 10^5$), so initializing `rowMin` to `0` makes `min(rowMin, matrix[i][j])` stay `0` permanently. Always initialize minima to infinity (or the first element of the row) and maxima to `0` (or the first element of the column).

### Assuming a Lucky Number Always Exists

While a matrix with distinct elements has at most one lucky number, it can also have none (for example, `[[1, 4], [3, 2]]`). In the greedy approach, only include `maxRowMin` in the output when `maxRowMin == minColMax`.
