## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Splitting a range of boxes into smaller ranges after one choice
- **Dynamic Programming (Memoization)** - Caching results of overlapping subproblems keyed by several parameters
- **Interval DP** - Defining states over a contiguous range `[l, r]` of the array
- **3-D Arrays** - Storing a table indexed by left end, right end and an extra count

---

## 1. Recursion

### Intuition

A range `[l, r]` alone is not enough to describe a subproblem: removing a middle group can bring two same-colored boxes together, so the boxes at the far left may later join a group that lies far to their right. To remember this, add a third parameter `k`: the number of extra boxes, all the same color as `boxes[l]`, that are already attached to the left of the range and will be removed together with `boxes[l]`.

With state `(l, r, k)` there are two choices for the box at `l`:

- Remove it now together with its `k` attached boxes, earning $(k + 1)^2$ points, and solve the rest `[l + 1, r]` with nothing attached.
- Pick a later box `m` of the same color. First clear everything strictly between, `[l + 1, m - 1]`, with nothing attached. Then `boxes[l]` and its attached boxes join `m`, which gives the state `(m, r, k + 1)`.

The answer is the best of all these choices. Trying every option with no caching repeats the same states exponentially often, so this version is only a stepping stone.

### Algorithm

1. Define `dfs(l, r, k)` as the best score for `boxes[l..r]` when `k` extra boxes of color `boxes[l]` are attached to the left.
2. If `l > r`, return `0`.
3. Start with `res = (k + 1) * (k + 1) + dfs(l + 1, r, 0)`.
4. For every `m` from `l + 1` to `r` with `boxes[m] == boxes[l]`:
    - Update `res = max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1))`.
5. Return `res`, and start with `dfs(0, n - 1, 0)`.

::tabs-start

```python
class Solution:
    def removeBoxes(self, boxes: List[int]) -> int:
        def dfs(l, r, k):
            if l > r:
                return 0

            res = (k + 1) * (k + 1) + dfs(l + 1, r, 0)
            for m in range(l + 1, r + 1):
                if boxes[m] == boxes[l]:
                    res = max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1))
            return res

        return dfs(0, len(boxes) - 1, 0)
```

```java
public class Solution {
    private int[] boxes;

    public int removeBoxes(int[] boxes) {
        this.boxes = boxes;
        return dfs(0, boxes.length - 1, 0);
    }

    private int dfs(int l, int r, int k) {
        if (l > r) {
            return 0;
        }

        int res = (k + 1) * (k + 1) + dfs(l + 1, r, 0);
        for (int m = l + 1; m <= r; m++) {
            if (boxes[m] == boxes[l]) {
                res = Math.max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1));
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int removeBoxes(vector<int>& boxes) {
        return dfs(boxes, 0, (int)boxes.size() - 1, 0);
    }

private:
    int dfs(vector<int>& boxes, int l, int r, int k) {
        if (l > r) {
            return 0;
        }

        int res = (k + 1) * (k + 1) + dfs(boxes, l + 1, r, 0);
        for (int m = l + 1; m <= r; m++) {
            if (boxes[m] == boxes[l]) {
                res = max(res, dfs(boxes, l + 1, m - 1, 0) + dfs(boxes, m, r, k + 1));
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} boxes
     * @return {number}
     */
    removeBoxes(boxes) {
        const dfs = (l, r, k) => {
            if (l > r) {
                return 0;
            }

            let res = (k + 1) * (k + 1) + dfs(l + 1, r, 0);
            for (let m = l + 1; m <= r; m++) {
                if (boxes[m] === boxes[l]) {
                    res = Math.max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1));
                }
            }
            return res;
        };

        return dfs(0, boxes.length - 1, 0);
    }
}
```

```csharp
public class Solution {
    private int[] boxes;

    public int RemoveBoxes(int[] boxes) {
        this.boxes = boxes;
        return Dfs(0, boxes.Length - 1, 0);
    }

    private int Dfs(int l, int r, int k) {
        if (l > r) {
            return 0;
        }

        int res = (k + 1) * (k + 1) + Dfs(l + 1, r, 0);
        for (int m = l + 1; m <= r; m++) {
            if (boxes[m] == boxes[l]) {
                res = Math.Max(res, Dfs(l + 1, m - 1, 0) + Dfs(m, r, k + 1));
            }
        }
        return res;
    }
}
```

```go
func removeBoxes(boxes []int) int {
    var dfs func(l, r, k int) int
    dfs = func(l, r, k int) int {
        if l > r {
            return 0
        }

        res := (k+1)*(k+1) + dfs(l+1, r, 0)
        for m := l + 1; m <= r; m++ {
            if boxes[m] == boxes[l] {
                res = max(res, dfs(l+1, m-1, 0)+dfs(m, r, k+1))
            }
        }
        return res
    }

    return dfs(0, len(boxes)-1, 0)
}
```

