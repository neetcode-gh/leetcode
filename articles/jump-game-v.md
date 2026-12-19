## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Exploring every jump available from an index
- **Dynamic Programming (Memoization)** - Caching the longest path from each index so it is computed only once
- **Directed Acyclic Graphs** - Seeing that jumps always go to a strictly lower pillar, so no path can repeat an index
- **Sorting** - Ordering indices by height so that every jump target is solved before its source

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Think of every index as a node, with an edge from `i` to each index `j` it may jump to. Every jump lands on a strictly lower pillar, so the graph has no cycles, and the number of indices we can visit starting at `i` depends only on `i` itself. Define `dfs(i)` as the largest number of indices visited when starting at `i`, including `i`.

To find the jump targets, scan outward from `i` in each direction for at most `d` steps. Stop as soon as we meet a pillar that is not lower than `arr[i]`: that pillar cannot be jumped to, and it also blocks everything behind it. Every pillar passed before stopping is a valid target `j`, giving `1 + dfs(j)`.

Many indices reach the same targets, so cache each `dfs(i)`. The answer is the best `dfs(i)` over all starting indices.

### Algorithm

1. Create `memo` of size `n`, filled with `0`.
2. Define `dfs(i)`:
    - If `memo[i]` is set, return it.
    - Start with `res = 1`.
    - For each direction (left and right), move `j` outward from `i` while `j` is inside the array, at most `d` steps away, and `arr[j] < arr[i]`. For each such `j`, update `res = max(res, 1 + dfs(j))`.
    - Store `res` in `memo[i]` and return it.
3. Return the maximum of `dfs(i)` for all `i`.

::tabs-start

```python
class Solution:
    def maxJumps(self, arr: List[int], d: int) -> int:
        n = len(arr)
        memo = [0] * n

        def dfs(i):
            if memo[i]:
                return memo[i]

            res = 1
            for step in (-1, 1):
                j = i + step
                while 0 <= j < n and abs(j - i) <= d and arr[j] < arr[i]:
                    res = max(res, 1 + dfs(j))
                    j += step

            memo[i] = res
            return res

        return max(dfs(i) for i in range(n))
```

```java
public class Solution {
    private int[] arr;
    private int d;
    private int[] memo;

    public int maxJumps(int[] arr, int d) {
        int n = arr.length;
        this.arr = arr;
        this.d = d;
        this.memo = new int[n];

        int res = 0;
        for (int i = 0; i < n; i++) {
            res = Math.max(res, dfs(i));
        }
        return res;
    }

    private int dfs(int i) {
        if (memo[i] != 0) {
            return memo[i];
        }

        int n = arr.length;
        int res = 1;
        for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
            res = Math.max(res, 1 + dfs(j));
        }
        for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
            res = Math.max(res, 1 + dfs(j));
        }

        memo[i] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxJumps(vector<int>& arr, int d) {
        int n = arr.size();
        vector<int> memo(n, 0);

        int res = 0;
        for (int i = 0; i < n; i++) {
            res = max(res, dfs(arr, d, memo, i));
        }
        return res;
    }

private:
    int dfs(vector<int>& arr, int d, vector<int>& memo, int i) {
        if (memo[i] != 0) {
            return memo[i];
        }

        int n = arr.size();
        int res = 1;
        for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
            res = max(res, 1 + dfs(arr, d, memo, j));
        }
        for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
            res = max(res, 1 + dfs(arr, d, memo, j));
        }

        memo[i] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} d
     * @return {number}
     */
    maxJumps(arr, d) {
        const n = arr.length;
        const memo = new Array(n).fill(0);

        const dfs = (i) => {
            if (memo[i] !== 0) {
                return memo[i];
            }

            let res = 1;
            for (let j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                res = Math.max(res, 1 + dfs(j));
            }
            for (let j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                res = Math.max(res, 1 + dfs(j));
            }

            memo[i] = res;
            return res;
        };

        let res = 0;
        for (let i = 0; i < n; i++) {
            res = Math.max(res, dfs(i));
        }
        return res;
    }
}
```

