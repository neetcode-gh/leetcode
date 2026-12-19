## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Exploring every way to assign each rod to a support or leave it unused
- **Dynamic Programming (Memoization)** - Caching results for repeated `(index, state)` pairs
- **Subset Sums** - Reasoning about the total length of a group of rods

---

## 1. Recursion

### Intuition

Each rod has three options: skip it, weld it to the taller support, or weld it to the shorter support. Tracking both heights separately is wasteful. All that matters for the future is the difference `diff` between the two supports, because the final answer needs `diff = 0`, and the height we report is the height of the shorter support (which grows whenever we add to it).

So we track only `diff`. Adding a rod of length `rod`:
- Skip it: `diff` stays the same.
- Add to the taller support: `diff` becomes `diff + rod`.
- Add to the shorter support: `diff` becomes `|diff - rod|`. If `rod <= diff` the shorter support gains `rod`, otherwise it becomes the taller one and the old shorter support effectively gains `diff` before the swap. In both cases the shorter height grows by `min(diff, rod)`.

At the end, only `diff = 0` is valid, and the shorter height is the billboard height. We return `-1` for impossible branches.

### Algorithm

1. Define `dfs(i, diff)` that returns the largest shorter-support height gained from `rods[i:]` so that the final difference is `0`, or `-1` if impossible.
2. If `i == n`, return `0` when `diff == 0`, otherwise `-1`.
3. Start with `res = dfs(i + 1, diff)` (skip the rod).
4. Take the maximum with `dfs(i + 1, diff + rods[i])` (add to the taller support).
5. Let `r = dfs(i + 1, |diff - rods[i]|)`. If `r >= 0`, take the maximum with `r + min(diff, rods[i])`.
6. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def tallestBillboard(self, rods: List[int]) -> int:
        n = len(rods)

        def dfs(i, diff):
            if i == n:
                return 0 if diff == 0 else -1

            res = dfs(i + 1, diff)
            res = max(res, dfs(i + 1, diff + rods[i]))
            r = dfs(i + 1, abs(diff - rods[i]))
            if r >= 0:
                res = max(res, r + min(diff, rods[i]))
            return res

        return dfs(0, 0)
```

```java
public class Solution {
    public int tallestBillboard(int[] rods) {
        return dfs(0, 0, rods);
    }