```kotlin
class Solution {
    fun removeBoxes(boxes: IntArray): Int {
        fun dfs(l: Int, r: Int, k: Int): Int {
            if (l > r) {
                return 0
            }

            var res = (k + 1) * (k + 1) + dfs(l + 1, r, 0)
            for (m in l + 1..r) {
                if (boxes[m] == boxes[l]) {
                    res = maxOf(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1))
                }
            }
            return res
        }

        return dfs(0, boxes.size - 1, 0)
    }
}
```

```swift
class Solution {
    func removeBoxes(_ boxes: [Int]) -> Int {
        func dfs(_ l: Int, _ r: Int, _ k: Int) -> Int {
            if l > r {
                return 0
            }

            var res = (k + 1) * (k + 1) + dfs(l + 1, r, 0)
            if l + 1 <= r {
                for m in (l + 1)...r {
                    if boxes[m] == boxes[l] {
                        res = max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1))
                    }
                }
            }
            return res
        }

        return dfs(0, boxes.count - 1, 0)
    }
}
```

```rust
impl Solution {
    pub fn remove_boxes(boxes: Vec<i32>) -> i32 {
        fn dfs(boxes: &Vec<i32>, l: i32, r: i32, k: i32) -> i32 {
            if l > r {
                return 0;
            }

            let mut res = (k + 1) * (k + 1) + dfs(boxes, l + 1, r, 0);
            for m in l + 1..=r {
                if boxes[m as usize] == boxes[l as usize] {
                    res = res.max(dfs(boxes, l + 1, m - 1, 0) + dfs(boxes, m, r, k + 1));
                }
            }
            res
        }

        dfs(&boxes, 0, boxes.len() as i32 - 1, 0)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} boxes
     * @return {number}
     */
    removeBoxes(boxes: number[]): number {
        const dfs = (l: number, r: number, k: number): number => {
            if (l > r) {
                return 0;
            }

            let res = (k + 1) * (k + 1) + dfs(l + 1, r, 0);
            for (let m = l + 1; m <= r; m++) {
                if (boxes[m] === boxes[l]) {
                    res = Math.max(res, dfs(l + 1, m - 1, 0) + dfs(m, r, k + 1));
                }
            }
            return res;
        };

        return dfs(0, boxes.length - 1, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 3^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `boxes`. The worst case is when all boxes have the same color: every later box is a match, the recursion makes $2 \cdot 3^{n-1}$ calls, and each call loops over up to $n$ boxes.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

The recursion revisits the same triples `(l, r, k)` many times, and there are only $O(n^3)$ distinct triples, so we cache each result in a table `memo[l][r][k]` (the Python code uses a dictionary keyed by the triple). Every real score is at least `1`, so `0` safely means "not computed yet".

We can also shrink the state space. If `boxes[l + 1]` has the same color as `boxes[l]`, removing them together is never worse than separating them, so we absorb the whole run of equal neighbors into `k` before doing anything else: move `l` forward and increase `k` for every equal neighbor. After this, `boxes[l + 1]` is a different color (or `l == r`), which means the only matches worth trying are boxes `m` of the same color that directly follow a different color, `boxes[m - 1] != boxes[l]`. Boxes inside a run are already covered by joining the run's first box.

### Algorithm

1. Create `memo[n][n][n]`, filled with `0`.
2. Define `dp(l, r, k)` as in the recursion, returning `0` when `l > r`.
3. While `l < r` and `boxes[l + 1] == boxes[l]`, move `l` forward and increase `k`.
4. If `memo[l][r][k]` is set, return it.
5. Start with `best = (k + 1) * (k + 1) + dp(l + 1, r, 0)`.
6. For every `m` from `l + 2` to `r` with `boxes[m] == boxes[l]` and `boxes[m - 1] != boxes[l]`:
    - Update `best = max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1))`.
7. Store `best` in `memo[l][r][k]` and return it.

::tabs-start

```python
class Solution:
    def removeBoxes(self, boxes: List[int]) -> int:
        n = len(boxes)
        memo = {}

        def dp(l, r, k):
            if l > r:
                return 0
            while l < r and boxes[l + 1] == boxes[l]:
                l += 1
                k += 1
            if (l, r, k) in memo:
                return memo[(l, r, k)]

            best = (k + 1) * (k + 1) + dp(l + 1, r, 0)
            for m in range(l + 2, r + 1):
                if boxes[m] == boxes[l] and boxes[m - 1] != boxes[l]:
                    best = max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1))

            memo[(l, r, k)] = best
            return best

        return dp(0, n - 1, 0)
```

```java
public class Solution {
    private int[] boxes;
    private int[][][] memo;

