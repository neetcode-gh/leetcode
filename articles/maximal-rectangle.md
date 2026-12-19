## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2-D Arrays** - Walking a matrix row by row and keeping per-column or per-cell information
- **Largest Rectangle in a Histogram** - The 1-D problem this one reduces to, one row at a time
- **Monotonic Stack** - Finding, for each bar, how far it can extend to the left and right

---

## 1. Brute Force (Consecutive Ones per Row)

### Intuition

Fix a cell `(r, c)` as the bottom-right corner of a rectangle. If we know how many consecutive `'1'` cells end at each cell of its row (looking left), then growing the rectangle upward is simple: the rectangle's width can never exceed the smallest such run among the rows it covers.

So we first store `width[r][c]`, the length of the run of `'1'` cells ending at `(r, c)`. Then for each cell we walk upward, keep the minimum width seen so far, and compute `minWidth * height` for every height. We stop as soon as the minimum width reaches `0`, because no rectangle can pass through a `'0'`.

### Algorithm

1. Create `width` with the same shape as `matrix`, and set `res = 0`.
2. For each cell `(r, c)` where `matrix[r][c] == '1'`:
    - Set `width[r][c] = width[r][c - 1] + 1` (use `1` when `c == 0`).
    - Set `w = width[r][c]`.
    - For each row `k` from `r` up to `0`:
        - Update `w = min(w, width[k][c])`. If `w == 0`, stop.
        - Update `res = max(res, w * (r - k + 1))`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximalRectangle(self, matrix: List[List[str]]) -> int:
        ROWS, COLS = len(matrix), len(matrix[0])
        width = [[0] * COLS for _ in range(ROWS)]
        res = 0

        for r in range(ROWS):
            for c in range(COLS):
                if matrix[r][c] == "0":
                    continue
                width[r][c] = (width[r][c - 1] if c > 0 else 0) + 1
                w = width[r][c]
                for k in range(r, -1, -1):
                    w = min(w, width[k][c])
                    if w == 0:
                        break
                    res = max(res, w * (r - k + 1))

        return res
