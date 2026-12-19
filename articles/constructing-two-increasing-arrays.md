## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (2-D)** - States indexed by how many elements of each array have been placed
- **Greedy Choices** - Always taking the smallest valid integer for the next element
- **Parity** - Even and odd integers alternate, so the next integer of a given parity is at most `2` above the previous one

---

## 1. Recursion

### Intuition

All integers across both arrays are distinct, so if we sort them in increasing order we get a single sequence in which the elements of `nums1` appear in their original order and so do the elements of `nums2`. In other words, the final arrangement is some interleaving (merge) of the two arrays.

Once we fix an interleaving, the best we can do is greedy: each element takes the smallest integer that is larger than the previous one in the merged order and has the right parity (even for `0`, odd for `1`). That integer is `prev + 1` if it has the right parity, otherwise `prev + 2`. The answer is the last value of the merged sequence.

We do not know which interleaving is best, so we try both choices at every step: take the next element of `nums1` or the next element of `nums2`.

### Algorithm

1. Define `nextValue(prev, bit)`: return `prev + 1` if `(prev + 1) % 2 == bit`, otherwise `prev + 2`.
2. Define `dfs(i, j, prev)` where `i` elements of `nums1` and `j` elements of `nums2` have been placed and `prev` is the last integer used.
3. If both arrays are fully placed, return `prev`.
4. Otherwise, try each available option and keep the smaller result:
    - If `i < n`, call `dfs(i + 1, j, nextValue(prev, nums1[i]))`.
    - If `j < m`, call `dfs(i, j + 1, nextValue(prev, nums2[j]))`.
5. Return `dfs(0, 0, 0)`.

::tabs-start

```python
class Solution:
    def minLargest(self, nums1: List[int], nums2: List[int]) -> int:
        n, m = len(nums1), len(nums2)

        def next_value(prev, bit):
            return prev + 1 if (prev + 1) % 2 == bit else prev + 2

        def dfs(i, j, prev):
            if i == n and j == m:
                return prev

            res = float("inf")
            if i < n:
                res = min(res, dfs(i + 1, j, next_value(prev, nums1[i])))
            if j < m:
                res = min(res, dfs(i, j + 1, next_value(prev, nums2[j])))
            return res

        return dfs(0, 0, 0)
```

```java
public class Solution {
    public int minLargest(int[] nums1, int[] nums2) {
        return dfs(0, 0, 0, nums1, nums2);
    }

    private int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }

    private int dfs(int i, int j, int prev, int[] nums1, int[] nums2) {
        if (i == nums1.length && j == nums2.length) {
            return prev;
        }

        int res = Integer.MAX_VALUE;
        if (i < nums1.length) {
            res = Math.min(res, dfs(i + 1, j, nextValue(prev, nums1[i]), nums1, nums2));
        }
        if (j < nums2.length) {
            res = Math.min(res, dfs(i, j + 1, nextValue(prev, nums2[j]), nums1, nums2));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minLargest(vector<int>& nums1, vector<int>& nums2) {
        return dfs(0, 0, 0, nums1, nums2);
    }

private:
    int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }

    int dfs(int i, int j, int prev, vector<int>& nums1, vector<int>& nums2) {
        if (i == (int)nums1.size() && j == (int)nums2.size()) {
            return prev;
        }

        int res = INT_MAX;
        if (i < (int)nums1.size()) {
            res = min(res, dfs(i + 1, j, nextValue(prev, nums1[i]), nums1, nums2));
        }
        if (j < (int)nums2.size()) {
            res = min(res, dfs(i, j + 1, nextValue(prev, nums2[j]), nums1, nums2));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1, nums2) {
        const n = nums1.length;
        const m = nums2.length;

        const nextValue = (prev, bit) => ((prev + 1) % 2 === bit ? prev + 1 : prev + 2);

        const dfs = (i, j, prev) => {
            if (i === n && j === m) {
                return prev;
            }

            let res = Infinity;
            if (i < n) {
                res = Math.min(res, dfs(i + 1, j, nextValue(prev, nums1[i])));
            }
            if (j < m) {
                res = Math.min(res, dfs(i, j + 1, nextValue(prev, nums2[j])));
            }
            return res;
        };

        return dfs(0, 0, 0);
    }
}
```