    public int removeBoxes(int[] boxes) {
        int n = boxes.length;
        this.boxes = boxes;
        this.memo = new int[n][n][n];
        return dp(0, n - 1, 0);
    }

    private int dp(int l, int r, int k) {
        if (l > r) {
            return 0;
        }
        while (l < r && boxes[l + 1] == boxes[l]) {
            l++;
            k++;
        }
        if (memo[l][r][k] > 0) {
            return memo[l][r][k];
        }

        int best = (k + 1) * (k + 1) + dp(l + 1, r, 0);
        for (int m = l + 2; m <= r; m++) {
            if (boxes[m] == boxes[l] && boxes[m - 1] != boxes[l]) {
                best = Math.max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1));
            }
        }

        memo[l][r][k] = best;
        return best;
    }
}
```

```cpp
class Solution {
public:
    int removeBoxes(vector<int>& boxes) {
        int n = boxes.size();
        vector<vector<vector<int>>> memo(n, vector<vector<int>>(n, vector<int>(n, 0)));
        return dp(boxes, memo, 0, n - 1, 0);
    }

private:
    int dp(vector<int>& boxes, vector<vector<vector<int>>>& memo, int l, int r, int k) {
        if (l > r) {
            return 0;
        }
        while (l < r && boxes[l + 1] == boxes[l]) {
            l++;
            k++;
        }
        if (memo[l][r][k] > 0) {
            return memo[l][r][k];
        }

        int best = (k + 1) * (k + 1) + dp(boxes, memo, l + 1, r, 0);
        for (int m = l + 2; m <= r; m++) {
            if (boxes[m] == boxes[l] && boxes[m - 1] != boxes[l]) {
                best = max(best, dp(boxes, memo, l + 1, m - 1, 0) + dp(boxes, memo, m, r, k + 1));
            }
        }

        memo[l][r][k] = best;
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} boxes
     * @return {number}
     */
    removeBoxes(boxes) {
        const n = boxes.length;
        const memo = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Array(n).fill(0)),
        );

        const dp = (l, r, k) => {
            if (l > r) {
                return 0;
            }
            while (l < r && boxes[l + 1] === boxes[l]) {
                l++;
                k++;
            }
            if (memo[l][r][k] > 0) {
                return memo[l][r][k];
            }

            let best = (k + 1) * (k + 1) + dp(l + 1, r, 0);
            for (let m = l + 2; m <= r; m++) {
                if (boxes[m] === boxes[l] && boxes[m - 1] !== boxes[l]) {
                    best = Math.max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1));
                }
            }

            memo[l][r][k] = best;
            return best;
        };

        return dp(0, n - 1, 0);
    }
}
```

```csharp
public class Solution {
    private int[] boxes;
    private int[,,] memo;

    public int RemoveBoxes(int[] boxes) {
        int n = boxes.Length;
        this.boxes = boxes;
        this.memo = new int[n, n, n];
        return Dp(0, n - 1, 0);
    }

    private int Dp(int l, int r, int k) {
        if (l > r) {
            return 0;
        }
        while (l < r && boxes[l + 1] == boxes[l]) {
            l++;
            k++;
        }
        if (memo[l, r, k] > 0) {
            return memo[l, r, k];
        }

        int best = (k + 1) * (k + 1) + Dp(l + 1, r, 0);
        for (int m = l + 2; m <= r; m++) {
            if (boxes[m] == boxes[l] && boxes[m - 1] != boxes[l]) {
                best = Math.Max(best, Dp(l + 1, m - 1, 0) + Dp(m, r, k + 1));
            }
        }

        memo[l, r, k] = best;
        return best;
    }
}
```

```go
func removeBoxes(boxes []int) int {
    n := len(boxes)
    memo := make([][][]int, n)
    for i := range memo {
        memo[i] = make([][]int, n)
        for j := range memo[i] {
            memo[i][j] = make([]int, n)
        }
    }

    var dp func(l, r, k int) int
    dp = func(l, r, k int) int {
        if l > r {
            return 0
        }
        for l < r && boxes[l+1] == boxes[l] {
            l++
            k++
        }
        if memo[l][r][k] > 0 {
            return memo[l][r][k]
        }

        best := (k+1)*(k+1) + dp(l+1, r, 0)
        for m := l + 2; m <= r; m++ {
            if boxes[m] == boxes[l] && boxes[m-1] != boxes[l] {
                best = max(best, dp(l+1, m-1, 0)+dp(m, r, k+1))
            }
        }

        memo[l][r][k] = best
        return best
    }

    return dp(0, n-1, 0)
}
```

```kotlin
class Solution {
    fun removeBoxes(boxes: IntArray): Int {
        val n = boxes.size
        val memo = Array(n) { Array(n) { IntArray(n) } }

        fun dp(left: Int, r: Int, extra: Int): Int {
            if (left > r) {
                return 0
            }
            var l = left
            var k = extra
            while (l < r && boxes[l + 1] == boxes[l]) {
                l++
                k++
            }
            if (memo[l][r][k] > 0) {
                return memo[l][r][k]
            }

            var best = (k + 1) * (k + 1) + dp(l + 1, r, 0)
            for (m in l + 2..r) {
                if (boxes[m] == boxes[l] && boxes[m - 1] != boxes[l]) {
                    best = maxOf(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1))
                }
            }

            memo[l][r][k] = best
            return best
        }