```csharp
public class Solution {
    private int[] arr;
    private int d;
    private int[] memo;

    public int MaxJumps(int[] arr, int d) {
        int n = arr.Length;
        this.arr = arr;
        this.d = d;
        this.memo = new int[n];

        int res = 0;
        for (int i = 0; i < n; i++) {
            res = Math.Max(res, Dfs(i));
        }
        return res;
    }

    private int Dfs(int i) {
        if (memo[i] != 0) {
            return memo[i];
        }

        int n = arr.Length;
        int res = 1;
        for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
            res = Math.Max(res, 1 + Dfs(j));
        }
        for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
            res = Math.Max(res, 1 + Dfs(j));
        }

        memo[i] = res;
        return res;
    }
}
```

```go
func maxJumps(arr []int, d int) int {
    n := len(arr)
    memo := make([]int, n)

    var dfs func(i int) int
    dfs = func(i int) int {
        if memo[i] != 0 {
            return memo[i]
        }

        res := 1
        for j := i - 1; j >= 0 && i-j <= d && arr[j] < arr[i]; j-- {
            res = max(res, 1+dfs(j))
        }
        for j := i + 1; j < n && j-i <= d && arr[j] < arr[i]; j++ {
            res = max(res, 1+dfs(j))
        }

        memo[i] = res
        return res
    }

    res := 0
    for i := 0; i < n; i++ {
        res = max(res, dfs(i))
    }
    return res
}
```

```kotlin
class Solution {
    fun maxJumps(arr: IntArray, d: Int): Int {
        val n = arr.size
        val memo = IntArray(n)

        fun dfs(i: Int): Int {
            if (memo[i] != 0) {
                return memo[i]
            }

            var res = 1
            var j = i - 1
            while (j >= 0 && i - j <= d && arr[j] < arr[i]) {
                res = maxOf(res, 1 + dfs(j))
                j--
            }
            j = i + 1
            while (j < n && j - i <= d && arr[j] < arr[i]) {
                res = maxOf(res, 1 + dfs(j))
                j++
            }

            memo[i] = res
            return res
        }

        var res = 0
        for (i in 0 until n) {
            res = maxOf(res, dfs(i))
        }
        return res
    }
}
```

```swift
class Solution {
    func maxJumps(_ arr: [Int], _ d: Int) -> Int {
        let n = arr.count
        var memo = Array(repeating: 0, count: n)

        func dfs(_ i: Int) -> Int {
            if memo[i] != 0 {
                return memo[i]
            }

            var res = 1
            var j = i - 1
            while j >= 0 && i - j <= d && arr[j] < arr[i] {
                res = max(res, 1 + dfs(j))
                j -= 1
            }
            j = i + 1
            while j < n && j - i <= d && arr[j] < arr[i] {
                res = max(res, 1 + dfs(j))
                j += 1
            }

            memo[i] = res
            return res
        }

        var res = 0
        for i in 0..<n {
            res = max(res, dfs(i))
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_jumps(arr: Vec<i32>, d: i32) -> i32 {
        fn dfs(arr: &Vec<i32>, d: usize, memo: &mut Vec<i32>, i: usize) -> i32 {
            if memo[i] != 0 {
                return memo[i];
            }

            let n = arr.len();
            let mut res = 1;
            let mut j = i;
            while j > 0 && i - (j - 1) <= d && arr[j - 1] < arr[i] {
                j -= 1;
                res = res.max(1 + dfs(arr, d, memo, j));
            }
            j = i + 1;
            while j < n && j - i <= d && arr[j] < arr[i] {
                res = res.max(1 + dfs(arr, d, memo, j));
                j += 1;
            }

            memo[i] = res;
            res
        }

        let n = arr.len();
        let mut memo = vec![0; n];
        let mut res = 0;
        for i in 0..n {
            res = res.max(dfs(&arr, d as usize, &mut memo, i));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} d
     * @return {number}
     */
    maxJumps(arr: number[], d: number): number {
        const n = arr.length;
        const memo: number[] = new Array(n).fill(0);

        const dfs = (i: number): number => {
            if (memo[i] !== 0) {
                return memo[i];
            }

            let res = 1;
            for (let j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                res = Math.max(res, 1 + dfs(j));
            }
            for (let j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                res = Math.max(res, 1 + dfs(j));
            }

            memo[i] = res;
            return res;
        };

        let res = 0;
        for (let i = 0; i < n; i++) {
            res = Math.max(res, dfs(i));
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot d)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr` and $d$ is the maximum jump distance.