```csharp
public class Solution {
    public int MinLargest(int[] nums1, int[] nums2) {
        return Dfs(0, 0, 0, nums1, nums2);
    }

    private int NextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }

    private int Dfs(int i, int j, int prev, int[] nums1, int[] nums2) {
        if (i == nums1.Length && j == nums2.Length) {
            return prev;
        }

        int res = int.MaxValue;
        if (i < nums1.Length) {
            res = Math.Min(res, Dfs(i + 1, j, NextValue(prev, nums1[i]), nums1, nums2));
        }
        if (j < nums2.Length) {
            res = Math.Min(res, Dfs(i, j + 1, NextValue(prev, nums2[j]), nums1, nums2));
        }
        return res;
    }
}
```

```go
func nextValue(prev, bit int) int {
    if (prev+1)%2 == bit {
        return prev + 1
    }
    return prev + 2
}

func minLargest(nums1 []int, nums2 []int) int {
    n, m := len(nums1), len(nums2)

    var dfs func(i, j, prev int) int
    dfs = func(i, j, prev int) int {
        if i == n && j == m {
            return prev
        }

        res := math.MaxInt32
        if i < n {
            if v := dfs(i+1, j, nextValue(prev, nums1[i])); v < res {
                res = v
            }
        }
        if j < m {
            if v := dfs(i, j+1, nextValue(prev, nums2[j])); v < res {
                res = v
            }
        }
        return res
    }

    return dfs(0, 0, 0)
}
```

```kotlin
class Solution {
    fun minLargest(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        val m = nums2.size

        fun nextValue(prev: Int, bit: Int): Int {
            return if ((prev + 1) % 2 == bit) prev + 1 else prev + 2
        }

        fun dfs(i: Int, j: Int, prev: Int): Int {
            if (i == n && j == m) {
                return prev
            }

            var res = Int.MAX_VALUE
            if (i < n) {
                res = minOf(res, dfs(i + 1, j, nextValue(prev, nums1[i])))
            }
            if (j < m) {
                res = minOf(res, dfs(i, j + 1, nextValue(prev, nums2[j])))
            }
            return res
        }

        return dfs(0, 0, 0)
    }
}
```

```swift
class Solution {
    func minLargest(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        let m = nums2.count

        func nextValue(_ prev: Int, _ bit: Int) -> Int {
            return (prev + 1) % 2 == bit ? prev + 1 : prev + 2
        }

        func dfs(_ i: Int, _ j: Int, _ prev: Int) -> Int {
            if i == n && j == m {
                return prev
            }

            var res = Int.max
            if i < n {
                res = min(res, dfs(i + 1, j, nextValue(prev, nums1[i])))
            }
            if j < m {
                res = min(res, dfs(i, j + 1, nextValue(prev, nums2[j])))
            }
            return res
        }

        return dfs(0, 0, 0)
    }
}
```

