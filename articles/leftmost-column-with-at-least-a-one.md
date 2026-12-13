## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Finding the first occurrence of a target value in a sorted array
- **2D Matrix Traversal** - Navigating rows and columns while leveraging sorted properties to prune the search space
- **Interactive API Design** - Minimizing queries to an opaque `BinaryMatrix` interface rather than accessing raw array elements

---

## 1. Binary Search on Each Row

### Intuition

Each row of the matrix is sorted in non-decreasing order, meaning all `0`s appear before any `1`s. Because of this monotonic structure, we do not need to scan every cell in a row—we can binary search each row to find the leftmost column containing a `1`. Taking the minimum column index across all rows gives the answer while keeping the number of `get` calls well within practical limits.

### Algorithm

1. Call `binaryMatrix.dimensions()` to obtain `rows` and `cols`.
2. Initialize `leftmost = cols` to track the smallest column index with a `1`.
3. For each row `row` from `0` to `rows - 1`:
    - Binary search in the half-open range `[0, cols)` with `l = 0` and `r = cols`.
    - While `l < r`, compute `mid = l + (r - l) // 2`.
    - If `binaryMatrix.get(row, mid) == 1`, set `r = mid`; otherwise set `l = mid + 1`.
    - Update `leftmost = min(leftmost, l)`.
4. If `leftmost == cols`, no `1` exists in the matrix, so return `-1`; otherwise return `leftmost`.

::tabs-start

```python
class Solution:
    def leftMostColumnWithOne(self, binaryMatrix: 'BinaryMatrix') -> int:
        rows, cols = binaryMatrix.dimensions()
        leftmost = cols

        for row in range(rows):
            l, r = 0, cols
            while l < r:
                mid = l + (r - l) // 2
                if binaryMatrix.get(row, mid) == 1:
                    r = mid
                else:
                    l = mid + 1
            leftmost = min(leftmost, l)

        return -1 if leftmost == cols else leftmost
```

```java
class Solution {
    public int leftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        List<Integer> dims = binaryMatrix.dimensions();
        int rows = dims.get(0), cols = dims.get(1);
        int leftmost = cols;

        for (int row = 0; row < rows; row++) {
            int l = 0, r = cols;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (binaryMatrix.get(row, mid) == 1) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = Math.min(leftmost, l);
        }

        return leftmost == cols ? -1 : leftmost;
    }
}
```

```cpp
class Solution {
public:
    int leftMostColumnWithOne(BinaryMatrix &binaryMatrix) {
        vector<int> dims = binaryMatrix.dimensions();
        int rows = dims[0], cols = dims[1];
        int leftmost = cols;

        for (int row = 0; row < rows; row++) {
            int l = 0, r = cols;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (binaryMatrix.get(row, mid) == 1) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = min(leftmost, l);
        }

        return leftmost == cols ? -1 : leftmost;
    }
};
```

```javascript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix) {
        const [rows, cols] = binaryMatrix.dimensions();
        let leftmost = cols;

        for (let row = 0; row < rows; row++) {
            let l = 0,
                r = cols;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (binaryMatrix.get(row, mid) === 1) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = Math.min(leftmost, l);
        }

        return leftmost === cols ? -1 : leftmost;
    }
}
```

```csharp
public class Solution {
    public int LeftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        var dims = binaryMatrix.Dimensions();
        int rows = dims[0], cols = dims[1];
        int leftmost = cols;

        for (int row = 0; row < rows; row++) {
            int l = 0, r = cols;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (binaryMatrix.Get(row, mid) == 1) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = Math.Min(leftmost, l);
        }

        return leftmost == cols ? -1 : leftmost;
    }
}
```

```go
func leftMostColumnWithOne(binaryMatrix BinaryMatrix) int {
    dims := binaryMatrix.Dimensions()
    rows, cols := dims[0], dims[1]
    leftmost := cols

    for row := 0; row < rows; row++ {
        l, r := 0, cols
        for l < r {
            mid := l + (r-l)/2
            if binaryMatrix.Get(row, mid) == 1 {
                r = mid
            } else {
                l = mid + 1
            }
        }
        if l < leftmost {
            leftmost = l
        }
    }

    if leftmost == cols {
        return -1
    }
    return leftmost
}
```

```kotlin
class Solution {
    fun leftMostColumnWithOne(binaryMatrix: BinaryMatrix): Int {
        val dims = binaryMatrix.dimensions()
        val rows = dims[0]
        val cols = dims[1]
        var leftmost = cols

        for (row in 0 until rows) {
            var l = 0
            var r = cols
            while (l < r) {
                val mid = l + (r - l) / 2
                if (binaryMatrix.get(row, mid) == 1) {
                    r = mid
                } else {
                    l = mid + 1
                }
            }
            leftmost = minOf(leftmost, l)
        }

        return if (leftmost == cols) -1 else leftmost
    }
}
```

