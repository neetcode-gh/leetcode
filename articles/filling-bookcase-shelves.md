## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D)** - Breaking a sequence optimization problem into overlapping prefix or suffix subproblems
- **Recursion & Memoization** - Caching intermediate recursive results to avoid redundant computation
- **Sliding / Partition Decisions** - Grouping consecutive elements under a capacity constraint while tracking a running maximum

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Because books must be placed in their given order, every shelf holds a contiguous slice of books. Once we decide which prefix of books goes on the current shelf, the remaining books form an identical, smaller subproblem.

Let `dfs(i)` be the minimum total bookcase height needed to place books from index `i` to `n - 1`. Starting a new shelf at book `i`, we try placing books `i, i + 1, ..., j` on this shelf as long as their combined thickness does not exceed `shelfWidth`. For each valid cutoff `j`, the shelf height is the tallest book among `books[i..j]`, and the remaining books require `dfs(j + 1)` height. Caching `dfs(i)` in a `memo` array ensures each index is computed only once.

### Algorithm

1. Create a `memo` array of size `n` initialized to `-1` to cache results for each starting index `i`.
2. Define a recursive function `dfs(i)`:
   - Base case: if `i == n`, all books are placed, so return `0`.
   - If `memo[i] != -1`, return the cached value.
   - Initialize `width = 0`, `maxHeight = 0`, and `res = infinity`.
   - Iterate `j` from `i` to `n - 1`:
     - Add `books[j][0]` to `width`. If `width > shelfWidth`, stop extending this shelf (`break`).
     - Update `maxHeight = max(maxHeight, books[j][1])`.
     - Update `res = min(res, maxHeight + dfs(j + 1))`.
   - Store `res` in `memo[i]` and return it.
3. Return `dfs(0)`.

::tabs-start

```python
class Solution:
    def minHeightShelves(self, books: List[List[int]], shelfWidth: int) -> int:
        n = len(books)
        sys.setrecursionlimit(max(2000, n + 50))
        memo = [-1] * n

        def dfs(i: int) -> int:
            if i == n:
                return 0
            if memo[i] != -1:
                return memo[i]

            width = 0
            max_height = 0
            res = float("inf")

            for j in range(i, n):
                width += books[j][0]
                if width > shelfWidth:
                    break
                max_height = max(max_height, books[j][1])
                res = min(res, max_height + dfs(j + 1))

            memo[i] = res
            return res

        return dfs(0)
```

```java
class Solution {
    public int minHeightShelves(int[][] books, int shelfWidth) {
        int n = books.length;
        int[] memo = new int[n];
        Arrays.fill(memo, -1);
        return dfs(0, books, shelfWidth, memo);
    }

    private int dfs(int i, int[][] books, int shelfWidth, int[] memo) {
        int n = books.length;
        if (i == n) {
            return 0;
        }
        if (memo[i] != -1) {
            return memo[i];
        }

        int width = 0;
        int maxHeight = 0;
        int res = Integer.MAX_VALUE;

        for (int j = i; j < n; j++) {
            width += books[j][0];
            if (width > shelfWidth) {
                break;
            }
            maxHeight = Math.max(maxHeight, books[j][1]);
            res = Math.min(res, maxHeight + dfs(j + 1, books, shelfWidth, memo));
        }

        memo[i] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = books.size();
        vector<int> memo(n, -1);
        return dfs(0, books, shelfWidth, memo);
    }

private:
    int dfs(int i, vector<vector<int>>& books, int shelfWidth, vector<int>& memo) {
        int n = books.size();
        if (i == n) {
            return 0;
        }
        if (memo[i] != -1) {
            return memo[i];
        }

        int width = 0;
        int maxHeight = 0;
        int res = INT_MAX;

        for (int j = i; j < n; j++) {
            width += books[j][0];
            if (width > shelfWidth) {
                break;
            }
            maxHeight = max(maxHeight, books[j][1]);
            res = min(res, maxHeight + dfs(j + 1, books, shelfWidth, memo));
        }

        memo[i] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books, shelfWidth) {
        const n = books.length;
        const memo = new Array(n).fill(-1);

        const dfs = (i) => {
            if (i === n) {
                return 0;
            }
            if (memo[i] !== -1) {
                return memo[i];
            }

            let width = 0;
            let maxHeight = 0;
            let res = Infinity;

            for (let j = i; j < n; j++) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                res = Math.min(res, maxHeight + dfs(j + 1));
            }

            memo[i] = res;
            return res;
        };

        return dfs(0);
    }
}
```

