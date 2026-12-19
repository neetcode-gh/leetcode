## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Arrays (Matrices)** - Accessing and traversing cells using row and column indices
- **Binary Search** - Finding a value in a sorted array in $O(\log n)$ time
- **Two Pointers** - Moving a row index and a column index in opposite directions based on a comparison

---

## 1. Brute Force

### Intuition

The simplest idea ignores the sorted structure: look at every cell and compare it with `target`. If any cell matches, the answer is `true`. If we finish the whole matrix without a match, the answer is `false`.

### Algorithm

1. Loop through every row of `matrix`.
2. For each row, loop through every column.
3. If the current value equals `target`, return `true`.
4. After scanning every cell, return `false`.

::tabs-start

```python
class Solution:
    def searchMatrix(self, matrix: List[List[int]], target: int) -> bool:
        for row in matrix:
            for value in row:
                if value == target:
                    return True
        return False
```

```java
public class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        for (int r = 0; r < matrix.length; r++) {
            for (int c = 0; c < matrix[r].length; c++) {
                if (matrix[r][c] == target) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        for (int r = 0; r < matrix.size(); r++) {
            for (int c = 0; c < matrix[r].size(); c++) {
                if (matrix[r][c] == target) {
                    return true;
                }
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix, target) {
        for (let r = 0; r < matrix.length; r++) {
            for (let c = 0; c < matrix[r].length; c++) {
                if (matrix[r][c] === target) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool SearchMatrix(int[][] matrix, int target) {
        for (int r = 0; r < matrix.Length; r++) {
            for (int c = 0; c < matrix[r].Length; c++) {
                if (matrix[r][c] == target) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

```go
func searchMatrix(matrix [][]int, target int) bool {
    for _, row := range matrix {
        for _, value := range row {
            if value == target {
                return true
            }
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun searchMatrix(matrix: Array<IntArray>, target: Int): Boolean {
        for (row in matrix) {
            for (value in row) {
                if (value == target) {
                    return true
                }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func searchMatrix(_ matrix: [[Int]], _ target: Int) -> Bool {
        for row in matrix {
            for value in row {
                if value == target {
                    return true
                }
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn search_matrix(matrix: Vec<Vec<i32>>, target: i32) -> bool {
        for row in &matrix {
            for &value in row {
                if value == target {
                    return true;
                }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix: number[][], target: number): boolean {
        for (let r = 0; r < matrix.length; r++) {
            for (let c = 0; c < matrix[r].length; c++) {
                if (matrix[r][c] === target) {
                    return true;
                }
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns of `matrix`.

---

## 2. Binary Search on Each Row

### Intuition

Every row is sorted from left to right, so we do not need to scan a row cell by cell. For each row we can run a binary search for `target`, which takes $O(\log n)$ instead of $O(n)$. If any row contains the value, we return `true`.

Rows are not sorted relative to each other in the way a flattened array would be, so we cannot skip rows with a single comparison. We still have to try all of them, but each attempt is cheap.

### Algorithm

1. For each row of `matrix`:
    - Set `l = 0` and `r = n - 1`.
    - While `l <= r`, compute `mid = l + (r - l) / 2`.
    - If `row[mid] == target`, return `true`.
    - If `row[mid] < target`, set `l = mid + 1`. Otherwise set `r = mid - 1`.
2. If no row contains `target`, return `false`.

::tabs-start

```python
class Solution:
    def searchMatrix(self, matrix: List[List[int]], target: int) -> bool:
        for row in matrix:
            l, r = 0, len(row) - 1
            while l <= r:
                mid = l + (r - l) // 2
                if row[mid] == target:
                    return True
                if row[mid] < target:
                    l = mid + 1
                else:
                    r = mid - 1
        return False
```

```java
public class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        for (int[] row : matrix) {
            int l = 0, r = row.length - 1;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (row[mid] == target) {
                    return true;
                }
                if (row[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        for (auto& row : matrix) {
            int l = 0, r = row.size() - 1;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (row[mid] == target) {
                    return true;
                }
                if (row[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix, target) {
        for (const row of matrix) {
            let l = 0, r = row.length - 1;
            while (l <= r) {
                const mid = l + Math.floor((r - l) / 2);
                if (row[mid] === target) {
                    return true;
                }
                if (row[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool SearchMatrix(int[][] matrix, int target) {
        foreach (int[] row in matrix) {
            int l = 0, r = row.Length - 1;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (row[mid] == target) {
                    return true;
                }
                if (row[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```go
func searchMatrix(matrix [][]int, target int) bool {
    for _, row := range matrix {
        l, r := 0, len(row)-1
        for l <= r {
            mid := l + (r-l)/2
            if row[mid] == target {
                return true
            }
            if row[mid] < target {
                l = mid + 1
            } else {
                r = mid - 1
            }
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun searchMatrix(matrix: Array<IntArray>, target: Int): Boolean {
        for (row in matrix) {
            var l = 0
            var r = row.size - 1
            while (l <= r) {
                val mid = l + (r - l) / 2
                if (row[mid] == target) {
                    return true
                }
                if (row[mid] < target) {
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func searchMatrix(_ matrix: [[Int]], _ target: Int) -> Bool {
        for row in matrix {
            var l = 0
            var r = row.count - 1
            while l <= r {
                let mid = l + (r - l) / 2
                if row[mid] == target {
                    return true
                }
                if row[mid] < target {
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn search_matrix(matrix: Vec<Vec<i32>>, target: i32) -> bool {
        for row in &matrix {
            let mut l = 0i32;
            let mut r = row.len() as i32 - 1;
            while l <= r {
                let mid = l + (r - l) / 2;
                let value = row[mid as usize];
                if value == target {
                    return true;
                }
                if value < target {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix: number[][], target: number): boolean {
        for (const row of matrix) {
            let l = 0, r = row.length - 1;
            while (l <= r) {
                const mid = l + Math.floor((r - l) / 2);
                if (row[mid] === target) {
                    return true;
                }
                if (row[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns of `matrix`.

---

## 3. Staircase Search from the Top Right

### Intuition

Start at the top-right cell. Every value to its left in the same row is smaller or equal, and every value below it in the same column is larger or equal. That makes the corner a decision point:

- If the cell is larger than `target`, nothing below it in this column can be the target (those values are even larger), so the whole column is ruled out and we move left.
- If the cell is smaller than `target`, nothing to its left in this row can be the target (those values are even smaller), so the whole row is ruled out and we move down.
- If it equals `target`, we are done.

Each step discards a full row or column, so the walk takes at most `m + n` steps. For example, with `target = 11` in the first example, we start at `14`, move left to `9`, move down to `11`, and find it.

### Algorithm

1. Set `r = 0` and `c = n - 1` (the top-right cell).
2. While `r < m` and `c >= 0`:
    - If `matrix[r][c] == target`, return `true`.
    - If `matrix[r][c] > target`, decrement `c`.
    - Otherwise, increment `r`.
3. Return `false`.

::tabs-start

```python
class Solution:
    def searchMatrix(self, matrix: List[List[int]], target: int) -> bool:
        m, n = len(matrix), len(matrix[0])
        r, c = 0, n - 1

        while r < m and c >= 0:
            if matrix[r][c] == target:
                return True
            if matrix[r][c] > target:
                c -= 1
            else:
                r += 1

        return False
```

```java
public class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        int m = matrix.length, n = matrix[0].length;
        int r = 0, c = n - 1;

        while (r < m && c >= 0) {
            if (matrix[r][c] == target) {
                return true;
            }
            if (matrix[r][c] > target) {
                c--;
            } else {
                r++;
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int r = 0, c = n - 1;

        while (r < m && c >= 0) {
            if (matrix[r][c] == target) {
                return true;
            }
            if (matrix[r][c] > target) {
                c--;
            } else {
                r++;
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix, target) {
        const m = matrix.length, n = matrix[0].length;
        let r = 0, c = n - 1;

        while (r < m && c >= 0) {
            if (matrix[r][c] === target) {
                return true;
            }
            if (matrix[r][c] > target) {
                c--;
            } else {
                r++;
            }
        }

        return false;
    }
}
```

```csharp
public class Solution {
    public bool SearchMatrix(int[][] matrix, int target) {
        int m = matrix.Length, n = matrix[0].Length;
        int r = 0, c = n - 1;

        while (r < m && c >= 0) {
            if (matrix[r][c] == target) {
                return true;
            }
            if (matrix[r][c] > target) {
                c--;
            } else {
                r++;
            }
        }

        return false;
    }
}
```

```go
func searchMatrix(matrix [][]int, target int) bool {
    m, n := len(matrix), len(matrix[0])
    r, c := 0, n-1

    for r < m && c >= 0 {
        if matrix[r][c] == target {
            return true
        }
        if matrix[r][c] > target {
            c--
        } else {
            r++
        }
    }

    return false
}
```

```kotlin
class Solution {
    fun searchMatrix(matrix: Array<IntArray>, target: Int): Boolean {
        val m = matrix.size
        val n = matrix[0].size
        var r = 0
        var c = n - 1

        while (r < m && c >= 0) {
            if (matrix[r][c] == target) {
                return true
            }
            if (matrix[r][c] > target) {
                c--
            } else {
                r++
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func searchMatrix(_ matrix: [[Int]], _ target: Int) -> Bool {
        let m = matrix.count
        let n = matrix[0].count
        var r = 0
        var c = n - 1

        while r < m && c >= 0 {
            if matrix[r][c] == target {
                return true
            }
            if matrix[r][c] > target {
                c -= 1
            } else {
                r += 1
            }
        }

        return false
    }
}
```

```rust
impl Solution {
    pub fn search_matrix(matrix: Vec<Vec<i32>>, target: i32) -> bool {
        let m = matrix.len();
        let n = matrix[0].len();
        let mut r = 0;
        let mut c = n as i32 - 1;

        while r < m && c >= 0 {
            let value = matrix[r][c as usize];
            if value == target {
                return true;
            }
            if value > target {
                c -= 1;
            } else {
                r += 1;
            }
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @param {number} target
     * @return {boolean}
     */
    searchMatrix(matrix: number[][], target: number): boolean {
        const m = matrix.length, n = matrix[0].length;
        let r = 0, c = n - 1;

        while (r < m && c >= 0) {
            if (matrix[r][c] === target) {
                return true;
            }
            if (matrix[r][c] > target) {
                c--;
            } else {
                r++;
            }
        }

        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m + n)$
- Space complexity: $O(1)$

> Where $m$ is the number of rows and $n$ is the number of columns of `matrix`.

---

## Common Pitfalls

### Assuming the Matrix Is Fully Sorted as One Array

In this problem a row's last value is not guaranteed to be smaller than the next row's first value (for example, `14` is larger than `3`). Flattening the matrix and running one binary search, as in the classic "Search a 2D Matrix" problem, gives wrong answers.

### Starting the Staircase at the Wrong Corner

The walk needs a corner where one direction increases and the other decreases. The top-right and bottom-left cells have this property. Starting at the top-left or bottom-right means both moves go the same way in value, so a comparison cannot tell you which direction to take.

### Moving the Wrong Pointer

When the current value is larger than `target`, move left (decrease the column). When it is smaller, move down (increase the row). Swapping these moves skips over cells that could hold the target.