---

## 2. Dynamic Programming (Bottom-Up, Sorted by Height)

### Intuition

The recursion works because a jump always goes to a lower pillar, so a target is always finished before its source. We can get the same order without recursion by sorting the indices by height from lowest to highest.

Let `dp[i]` be the largest number of indices visited when starting at `i`. Process indices from the lowest pillar upward. When we reach `i`, every pillar lower than `arr[i]` has already been processed, so every `dp[j]` we need is final. Scan left and right from `i`, up to `d` steps and stopping at the first pillar that is not lower, and set `dp[i] = max(dp[i], dp[j] + 1)`. Pillars of equal height can never jump to each other, so the order among them does not matter.

### Algorithm

1. Create `dp` of size `n`, filled with `1`.
2. Sort the indices `0..n-1` by `arr[i]` in increasing order.
3. For each index `i` in that order:
    - For `j` going left from `i - 1` while `j >= 0`, `i - j <= d` and `arr[j] < arr[i]`, update `dp[i] = max(dp[i], dp[j] + 1)`.
    - For `j` going right from `i + 1` while `j < n`, `j - i <= d` and `arr[j] < arr[i]`, update `dp[i] = max(dp[i], dp[j] + 1)`.
4. Return the maximum value in `dp`.

::tabs-start

```python
class Solution:
    def maxJumps(self, arr: List[int], d: int) -> int:
        n = len(arr)
        dp = [1] * n

        for i in sorted(range(n), key=lambda i: arr[i]):
            for step in (-1, 1):
                j = i + step
                while 0 <= j < n and abs(j - i) <= d and arr[j] < arr[i]:
                    dp[i] = max(dp[i], dp[j] + 1)
                    j += step

        return max(dp)
```

```java
public class Solution {
    public int maxJumps(int[] arr, int d) {
        int n = arr.length;
        int[] dp = new int[n];
        Arrays.fill(dp, 1);

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> arr[a] - arr[b]);

        int res = 1;
        for (int i : order) {
            for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            res = Math.max(res, dp[i]);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxJumps(vector<int>& arr, int d) {
        int n = arr.size();
        vector<int> dp(n, 1);

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return arr[a] < arr[b];
        });

        int res = 1;
        for (int i : order) {
            for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
            for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
            res = max(res, dp[i]);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} d
     * @return {number}
     */
    maxJumps(arr, d) {
        const n = arr.length;
        const dp = new Array(n).fill(1);
        const order = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) => arr[a] - arr[b]);

        let res = 1;
        for (const i of order) {
            for (let j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            for (let j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            res = Math.max(res, dp[i]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxJumps(int[] arr, int d) {
        int n = arr.Length;
        int[] dp = new int[n];
        Array.Fill(dp, 1);

        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => arr[a].CompareTo(arr[b]));

        int res = 1;
        foreach (int i in order) {
            for (int j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                dp[i] = Math.Max(dp[i], dp[j] + 1);
            }
            for (int j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                dp[i] = Math.Max(dp[i], dp[j] + 1);
            }
            res = Math.Max(res, dp[i]);
        }

        return res;
    }
}
```