```csharp
public class Solution {
    public int MinHeightShelves(int[][] books, int shelfWidth) {
        int n = books.Length;
        int[] memo = new int[n];
        Array.Fill(memo, -1);
        return Dfs(0, books, shelfWidth, memo);
    }

    private int Dfs(int i, int[][] books, int shelfWidth, int[] memo) {
        int n = books.Length;
        if (i == n) {
            return 0;
        }
        if (memo[i] != -1) {
            return memo[i];
        }

        int width = 0;
        int maxHeight = 0;
        int res = int.MaxValue;

        for (int j = i; j < n; j++) {
            width += books[j][0];
            if (width > shelfWidth) {
                break;
            }
            maxHeight = Math.Max(maxHeight, books[j][1]);
            res = Math.Min(res, maxHeight + Dfs(j + 1, books, shelfWidth, memo));
        }

        memo[i] = res;
        return res;
    }
}
```

```go
func minHeightShelves(books [][]int, shelfWidth int) int {
    n := len(books)
    memo := make([]int, n)
    for i := range memo {
        memo[i] = -1
    }

    var dfs func(int) int
    dfs = func(i int) int {
        if i == n {
            return 0
        }
        if memo[i] != -1 {
            return memo[i]
        }

        width, maxHeight := 0, 0
        res := 1000000000

        for j := i; j < n; j++ {
            width += books[j][0]
            if width > shelfWidth {
                break
            }
            if books[j][1] > maxHeight {
                maxHeight = books[j][1]
            }
            cand := maxHeight + dfs(j+1)
            if cand < res {
                res = cand
            }
        }

        memo[i] = res
        return res
    }

    return dfs(0)
}
```

```kotlin
class Solution {
    fun minHeightShelves(books: Array<IntArray>, shelfWidth: Int): Int {
        val n = books.size
        val memo = IntArray(n) { -1 }

        fun dfs(i: Int): Int {
            if (i == n) return 0
            if (memo[i] != -1) return memo[i]

            var width = 0
            var maxHeight = 0
            var res = Int.MAX_VALUE

            for (j in i until n) {
                width += books[j][0]
                if (width > shelfWidth) break
                maxHeight = maxOf(maxHeight, books[j][1])
                res = minOf(res, maxHeight + dfs(j + 1))
            }

            memo[i] = res
            return res
        }

        return dfs(0)
    }
}
```

```swift
class Solution {
    func minHeightShelves(_ books: [[Int]], _ shelfWidth: Int) -> Int {
        let n = books.count
        var memo = Array(repeating: -1, count: n)

        func dfs(_ i: Int) -> Int {
            if i == n { return 0 }
            if memo[i] != -1 { return memo[i] }

            var width = 0
            var maxHeight = 0
            var res = Int.max

            for j in i..<n {
                width += books[j][0]
                if width > shelfWidth { break }
                maxHeight = max(maxHeight, books[j][1])
                res = min(res, maxHeight + dfs(j + 1))
            }

            memo[i] = res
            return res
        }

        return dfs(0)
    }
}
```

