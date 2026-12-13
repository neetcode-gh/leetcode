## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Singly Linked Lists** - Traversing nodes sequentially via `.next` pointers until reaching null
- **2D Matrix Manipulation** - Initializing an `m x n` grid with a default sentinel value (`-1`)
- **Spiral Traversal** - Tracking shrinking boundaries or rotating direction vectors clockwise

---

## 1. Layer-by-Layer (Boundary Tracking)

### Intuition

We can fill the matrix ring by ring from the outside inward, just like standard spiral matrix traversal. Maintain four boundaries—`top`, `bottom`, `left`, and `right`—representing the unfilled rectangular submatrix.

Each pass walks along the four edges of the current layer in clockwise order (top row left-to-right, right column top-to-bottom, bottom row right-to-left, left column bottom-to-top) and shrinks the corresponding boundary after completing each edge. Since the matrix is pre-filled with `-1` and the linked list has at most `m * n` nodes, we can return immediately as soon as `head` becomes null.

### Algorithm

1. Initialize an `m x n` matrix `res` filled with `-1`.
2. Set `top = 0`, `bottom = m - 1`, `left = 0`, and `right = n - 1`.
3. While `head` is not null:
   - Traverse `c` from `left` to `right`: if `head` is null, return `res`; otherwise set `res[top][c] = head.val` and advance `head`. Increment `top`.
   - Traverse `r` from `top` to `bottom`: if `head` is null, return `res`; otherwise set `res[r][right] = head.val` and advance `head`. Decrement `right`.
   - Traverse `c` from `right` down to `left`: if `head` is null, return `res`; otherwise set `res[bottom][c] = head.val` and advance `head`. Decrement `bottom`.
   - Traverse `r` from `bottom` down to `top`: if `head` is null, return `res`; otherwise set `res[r][left] = head.val` and advance `head`. Increment `left`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def spiralMatrix(
        self, m: int, n: int, head: Optional[ListNode]
    ) -> List[List[int]]:
        res = [[-1] * n for _ in range(m)]
        top, bottom = 0, m - 1
        left, right = 0, n - 1

        while head:
            for c in range(left, right + 1):
                if not head:
                    return res
                res[top][c] = head.val
                head = head.next
            top += 1

            for r in range(top, bottom + 1):
                if not head:
                    return res
                res[r][right] = head.val
                head = head.next
            right -= 1

            for c in range(right, left - 1, -1):
                if not head:
                    return res
                res[bottom][c] = head.val
                head = head.next
            bottom -= 1

            for r in range(bottom, top - 1, -1):
                if not head:
                    return res
                res[r][left] = head.val
                head = head.next
            left += 1

        return res
