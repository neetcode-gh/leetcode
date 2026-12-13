## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - Recognizing invariants preserved under adding or subtracting a fixed step `x`
- **Sorting & Prefix Sums** - Evaluating total absolute distance to every candidate value in linear time after sorting
- **Median Property** - Understanding why the median minimizes the sum of absolute deviations $\sum |v_i - t|$

---

## 1. Sorting + Prefix Sum

### Intuition

Adding or subtracting `x` never changes a cell's remainder modulo `x`. Thus, all cells can be made equal if and only if every cell in `grid` shares the same remainder `grid[0][0] % x`.

Once flattened and sorted into an array `nums` of length $n$, we can test every element `nums[i]` as the final target value in $O(1)$ time using prefix sums. All `i` elements to the left must be increased to `nums[i]` (total difference `nums[i] * i - prefix`), and all `n - 1 - i` elements to the right must be decreased to `nums[i]` (total difference `suffix - nums[i] * (n - 1 - i)`). Dividing their sum by `x` gives the exact operation count for choosing `nums[i]`.

### Algorithm

1. Let `rem = grid[0][0] % x`. Flatten all cells into `nums` while checking `v % x == rem` (returning `-1` on any mismatch) and accumulating their 64-bit sum `total`.
2. Sort `nums` in non-decreasing order.
3. Initialize 64-bit `prefix = 0` and `res` to infinity.
4. For each index `i` from `0` to `n - 1`:
    - Compute `leftDiff = nums[i] * i - prefix` and `rightDiff = (total - prefix - nums[i]) - nums[i] * (n - 1 - i)`.
    - Update `res = min(res, (leftDiff + rightDiff) / x)`.
    - Add `nums[i]` to `prefix`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minOperations(self, grid: List[List[int]], x: int) -> int:
        rem = grid[0][0] % x
        nums = []
        total = 0
        for row in grid:
            for v in row:
                if v % x != rem:
                    return -1
                nums.append(v)
                total += v

        nums.sort()
        n = len(nums)
        prefix = 0
        res = float("inf")

        for i, v in enumerate(nums):
            leftDiff = v * i - prefix
            rightDiff = (total - prefix - v) - v * (n - 1 - i)
            res = min(res, (leftDiff + rightDiff) // x)
            prefix += v

        return res
```

```java
public class Solution {
    public int minOperations(int[][] grid, int x) {
        int rows = grid.length, cols = grid[0].length;
        int n = rows * cols;
        int[] nums = new int[n];
        int rem = grid[0][0] % x, idx = 0;
        long total = 0;

        for (int[] row : grid) {
            for (int v : row) {
                if (v % x != rem) {
                    return -1;
                }
                nums[idx++] = v;
                total += v;
            }
        }

        Arrays.sort(nums);
        long prefix = 0, res = Long.MAX_VALUE;
        for (int i = 0; i < n; i++) {
            long v = nums[i];
            long leftDiff = v * i - prefix;
            long rightDiff = (total - prefix - v) - v * (n - 1 - i);
            res = Math.min(res, (leftDiff + rightDiff) / x);
            prefix += v;
        }
        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<vector<int>>& grid, int x) {
        int rem = grid[0][0] % x;
        vector<int> nums;
        nums.reserve(grid.size() * grid[0].size());
        long long total = 0;

        for (const auto& row : grid) {
            for (int v : row) {
                if (v % x != rem) {
                    return -1;
                }
                nums.push_back(v);
                total += v;
            }
        }

        sort(nums.begin(), nums.end());
        int n = nums.size();
        long long prefix = 0, res = LLONG_MAX;

        for (int i = 0; i < n; i++) {
            long long v = nums[i];
            long long leftDiff = v * i - prefix;
            long long rightDiff = (total - prefix - v) - v * (n - 1 - i);
            res = min(res, (leftDiff + rightDiff) / x);
            prefix += v;
        }
        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid, x) {
        const rem = grid[0][0] % x;
        const nums = [];
        let total = 0;

        for (const row of grid) {
            for (const v of row) {
                if (v % x !== rem) {
                    return -1;
                }
                nums.push(v);
                total += v;
            }
        }

        nums.sort((a, b) => a - b);
        const n = nums.length;
        let prefix = 0;
        let res = Infinity;

        for (let i = 0; i < n; i++) {
            const v = nums[i];
            const leftDiff = v * i - prefix;
            const rightDiff = total - prefix - v - v * (n - 1 - i);
            res = Math.min(res, (leftDiff + rightDiff) / x);
            prefix += v;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[][] grid, int x) {
        int rows = grid.Length, cols = grid[0].Length;
        int n = rows * cols;
        int[] nums = new int[n];
        int rem = grid[0][0] % x, idx = 0;
        long total = 0;

        foreach (int[] row in grid) {
            foreach (int v in row) {
                if (v % x != rem) {
                    return -1;
                }
                nums[idx++] = v;
                total += v;
            }
        }

        Array.Sort(nums);
        long prefix = 0, res = long.MaxValue;
        for (int i = 0; i < n; i++) {
            long v = nums[i];
            long leftDiff = v * i - prefix;
            long rightDiff = (total - prefix - v) - v * (n - 1 - i);
            res = Math.Min(res, (leftDiff + rightDiff) / x);
            prefix += v;
        }
        return (int)res;
    }
}
```

```go
func minOperations(grid [][]int, x int) int {
    rem := grid[0][0] % x
    n := len(grid) * len(grid[0])
    nums := make([]int, 0, n)
    var total int64

    for _, row := range grid {
        for _, v := range row {
            if v%x != rem {
                return -1
            }
            nums = append(nums, v)
            total += int64(v)
        }
    }

    sort.Ints(nums)
    var prefix int64
    res := int64(-1)
    step := int64(x)

    for i, val := range nums {
        v := int64(val)
        leftDiff := v*int64(i) - prefix
        rightDiff := (total - prefix - v) - v*int64(n-1-i)
        ops := (leftDiff + rightDiff) / step
        if res == -1 || ops < res {
            res = ops
        }
        prefix += v
    }
    return int(res)
}
```

```kotlin
class Solution {
    fun minOperations(grid: Array<IntArray>, x: Int): Int {
        val n = grid.size * grid[0].size
        val nums = IntArray(n)
        val rem = grid[0][0] % x
        var idx = 0
        var total = 0L

        for (row in grid) {
            for (v in row) {
                if (v % x != rem) {
                    return -1
                }
                nums[idx++] = v
                total += v
            }
        }

        nums.sort()
        var prefix = 0L
        var res = Long.MAX_VALUE
        for (i in 0 until n) {
            val v = nums[i].toLong()
            val leftDiff = v * i - prefix
            val rightDiff = (total - prefix - v) - v * (n - 1 - i)
            res = minOf(res, (leftDiff + rightDiff) / x)
            prefix += v
        }
        return res.toInt()
    }
}
```

```swift
class Solution {
    func minOperations(_ grid: [[Int]], _ x: Int) -> Int {
        let rem = grid[0][0] % x
        var nums = [Int]()
        nums.reserveCapacity(grid.count * grid[0].count)
        var total: Int64 = 0

        for row in grid {
            for v in row {
                if v % x != rem {
                    return -1
                }
                nums.append(v)
                total += Int64(v)
            }
        }

        nums.sort()
        let n = nums.count
        var prefix: Int64 = 0
        var res = Int64.max
        let step = Int64(x)

        for i in 0..<n {
            let v = Int64(nums[i])
            let leftDiff = v * Int64(i) - prefix
            let rightDiff = (total - prefix - v) - v * Int64(n - 1 - i)
            res = min(res, (leftDiff + rightDiff) / step)
            prefix += v
        }
        return Int(res)
    }
}
```

```rust
impl Solution {
    pub fn min_operations(grid: Vec<Vec<i32>>, x: i32) -> i32 {
        let rem = grid[0][0] % x;
        let mut nums = Vec::with_capacity(grid.len() * grid[0].len());
        let mut total: i64 = 0;

        for row in &grid {
            for &v in row {
                if v % x != rem {
                    return -1;
                }
                nums.push(v);
                total += v as i64;
            }
        }

        nums.sort_unstable();
        let n = nums.len();
        let mut prefix: i64 = 0;
        let mut res = i64::MAX;
        let step = x as i64;

        for (i, &val) in nums.iter().enumerate() {
            let v = val as i64;
            let left_diff = v * (i as i64) - prefix;
            let right_diff = (total - prefix - v) - v * ((n - 1 - i) as i64);
            res = res.min((left_diff + right_diff) / step);
            prefix += v;
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid: number[][], x: number): number {
        const rem = grid[0][0] % x;
        const nums: number[] = [];
        let total = 0;

        for (const row of grid) {
            for (const v of row) {
                if (v % x !== rem) {
                    return -1;
                }
                nums.push(v);
                total += v;
            }
        }

        nums.sort((a, b) => a - b);
        const n = nums.length;
        let prefix = 0;
        let res = Infinity;

        for (let i = 0; i < n; i++) {
            const v = nums[i];
            const leftDiff = v * i - prefix;
            const rightDiff = total - prefix - v - v * (n - 1 - i);
            res = Math.min(res, (leftDiff + rightDiff) / x);
            prefix += v;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 2. Sorting + Median

### Intuition

Minimizing $\sum_{i=0}^{k-1} \frac{|v_i - t|}{x}$ is equivalent to minimizing $\sum_{i=0}^{k-1} |v_i - t|$. A fundamental property of the median is that it minimizes the sum of absolute deviations: shifting the target `t` above the median increases distances for more than half the elements while decreasing them for fewer than half, and shifting below has the same effect in reverse.

Therefore, after sorting the flattened values, we do not need prefix sums or a scan over all candidates—we can directly choose the median `nums[k // 2]` as the target value.

### Algorithm

1. Flatten all cells of `grid` into `nums` and sort `nums`.
2. Let `target = nums[nums.length / 2]` and initialize `res = 0`.
3. For each `v` in `nums`:
    - Compute `diff = abs(v - target)`.
    - If `diff % x != 0`, return `-1`.
    - Add `diff / x` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minOperations(self, grid: List[List[int]], x: int) -> int:
        nums = sorted(v for row in grid for v in row)
        target = nums[len(nums) // 2]
        res = 0
        for v in nums:
            diff = abs(v - target)
            if diff % x != 0:
                return -1
            res += diff // x
        return res
```

```java
public class Solution {
    public int minOperations(int[][] grid, int x) {
        int n = grid.length * grid[0].length;
        int[] nums = new int[n];
        int idx = 0;
        for (int[] row : grid) {
            for (int v : row) {
                nums[idx++] = v;
            }
        }
        Arrays.sort(nums);
        int target = nums[n / 2], res = 0;
        for (int v : nums) {
            int diff = Math.abs(v - target);
            if (diff % x != 0) {
                return -1;
            }
            res += diff / x;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<vector<int>>& grid, int x) {
        vector<int> nums;
        nums.reserve(grid.size() * grid[0].size());
        for (const auto& row : grid) {
            for (int v : row) {
                nums.push_back(v);
            }
        }
        sort(nums.begin(), nums.end());
        int target = nums[nums.size() / 2], res = 0;
        for (int v : nums) {
            int diff = abs(v - target);
            if (diff % x != 0) {
                return -1;
            }
            res += diff / x;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid, x) {
        const nums = grid.flat().sort((a, b) => a - b);
        const target = nums[Math.floor(nums.length / 2)];
        let res = 0;
        for (const v of nums) {
            const diff = Math.abs(v - target);
            if (diff % x !== 0) {
                return -1;
            }
            res += diff / x;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[][] grid, int x) {
        int n = grid.Length * grid[0].Length;
        int[] nums = new int[n];
        int idx = 0;
        foreach (int[] row in grid) {
            foreach (int v in row) {
                nums[idx++] = v;
            }
        }
        Array.Sort(nums);
        int target = nums[n / 2], res = 0;
        foreach (int v in nums) {
            int diff = Math.Abs(v - target);
            if (diff % x != 0) {
                return -1;
            }
            res += diff / x;
        }
        return res;
    }
}
```

```go
func minOperations(grid [][]int, x int) int {
    nums := make([]int, 0, len(grid)*len(grid[0]))
    for _, row := range grid {
        nums = append(nums, row...)
    }
    sort.Ints(nums)
    target := nums[len(nums)/2]
    res := 0
    for _, v := range nums {
        diff := v - target
        if diff < 0 {
            diff = -diff
        }
        if diff%x != 0 {
            return -1
        }
        res += diff / x
    }
    return res
}
```

```kotlin
class Solution {
    fun minOperations(grid: Array<IntArray>, x: Int): Int {
        val n = grid.size * grid[0].size
        val nums = IntArray(n)
        var idx = 0
        for (row in grid) {
            for (v in row) {
                nums[idx++] = v
            }
        }
        nums.sort()
        val target = nums[n / 2]
        var res = 0
        for (v in nums) {
            val diff = kotlin.math.abs(v - target)
            if (diff % x != 0) {
                return -1
            }
            res += diff / x
        }
        return res
    }
}
```

```swift
class Solution {
    func minOperations(_ grid: [[Int]], _ x: Int) -> Int {
        let nums = grid.flatMap { $0 }.sorted()
        let target = nums[nums.count / 2]
        var res = 0
        for v in nums {
            let diff = abs(v - target)
            if diff % x != 0 {
                return -1
            }
            res += diff / x
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_operations(grid: Vec<Vec<i32>>, x: i32) -> i32 {
        let mut nums: Vec<i32> = grid.into_iter().flatten().collect();
        nums.sort_unstable();
        let target = nums[nums.len() / 2];
        let mut res = 0;
        for v in nums {
            let diff = (v - target).abs();
            if diff % x != 0 {
                return -1;
            }
            res += diff / x;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid: number[][], x: number): number {
        const nums = grid.flat().sort((a, b) => a - b);
        const target = nums[Math.floor(nums.length / 2)];
        let res = 0;
        for (const v of nums) {
            const diff = Math.abs(v - target);
            if (diff % x !== 0) {
                return -1;
            }
            res += diff / x;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n \log(m \cdot n))$
- Space complexity: $O(m \cdot n)$

> Where $m$ is the number of rows and $n$ is the number of columns in `grid`.

---

## 3. Counting Sort + Median

### Intuition

Notice from the constraints that every cell value satisfies `1 <= grid[i][j] <= 10000`, whereas the total number of cells can be up to `100000`. Because the value range $V = \max(\text{grid}) - \min(\text{grid}) + 1$ is small, we can avoid comparison sorting entirely by counting the frequency of each value in an array of size $V$.

Walking through the frequency array in ascending order lets us locate the median element in $O(V)$ time, and a second scan over the frequency array accumulates the total operations in $O(V)$ time without allocating an $O(m \cdot n)$ flattened array.

### Algorithm

1. Scan `grid` to find `minVal` and `maxVal`, while verifying every cell satisfies `v % x == grid[0][0] % x` (returning `-1` immediately if any cell does not).
2. Allocate a frequency array `freq` of size `maxVal - minVal + 1` and count occurrences of each `v - minVal`.
3. Let `half = (rows * cols) / 2`. Scan `i` from `0` to `maxVal - minVal`, adding `freq[i]` to `count`; the first `i` where `count > half` gives the median `target = i + minVal`.
4. Scan `i` from `0` to `maxVal - minVal`: whenever `freq[i] > 0`, add `freq[i] * (abs(i + minVal - target) / x)` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minOperations(self, grid: List[List[int]], x: int) -> int:
        rem = grid[0][0] % x
        minVal = maxVal = grid[0][0]
        totalCells = len(grid) * len(grid[0])

        for row in grid:
            for v in row:
                if v % x != rem:
                    return -1
                if v < minVal:
                    minVal = v
                if v > maxVal:
                    maxVal = v

        freq = [0] * (maxVal - minVal + 1)
        for row in grid:
            for v in row:
                freq[v - minVal] += 1

        half = totalCells // 2
        count = 0
        target = minVal
        for i, c in enumerate(freq):
            count += c
            if count > half:
                target = i + minVal
                break

        res = 0
        for i, c in enumerate(freq):
            if c:
                res += c * (abs(i + minVal - target) // x)
        return res
```

```java
public class Solution {
    public int minOperations(int[][] grid, int x) {
        int rem = grid[0][0] % x;
        int minVal = grid[0][0], maxVal = grid[0][0];
        int totalCells = grid.length * grid[0].length;

        for (int[] row : grid) {
            for (int v : row) {
                if (v % x != rem) {
                    return -1;
                }
                if (v < minVal) minVal = v;
                if (v > maxVal) maxVal = v;
            }
        }

        int range = maxVal - minVal + 1;
        int[] freq = new int[range];
        for (int[] row : grid) {
            for (int v : row) {
                freq[v - minVal]++;
            }
        }

        int half = totalCells / 2, count = 0, target = minVal;
        for (int i = 0; i < range; i++) {
            count += freq[i];
            if (count > half) {
                target = i + minVal;
                break;
            }
        }

        int res = 0;
        for (int i = 0; i < range; i++) {
            if (freq[i] > 0) {
                res += freq[i] * (Math.abs(i + minVal - target) / x);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minOperations(vector<vector<int>>& grid, int x) {
        int rem = grid[0][0] % x;
        int minVal = grid[0][0], maxVal = grid[0][0];
        int totalCells = grid.size() * grid[0].size();

        for (const auto& row : grid) {
            for (int v : row) {
                if (v % x != rem) {
                    return -1;
                }
                minVal = min(minVal, v);
                maxVal = max(maxVal, v);
            }
        }

        int range = maxVal - minVal + 1;
        vector<int> freq(range, 0);
        for (const auto& row : grid) {
            for (int v : row) {
                freq[v - minVal]++;
            }
        }

        int half = totalCells / 2, count = 0, target = minVal;
        for (int i = 0; i < range; i++) {
            count += freq[i];
            if (count > half) {
                target = i + minVal;
                break;
            }
        }

        int res = 0;
        for (int i = 0; i < range; i++) {
            if (freq[i] > 0) {
                res += freq[i] * (abs(i + minVal - target) / x);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid, x) {
        const rem = grid[0][0] % x;
        let minVal = grid[0][0];
        let maxVal = grid[0][0];
        const totalCells = grid.length * grid[0].length;

        for (const row of grid) {
            for (const v of row) {
                if (v % x !== rem) {
                    return -1;
                }
                if (v < minVal) minVal = v;
                if (v > maxVal) maxVal = v;
            }
        }

        const range = maxVal - minVal + 1;
        const freq = new Int32Array(range);
        for (const row of grid) {
            for (const v of row) {
                freq[v - minVal]++;
            }
        }

        const half = Math.floor(totalCells / 2);
        let count = 0;
        let target = minVal;
        for (let i = 0; i < range; i++) {
            count += freq[i];
            if (count > half) {
                target = i + minVal;
                break;
            }
        }

        let res = 0;
        for (let i = 0; i < range; i++) {
            if (freq[i] > 0) {
                res += freq[i] * (Math.abs(i + minVal - target) / x);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinOperations(int[][] grid, int x) {
        int rem = grid[0][0] % x;
        int minVal = grid[0][0], maxVal = grid[0][0];
        int totalCells = grid.Length * grid[0].Length;

        foreach (int[] row in grid) {
            foreach (int v in row) {
                if (v % x != rem) {
                    return -1;
                }
                if (v < minVal) minVal = v;
                if (v > maxVal) maxVal = v;
            }
        }

        int range = maxVal - minVal + 1;
        int[] freq = new int[range];
        foreach (int[] row in grid) {
            foreach (int v in row) {
                freq[v - minVal]++;
            }
        }

        int half = totalCells / 2, count = 0, target = minVal;
        for (int i = 0; i < range; i++) {
            count += freq[i];
            if (count > half) {
                target = i + minVal;
                break;
            }
        }

        int res = 0;
        for (int i = 0; i < range; i++) {
            if (freq[i] > 0) {
                res += freq[i] * (Math.Abs(i + minVal - target) / x);
            }
        }
        return res;
    }
}
```

```go
func minOperations(grid [][]int, x int) int {
    rem := grid[0][0] % x
    minVal, maxVal := grid[0][0], grid[0][0]
    totalCells := len(grid) * len(grid[0])

    for _, row := range grid {
        for _, v := range row {
            if v%x != rem {
                return -1
            }
            if v < minVal {
                minVal = v
            }
            if v > maxVal {
                maxVal = v
            }
        }
    }

    size := maxVal - minVal + 1
    freq := make([]int, size)
    for _, row := range grid {
        for _, v := range row {
            freq[v-minVal]++
        }
    }

    prefix := make([]int, size)
    prefix[0] = freq[0]
    for i := 1; i < size; i++ {
        prefix[i] = prefix[i-1] + freq[i]
    }
    half := totalCells / 2
    target := minVal + sort.Search(size, func(i int) bool { return prefix[i] > half })

    res := 0
    for i, c := range freq {
        if c > 0 {
            diff := i + minVal - target
            if diff < 0 {
                diff = -diff
            }
            res += c * (diff / x)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minOperations(grid: Array<IntArray>, x: Int): Int {
        val rem = grid[0][0] % x
        var minVal = grid[0][0]
        var maxVal = grid[0][0]
        val totalCells = grid.size * grid[0].size

        for (row in grid) {
            for (v in row) {
                if (v % x != rem) {
                    return -1
                }
                if (v < minVal) minVal = v
                if (v > maxVal) maxVal = v
            }
        }

        val range = maxVal - minVal + 1
        val freq = IntArray(range)
        for (row in grid) {
            for (v in row) {
                freq[v - minVal]++
            }
        }

        val half = totalCells / 2
        var count = 0
        var target = minVal
        for (i in 0 until range) {
            count += freq[i]
            if (count > half) {
                target = i + minVal
                break
            }
        }

        var res = 0
        for (i in 0 until range) {
            if (freq[i] > 0) {
                res += freq[i] * (kotlin.math.abs(i + minVal - target) / x)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func minOperations(_ grid: [[Int]], _ x: Int) -> Int {
        let rem = grid[0][0] % x
        var minVal = grid[0][0]
        var maxVal = grid[0][0]
        let totalCells = grid.count * grid[0].count

        for row in grid {
            for v in row {
                if v % x != rem {
                    return -1
                }
                if v < minVal { minVal = v }
                if v > maxVal { maxVal = v }
            }
        }

        let size = maxVal - minVal + 1
        var freq = Array(repeating: 0, count: size)
        for row in grid {
            for v in row {
                freq[v - minVal] += 1
            }
        }

        let half = totalCells / 2
        var count = 0
        var target = minVal
        for i in 0..<size {
            count += freq[i]
            if count > half {
                target = i + minVal
                break
            }
        }

        var res = 0
        for i in 0..<size {
            if freq[i] > 0 {
                res += freq[i] * (abs(i + minVal - target) / x)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_operations(grid: Vec<Vec<i32>>, x: i32) -> i32 {
        let rem = grid[0][0] % x;
        let mut min_val = grid[0][0];
        let mut max_val = grid[0][0];
        let total_cells = grid.len() * grid[0].len();

        for row in &grid {
            for &v in row {
                if v % x != rem {
                    return -1;
                }
                min_val = min_val.min(v);
                max_val = max_val.max(v);
            }
        }

        let range = (max_val - min_val + 1) as usize;
        let mut freq = vec![0i32; range];
        for row in &grid {
            for &v in row {
                freq[(v - min_val) as usize] += 1;
            }
        }

        let half = (total_cells / 2) as i32;
        let mut count = 0;
        let mut target = min_val;
        for (i, &c) in freq.iter().enumerate() {
            count += c;
            if count > half {
                target = i as i32 + min_val;
                break;
            }
        }

        let mut res = 0;
        for (i, &c) in freq.iter().enumerate() {
            if c > 0 {
                res += c * ((i as i32 + min_val - target).abs() / x);
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} grid
     * @param {number} x
     * @return {number}
     */
    minOperations(grid: number[][], x: number): number {
        const rem = grid[0][0] % x;
        let minVal = grid[0][0];
        let maxVal = grid[0][0];
        const totalCells = grid.length * grid[0].length;

        for (const row of grid) {
            for (const v of row) {
                if (v % x !== rem) {
                    return -1;
                }
                if (v < minVal) minVal = v;
                if (v > maxVal) maxVal = v;
            }
        }

        const range = maxVal - minVal + 1;
        const freq = new Int32Array(range);
        for (const row of grid) {
            for (const v of row) {
                freq[v - minVal]++;
            }
        }

        const half = Math.floor(totalCells / 2);
        let count = 0;
        let target = minVal;
        for (let i = 0; i < range; i++) {
            count += freq[i];
            if (count > half) {
                target = i + minVal;
                break;
            }
        }

        let res = 0;
        for (let i = 0; i < range; i++) {
            if (freq[i] > 0) {
                res += freq[i] * (Math.abs(i + minVal - target) / x);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot n + V)$
- Space complexity: $O(V)$

> Where $m$ is the number of rows, $n$ is the number of columns, and $V = \max(\text{grid}) - \min(\text{grid}) + 1$ is the value range of `grid`.

---

## Common Pitfalls

### Choosing the Mean Instead of the Median

The arithmetic mean minimizes the sum of **squared** differences, not the sum of **absolute** differences—and may not even have the same remainder modulo `x` as the grid values. For example, on `[[1, 1, 10]]` with `x = 1`, the mean `4` requires `3 + 3 + 6 = 12` operations, whereas the median `1` requires only `0 + 0 + 9 = 9` operations.

### Using Naive Quickselect on Grids with Many Duplicates

While average-case Quickselect runs in $O(m \cdot n)$ time, standard two-way partitioning degrades to $O((m \cdot n)^2)$ when the grid contains up to `100000` identical or two-valued elements, causing Time Limit Exceeded. Counting sort avoids worst-case quadratic behavior entirely when cell values lie in `[1, 10000]`.

### Overflowing 32-Bit Integers in Prefix Sums

In the prefix-sum approach, the total sum of up to `100000` cells with values up to `10000` reaches $10^9$, and intermediate expressions like `nums[i] * i` can approach $10^9$ before subtracting or adding. Using 64-bit integers (`long`, `long long`, `int64`, `i64`) for `total`, `prefix`, and differences prevents signed 32-bit overflow.