    private int dfs(int i, int diff, int[] rods) {
        if (i == rods.length) {
            return diff == 0 ? 0 : -1;
        }

        int res = dfs(i + 1, diff, rods);
        res = Math.max(res, dfs(i + 1, diff + rods[i], rods));
        int r = dfs(i + 1, Math.abs(diff - rods[i]), rods);
        if (r >= 0) {
            res = Math.max(res, r + Math.min(diff, rods[i]));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        return dfs(0, 0, rods);
    }

private:
    int dfs(int i, int diff, vector<int>& rods) {
        if (i == (int)rods.size()) {
            return diff == 0 ? 0 : -1;
        }

        int res = dfs(i + 1, diff, rods);
        res = max(res, dfs(i + 1, diff + rods[i], rods));
        int r = dfs(i + 1, abs(diff - rods[i]), rods);
        if (r >= 0) {
            res = max(res, r + min(diff, rods[i]));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods) {
        const n = rods.length;

        const dfs = (i, diff) => {
            if (i === n) {
                return diff === 0 ? 0 : -1;
            }

            let res = dfs(i + 1, diff);
            res = Math.max(res, dfs(i + 1, diff + rods[i]));
            const r = dfs(i + 1, Math.abs(diff - rods[i]));
            if (r >= 0) {
                res = Math.max(res, r + Math.min(diff, rods[i]));
            }
            return res;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int TallestBillboard(int[] rods) {
        return Dfs(0, 0, rods);
    }

    private int Dfs(int i, int diff, int[] rods) {
        if (i == rods.Length) {
            return diff == 0 ? 0 : -1;
        }

        int res = Dfs(i + 1, diff, rods);
        res = Math.Max(res, Dfs(i + 1, diff + rods[i], rods));
        int r = Dfs(i + 1, Math.Abs(diff - rods[i]), rods);
        if (r >= 0) {
            res = Math.Max(res, r + Math.Min(diff, rods[i]));
        }
        return res;
    }
}
```

```go
func tallestBillboard(rods []int) int {
    n := len(rods)

    var dfs func(i, diff int) int
    dfs = func(i, diff int) int {
        if i == n {
            if diff == 0 {
                return 0
            }
            return -1
        }

        res := dfs(i+1, diff)
        if v := dfs(i+1, diff+rods[i]); v > res {
            res = v
        }
        newDiff, gain := diff-rods[i], rods[i]
        if newDiff < 0 {
            newDiff, gain = -newDiff, diff
        }
        if r := dfs(i+1, newDiff); r >= 0 && r+gain > res {
            res = r + gain
        }
        return res
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun tallestBillboard(rods: IntArray): Int {
        val n = rods.size

        fun dfs(i: Int, diff: Int): Int {
            if (i == n) {
                return if (diff == 0) 0 else -1
            }

            var res = dfs(i + 1, diff)
            res = maxOf(res, dfs(i + 1, diff + rods[i]))
            val r = dfs(i + 1, Math.abs(diff - rods[i]))
            if (r >= 0) {
                res = maxOf(res, r + minOf(diff, rods[i]))
            }
            return res
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func tallestBillboard(_ rods: [Int]) -> Int {
        let n = rods.count

        func dfs(_ i: Int, _ diff: Int) -> Int {
            if i == n {
                return diff == 0 ? 0 : -1
            }

            var res = dfs(i + 1, diff)
            res = max(res, dfs(i + 1, diff + rods[i]))
            let r = dfs(i + 1, abs(diff - rods[i]))
            if r >= 0 {
                res = max(res, r + min(diff, rods[i]))
            }
            return res
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn tallest_billboard(rods: Vec<i32>) -> i32 {
        Self::dfs(0, 0, &rods)
    }

    fn dfs(i: usize, diff: i32, rods: &Vec<i32>) -> i32 {
        if i == rods.len() {
            return if diff == 0 { 0 } else { -1 };
        }

        let mut res = Self::dfs(i + 1, diff, rods);
        res = res.max(Self::dfs(i + 1, diff + rods[i], rods));
        let r = Self::dfs(i + 1, (diff - rods[i]).abs(), rods);
        if r >= 0 {
            res = res.max(r + diff.min(rods[i]));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods: number[]): number {
        const n = rods.length;

        const dfs = (i: number, diff: number): number => {
            if (i === n) {
                return diff === 0 ? 0 : -1;
            }

            let res = dfs(i + 1, diff);
            res = Math.max(res, dfs(i + 1, diff + rods[i]));
            const r = dfs(i + 1, Math.abs(diff - rods[i]));
            if (r >= 0) {
                res = Math.max(res, r + Math.min(diff, rods[i]));
            }
            return res;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(3^n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `rods`.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

The recursion revisits the same `(i, diff)` pair many times: different ways of splitting the first `i` rods can lead to the same difference. The answer from `rods[i:]` depends only on `i` and `diff`, so we can cache it. The difference never exceeds the total length of all rods, so there are at most `n * (sum + 1)` states, each computed in constant time.

### Algorithm

1. Compute `total`, the sum of all rods, and create `memo[i][diff]` for `0 <= i < n` and `0 <= diff <= total`, filled with a marker meaning "not computed" (`-2`).
2. Run the same `dfs(i, diff)` as before, but return `memo[i][diff]` immediately if it is already set.
3. Store the result in `memo[i][diff]` before returning.
4. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def tallestBillboard(self, rods: List[int]) -> int:
        n = len(rods)
        total = sum(rods)
        memo = [[-2] * (total + 1) for _ in range(n)]

        def dfs(i, diff):
            if i == n:
                return 0 if diff == 0 else -1
            if memo[i][diff] != -2:
                return memo[i][diff]

            res = dfs(i + 1, diff)
            res = max(res, dfs(i + 1, diff + rods[i]))
            r = dfs(i + 1, abs(diff - rods[i]))
            if r >= 0:
                res = max(res, r + min(diff, rods[i]))

            memo[i][diff] = res
            return res

        return dfs(0, 0)
```

```java
public class Solution {
    public int tallestBillboard(int[] rods) {
        int total = 0;
        for (int rod : rods) {
            total += rod;
        }
        int[][] memo = new int[rods.length][total + 1];
        for (int[] row : memo) {
            Arrays.fill(row, -2);
        }
        return dfs(0, 0, rods, memo);
    }

    private int dfs(int i, int diff, int[] rods, int[][] memo) {
        if (i == rods.length) {
            return diff == 0 ? 0 : -1;
        }
        if (memo[i][diff] != -2) {
            return memo[i][diff];
        }

        int res = dfs(i + 1, diff, rods, memo);
        res = Math.max(res, dfs(i + 1, diff + rods[i], rods, memo));
        int r = dfs(i + 1, Math.abs(diff - rods[i]), rods, memo);
        if (r >= 0) {
            res = Math.max(res, r + Math.min(diff, rods[i]));
        }

        memo[i][diff] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        int total = accumulate(rods.begin(), rods.end(), 0);
        vector<vector<int>> memo(rods.size(), vector<int>(total + 1, -2));
        return dfs(0, 0, rods, memo);
    }

private:
    int dfs(int i, int diff, vector<int>& rods, vector<vector<int>>& memo) {
        if (i == (int)rods.size()) {
            return diff == 0 ? 0 : -1;
        }
        if (memo[i][diff] != -2) {
            return memo[i][diff];
        }

        int res = dfs(i + 1, diff, rods, memo);
        res = max(res, dfs(i + 1, diff + rods[i], rods, memo));
        int r = dfs(i + 1, abs(diff - rods[i]), rods, memo);
        if (r >= 0) {
            res = max(res, r + min(diff, rods[i]));
        }

        memo[i][diff] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods) {
        const n = rods.length;
        const total = rods.reduce((a, b) => a + b, 0);
        const memo = Array.from({ length: n }, () => new Array(total + 1).fill(-2));

        const dfs = (i, diff) => {
            if (i === n) {
                return diff === 0 ? 0 : -1;
            }
            if (memo[i][diff] !== -2) {
                return memo[i][diff];
            }

            let res = dfs(i + 1, diff);
            res = Math.max(res, dfs(i + 1, diff + rods[i]));
            const r = dfs(i + 1, Math.abs(diff - rods[i]));
            if (r >= 0) {
                res = Math.max(res, r + Math.min(diff, rods[i]));
            }

            memo[i][diff] = res;
            return res;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int TallestBillboard(int[] rods) {
        int total = 0;
        foreach (int rod in rods) {
            total += rod;
        }
        int[][] memo = new int[rods.Length][];
        for (int i = 0; i < rods.Length; i++) {
            memo[i] = new int[total + 1];
            Array.Fill(memo[i], -2);
        }
        return Dfs(0, 0, rods, memo);
    }

    private int Dfs(int i, int diff, int[] rods, int[][] memo) {
        if (i == rods.Length) {
            return diff == 0 ? 0 : -1;
        }
        if (memo[i][diff] != -2) {
            return memo[i][diff];
        }

        int res = Dfs(i + 1, diff, rods, memo);
        res = Math.Max(res, Dfs(i + 1, diff + rods[i], rods, memo));
        int r = Dfs(i + 1, Math.Abs(diff - rods[i]), rods, memo);
        if (r >= 0) {
            res = Math.Max(res, r + Math.Min(diff, rods[i]));
        }

        memo[i][diff] = res;
        return res;
    }
}
```

```go
func tallestBillboard(rods []int) int {
    n := len(rods)
    total := 0
    for _, rod := range rods {
        total += rod
    }
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, total+1)
        for j := range memo[i] {
            memo[i][j] = -2
        }
    }

    var dfs func(i, diff int) int
    dfs = func(i, diff int) int {
        if i == n {
            if diff == 0 {
                return 0
            }
            return -1
        }
        if memo[i][diff] != -2 {
            return memo[i][diff]
        }

        res := dfs(i+1, diff)
        if v := dfs(i+1, diff+rods[i]); v > res {
            res = v
        }
        newDiff, gain := diff-rods[i], rods[i]
        if newDiff < 0 {
            newDiff, gain = -newDiff, diff
        }
        if r := dfs(i+1, newDiff); r >= 0 && r+gain > res {
            res = r + gain
        }

        memo[i][diff] = res
        return res
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun tallestBillboard(rods: IntArray): Int {
        val n = rods.size
        val total = rods.sum()
        val memo = Array(n) { IntArray(total + 1) { -2 } }

        fun dfs(i: Int, diff: Int): Int {
            if (i == n) {
                return if (diff == 0) 0 else -1
            }
            if (memo[i][diff] != -2) {
                return memo[i][diff]
            }

            var res = dfs(i + 1, diff)
            res = maxOf(res, dfs(i + 1, diff + rods[i]))
            val r = dfs(i + 1, Math.abs(diff - rods[i]))
            if (r >= 0) {
                res = maxOf(res, r + minOf(diff, rods[i]))
            }

            memo[i][diff] = res
            return res
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func tallestBillboard(_ rods: [Int]) -> Int {
        let n = rods.count
        let total = rods.reduce(0, +)
        var memo = Array(repeating: Array(repeating: -2, count: total + 1), count: n)

        func dfs(_ i: Int, _ diff: Int) -> Int {
            if i == n {
                return diff == 0 ? 0 : -1
            }
            if memo[i][diff] != -2 {
                return memo[i][diff]
            }

            var res = dfs(i + 1, diff)
            res = max(res, dfs(i + 1, diff + rods[i]))
            let r = dfs(i + 1, abs(diff - rods[i]))
            if r >= 0 {
                res = max(res, r + min(diff, rods[i]))
            }

            memo[i][diff] = res
            return res
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn tallest_billboard(rods: Vec<i32>) -> i32 {
        let total: i32 = rods.iter().sum();
        let mut memo = vec![vec![-2; total as usize + 1]; rods.len()];
        Self::dfs(0, 0, &rods, &mut memo)
    }

    fn dfs(i: usize, diff: i32, rods: &Vec<i32>, memo: &mut Vec<Vec<i32>>) -> i32 {
        if i == rods.len() {
            return if diff == 0 { 0 } else { -1 };
        }
        if memo[i][diff as usize] != -2 {
            return memo[i][diff as usize];
        }

        let mut res = Self::dfs(i + 1, diff, rods, memo);
        res = res.max(Self::dfs(i + 1, diff + rods[i], rods, memo));
        let r = Self::dfs(i + 1, (diff - rods[i]).abs(), rods, memo);
        if r >= 0 {
            res = res.max(r + diff.min(rods[i]));
        }

        memo[i][diff as usize] = res;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods: number[]): number {
        const n = rods.length;
        const total = rods.reduce((a, b) => a + b, 0);
        const memo: number[][] = Array.from({ length: n }, () => new Array(total + 1).fill(-2));

        const dfs = (i: number, diff: number): number => {
            if (i === n) {
                return diff === 0 ? 0 : -1;
            }
            if (memo[i][diff] !== -2) {
                return memo[i][diff];
            }

            let res = dfs(i + 1, diff);
            res = Math.max(res, dfs(i + 1, diff + rods[i]));
            const r = dfs(i + 1, Math.abs(diff - rods[i]));
            if (r >= 0) {
                res = Math.max(res, r + Math.min(diff, rods[i]));
            }

            memo[i][diff] = res;
            return res;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot S)$
- Space complexity: $O(n \cdot S)$

> Where $n$ is the length of `rods` and $S$ is the sum of all rod lengths.

---

## 3. Dynamic Programming (Bottom-Up)

### Intuition

The same idea works without recursion. Let `dp[diff]` be the largest height of the shorter support among all arrangements of the rods processed so far whose supports differ by exactly `diff` (or `-1` if no arrangement does). Initially only `diff = 0` is reachable, with height `0`.

For each new rod we build a fresh table from the old one, since a rod can be used only once. From each reachable `diff` we try the three choices: skip (carried over by copying the table), add to the taller support, or add to the shorter support. The answer is `dp[0]`: the best shorter height when both supports are equal.

### Algorithm

1. Let `total` be the sum of all rods. Create `dp` of size `total + 1` filled with `-1`, and set `dp[0] = 0`.
2. For each `rod`:
    - Copy `dp` into `nextDp` (this covers skipping the rod).
    - For every `diff` with `dp[diff] >= 0`, let `shorter = dp[diff]`:
        - Set `nextDp[diff + rod] = max(nextDp[diff + rod], shorter)`.
        - Set `nextDp[|diff - rod|] = max(nextDp[|diff - rod|], shorter + min(diff, rod))`.
    - Replace `dp` with `nextDp`.
3. Return `dp[0]`.

::tabs-start

```python
class Solution:
    def tallestBillboard(self, rods: List[int]) -> int:
        total = sum(rods)
        dp = [-1] * (total + 1)
        dp[0] = 0

        for rod in rods:
            next_dp = dp[:]
            for diff in range(total + 1):
                if dp[diff] < 0:
                    continue
                shorter = dp[diff]
                next_dp[diff + rod] = max(next_dp[diff + rod], shorter)
                new_diff = abs(diff - rod)
                next_dp[new_diff] = max(next_dp[new_diff], shorter + min(diff, rod))
            dp = next_dp
        return dp[0]
```

```java
public class Solution {
    public int tallestBillboard(int[] rods) {
        int total = 0;
        for (int rod : rods) {
            total += rod;
        }
        int[] dp = new int[total + 1];
        Arrays.fill(dp, -1);
        dp[0] = 0;

        for (int rod : rods) {
            int[] nextDp = dp.clone();
            for (int diff = 0; diff <= total; diff++) {
                if (dp[diff] < 0) {
                    continue;
                }
                int shorter = dp[diff];
                nextDp[diff + rod] = Math.max(nextDp[diff + rod], shorter);
                int newDiff = Math.abs(diff - rod);
                nextDp[newDiff] = Math.max(nextDp[newDiff], shorter + Math.min(diff, rod));
            }
            dp = nextDp;
        }

        return dp[0];
    }
}
```

```cpp
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        int total = accumulate(rods.begin(), rods.end(), 0);
        vector<int> dp(total + 1, -1);
        dp[0] = 0;

        for (int rod : rods) {
            vector<int> nextDp = dp;
            for (int diff = 0; diff <= total; diff++) {
                if (dp[diff] < 0) {
                    continue;
                }
                int shorter = dp[diff];
                nextDp[diff + rod] = max(nextDp[diff + rod], shorter);
                int newDiff = abs(diff - rod);
                nextDp[newDiff] = max(nextDp[newDiff], shorter + min(diff, rod));
            }
            dp = nextDp;
        }

        return dp[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods) {
        const total = rods.reduce((a, b) => a + b, 0);
        let dp = new Array(total + 1).fill(-1);
        dp[0] = 0;

        for (const rod of rods) {
            const nextDp = dp.slice();
            for (let diff = 0; diff <= total; diff++) {
                if (dp[diff] < 0) {
                    continue;
                }
                const shorter = dp[diff];
                nextDp[diff + rod] = Math.max(nextDp[diff + rod], shorter);
                const newDiff = Math.abs(diff - rod);
                nextDp[newDiff] = Math.max(nextDp[newDiff], shorter + Math.min(diff, rod));
            }
            dp = nextDp;
        }

        return dp[0];
    }
}
```

```csharp
public class Solution {
    public int TallestBillboard(int[] rods) {
        int total = 0;
        foreach (int rod in rods) {
            total += rod;
        }
        int[] dp = new int[total + 1];
        Array.Fill(dp, -1);
        dp[0] = 0;

        foreach (int rod in rods) {
            int[] nextDp = (int[])dp.Clone();
            for (int diff = 0; diff <= total; diff++) {
                if (dp[diff] < 0) {
                    continue;
                }
                int shorter = dp[diff];
                nextDp[diff + rod] = Math.Max(nextDp[diff + rod], shorter);
                int newDiff = Math.Abs(diff - rod);
                nextDp[newDiff] = Math.Max(nextDp[newDiff], shorter + Math.Min(diff, rod));
            }
            dp = nextDp;
        }

        return dp[0];
    }
}
```

```go
func tallestBillboard(rods []int) int {
    total := 0
    for _, rod := range rods {
        total += rod
    }
    dp := make([]int, total+1)
    for i := range dp {
        dp[i] = -1
    }
    dp[0] = 0

    for _, rod := range rods {
        nextDp := append([]int(nil), dp...)
        for diff := 0; diff <= total; diff++ {
            if dp[diff] < 0 {
                continue
            }
            shorter := dp[diff]
            if shorter > nextDp[diff+rod] {
                nextDp[diff+rod] = shorter
            }
            newDiff, gain := diff-rod, rod
            if newDiff < 0 {
                newDiff, gain = -newDiff, diff
            }
            if shorter+gain > nextDp[newDiff] {
                nextDp[newDiff] = shorter + gain
            }
        }
        dp = nextDp
    }

    return dp[0]
}
```

```kotlin
class Solution {
    fun tallestBillboard(rods: IntArray): Int {
        val total = rods.sum()
        var dp = IntArray(total + 1) { -1 }
        dp[0] = 0

        for (rod in rods) {
            val nextDp = dp.copyOf()
            for (diff in 0..total) {
                if (dp[diff] < 0) {
                    continue
                }
                val shorter = dp[diff]
                nextDp[diff + rod] = maxOf(nextDp[diff + rod], shorter)
                val newDiff = Math.abs(diff - rod)
                nextDp[newDiff] = maxOf(nextDp[newDiff], shorter + minOf(diff, rod))
            }
            dp = nextDp
        }

        return dp[0]
    }
}
```

```swift
class Solution {
    func tallestBillboard(_ rods: [Int]) -> Int {
        let total = rods.reduce(0, +)
        var dp = [Int](repeating: -1, count: total + 1)
        dp[0] = 0

        for rod in rods {
            var nextDp = dp
            for diff in 0...total where dp[diff] >= 0 {
                let shorter = dp[diff]
                nextDp[diff + rod] = max(nextDp[diff + rod], shorter)
                let newDiff = abs(diff - rod)
                nextDp[newDiff] = max(nextDp[newDiff], shorter + min(diff, rod))
            }
            dp = nextDp
        }

        return dp[0]
    }
}
```

```rust
impl Solution {
    pub fn tallest_billboard(rods: Vec<i32>) -> i32 {
        let total: usize = rods.iter().map(|&rod| rod as usize).sum();
        let mut dp = vec![-1i32; total + 1];
        dp[0] = 0;

        for &rod in &rods {
            let rod = rod as usize;
            let mut next_dp = dp.clone();
            for diff in 0..=total {
                if dp[diff] < 0 {
                    continue;
                }
                let shorter = dp[diff];
                next_dp[diff + rod] = next_dp[diff + rod].max(shorter);
                let new_diff = diff.abs_diff(rod);
                let gain = diff.min(rod) as i32;
                next_dp[new_diff] = next_dp[new_diff].max(shorter + gain);
            }
            dp = next_dp;
        }

        dp[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rods
     * @return {number}
     */
    tallestBillboard(rods: number[]): number {
        const total = rods.reduce((a, b) => a + b, 0);
        let dp: number[] = new Array(total + 1).fill(-1);
        dp[0] = 0;

        for (const rod of rods) {
            const nextDp = dp.slice();
            for (let diff = 0; diff <= total; diff++) {
                if (dp[diff] < 0) {
                    continue;
                }
                const shorter = dp[diff];
                nextDp[diff + rod] = Math.max(nextDp[diff + rod], shorter);
                const newDiff = Math.abs(diff - rod);
                nextDp[newDiff] = Math.max(nextDp[newDiff], shorter + Math.min(diff, rod));
            }
            dp = nextDp;
        }

        return dp[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot S)$
- Space complexity: $O(S)$

> Where $n$ is the length of `rods` and $S$ is the sum of all rod lengths.

---

## Common Pitfalls

### Reusing a Rod Within the Same Round

When processing a rod, the updates must read from the old table and write into a new one. If you update `dp` in place, the same rod can be welded twice (for example added to the taller support and then again from the entry it just created). Always copy into `nextDp` first.

### Mishandling the Swap When a Rod Overtakes the Taller Support

When you add `rod` to the shorter support and `rod > diff`, the supports swap roles and the new difference is `rod - diff`. The shorter support's height grows by `diff`, not by `rod`. Using `min(diff, rod)` as the gain covers both cases; adding `rod` unconditionally overcounts.

### Returning the Wrong Value for Unreachable Differences

A table entry of `0` is a valid height (for `diff = 0` before any rod is used), so it cannot also mean "unreachable". Use a separate marker such as `-1` and skip those entries, otherwise impossible states propagate bogus heights. Also remember that if no valid split exists the answer is `dp[0] = 0`, which is the required output.