```go
func maxJumps(arr []int, d int) int {
    n := len(arr)
    dp := make([]int, n)
    order := make([]int, n)
    for i := 0; i < n; i++ {
        dp[i] = 1
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool {
        return arr[order[a]] < arr[order[b]]
    })

    res := 1
    for _, i := range order {
        for j := i - 1; j >= 0 && i-j <= d && arr[j] < arr[i]; j-- {
            dp[i] = max(dp[i], dp[j]+1)
        }
        for j := i + 1; j < n && j-i <= d && arr[j] < arr[i]; j++ {
            dp[i] = max(dp[i], dp[j]+1)
        }
        res = max(res, dp[i])
    }

    return res
}
```

```kotlin
class Solution {
    fun maxJumps(arr: IntArray, d: Int): Int {
        val n = arr.size
        val dp = IntArray(n) { 1 }
        val order = (0 until n).sortedBy { arr[it] }

        var res = 1
        for (i in order) {
            var j = i - 1
            while (j >= 0 && i - j <= d && arr[j] < arr[i]) {
                dp[i] = maxOf(dp[i], dp[j] + 1)
                j--
            }
            j = i + 1
            while (j < n && j - i <= d && arr[j] < arr[i]) {
                dp[i] = maxOf(dp[i], dp[j] + 1)
                j++
            }
            res = maxOf(res, dp[i])
        }

        return res
    }
}
```

```swift
class Solution {
    func maxJumps(_ arr: [Int], _ d: Int) -> Int {
        let n = arr.count
        var dp = Array(repeating: 1, count: n)
        let order = Array(0..<n).sorted { arr[$0] < arr[$1] }

        var res = 1
        for i in order {
            var j = i - 1
            while j >= 0 && i - j <= d && arr[j] < arr[i] {
                dp[i] = max(dp[i], dp[j] + 1)
                j -= 1
            }
            j = i + 1
            while j < n && j - i <= d && arr[j] < arr[i] {
                dp[i] = max(dp[i], dp[j] + 1)
                j += 1
            }
            res = max(res, dp[i])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_jumps(arr: Vec<i32>, d: i32) -> i32 {
        let n = arr.len();
        let d = d as usize;
        let mut dp = vec![1; n];
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_by_key(|&i| arr[i]);

        let mut res = 1;
        for &i in &order {
            let mut j = i;
            while j > 0 && i - (j - 1) <= d && arr[j - 1] < arr[i] {
                j -= 1;
                dp[i] = dp[i].max(dp[j] + 1);
            }
            j = i + 1;
            while j < n && j - i <= d && arr[j] < arr[i] {
                dp[i] = dp[i].max(dp[j] + 1);
                j += 1;
            }
            res = res.max(dp[i]);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @param {number} d
     * @return {number}
     */
    maxJumps(arr: number[], d: number): number {
        const n = arr.length;
        const dp: number[] = new Array(n).fill(1);
        const order: number[] = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) => arr[a] - arr[b]);

        let res = 1;
        for (const i of order) {
            for (let j = i - 1; j >= 0 && i - j <= d && arr[j] < arr[i]; j--) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            for (let j = i + 1; j < n && j - i <= d && arr[j] < arr[i]; j++) {
                dp[i] = Math.max(dp[i], dp[j] + 1);
            }
            res = Math.max(res, dp[i]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n + n \cdot d)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr` and $d$ is the maximum jump distance.

---

## Common Pitfalls

### Jumping Over a Pillar That Is Too Tall

A jump from `i` to `j` is only allowed when every pillar strictly between them is lower than `arr[i]`. Scanning outward and stopping at the first pillar with `arr[j] >= arr[i]` enforces this. Checking only `arr[j] < arr[i]` for each `j` independently would let a jump skip over a blocking pillar.

### Counting Jumps Instead of Indices

The answer is the number of indices visited, including the starting one, not the number of jumps. Every `dp` value starts at `1` for the starting index alone, so a path with three jumps has value `4`.

### Processing Indices in the Wrong Order

In the bottom-up version, `dp[j]` must be final before `dp[i]` reads it. Iterating from left to right across the array does not guarantee that, since a jump can go to either side. Sorting by height guarantees that every lower target is processed first.