```rust
impl Solution {
    pub fn min_largest(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        Self::dfs(0, 0, 0, &nums1, &nums2)
    }

    fn next_value(prev: i32, bit: i32) -> i32 {
        if (prev + 1) % 2 == bit { prev + 1 } else { prev + 2 }
    }

    fn dfs(i: usize, j: usize, prev: i32, nums1: &Vec<i32>, nums2: &Vec<i32>) -> i32 {
        if i == nums1.len() && j == nums2.len() {
            return prev;
        }

        let mut res = i32::MAX;
        if i < nums1.len() {
            res = res.min(Self::dfs(i + 1, j, Self::next_value(prev, nums1[i]), nums1, nums2));
        }
        if j < nums2.len() {
            res = res.min(Self::dfs(i, j + 1, Self::next_value(prev, nums2[j]), nums1, nums2));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const m = nums2.length;

        const nextValue = (prev: number, bit: number): number =>
            (prev + 1) % 2 === bit ? prev + 1 : prev + 2;

        const dfs = (i: number, j: number, prev: number): number => {
            if (i === n && j === m) {
                return prev;
            }

            let res = Infinity;
            if (i < n) {
                res = Math.min(res, dfs(i + 1, j, nextValue(prev, nums1[i])));
            }
            if (j < m) {
                res = Math.min(res, dfs(i, j + 1, nextValue(prev, nums2[j])));
            }
            return res;
        };

        return dfs(0, 0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^{n + m})$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `nums1` and $m$ is the length of `nums2`.

---

## 2. Dynamic Programming (2-D)

### Intuition

The recursion above carries `prev` along, but `prev` is exactly what we want to minimize, and a smaller `prev` can never lead to a worse final answer (the next valid integer is monotone in `prev`). So for every pair `(i, j)` we only need to remember the smallest possible last value after placing the first `i` elements of `nums1` and the first `j` elements of `nums2`.

Let `dp[i][j]` be that smallest value. The last placed element is either `nums1[i - 1]`, coming from state `(i - 1, j)`, or `nums2[j - 1]`, coming from state `(i, j - 1)`. We take the better of the two. The first row and column have only one source.

### Algorithm

1. Create `dp` of size `(n + 1) x (m + 1)` with `dp[0][0] = 0`.
2. Fill the first row: `dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1])`.
3. Fill the first column: `dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1])`.
4. For every `i` from `1` to `n` and `j` from `1` to `m`:
    - `dp[i][j] = min(nextValue(dp[i - 1][j], nums1[i - 1]), nextValue(dp[i][j - 1], nums2[j - 1]))`.
5. Return `dp[n][m]`.

::tabs-start

```python
class Solution:
    def minLargest(self, nums1: List[int], nums2: List[int]) -> int:
        n, m = len(nums1), len(nums2)

        def next_value(prev, bit):
            return prev + 1 if (prev + 1) % 2 == bit else prev + 2

        dp = [[0] * (m + 1) for _ in range(n + 1)]
        for j in range(1, m + 1):
            dp[0][j] = next_value(dp[0][j - 1], nums2[j - 1])
        for i in range(1, n + 1):
            dp[i][0] = next_value(dp[i - 1][0], nums1[i - 1])
            for j in range(1, m + 1):
                dp[i][j] = min(
                    next_value(dp[i - 1][j], nums1[i - 1]),
                    next_value(dp[i][j - 1], nums2[j - 1]),
                )

        return dp[n][m]
```

```java
public class Solution {
    public int minLargest(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int m = nums2.length;
        int[][] dp = new int[n + 1][m + 1];

        for (int j = 1; j <= m; j++) {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1]);
        }
        for (int i = 1; i <= n; i++) {
            dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1]);
            for (int j = 1; j <= m; j++) {
                dp[i][j] = Math.min(
                    nextValue(dp[i - 1][j], nums1[i - 1]),
                    nextValue(dp[i][j - 1], nums2[j - 1])
                );
            }
        }

        return dp[n][m];
    }

    private int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
}
```

```cpp
class Solution {
public:
    int minLargest(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        for (int j = 1; j <= m; j++) {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1]);
        }
        for (int i = 1; i <= n; i++) {
            dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1]);
            for (int j = 1; j <= m; j++) {
                dp[i][j] = min(
                    nextValue(dp[i - 1][j], nums1[i - 1]),
                    nextValue(dp[i][j - 1], nums2[j - 1])
                );
            }
        }

        return dp[n][m];
    }

private:
    int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1, nums2) {
        const n = nums1.length;
        const m = nums2.length;
        const nextValue = (prev, bit) => ((prev + 1) % 2 === bit ? prev + 1 : prev + 2);

        const dp = Array.from({ length: n + 1 }, () => new Array(m + 1).fill(0));
        for (let j = 1; j <= m; j++) {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1]);
        }
        for (let i = 1; i <= n; i++) {
            dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1]);
            for (let j = 1; j <= m; j++) {
                dp[i][j] = Math.min(
                    nextValue(dp[i - 1][j], nums1[i - 1]),
                    nextValue(dp[i][j - 1], nums2[j - 1])
                );
            }
        }

        return dp[n][m];
    }
}
```

```csharp
public class Solution {
    public int MinLargest(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int m = nums2.Length;
        int[][] dp = new int[n + 1][];
        for (int i = 0; i <= n; i++) {
            dp[i] = new int[m + 1];
        }

        for (int j = 1; j <= m; j++) {
            dp[0][j] = NextValue(dp[0][j - 1], nums2[j - 1]);
        }
        for (int i = 1; i <= n; i++) {
            dp[i][0] = NextValue(dp[i - 1][0], nums1[i - 1]);
            for (int j = 1; j <= m; j++) {
                dp[i][j] = Math.Min(
                    NextValue(dp[i - 1][j], nums1[i - 1]),
                    NextValue(dp[i][j - 1], nums2[j - 1])
                );
            }
        }

        return dp[n][m];
    }