        return dp(0, n - 1, 0)
    }
}
```

```swift
class Solution {
    func removeBoxes(_ boxes: [Int]) -> Int {
        let n = boxes.count
        var memo = Array(
            repeating: Array(repeating: Array(repeating: 0, count: n), count: n),
            count: n
        )

        func dp(_ left: Int, _ r: Int, _ extra: Int) -> Int {
            if left > r {
                return 0
            }
            var l = left
            var k = extra
            while l < r && boxes[l + 1] == boxes[l] {
                l += 1
                k += 1
            }
            if memo[l][r][k] > 0 {
                return memo[l][r][k]
            }

            var best = (k + 1) * (k + 1) + dp(l + 1, r, 0)
            var m = l + 2
            while m <= r {
                if boxes[m] == boxes[l] && boxes[m - 1] != boxes[l] {
                    best = max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1))
                }
                m += 1
            }

            memo[l][r][k] = best
            return best
        }

        return dp(0, n - 1, 0)
    }
}
```

```rust
impl Solution {
    pub fn remove_boxes(boxes: Vec<i32>) -> i32 {
        fn dp(boxes: &Vec<i32>, memo: &mut Vec<Vec<Vec<i32>>>, mut l: usize, r: i32, mut k: usize) -> i32 {
            if l as i32 > r {
                return 0;
            }
            let r = r as usize;
            while l < r && boxes[l + 1] == boxes[l] {
                l += 1;
                k += 1;
            }
            if memo[l][r][k] > 0 {
                return memo[l][r][k];
            }

            let mut best = ((k + 1) * (k + 1)) as i32 + dp(boxes, memo, l + 1, r as i32, 0);
            for m in l + 2..=r {
                if boxes[m] == boxes[l] && boxes[m - 1] != boxes[l] {
                    let inner = dp(boxes, memo, l + 1, m as i32 - 1, 0);
                    let outer = dp(boxes, memo, m, r as i32, k + 1);
                    best = best.max(inner + outer);
                }
            }

            memo[l][r][k] = best;
            best
        }

        let n = boxes.len();
        let mut memo = vec![vec![vec![0; n]; n]; n];
        dp(&boxes, &mut memo, 0, n as i32 - 1, 0)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} boxes
     * @return {number}
     */
    removeBoxes(boxes: number[]): number {
        const n = boxes.length;
        const memo: number[][][] = Array.from({ length: n }, () =>
            Array.from({ length: n }, () => new Array(n).fill(0)),
        );

        const dp = (l: number, r: number, k: number): number => {
            if (l > r) {
                return 0;
            }
            while (l < r && boxes[l + 1] === boxes[l]) {
                l++;
                k++;
            }
            if (memo[l][r][k] > 0) {
                return memo[l][r][k];
            }

            let best = (k + 1) * (k + 1) + dp(l + 1, r, 0);
            for (let m = l + 2; m <= r; m++) {
                if (boxes[m] === boxes[l] && boxes[m - 1] !== boxes[l]) {
                    best = Math.max(best, dp(l + 1, m - 1, 0) + dp(m, r, k + 1));
                }
            }

            memo[l][r][k] = best;
            return best;
        };

        return dp(0, n - 1, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^4)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of `boxes`.

---

## Common Pitfalls

### Forgetting the Count of Attached Boxes

A state of just `(l, r)` cannot capture the problem, because boxes that were adjacent after earlier removals may be worth more together. Without the extra parameter `k`, the DP can only score each box inside its own range and misses that `[1, 2, 1, 2, 1]` is best solved by removing both `2`s first and then taking all three `1`s for `9` points.

### Greedily Removing the Largest Group First

Taking the biggest group that is available right now can destroy a better combination later. In Example 2, `[1,2,2,1,1,3,1]`, taking the group `2,2` and then the biggest group `1,1,1` scores `4 + 9 + 1 + 1 = 15`. Removing the `3` before any `1` joins all four `1`s and scores `4 + 1 + 16 = 21`.

### Not Clearing the Boxes in Between Before Joining

When `boxes[l]` joins a later box `m`, the boxes strictly between them must be removed first, with nothing attached. Passing a non-zero `k` into `dp(l + 1, m - 1, k)` would wrongly reuse the attached boxes twice.