```

```java
public class Solution {
    public int maximalRectangle(char[][] matrix) {
        int rows = matrix.length, cols = matrix[0].length;
        int[][] width = new int[rows][cols];
        int res = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (matrix[r][c] == '0') {
                    continue;
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1;
                int w = width[r][c];
                for (int k = r; k >= 0; k--) {
                    w = Math.min(w, width[k][c]);
                    if (w == 0) {
                        break;
                    }
                    res = Math.max(res, w * (r - k + 1));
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
    int maximalRectangle(vector<vector<char>>& matrix) {
        int rows = matrix.size(), cols = matrix[0].size();
        vector<vector<int>> width(rows, vector<int>(cols, 0));
        int res = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (matrix[r][c] == '0') {
                    continue;
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1;
                int w = width[r][c];
                for (int k = r; k >= 0; k--) {
                    w = min(w, width[k][c]);
                    if (w == 0) {
                        break;
                    }
                    res = max(res, w * (r - k + 1));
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
     * @param {character[][]} matrix
     * @return {number}
     */
    maximalRectangle(matrix) {
        const rows = matrix.length, cols = matrix[0].length;
        const width = Array.from({ length: rows }, () => new Array(cols).fill(0));
        let res = 0;

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (matrix[r][c] === '0') {
                    continue;
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1;
                let w = width[r][c];
                for (let k = r; k >= 0; k--) {
                    w = Math.min(w, width[k][c]);
                    if (w === 0) {
                        break;
                    }
                    res = Math.max(res, w * (r - k + 1));
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximalRectangle(char[][] matrix) {
        int rows = matrix.Length, cols = matrix[0].Length;
        int[][] width = new int[rows][];
        for (int i = 0; i < rows; i++) {
            width[i] = new int[cols];
        }
        int res = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (matrix[r][c] == '0') {
                    continue;
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1;
                int w = width[r][c];
                for (int k = r; k >= 0; k--) {
                    w = Math.Min(w, width[k][c]);
                    if (w == 0) {
                        break;
                    }
                    res = Math.Max(res, w * (r - k + 1));
                }
            }
        }

        return res;
    }
}
```

```go
func maximalRectangle(matrix [][]byte) int {
    rows, cols := len(matrix), len(matrix[0])
    width := make([][]int, rows)
    for i := range width {
        width[i] = make([]int, cols)
    }
    res := 0

    for r := 0; r < rows; r++ {
        for c := 0; c < cols; c++ {
            if matrix[r][c] == '0' {
                continue
            }
            width[r][c] = 1
            if c > 0 {
                width[r][c] += width[r][c-1]
            }
            w := width[r][c]
            for k := r; k >= 0; k-- {
                if width[k][c] < w {
                    w = width[k][c]
                }
                if w == 0 {
                    break
                }
                if w*(r-k+1) > res {
                    res = w * (r - k + 1)
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximalRectangle(matrix: Array<CharArray>): Int {
        val rows = matrix.size
        val cols = matrix[0].size
        val width = Array(rows) { IntArray(cols) }
        var res = 0

        for (r in 0 until rows) {
            for (c in 0 until cols) {
                if (matrix[r][c] == '0') {
                    continue
                }
                width[r][c] = (if (c > 0) width[r][c - 1] else 0) + 1
                var w = width[r][c]
                for (k in r downTo 0) {
                    w = minOf(w, width[k][c])
                    if (w == 0) {
                        break
                    }
                    res = maxOf(res, w * (r - k + 1))
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maximalRectangle(_ matrix: [[Character]]) -> Int {
        let rows = matrix.count, cols = matrix[0].count
        var width = Array(repeating: Array(repeating: 0, count: cols), count: rows)
        var res = 0

        for r in 0..<rows {
            for c in 0..<cols {
                if matrix[r][c] == "0" {
                    continue
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1
                var w = width[r][c]
                for k in stride(from: r, through: 0, by: -1) {
                    w = min(w, width[k][c])
                    if w == 0 {
                        break
                    }
                    res = max(res, w * (r - k + 1))
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximal_rectangle(matrix: Vec<Vec<char>>) -> i32 {
        let rows = matrix.len();
        let cols = matrix[0].len();
        let mut width = vec![vec![0i32; cols]; rows];
        let mut res = 0;

        for r in 0..rows {
            for c in 0..cols {
                if matrix[r][c] == '0' {
                    continue;
                }
                width[r][c] = if c > 0 { width[r][c - 1] } else { 0 } + 1;
                let mut w = width[r][c];
                for k in (0..=r).rev() {
                    w = w.min(width[k][c]);
                    if w == 0 {
                        break;
                    }
                    res = res.max(w * (r - k + 1) as i32);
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
     * @param {character[][]} matrix
     * @return {number}
     */
    maximalRectangle(matrix: string[][]): number {
        const rows = matrix.length, cols = matrix[0].length;
        const width: number[][] = Array.from({ length: rows }, () => new Array(cols).fill(0));
        let res = 0;

        for (let r = 0; r < rows; r++) {
            for (let c = 0; c < cols; c++) {
                if (matrix[r][c] === '0') {
                    continue;
                }
                width[r][c] = (c > 0 ? width[r][c - 1] : 0) + 1;
                let w = width[r][c];
                for (let k = r; k >= 0; k--) {
                    w = Math.min(w, width[k][c]);
                    if (w === 0) {
                        break;
                    }
                    res = Math.max(res, w * (r - k + 1));
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m ^ 2 * n)$
- Space complexity: $O(m * n)$

> Where $m$ is the number of rows and $n$ is the number of columns of `matrix`.

---

## 2. Histogram + Monotonic Stack

### Intuition

Treat each row as the floor of a histogram. For every column, `heights[c]` is the number of consecutive `'1'` cells ending at the current row in that column (it resets to `0` when the cell is `'0'`). Any rectangle of ones has a bottom row, and in that row it is exactly a rectangle inside the histogram, so the answer is the best histogram rectangle over all rows.

For one histogram, a monotonic stack of increasing bar heights finds the best rectangle: when a bar is shorter than the one on top of the stack, the popped bar can no longer extend right, and the new stack top (or the left edge) marks how far it extends left. We append a bar of height `0` at the end so every remaining bar gets popped.

### Algorithm

1. Create `heights` of size `n + 1`, all `0`; the extra last entry is the sentinel. Set `res = 0`.
2. For each row of `matrix`:
    - For each column `c`, set `heights[c] = heights[c] + 1` if the cell is `'1'`, otherwise `0`.
    - Create an empty `stack` of column indices.
    - For `i` from `0` to `n`:
        - While `stack` is non-empty and `heights[stack.top] >= heights[i]`:
            - Pop the top and let `height` be its height.
            - The width is `i` if the stack is now empty, otherwise `i - stack.top - 1`.
            - Update `res = max(res, height * width)`.
        - Push `i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximalRectangle(self, matrix: List[List[str]]) -> int:
        COLS = len(matrix[0])
        heights = [0] * (COLS + 1)
        res = 0

        for row in matrix:
            for c in range(COLS):
                heights[c] = heights[c] + 1 if row[c] == "1" else 0

            stack = []
            for i in range(COLS + 1):
                while stack and heights[stack[-1]] >= heights[i]:
                    height = heights[stack.pop()]
                    width = i if not stack else i - stack[-1] - 1
                    res = max(res, height * width)
                stack.append(i)

        return res
```

```java
public class Solution {
    public int maximalRectangle(char[][] matrix) {
        int cols = matrix[0].length;
        int[] heights = new int[cols + 1];
        int res = 0;

        for (char[] row : matrix) {
            for (int c = 0; c < cols; c++) {
                heights[c] = row[c] == '1' ? heights[c] + 1 : 0;
            }

            Deque<Integer> stack = new ArrayDeque<>();
            for (int i = 0; i <= cols; i++) {
                while (!stack.isEmpty() && heights[stack.peek()] >= heights[i]) {
                    int height = heights[stack.pop()];
                    int width = stack.isEmpty() ? i : i - stack.peek() - 1;
                    res = Math.max(res, height * width);
                }
                stack.push(i);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int cols = matrix[0].size();
        vector<int> heights(cols + 1, 0);
        int res = 0;

        for (auto& row : matrix) {
            for (int c = 0; c < cols; c++) {
                heights[c] = row[c] == '1' ? heights[c] + 1 : 0;
            }

            stack<int> st;
            for (int i = 0; i <= cols; i++) {
                while (!st.empty() && heights[st.top()] >= heights[i]) {
                    int height = heights[st.top()];
                    st.pop();
                    int width = st.empty() ? i : i - st.top() - 1;
                    res = max(res, height * width);
                }
                st.push(i);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {character[][]} matrix
     * @return {number}
     */
    maximalRectangle(matrix) {
        const cols = matrix[0].length;
        const heights = new Array(cols + 1).fill(0);
        let res = 0;

        for (const row of matrix) {
            for (let c = 0; c < cols; c++) {
                heights[c] = row[c] === '1' ? heights[c] + 1 : 0;
            }

            const stack = [];
            for (let i = 0; i <= cols; i++) {
                while (stack.length && heights[stack[stack.length - 1]] >= heights[i]) {
                    const height = heights[stack.pop()];
                    const width = stack.length ? i - stack[stack.length - 1] - 1 : i;
                    res = Math.max(res, height * width);
                }
                stack.push(i);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximalRectangle(char[][] matrix) {
        int cols = matrix[0].Length;
        int[] heights = new int[cols + 1];
        int res = 0;

        foreach (char[] row in matrix) {
            for (int c = 0; c < cols; c++) {
                heights[c] = row[c] == '1' ? heights[c] + 1 : 0;
            }

            Stack<int> stack = new Stack<int>();
            for (int i = 0; i <= cols; i++) {
                while (stack.Count > 0 && heights[stack.Peek()] >= heights[i]) {
                    int height = heights[stack.Pop()];
                    int width = stack.Count == 0 ? i : i - stack.Peek() - 1;
                    res = Math.Max(res, height * width);
                }
                stack.Push(i);
            }
        }

        return res;
    }
}
```

```go
func maximalRectangle(matrix [][]byte) int {
    cols := len(matrix[0])
    heights := make([]int, cols+1)
    res := 0

    for _, row := range matrix {
        for c := 0; c < cols; c++ {
            if row[c] == '1' {
                heights[c]++
            } else {
                heights[c] = 0
            }
        }

        stack := []int{}
        for i := 0; i <= cols; i++ {
            for len(stack) > 0 && heights[stack[len(stack)-1]] >= heights[i] {
                height := heights[stack[len(stack)-1]]
                stack = stack[:len(stack)-1]
                width := i
                if len(stack) > 0 {
                    width = i - stack[len(stack)-1] - 1
                }
                if height*width > res {
                    res = height * width
                }
            }
            stack = append(stack, i)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximalRectangle(matrix: Array<CharArray>): Int {
        val cols = matrix[0].size
        val heights = IntArray(cols + 1)
        var res = 0

        for (row in matrix) {
            for (c in 0 until cols) {
                heights[c] = if (row[c] == '1') heights[c] + 1 else 0
            }

            val stack = ArrayDeque<Int>()
            for (i in 0..cols) {
                while (stack.isNotEmpty() && heights[stack.last()] >= heights[i]) {
                    val height = heights[stack.removeLast()]
                    val width = if (stack.isEmpty()) i else i - stack.last() - 1
                    res = maxOf(res, height * width)
                }
                stack.addLast(i)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maximalRectangle(_ matrix: [[Character]]) -> Int {
        let cols = matrix[0].count
        var heights = Array(repeating: 0, count: cols + 1)
        var res = 0

        for row in matrix {
            for c in 0..<cols {
                heights[c] = row[c] == "1" ? heights[c] + 1 : 0
            }

            var stack = [Int]()
            for i in 0...cols {
                while let top = stack.last, heights[top] >= heights[i] {
                    stack.removeLast()
                    let width = stack.isEmpty ? i : i - stack.last! - 1
                    res = max(res, heights[top] * width)
                }
                stack.append(i)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximal_rectangle(matrix: Vec<Vec<char>>) -> i32 {
        let cols = matrix[0].len();
        let mut heights = vec![0i32; cols + 1];
        let mut res = 0;

        for row in &matrix {
            for c in 0..cols {
                heights[c] = if row[c] == '1' { heights[c] + 1 } else { 0 };
            }

            let mut stack: Vec<usize> = Vec::new();
            for i in 0..=cols {
                while let Some(&top) = stack.last() {
                    if heights[top] < heights[i] {
                        break;
                    }
                    stack.pop();
                    let width = match stack.last() {
                        Some(&left) => i - left - 1,
                        None => i,
                    };
                    res = res.max(heights[top] * width as i32);
                }
                stack.push(i);
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {character[][]} matrix
     * @return {number}
     */
    maximalRectangle(matrix: string[][]): number {
        const cols = matrix[0].length;
        const heights: number[] = new Array(cols + 1).fill(0);
        let res = 0;

        for (const row of matrix) {
            for (let c = 0; c < cols; c++) {
                heights[c] = row[c] === '1' ? heights[c] + 1 : 0;
            }

            const stack: number[] = [];
            for (let i = 0; i <= cols; i++) {
                while (stack.length && heights[stack[stack.length - 1]] >= heights[i]) {
                    const height = heights[stack.pop()!];
                    const width = stack.length ? i - stack[stack.length - 1] - 1 : i;
                    res = Math.max(res, height * width);
                }
                stack.push(i);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(n)$

> Where $m$ is the number of rows and $n$ is the number of columns of `matrix`.

---

## Common Pitfalls

### Not Resetting a Column Height on a Zero

When a cell is `'0'`, the height of that column must go back to `0`, not stay at its previous value. A rectangle cannot pass through a `'0'`, so carrying the old height over would count bars that are no longer connected to the current row.

### Forgetting the Sentinel Bar

Without a final bar of height `0`, the bars still on the stack when the row ends are never popped, so rectangles that extend to the right edge are missed. Allocating `n + 1` heights, with the last one always `0`, flushes the stack.

### Computing the Width After Popping

The width of a popped bar depends on the new stack top after the pop, not the one before it. If the stack is empty the bar extends all the way to the left edge, so the width is `i`; otherwise it is `i - top - 1`.

### Treating Characters as Numbers

The matrix holds the characters `'0'` and `'1'`, not integers. Compare each cell to the character `'1'` (or the string `"1"` where cells are strings), not to the integer `1`. Comparing a character or string to an integer never matches in many languages, so every height stays `0`.