```rust
impl Solution {
    pub fn min_height_shelves(books: Vec<Vec<i32>>, shelf_width: i32) -> i32 {
        fn dfs(i: usize, books: &Vec<Vec<i32>>, shelf_width: i32, memo: &mut Vec<i32>) -> i32 {
            let n = books.len();
            if i == n {
                return 0;
            }
            if memo[i] != -1 {
                return memo[i];
            }

            let mut width = 0;
            let mut max_height = 0;
            let mut res = i32::MAX;

            for j in i..n {
                width += books[j][0];
                if width > shelf_width {
                    break;
                }
                max_height = max_height.max(books[j][1]);
                res = res.min(max_height + dfs(j + 1, books, shelf_width, memo));
            }

            memo[i] = res;
            res
        }

        let mut memo = vec![-1; books.len()];
        dfs(0, &books, shelf_width, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books: number[][], shelfWidth: number): number {
        const n = books.length;
        const memo: number[] = new Array(n).fill(-1);

        const dfs = (i: number): number => {
            if (i === n) {
                return 0;
            }
            if (memo[i] !== -1) {
                return memo[i];
            }

            let width = 0;
            let maxHeight = 0;
            let res = Infinity;

            for (let j = i; j < n; j++) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                res = Math.min(res, maxHeight + dfs(j + 1));
            }

            memo[i] = res;
            return res;
        };

        return dfs(0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \min(n, w))$
- Space complexity: $O(n)$

> Where $n$ is the number of books and $w$ is `shelfWidth`. Because each book has thickness at least $1$, at most $\min(n, w)$ books can fit on a single shelf.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can eliminate recursion overhead by building the solution iteratively from left to right. Let `dp[i]` be the minimum bookcase height required to place the first `i` books (`books[0..i-1]`).

To compute `dp[i]`, we consider placing book `i - 1` on the bottom-most shelf and pulling preceding books `j = i - 1, i - 2, ...` onto that same shelf one by one while their combined width does not exceed `shelfWidth`. For each valid `j`, the books `books[j..i-1]` form the last shelf with height `maxHeight`, and the optimal height for the earlier books is already known in `dp[j]`.

### Algorithm

1. Initialize an array `dp` of size `n + 1` with `dp[0] = 0` and all other entries set to infinity.
2. For `i` from `1` to `n`:
   - Initialize `width = 0` and `maxHeight = 0`.
   - Iterate `j` backwards from `i - 1` down to `0`:
     - Add `books[j][0]` to `width`. If `width > shelfWidth`, stop (`break`).
     - Update `maxHeight = max(maxHeight, books[j][1])`.
     - Update `dp[i] = min(dp[i], dp[j] + maxHeight)`.
3. Return `dp[n]`.

::tabs-start

```python
class Solution:
    def minHeightShelves(self, books: List[List[int]], shelfWidth: int) -> int:
        n = len(books)
        dp = [0] + [float("inf")] * n

        for i in range(1, n + 1):
            width = 0
            max_height = 0
            for j in range(i - 1, -1, -1):
                width += books[j][0]
                if width > shelfWidth:
                    break
                max_height = max(max_height, books[j][1])
                dp[i] = min(dp[i], dp[j] + max_height)

        return dp[n]