```

```java
public class Solution {
    public int[][] spiralMatrix(int m, int n, ListNode head) {
        int[][] res = new int[m][n];
        for (int[] row : res) {
            Arrays.fill(row, -1);
        }

        int top = 0, bottom = m - 1;
        int left = 0, right = n - 1;

        while (head != null) {
            for (int c = left; c <= right; c++) {
                if (head == null) return res;
                res[top][c] = head.val;
                head = head.next;
            }
            top++;

            for (int r = top; r <= bottom; r++) {
                if (head == null) return res;
                res[r][right] = head.val;
                head = head.next;
            }
            right--;

            for (int c = right; c >= left; c--) {
                if (head == null) return res;
                res[bottom][c] = head.val;
                head = head.next;
            }
            bottom--;

            for (int r = bottom; r >= top; r--) {
                if (head == null) return res;
                res[r][left] = head.val;
                head = head.next;
            }
            left++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> spiralMatrix(int m, int n, ListNode* head) {
        vector<vector<int>> res(m, vector<int>(n, -1));
        int top = 0, bottom = m - 1;
        int left = 0, right = n - 1;

        while (head) {
            for (int c = left; c <= right; c++) {
                if (!head) return res;
                res[top][c] = head->val;
                head = head->next;
            }
            top++;

            for (int r = top; r <= bottom; r++) {
                if (!head) return res;
                res[r][right] = head->val;
                head = head->next;
            }
            right--;

            for (int c = right; c >= left; c--) {
                if (!head) return res;
                res[bottom][c] = head->val;
                head = head->next;
            }
            bottom--;

            for (int r = bottom; r >= top; r--) {
                if (!head) return res;
                res[r][left] = head->val;
                head = head->next;
            }
            left++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {ListNode} head
     * @return {number[][]}
     */
    spiralMatrix(m, n, head) {
        const res = Array.from({ length: m }, () => Array(n).fill(-1));
        let top = 0,
            bottom = m - 1;
        let left = 0,
            right = n - 1;

        while (head) {
            for (let c = left; c <= right; c++) {
                if (!head) return res;
                res[top][c] = head.val;
                head = head.next;
            }
            top++;

            for (let r = top; r <= bottom; r++) {
                if (!head) return res;
                res[r][right] = head.val;
                head = head.next;
            }
            right--;

            for (let c = right; c >= left; c--) {
                if (!head) return res;
                res[bottom][c] = head.val;
                head = head.next;
            }
            bottom--;

            for (let r = bottom; r >= top; r--) {
                if (!head) return res;
                res[r][left] = head.val;
                head = head.next;
            }
            left++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] SpiralMatrix(int m, int n, ListNode head) {
        int[][] res = new int[m][];
        for (int i = 0; i < m; i++) {
            res[i] = new int[n];
            Array.Fill(res[i], -1);
        }

        int top = 0, bottom = m - 1;
        int left = 0, right = n - 1;

        while (head != null) {
            for (int c = left; c <= right; c++) {
                if (head == null) return res;
                res[top][c] = head.val;
                head = head.next;
            }
            top++;

            for (int r = top; r <= bottom; r++) {
                if (head == null) return res;
                res[r][right] = head.val;
                head = head.next;
            }
            right--;

            for (int c = right; c >= left; c--) {
                if (head == null) return res;
                res[bottom][c] = head.val;
                head = head.next;
            }
            bottom--;

            for (int r = bottom; r >= top; r--) {
                if (head == null) return res;
                res[r][left] = head.val;
                head = head.next;
            }
            left++;
        }

        return res;
    }
}
```

```go
func spiralMatrix(m int, n int, head *ListNode) [][]int {
    res := make([][]int, m)
    for i := range res {
        res[i] = make([]int, n)
        for j := range res[i] {
            res[i][j] = -1
        }
    }

    top, bottom := 0, m-1
    left, right := 0, n-1

    for head != nil {
        for c := left; c <= right; c++ {
            if head == nil {
                return res
            }
            res[top][c] = head.Val
            head = head.Next
        }
        top++

        for r := top; r <= bottom; r++ {
            if head == nil {
                return res
            }
            res[r][right] = head.Val
            head = head.Next
        }
        right--

        for c := right; c >= left; c-- {
            if head == nil {
                return res
            }
            res[bottom][c] = head.Val
            head = head.Next
        }
        bottom--

        for r := bottom; r >= top; r-- {
            if head == nil {
                return res
            }
            res[r][left] = head.Val
            head = head.Next
        }
        left++
    }

    return res
}
```

```kotlin
class Solution {
    fun spiralMatrix(m: Int, n: Int, head: ListNode?): Array<IntArray> {
        val res = Array(m) { IntArray(n) { -1 } }
        var top = 0
        var bottom = m - 1
        var left = 0
        var right = n - 1
        var cur = head

        while (cur != null) {
            for (c in left..right) {
                if (cur == null) return res
                res[top][c] = cur.`val`
                cur = cur.next
            }
            top++

            for (r in top..bottom) {
                if (cur == null) return res
                res[r][right] = cur.`val`
                cur = cur.next
            }
            right--

            for (c in right downTo left) {
                if (cur == null) return res
                res[bottom][c] = cur.`val`
                cur = cur.next
            }
            bottom--

            for (r in bottom downTo top) {
                if (cur == null) return res
                res[r][left] = cur.`val`
                cur = cur.next
            }
            left++
        }

        return res
    }
}
```

```swift
class Solution {
    func spiralMatrix(_ m: Int, _ n: Int, _ head: ListNode?) -> [[Int]] {
        var res = Array(repeating: Array(repeating: -1, count: n), count: m)
        var top = 0, bottom = m - 1
        var left = 0, right = n - 1
        var cur = head

        while cur != nil {
            if left <= right {
                for c in left...right {
                    guard let node = cur else { return res }
                    res[top][c] = node.val
                    cur = node.next
                }
            }
            top += 1

            if top <= bottom {
                for r in top...bottom {
                    guard let node = cur else { return res }
                    res[r][right] = node.val
                    cur = node.next
                }
            }
            right -= 1

            for c in stride(from: right, through: left, by: -1) {
                guard let node = cur else { return res }
                res[bottom][c] = node.val
                cur = node.next
            }
            bottom -= 1

            for r in stride(from: bottom, through: top, by: -1) {
                guard let node = cur else { return res }
                res[r][left] = node.val
                cur = node.next
            }
            left += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn spiral_matrix(m: i32, n: i32, mut head: Option<Box<ListNode>>) -> Vec<Vec<i32>> {
        let mut res = vec![vec![-1; n as usize]; m as usize];
        let (mut top, mut bottom) = (0, m - 1);
        let (mut left, mut right) = (0, n - 1);

        while head.is_some() {
            for c in left..=right {
                if let Some(mut node) = head.take() {
                    res[top as usize][c as usize] = node.val;
                    head = node.next.take();
                } else {
                    return res;
                }
            }
            top += 1;

            for r in top..=bottom {
                if let Some(mut node) = head.take() {
                    res[r as usize][right as usize] = node.val;
                    head = node.next.take();
                } else {
                    return res;
                }
            }
            right -= 1;

            for c in (left..=right).rev() {
                if let Some(mut node) = head.take() {
                    res[bottom as usize][c as usize] = node.val;
                    head = node.next.take();
                } else {
                    return res;
                }
            }
            bottom -= 1;

            for r in (top..=bottom).rev() {
                if let Some(mut node) = head.take() {
                    res[r as usize][left as usize] = node.val;
                    head = node.next.take();
                } else {
                    return res;
                }
            }
            left += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {ListNode | null} head
     * @return {number[][]}
     */
    spiralMatrix(m: number, n: number, head: ListNode | null): number[][] {
        const res: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(-1),
        );
        let top = 0,
            bottom = m - 1;
        let left = 0,
            right = n - 1;

        while (head) {
            for (let c = left; c <= right; c++) {
                if (!head) return res;
                res[top][c] = head.val;
                head = head.next;
            }
            top++;

            for (let r = top; r <= bottom; r++) {
                if (!head) return res;
                res[r][right] = head.val;
                head = head.next;
            }
            right--;

            for (let c = right; c >= left; c--) {
                if (!head) return res;
                res[bottom][c] = head.val;
                head = head.next;
            }
            bottom--;

            for (let r = bottom; r >= top; r--) {
                if (!head) return res;
                res[r][left] = head.val;
                head = head.next;
            }
            left++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$ extra space, $O(m \cdot n)$ for the output matrix.

> Initializing all $m \cdot n$ cells to `-1` takes $O(m \cdot n)$ time, and each linked-list node is visited at most once in $O(1)$ time.

---

## 2. Direction Vectors Simulation

### Intuition

Instead of writing four separate loops per layer, we can unify the traversal into a single loop driven by a direction array `[(0, 1), (1, 0), (0, -1), (-1, 0)]` (right, down, left, up).

Because the constraints guarantee `0 <= Node.val <= 1000`, the initial sentinel value `-1` uniquely marks unvisited cells. Before stepping from `(r, c)` to the next cell `(nr, nc)`, we check whether `(nr, nc)` is out of bounds or already filled (`res[nr][nc] != -1`). If so, we rotate clockwise to the next direction and step forward.

### Algorithm

1. Initialize an `m x n` matrix `res` with `-1`.
2. Set `(r, c) = (0, 0)`, direction index `d = 0`, and `dirs = [[0, 1], [1, 0], [0, -1], [-1, 0]]`.
3. While `head` is not null:
   - Assign `res[r][c] = head.val` and advance `head = head.next`.
   - If `head` is now null, break.
   - Compute candidate next cell `(nr, nc) = (r + dirs[d][0], c + dirs[d][1])`.
   - If `(nr, nc)` is out of bounds or `res[nr][nc] != -1`, turn clockwise: `d = (d + 1) % 4`.
   - Update `r += dirs[d][0]` and `c += dirs[d][1]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def spiralMatrix(
        self, m: int, n: int, head: Optional[ListNode]
    ) -> List[List[int]]:
        res = [[-1] * n for _ in range(m)]
        dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        r = c = d = 0

        while head:
            res[r][c] = head.val
            head = head.next
            if not head:
                break

            nr, nc = r + dirs[d][0], c + dirs[d][1]
            if not (0 <= nr < m and 0 <= nc < n) or res[nr][nc] != -1:
                d = (d + 1) % 4

            r += dirs[d][0]
            c += dirs[d][1]

        return res
```

```java
public class Solution {
    public int[][] spiralMatrix(int m, int n, ListNode head) {
        int[][] res = new int[m][n];
        for (int[] row : res) {
            Arrays.fill(row, -1);
        }

        int[][] dirs = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        int r = 0, c = 0, d = 0;

        while (head != null) {
            res[r][c] = head.val;
            head = head.next;
            if (head == null) break;

            int nr = r + dirs[d][0];
            int nc = c + dirs[d][1];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1) {
                d = (d + 1) % 4;
            }

            r += dirs[d][0];
            c += dirs[d][1];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> spiralMatrix(int m, int n, ListNode* head) {
        vector<vector<int>> res(m, vector<int>(n, -1));
        int dirs[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        int r = 0, c = 0, d = 0;

        while (head) {
            res[r][c] = head->val;
            head = head->next;
            if (!head) break;

            int nr = r + dirs[d][0];
            int nc = c + dirs[d][1];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1) {
                d = (d + 1) % 4;
            }

            r += dirs[d][0];
            c += dirs[d][1];
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {ListNode} head
     * @return {number[][]}
     */
    spiralMatrix(m, n, head) {
        const res = Array.from({ length: m }, () => Array(n).fill(-1));
        const dirs = [
            [0, 1],
            [1, 0],
            [0, -1],
            [-1, 0],
        ];
        let r = 0,
            c = 0,
            d = 0;

        while (head) {
            res[r][c] = head.val;
            head = head.next;
            if (!head) break;

            const nr = r + dirs[d][0];
            const nc = c + dirs[d][1];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] !== -1) {
                d = (d + 1) % 4;
            }

            r += dirs[d][0];
            c += dirs[d][1];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[][] SpiralMatrix(int m, int n, ListNode head) {
        int[][] res = new int[m][];
        for (int i = 0; i < m; i++) {
            res[i] = new int[n];
            Array.Fill(res[i], -1);
        }

        int[][] dirs = {
            new[] { 0, 1 }, new[] { 1, 0 },
            new[] { 0, -1 }, new[] { -1, 0 }
        };
        int r = 0, c = 0, d = 0;

        while (head != null) {
            res[r][c] = head.val;
            head = head.next;
            if (head == null) break;

            int nr = r + dirs[d][0];
            int nc = c + dirs[d][1];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1) {
                d = (d + 1) % 4;
            }

            r += dirs[d][0];
            c += dirs[d][1];
        }

        return res;
    }
}
```

```go
func spiralMatrix(m int, n int, head *ListNode) [][]int {
    res := make([][]int, m)
    for i := range res {
        res[i] = make([]int, n)
        for j := range res[i] {
            res[i][j] = -1
        }
    }

    dirs := [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}
    r, c, d := 0, 0, 0

    for head != nil {
        res[r][c] = head.Val
        head = head.Next
        if head == nil {
            break
        }

        nr, nc := r+dirs[d][0], c+dirs[d][1]
        if nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1 {
            d = (d + 1) % 4
        }

        r += dirs[d][0]
        c += dirs[d][1]
    }

    return res
}
```

```kotlin
class Solution {
    fun spiralMatrix(m: Int, n: Int, head: ListNode?): Array<IntArray> {
        val res = Array(m) { IntArray(n) { -1 } }
        val dirs = arrayOf(
            intArrayOf(0, 1), intArrayOf(1, 0),
            intArrayOf(0, -1), intArrayOf(-1, 0)
        )
        var r = 0
        var c = 0
        var d = 0
        var cur = head

        while (cur != null) {
            res[r][c] = cur.`val`
            cur = cur.next
            if (cur == null) break

            val nr = r + dirs[d][0]
            val nc = c + dirs[d][1]
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1) {
                d = (d + 1) % 4
            }

            r += dirs[d][0]
            c += dirs[d][1]
        }

        return res
    }
}
```

```swift
class Solution {
    func spiralMatrix(_ m: Int, _ n: Int, _ head: ListNode?) -> [[Int]] {
        var res = Array(repeating: Array(repeating: -1, count: n), count: m)
        let dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        var r = 0, c = 0, d = 0
        var cur = head

        while let node = cur {
            res[r][c] = node.val
            cur = node.next
            if cur == nil { break }

            let nr = r + dirs[d].0
            let nc = c + dirs[d].1
            if nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] != -1 {
                d = (d + 1) % 4
            }

            r += dirs[d].0
            c += dirs[d].1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn spiral_matrix(m: i32, n: i32, mut head: Option<Box<ListNode>>) -> Vec<Vec<i32>> {
        let mut res = vec![vec![-1; n as usize]; m as usize];
        let dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)];
        let (mut r, mut c, mut d) = (0i32, 0i32, 0usize);

        while let Some(mut node) = head.take() {
            res[r as usize][c as usize] = node.val;
            head = node.next.take();
            if head.is_none() {
                break;
            }

            let (nr, nc) = (r + dirs[d].0, c + dirs[d].1);
            if nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr as usize][nc as usize] != -1 {
                d = (d + 1) % 4;
            }

            r += dirs[d].0;
            c += dirs[d].1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} m
     * @param {number} n
     * @param {ListNode | null} head
     * @return {number[][]}
     */
    spiralMatrix(m: number, n: number, head: ListNode | null): number[][] {
        const res: number[][] = Array.from({ length: m }, () =>
            Array(n).fill(-1),
        );
        const dirs = [
            [0, 1],
            [1, 0],
            [0, -1],
            [-1, 0],
        ];
        let r = 0,
            c = 0,
            d = 0;

        while (head) {
            res[r][c] = head.val;
            head = head.next;
            if (!head) break;

            const nr = r + dirs[d][0];
            const nc = c + dirs[d][1];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || res[nr][nc] !== -1) {
                d = (d + 1) % 4;
            }

            r += dirs[d][0];
            c += dirs[d][1];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n)$
- Space complexity: $O(1)$ extra space, $O(m \cdot n)$ for the output matrix.

> Every cell is initialized once to `-1`, and each node in the linked list performs $O(1)$ work to write its value and choose the next coordinate.

---

## Common Pitfalls

### Treating `0` as Unvisited

Node values satisfy `0 <= Node.val <= 1000`, so `0` is a valid linked-list value. Always pre-fill the grid with `-1` and explicitly check `res[nr][nc] != -1` rather than initializing with `0` or relying on truthiness checks.

### Forgetting to Stop Early When the List Ends

In a layer-by-layer traversal, checking `head != null` only on the outer `while` loop can cause a null pointer dereference midway through a row or column. Always check whether `head` is null inside each directional loop (or immediately after advancing `head` in the direction-vector loop).

### Shared Row References When Initializing the Matrix

In Python (`[[-1] * n] * m`) or JavaScript (`Array(m).fill(Array(n).fill(-1))`), copying the same inner array reference across all rows causes writes in one row to overwrite every other row. Always construct a distinct inner array for each row.