```swift
class Solution {
    func leftMostColumnWithOne(_ binaryMatrix: BinaryMatrix) -> Int {
        let dims = binaryMatrix.dimensions()
        let rows = dims[0]
        let cols = dims[1]
        var leftmost = cols

        for row in 0..<rows {
            var l = 0
            var r = cols
            while l < r {
                let mid = l + (r - l) / 2
                if binaryMatrix.get(row, mid) == 1 {
                    r = mid
                } else {
                    l = mid + 1
                }
            }
            leftmost = min(leftmost, l)
        }

        return leftmost == cols ? -1 : leftmost
    }
}
```

```rust
impl Solution {
    pub fn leftmost_column_with_one(binary_matrix: &BinaryMatrix) -> i32 {
        let dims = binary_matrix.dimensions();
        let rows = dims[0] as usize;
        let cols = dims[1] as usize;
        let mut leftmost = cols;

        for row in 0..rows {
            let mut l = 0;
            let mut r = cols;
            while l < r {
                let mid = l + (r - l) / 2;
                if binary_matrix.get(row, mid) == 1 {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = leftmost.min(l);
        }

        if leftmost == cols {
            -1
        } else {
            leftmost as i32
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix: BinaryMatrix): number {
        const [rows, cols] = binaryMatrix.dimensions();
        let leftmost = cols;

        for (let row = 0; row < rows; row++) {
            let l = 0,
                r = cols;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (binaryMatrix.get(row, mid) === 1) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            leftmost = Math.min(leftmost, l);
        }

        return leftmost === cols ? -1 : leftmost;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns.

---

## 2. Binary Search on Columns

### Intuition

Because every row is sorted, if column `c` contains at least one `1`, then every column to the right of `c` must also contain at least one `1`. Conversely, if column `c` consists entirely of `0`s, no column to its left can contain a `1`. This gives us a monotonic predicate across columns, so we can binary search directly on the column index and scan down the middle column to check whether it holds a `1`.

### Algorithm

1. Call `binaryMatrix.dimensions()` to obtain `rows` and `cols`.
2. Initialize binary search bounds `l = 0` and `r = cols`.
3. While `l < r`:
    - Compute `mid = l + (r - l) // 2`.
    - Check whether any row `row` in `[0, rows - 1]` has `binaryMatrix.get(row, mid) == 1`, stopping early as soon as a `1` is found.
    - If a `1` is found, set `r = mid`; otherwise set `l = mid + 1`.
4. Return `-1` if `l == cols`, otherwise return `l`.

::tabs-start

```python
class Solution:
    def leftMostColumnWithOne(self, binaryMatrix: 'BinaryMatrix') -> int:
        rows, cols = binaryMatrix.dimensions()
        l, r = 0, cols

        while l < r:
            mid = l + (r - l) // 2
            has_one = False
            for row in range(rows):
                if binaryMatrix.get(row, mid) == 1:
                    has_one = True
                    break
            if has_one:
                r = mid
            else:
                l = mid + 1

        return -1 if l == cols else l
```

```java
class Solution {
    public int leftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        List<Integer> dims = binaryMatrix.dimensions();
        int rows = dims.get(0), cols = dims.get(1);
        int l = 0, r = cols;

        while (l < r) {
            int mid = l + (r - l) / 2;
            boolean hasOne = false;
            for (int row = 0; row < rows; row++) {
                if (binaryMatrix.get(row, mid) == 1) {
                    hasOne = true;
                    break;
                }
            }
            if (hasOne) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l == cols ? -1 : l;
    }
}
```

```cpp
class Solution {
public:
    int leftMostColumnWithOne(BinaryMatrix &binaryMatrix) {
        vector<int> dims = binaryMatrix.dimensions();
        int rows = dims[0], cols = dims[1];
        int l = 0, r = cols;

        while (l < r) {
            int mid = l + (r - l) / 2;
            bool hasOne = false;
            for (int row = 0; row < rows; row++) {
                if (binaryMatrix.get(row, mid) == 1) {
                    hasOne = true;
                    break;
                }
            }
            if (hasOne) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l == cols ? -1 : l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix) {
        const [rows, cols] = binaryMatrix.dimensions();
        let l = 0,
            r = cols;

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let hasOne = false;
            for (let row = 0; row < rows; row++) {
                if (binaryMatrix.get(row, mid) === 1) {
                    hasOne = true;
                    break;
                }
            }
            if (hasOne) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l === cols ? -1 : l;
    }
}
```