    private int NextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
}
```

```go
func nextValue(prev, bit int) int {
    if (prev+1)%2 == bit {
        return prev + 1
    }
    return prev + 2
}

func minLargest(nums1 []int, nums2 []int) int {
    n, m := len(nums1), len(nums2)
    dp := make([][]int, n+1)
    for i := range dp {
        dp[i] = make([]int, m+1)
    }

    for j := 1; j <= m; j++ {
        dp[0][j] = nextValue(dp[0][j-1], nums2[j-1])
    }
    for i := 1; i <= n; i++ {
        dp[i][0] = nextValue(dp[i-1][0], nums1[i-1])
        for j := 1; j <= m; j++ {
            a := nextValue(dp[i-1][j], nums1[i-1])
            b := nextValue(dp[i][j-1], nums2[j-1])
            if a < b {
                dp[i][j] = a
            } else {
                dp[i][j] = b
            }
        }
    }

    return dp[n][m]
}
```

```kotlin
class Solution {
    fun minLargest(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        val m = nums2.size
        val dp = Array(n + 1) { IntArray(m + 1) }

        fun nextValue(prev: Int, bit: Int): Int {
            return if ((prev + 1) % 2 == bit) prev + 1 else prev + 2
        }

        for (j in 1..m) {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1])
        }
        for (i in 1..n) {
            dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1])
            for (j in 1..m) {
                dp[i][j] = minOf(
                    nextValue(dp[i - 1][j], nums1[i - 1]),
                    nextValue(dp[i][j - 1], nums2[j - 1])
                )
            }
        }

        return dp[n][m]
    }
}
```

```swift
class Solution {
    func minLargest(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        let m = nums2.count
        var dp = Array(repeating: Array(repeating: 0, count: m + 1), count: n + 1)

        func nextValue(_ prev: Int, _ bit: Int) -> Int {
            return (prev + 1) % 2 == bit ? prev + 1 : prev + 2
        }

        for j in 1...m {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1])
        }
        if n > 0 {
            for i in 1...n {
                dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1])
                for j in 1...m {
                    dp[i][j] = min(
                        nextValue(dp[i - 1][j], nums1[i - 1]),
                        nextValue(dp[i][j - 1], nums2[j - 1])
                    )
                }
            }
        }

        return dp[n][m]
    }
}
```

```rust
impl Solution {
    pub fn min_largest(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len();
        let m = nums2.len();
        let mut dp = vec![vec![0; m + 1]; n + 1];

        for j in 1..=m {
            dp[0][j] = Self::next_value(dp[0][j - 1], nums2[j - 1]);
        }
        for i in 1..=n {
            dp[i][0] = Self::next_value(dp[i - 1][0], nums1[i - 1]);
            for j in 1..=m {
                dp[i][j] = Self::next_value(dp[i - 1][j], nums1[i - 1])
                    .min(Self::next_value(dp[i][j - 1], nums2[j - 1]));
            }
        }

        dp[n][m]
    }