```

```java
class Solution {
    public int minHeightShelves(int[][] books, int shelfWidth) {
        int n = books.length;
        int[] dp = new int[n + 1];
        Arrays.fill(dp, Integer.MAX_VALUE);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                dp[i] = Math.min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];
    }
}
```

```cpp
class Solution {
public:
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = books.size();
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = max(maxHeight, books[j][1]);
                dp[i] = min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books, shelfWidth) {
        const n = books.length;
        const dp = new Array(n + 1).fill(Infinity);
        dp[0] = 0;

        for (let i = 1; i <= n; i++) {
            let width = 0;
            let maxHeight = 0;
            for (let j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                dp[i] = Math.min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];
    }
}
```

```csharp
public class Solution {
    public int MinHeightShelves(int[][] books, int shelfWidth) {
        int n = books.Length;
        int[] dp = new int[n + 1];
        Array.Fill(dp, int.MaxValue);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.Max(maxHeight, books[j][1]);
                dp[i] = Math.Min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];
    }
}
```

```go
func minHeightShelves(books [][]int, shelfWidth int) int {
    n := len(books)
    dp := make([]int, n+1)

    for i := 1; i <= n; i++ {
        dp[i] = 1000000000
        width, maxHeight := 0, 0
        for j := i - 1; j >= 0; j-- {
            width += books[j][0]
            if width > shelfWidth {
                break
            }
            if books[j][1] > maxHeight {
                maxHeight = books[j][1]
            }
            if dp[j]+maxHeight < dp[i] {
                dp[i] = dp[j] + maxHeight
            }
        }
    }

    return dp[n]
}
```

```kotlin
class Solution {
    fun minHeightShelves(books: Array<IntArray>, shelfWidth: Int): Int {
        val n = books.size
        val dp = IntArray(n + 1) { Int.MAX_VALUE }
        dp[0] = 0

        for (i in 1..n) {
            var width = 0
            var maxHeight = 0
            for (j in i - 1 downTo 0) {
                width += books[j][0]
                if (width > shelfWidth) break
                maxHeight = maxOf(maxHeight, books[j][1])
                dp[i] = minOf(dp[i], dp[j] + maxHeight)
            }
        }

        return dp[n]
    }
}
```

```swift
class Solution {
    func minHeightShelves(_ books: [[Int]], _ shelfWidth: Int) -> Int {
        let n = books.count
        var dp = Array(repeating: Int.max, count: n + 1)
        dp[0] = 0

        for i in 1...n {
            var width = 0
            var maxHeight = 0
            for j in stride(from: i - 1, through: 0, by: -1) {
                width += books[j][0]
                if width > shelfWidth { break }
                maxHeight = max(maxHeight, books[j][1])
                dp[i] = min(dp[i], dp[j] + maxHeight)
            }
        }

        return dp[n]
    }
}
```

```rust
impl Solution {
    pub fn min_height_shelves(books: Vec<Vec<i32>>, shelf_width: i32) -> i32 {
        let n = books.len();
        let mut dp = vec![i32::MAX; n + 1];
        dp[0] = 0;

        for i in 1..=n {
            let mut width = 0;
            let mut max_height = 0;
            for j in (0..i).rev() {
                width += books[j][0];
                if width > shelf_width {
                    break;
                }
                max_height = max_height.max(books[j][1]);
                dp[i] = dp[i].min(dp[j] + max_height);
            }
        }

        dp[n]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books: number[][], shelfWidth: number): number {
        const n = books.length;
        const dp: number[] = new Array(n + 1).fill(Infinity);
        dp[0] = 0;

        for (let i = 1; i <= n; i++) {
            let width = 0;
            let maxHeight = 0;
            for (let j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                dp[i] = Math.min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \min(n, w))$
- Space complexity: $O(n)$

> Where $n$ is the number of books and $w$ is `shelfWidth`.

---

## 3. Dynamic Programming (Space-Optimized)

### Intuition

Notice that every book has thickness at least `1`, so a single shelf can never hold more than `min(n, shelfWidth)` books. When computing `dp[i]`, the inner loop only ever looks back at indices `j` within `min(n, shelfWidth)` steps of `i`.

Instead of keeping all `n + 1` states, we can store the DP values in a circular buffer of size `m = min(n, shelfWidth) + 1`, accessing index `k` at `dp[k % m]`. While evaluating `i`, we track the best height in a local variable and only write `dp[i % m]` after the inner loop finishes so none of the still-needed previous states are overwritten.

### Algorithm

1. Set `m = min(n, shelfWidth) + 1` and allocate a circular DP array `dp` of size `m` with `dp[0] = 0`.
2. For `i` from `1` to `n`:
   - Initialize `width = 0`, `maxHeight = 0`, and `best = infinity`.
   - Iterate `j` backwards from `i - 1` down to `0`:
     - Add `books[j][0]` to `width`. If `width > shelfWidth`, stop (`break`).
     - Update `maxHeight = max(maxHeight, books[j][1])`.
     - Update `best = min(best, dp[j % m] + maxHeight)`.
   - Store `dp[i % m] = best`.
3. Return `dp[n % m]`.

::tabs-start

```python
class Solution:
    def minHeightShelves(self, books: List[List[int]], shelfWidth: int) -> int:
        n = len(books)
        m = min(n, shelfWidth) + 1
        dp = [0] * m

        for i in range(1, n + 1):
            width = 0
            max_height = 0
            best = float("inf")
            for j in range(i - 1, -1, -1):
                width += books[j][0]
                if width > shelfWidth:
                    break
                max_height = max(max_height, books[j][1])
                best = min(best, dp[j % m] + max_height)
            dp[i % m] = best

        return dp[n % m]
```

```java
class Solution {
    public int minHeightShelves(int[][] books, int shelfWidth) {
        int n = books.length;
        int m = Math.min(n, shelfWidth) + 1;
        int[] dp = new int[m];

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            int best = Integer.MAX_VALUE;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                best = Math.min(best, dp[j % m] + maxHeight);
            }
            dp[i % m] = best;
        }

        return dp[n % m];
    }
}
```

```cpp
class Solution {
public:
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = books.size();
        int m = min(n, shelfWidth) + 1;
        vector<int> dp(m, 0);

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            int best = INT_MAX;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = max(maxHeight, books[j][1]);
                best = min(best, dp[j % m] + maxHeight);
            }
            dp[i % m] = best;
        }

        return dp[n % m];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books, shelfWidth) {
        const n = books.length;
        const m = Math.min(n, shelfWidth) + 1;
        const dp = new Array(m).fill(0);

        for (let i = 1; i <= n; i++) {
            let width = 0;
            let maxHeight = 0;
            let best = Infinity;
            for (let j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                best = Math.min(best, dp[j % m] + maxHeight);
            }
            dp[i % m] = best;
        }

        return dp[n % m];
    }
}
```

```csharp
public class Solution {
    public int MinHeightShelves(int[][] books, int shelfWidth) {
        int n = books.Length;
        int m = Math.Min(n, shelfWidth) + 1;
        int[] dp = new int[m];

        for (int i = 1; i <= n; i++) {
            int width = 0;
            int maxHeight = 0;
            int best = int.MaxValue;
            for (int j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.Max(maxHeight, books[j][1]);
                best = Math.Min(best, dp[j % m] + maxHeight);
            }
            dp[i % m] = best;
        }

        return dp[n % m];
    }
}
```

```go
func minHeightShelves(books [][]int, shelfWidth int) int {
    n := len(books)
    m := n + 1
    if shelfWidth+1 < m {
        m = shelfWidth + 1
    }
    dp := make([]int, m)

    for i := 1; i <= n; i++ {
        width, maxHeight := 0, 0
        best := 1000000000
        for j := i - 1; j >= 0; j-- {
            width += books[j][0]
            if width > shelfWidth {
                break
            }
            if books[j][1] > maxHeight {
                maxHeight = books[j][1]
            }
            if dp[j%m]+maxHeight < best {
                best = dp[j%m] + maxHeight
            }
        }
        dp[i%m] = best
    }

    return dp[n%m]
}
```

```kotlin
class Solution {
    fun minHeightShelves(books: Array<IntArray>, shelfWidth: Int): Int {
        val n = books.size
        val m = minOf(n, shelfWidth) + 1
        val dp = IntArray(m)

        for (i in 1..n) {
            var width = 0
            var maxHeight = 0
            var best = Int.MAX_VALUE
            for (j in i - 1 downTo 0) {
                width += books[j][0]
                if (width > shelfWidth) break
                maxHeight = maxOf(maxHeight, books[j][1])
                best = minOf(best, dp[j % m] + maxHeight)
            }
            dp[i % m] = best
        }

        return dp[n % m]
    }
}
```

```swift
class Solution {
    func minHeightShelves(_ books: [[Int]], _ shelfWidth: Int) -> Int {
        let n = books.count
        let m = min(n, shelfWidth) + 1
        var dp = Array(repeating: 0, count: m)

        for i in 1...n {
            var width = 0
            var maxHeight = 0
            var best = Int.max
            for j in stride(from: i - 1, through: 0, by: -1) {
                width += books[j][0]
                if width > shelfWidth { break }
                maxHeight = max(maxHeight, books[j][1])
                best = min(best, dp[j % m] + maxHeight)
            }
            dp[i % m] = best
        }

        return dp[n % m]
    }
}
```

```rust
impl Solution {
    pub fn min_height_shelves(books: Vec<Vec<i32>>, shelf_width: i32) -> i32 {
        let n = books.len();
        let m = n.min(shelf_width as usize) + 1;
        let mut dp = vec![0; m];

        for i in 1..=n {
            let mut width = 0;
            let mut max_height = 0;
            let mut best = i32::MAX;
            for j in (0..i).rev() {
                width += books[j][0];
                if width > shelf_width {
                    break;
                }
                max_height = max_height.max(books[j][1]);
                best = best.min(dp[j % m] + max_height);
            }
            dp[i % m] = best;
        }

        dp[n % m]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} books
     * @param {number} shelfWidth
     * @return {number}
     */
    minHeightShelves(books: number[][], shelfWidth: number): number {
        const n = books.length;
        const m = Math.min(n, shelfWidth) + 1;
        const dp: number[] = new Array(m).fill(0);

        for (let i = 1; i <= n; i++) {
            let width = 0;
            let maxHeight = 0;
            let best = Infinity;
            for (let j = i - 1; j >= 0; j--) {
                width += books[j][0];
                if (width > shelfWidth) {
                    break;
                }
                maxHeight = Math.max(maxHeight, books[j][1]);
                best = Math.min(best, dp[j % m] + maxHeight);
            }
            dp[i % m] = best;
        }

        return dp[n % m];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot \min(n, w))$
- Space complexity: $O(\min(n, w))$

> Where $n$ is the number of books and $w$ is `shelfWidth`.

---

## Common Pitfalls

### Greedily Packing Each Shelf Full

Packing as many books as possible onto the current shelf does not always minimize total height. For example, placing a tall book at the end of a shelf of short books forces the entire shelf to grow tall, whereas starting a new shelf with the tall book and grouping it with other tall books after it yields a smaller total height.

### Reordering Books or Confusing Thickness with Height

Books must remain strictly in their input order, so sorting them by height or width violates the problem statement. Also be careful with indexing: `books[i][0]` is the book's thickness (which sums against `shelfWidth`), while `books[i][1]` is its height (of which we take the maximum per shelf).

### Using `dp[i]` Instead of `dp[j]` in the Transition

When placing books `books[j..i-1]` together on the last shelf, the preceding books are `books[0..j-1]`, whose optimal height is `dp[j]` (not `dp[j - 1]`). Using an array of size `n + 1` with `dp[0] = 0` keeps the transition clean and avoids off-by-one boundary checks.