```csharp
public class Solution {
    public int LeftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        var dims = binaryMatrix.Dimensions();
        int rows = dims[0], cols = dims[1];
        int l = 0, r = cols;

        while (l < r) {
            int mid = l + (r - l) / 2;
            bool hasOne = false;
            for (int row = 0; row < rows; row++) {
                if (binaryMatrix.Get(row, mid) == 1) {
                    hasOne = true;
                    break;
                }
            }
            if (hasOne) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l == cols ? -1 : l;
    }
}
```

```go
func leftMostColumnWithOne(binaryMatrix BinaryMatrix) int {
    dims := binaryMatrix.Dimensions()
    rows, cols := dims[0], dims[1]
    l, r := 0, cols

    for l < r {
        mid := l + (r-l)/2
        hasOne := false
        for row := 0; row < rows; row++ {
            if binaryMatrix.Get(row, mid) == 1 {
                hasOne = true
                break
            }
        }
        if hasOne {
            r = mid
        } else {
            l = mid + 1
        }
    }

    if l == cols {
        return -1
    }
    return l
}
```

```kotlin
class Solution {
    fun leftMostColumnWithOne(binaryMatrix: BinaryMatrix): Int {
        val dims = binaryMatrix.dimensions()
        val rows = dims[0]
        val cols = dims[1]
        var l = 0
        var r = cols

        while (l < r) {
            val mid = l + (r - l) / 2
            var hasOne = false
            for (row in 0 until rows) {
                if (binaryMatrix.get(row, mid) == 1) {
                    hasOne = true
                    break
                }
            }
            if (hasOne) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return if (l == cols) -1 else l
    }
}
```

```swift
class Solution {
    func leftMostColumnWithOne(_ binaryMatrix: BinaryMatrix) -> Int {
        let dims = binaryMatrix.dimensions()
        let rows = dims[0]
        let cols = dims[1]
        var l = 0
        var r = cols

        while l < r {
            let mid = l + (r - l) / 2
            var hasOne = false
            for row in 0..<rows {
                if binaryMatrix.get(row, mid) == 1 {
                    hasOne = true
                    break
                }
            }
            if hasOne {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l == cols ? -1 : l
    }
}
```

```rust
impl Solution {
    pub fn leftmost_column_with_one(binary_matrix: &BinaryMatrix) -> i32 {
        let dims = binary_matrix.dimensions();
        let rows = dims[0] as usize;
        let cols = dims[1] as usize;
        let mut l = 0;
        let mut r = cols;

        while l < r {
            let mid = l + (r - l) / 2;
            let mut has_one = false;
            for row in 0..rows {
                if binary_matrix.get(row, mid) == 1 {
                    has_one = true;
                    break;
                }
            }
            if has_one {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        if l == cols {
            -1
        } else {
            l as i32
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix: BinaryMatrix): number {
        const [rows, cols] = binaryMatrix.dimensions();
        let l = 0,
            r = cols;

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let hasOne = false;
            for (let row = 0; row < rows; row++) {
                if (binaryMatrix.get(row, mid) === 1) {
                    hasOne = true;
                    break;
                }
            }
            if (hasOne) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l === cols ? -1 : l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns.

---

## 3. Top-Right Traversal (Staircase Search)

### Intuition

Start at the top-right corner `(0, cols - 1)` and move only left or down. If the current cell is `0`, every cell to its left in the same row is also `0`, so we can discard the entire row by moving down. If the current cell is `1`, this column is a valid candidate and we want to check whether an even smaller column contains a `1`, so we move left. Since each step either increments the row or decrements the column, we make at most $m + n$ queries.

### Algorithm

1. Call `binaryMatrix.dimensions()` to obtain `rows` and `cols`.
2. Initialize `row = 0` and `col = cols - 1`.
3. While `row < rows` and `col >= 0`:
    - If `binaryMatrix.get(row, col) == 0`, increment `row` to move down.
    - Otherwise, decrement `col` to move left.
4. If `col == cols - 1`, we never moved left (meaning no `1` was found), so return `-1`; otherwise return `col + 1`.

::tabs-start

```python
class Solution:
    def leftMostColumnWithOne(self, binaryMatrix: 'BinaryMatrix') -> int:
        rows, cols = binaryMatrix.dimensions()
        row, col = 0, cols - 1

        while row < rows and col >= 0:
            if binaryMatrix.get(row, col) == 0:
                row += 1
            else:
                col -= 1

        return -1 if col == cols - 1 else col + 1
```

```java
class Solution {
    public int leftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        List<Integer> dims = binaryMatrix.dimensions();
        int rows = dims.get(0), cols = dims.get(1);
        int row = 0, col = cols - 1;