    fn next_value(prev: i32, bit: i32) -> i32 {
        if (prev + 1) % 2 == bit { prev + 1 } else { prev + 2 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const m = nums2.length;
        const nextValue = (prev: number, bit: number): number =>
            (prev + 1) % 2 === bit ? prev + 1 : prev + 2;

        const dp: number[][] = Array.from({ length: n + 1 }, () => new Array(m + 1).fill(0));
        for (let j = 1; j <= m; j++) {
            dp[0][j] = nextValue(dp[0][j - 1], nums2[j - 1]);
        }
        for (let i = 1; i <= n; i++) {
            dp[i][0] = nextValue(dp[i - 1][0], nums1[i - 1]);
            for (let j = 1; j <= m; j++) {
                dp[i][j] = Math.min(
                    nextValue(dp[i - 1][j], nums1[i - 1]),
                    nextValue(dp[i][j - 1], nums2[j - 1])
                );
            }
        }

        return dp[n][m];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n \cdot m)$

> Where $n$ is the length of `nums1` and $m$ is the length of `nums2`.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

Row `i` of the table depends only on row `i - 1` (the cell above) and on the cell to its left in the same row. So a single array of length `m + 1` is enough: before updating row `i`, `dp[j]` still holds the value for `(i - 1, j)`, and `dp[j - 1]` already holds the value for `(i, j - 1)`.

### Algorithm

1. Create `dp` of length `m + 1` and fill `dp[j] = nextValue(dp[j - 1], nums2[j - 1])` for `j` from `1` to `m`.
2. For each `bit` in `nums1`:
    - Update `dp[0] = nextValue(dp[0], bit)`.
    - For `j` from `1` to `m`, set `dp[j] = min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]))`.
3. Return `dp[m]`.

::tabs-start

```python
class Solution:
    def minLargest(self, nums1: List[int], nums2: List[int]) -> int:
        def next_value(prev, bit):
            return prev + 1 if (prev + 1) % 2 == bit else prev + 2

        m = len(nums2)
        dp = [0] * (m + 1)
        for j in range(1, m + 1):
            dp[j] = next_value(dp[j - 1], nums2[j - 1])

        for bit in nums1:
            dp[0] = next_value(dp[0], bit)
            for j in range(1, m + 1):
                dp[j] = min(next_value(dp[j], bit), next_value(dp[j - 1], nums2[j - 1]))

        return dp[m]
```

```java
public class Solution {
    public int minLargest(int[] nums1, int[] nums2) {
        int m = nums2.length;
        int[] dp = new int[m + 1];
        for (int j = 1; j <= m; j++) {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1]);
        }

        for (int bit : nums1) {
            dp[0] = nextValue(dp[0], bit);
            for (int j = 1; j <= m; j++) {
                dp[j] = Math.min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]));
            }
        }

        return dp[m];
    }

    private int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
}
```

```cpp
class Solution {
public:
    int minLargest(vector<int>& nums1, vector<int>& nums2) {
        int m = nums2.size();
        vector<int> dp(m + 1, 0);
        for (int j = 1; j <= m; j++) {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1]);
        }

        for (int bit : nums1) {
            dp[0] = nextValue(dp[0], bit);
            for (int j = 1; j <= m; j++) {
                dp[j] = min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]));
            }
        }

        return dp[m];
    }

private:
    int nextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1, nums2) {
        const nextValue = (prev, bit) => ((prev + 1) % 2 === bit ? prev + 1 : prev + 2);

        const m = nums2.length;
        const dp = new Array(m + 1).fill(0);
        for (let j = 1; j <= m; j++) {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1]);
        }

        for (const bit of nums1) {
            dp[0] = nextValue(dp[0], bit);
            for (let j = 1; j <= m; j++) {
                dp[j] = Math.min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]));
            }
        }

        return dp[m];
    }
}
```

```csharp
public class Solution {
    public int MinLargest(int[] nums1, int[] nums2) {
        int m = nums2.Length;
        int[] dp = new int[m + 1];
        for (int j = 1; j <= m; j++) {
            dp[j] = NextValue(dp[j - 1], nums2[j - 1]);
        }

        foreach (int bit in nums1) {
            dp[0] = NextValue(dp[0], bit);
            for (int j = 1; j <= m; j++) {
                dp[j] = Math.Min(NextValue(dp[j], bit), NextValue(dp[j - 1], nums2[j - 1]));
            }
        }

        return dp[m];
    }

    private int NextValue(int prev, int bit) {
        return (prev + 1) % 2 == bit ? prev + 1 : prev + 2;
    }
}
```

```go
func nextValue(prev, bit int) int {
    if (prev+1)%2 == bit {
        return prev + 1
    }
    return prev + 2
}

func minLargest(nums1 []int, nums2 []int) int {
    m := len(nums2)
    dp := make([]int, m+1)
    for j := 1; j <= m; j++ {
        dp[j] = nextValue(dp[j-1], nums2[j-1])
    }

    for _, bit := range nums1 {
        dp[0] = nextValue(dp[0], bit)
        for j := 1; j <= m; j++ {
            a := nextValue(dp[j], bit)
            b := nextValue(dp[j-1], nums2[j-1])
            if a < b {
                dp[j] = a
            } else {
                dp[j] = b
            }
        }
    }

    return dp[m]
}
```

```kotlin
class Solution {
    fun minLargest(nums1: IntArray, nums2: IntArray): Int {
        fun nextValue(prev: Int, bit: Int): Int {
            return if ((prev + 1) % 2 == bit) prev + 1 else prev + 2
        }

        val m = nums2.size
        val dp = IntArray(m + 1)
        for (j in 1..m) {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1])
        }

        for (bit in nums1) {
            dp[0] = nextValue(dp[0], bit)
            for (j in 1..m) {
                dp[j] = minOf(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]))
            }
        }

        return dp[m]
    }
}
```

```swift
class Solution {
    func minLargest(_ nums1: [Int], _ nums2: [Int]) -> Int {
        func nextValue(_ prev: Int, _ bit: Int) -> Int {
            return (prev + 1) % 2 == bit ? prev + 1 : prev + 2
        }

        let m = nums2.count
        var dp = [Int](repeating: 0, count: m + 1)
        for j in 1...m {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1])
        }

        for bit in nums1 {
            dp[0] = nextValue(dp[0], bit)
            for j in 1...m {
                dp[j] = min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]))
            }
        }

        return dp[m]
    }
}
```

```rust
impl Solution {
    pub fn min_largest(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let m = nums2.len();
        let mut dp = vec![0; m + 1];
        for j in 1..=m {
            dp[j] = Self::next_value(dp[j - 1], nums2[j - 1]);
        }

        for &bit in &nums1 {
            dp[0] = Self::next_value(dp[0], bit);
            for j in 1..=m {
                dp[j] = Self::next_value(dp[j], bit)
                    .min(Self::next_value(dp[j - 1], nums2[j - 1]));
            }
        }

        dp[m]
    }

    fn next_value(prev: i32, bit: i32) -> i32 {
        if (prev + 1) % 2 == bit { prev + 1 } else { prev + 2 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    minLargest(nums1: number[], nums2: number[]): number {
        const nextValue = (prev: number, bit: number): number =>
            (prev + 1) % 2 === bit ? prev + 1 : prev + 2;

        const m = nums2.length;
        const dp: number[] = new Array(m + 1).fill(0);
        for (let j = 1; j <= m; j++) {
            dp[j] = nextValue(dp[j - 1], nums2[j - 1]);
        }

        for (const bit of nums1) {
            dp[0] = nextValue(dp[0], bit);
            for (let j = 1; j <= m; j++) {
                dp[j] = Math.min(nextValue(dp[j], bit), nextValue(dp[j - 1], nums2[j - 1]));
            }
        }

        return dp[m];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `nums1` and $m$ is the length of `nums2`.

---

## Common Pitfalls

### Picking the Wrong Parity Step

The next integer after `prev` with the required parity is `prev + 1` when that value has the right parity and `prev + 2` otherwise. Always using `prev + 1` ignores the even/odd requirement, and always using `prev + 2` can skip a smaller valid integer.

### Treating the Two Arrays Independently

Both arrays share one pool of distinct integers, so you cannot solve each array on its own and combine the answers. The elements of the two arrays must be merged into a single increasing order, and the DP state `(i, j)` captures exactly how far into each array that merged order has progressed.

### Starting From the Wrong Base Value

The integers must be positive, so the starting value is `0`, not `1`. With `prev = 0`, an element that must be even gets `2` and an element that must be odd gets `1`. Also handle an empty `nums1`: the answer is then just the value after placing all of `nums2`.