        while (row < rows && col >= 0) {
            if (binaryMatrix.get(row, col) == 0) {
                row++;
            } else {
                col--;
            }
        }

        return col == cols - 1 ? -1 : col + 1;
    }
}
```

```cpp
class Solution {
public:
    int leftMostColumnWithOne(BinaryMatrix &binaryMatrix) {
        vector<int> dims = binaryMatrix.dimensions();
        int rows = dims[0], cols = dims[1];
        int row = 0, col = cols - 1;

        while (row < rows && col >= 0) {
            if (binaryMatrix.get(row, col) == 0) {
                row++;
            } else {
                col--;
            }
        }

        return col == cols - 1 ? -1 : col + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix) {
        const [rows, cols] = binaryMatrix.dimensions();
        let row = 0,
            col = cols - 1;

        while (row < rows && col >= 0) {
            if (binaryMatrix.get(row, col) === 0) {
                row++;
            } else {
                col--;
            }
        }

        return col === cols - 1 ? -1 : col + 1;
    }
}
```

```csharp
public class Solution {
    public int LeftMostColumnWithOne(BinaryMatrix binaryMatrix) {
        var dims = binaryMatrix.Dimensions();
        int rows = dims[0], cols = dims[1];
        int row = 0, col = cols - 1;

        while (row < rows && col >= 0) {
            if (binaryMatrix.Get(row, col) == 0) {
                row++;
            } else {
                col--;
            }
        }

        return col == cols - 1 ? -1 : col + 1;
    }
}
```

```go
func leftMostColumnWithOne(binaryMatrix BinaryMatrix) int {
    dims := binaryMatrix.Dimensions()
    rows, cols := dims[0], dims[1]
    row, col := 0, cols-1

    for row < rows && col >= 0 {
        if binaryMatrix.Get(row, col) == 0 {
            row++
        } else {
            col--
        }
    }

    if col == cols-1 {
        return -1
    }
    return col + 1
}
```

```kotlin
class Solution {
    fun leftMostColumnWithOne(binaryMatrix: BinaryMatrix): Int {
        val dims = binaryMatrix.dimensions()
        val rows = dims[0]
        val cols = dims[1]
        var row = 0
        var col = cols - 1

        while (row < rows && col >= 0) {
            if (binaryMatrix.get(row, col) == 0) {
                row++
            } else {
                col--
            }
        }

        return if (col == cols - 1) -1 else col + 1
    }
}
```

```swift
class Solution {
    func leftMostColumnWithOne(_ binaryMatrix: BinaryMatrix) -> Int {
        let dims = binaryMatrix.dimensions()
        let rows = dims[0]
        let cols = dims[1]
        var row = 0
        var col = cols - 1

        while row < rows && col >= 0 {
            if binaryMatrix.get(row, col) == 0 {
                row += 1
            } else {
                col -= 1
            }
        }

        return col == cols - 1 ? -1 : col + 1
    }
}
```

```rust
impl Solution {
    pub fn leftmost_column_with_one(binary_matrix: &BinaryMatrix) -> i32 {
        let dims = binary_matrix.dimensions();
        let rows = dims[0] as usize;
        let cols = dims[1] as i32;
        let mut row = 0;
        let mut col = cols - 1;

        while row < rows && col >= 0 {
            if binary_matrix.get(row, col as usize) == 0 {
                row += 1;
            } else {
                col -= 1;
            }
        }

        if col == cols - 1 {
            -1
        } else {
            col + 1
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {BinaryMatrix} binaryMatrix
     * @return {number}
     */
    leftMostColumnWithOne(binaryMatrix: BinaryMatrix): number {
        const [rows, cols] = binaryMatrix.dimensions();
        let row = 0,
            col = cols - 1;

        while (row < rows && col >= 0) {
            if (binaryMatrix.get(row, col) === 0) {
                row++;
            } else {
                col--;
            }
        }

        return col === cols - 1 ? -1 : col + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns.

---

## Common Pitfalls

### Off-by-One When Returning the Result in Top-Right Traversal

In the staircase search, `col` is decremented whenever a `1` is seen, so after the loop ends, `col` sits one position to the left of the leftmost `1` (possibly `-1` if column `0` had a `1`). Returning `col` instead of `col + 1`, or forgetting to return `-1` when `col` never moved from `cols - 1`, produces wrong answers on all-zero matrices and matrices with a `1` in column `0`.

### Scanning the Entire Matrix Cell by Cell

Iterating over all $m \times n$ entries with `binaryMatrix.get(row, col)` ignores the row-sorted guarantee and makes up to $10{,}000$ API calls on a $100 \times 100$ grid, which exceeds typical interactive query budgets (such as 1,000 calls). Always use binary search or the top-right staircase traversal to avoid redundant queries.
