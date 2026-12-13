## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (Suffix Sums)** - Computing strided suffix sums in reverse order where `dp[i]` depends on `dp[i + step]`
- **Square Root Decomposition** - Splitting queries into small-step and large-step regimes at threshold $\sqrt{n}$ to balance preprocessing and query time
- **Modular Arithmetic** - Reducing intermediate sums modulo $10^9 + 7$ to prevent integer overflow

---

## 1. Square Root Decomposition (Online Memoized DP)

### Intuition

Directly simulating every query `[start, step]` takes $O(n / \text{step})$ time. When `step` is large (specifically, `step > sqrt(n)`), a single query visits fewer than $\sqrt{n}$ elements, so direct summation is already fast. The bottleneck only occurs when `step` is small (`step <= sqrt(n)`), because a query could visit up to $n$ elements.

However, there are at most $\lfloor\sqrt{n}\rfloor$ possible small step sizes! For any fixed small `step`, every query `[start, step]` is simply a strided suffix sum starting at `start`:

`suffix[pos] = (nums[pos] + suffix[pos + step]) % MOD`

By caching the `suffix` array for each small `step` the first time it is queried, we compute each small step's DP table at most once in $O(n)$ time and answer every subsequent query with that `step` in $O(1)$ time.

### Algorithm

1. Let `MOD = 10^9 + 7` and `limit = floor(sqrt(n))`.
2. Allocate a cache `dp` of size `limit + 1` (initially empty/null entries) to store lazily computed suffix arrays for small steps `1..limit`.
3. For each query `[start, step]`:
   - If `step <= limit`:
     - If `dp[step]` has not been computed yet, allocate an array `suffix` of length `n` and fill it backward from `pos = n - 1` down to `0`:
       `suffix[pos] = (nums[pos] + (suffix[pos + step] if pos + step < n else 0)) % MOD`.
     - Store `dp[step] = suffix` and record `dp[step][start]` as the answer.
   - Else (`step > limit`):
     - Sum `nums[pos]` for `pos = start, start + step, ... < n` modulo `MOD` and record the sum.
4. Return the list of answers.

::tabs-start

```python
class Solution:
    def solve(self, nums: List[int], queries: List[List[int]]) -> List[int]:
        MOD = 10**9 + 7
        n = len(nums)
        limit = int(n**0.5)
        dp = [None] * (limit + 1)
        ans = [0] * len(queries)

        for idx, (start, step) in enumerate(queries):
            if step <= limit:
                if dp[step] is None:
                    suffix = [0] * n
                    for pos in range(n - 1, -1, -1):
                        nxt = suffix[pos + step] if pos + step < n else 0
                        suffix[pos] = (nums[pos] + nxt) % MOD
                    dp[step] = suffix
                ans[idx] = dp[step][start]
            else:
                ans[idx] = sum(nums[start::step]) % MOD

        return ans
```

```java
class Solution {
    public int[] solve(int[] nums, int[][] queries) {
        final int MOD = 1_000_000_007;
        int n = nums.length;
        int limit = (int) Math.sqrt(n);
        int[][] dp = new int[limit + 1][];
        int[] ans = new int[queries.length];

        for (int i = 0; i < queries.length; i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                if (dp[step] == null) {
                    int[] suffix = new int[n];
                    for (int pos = n - 1; pos >= 0; pos--) {
                        long total = nums[pos];
                        if (pos + step < n) {
                            total += suffix[pos + step];
                        }
                        suffix[pos] = (int) (total % MOD);
                    }
                    dp[step] = suffix;
                }
                ans[i] = dp[step][start];
            } else {
                long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = (int) total;
            }
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> solve(vector<int>& nums, vector<vector<int>>& queries) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        int limit = static_cast<int>(sqrt(n));
        vector<vector<int>> dp(limit + 1);
        vector<int> ans(queries.size());

        for (int i = 0; i < (int)queries.size(); i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                if (dp[step].empty()) {
                    dp[step].resize(n);
                    for (int pos = n - 1; pos >= 0; pos--) {
                        long long total = nums[pos];
                        if (pos + step < n) {
                            total += dp[step][pos + step];
                        }
                        dp[step][pos] = total % MOD;
                    }
                }
                ans[i] = dp[step][start];
            } else {
                long long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    solve(nums, queries) {
        const MOD = 1000000007;
        const n = nums.length;
        const limit = Math.floor(Math.sqrt(n));
        const dp = new Array(limit + 1).fill(null);
        const ans = new Array(queries.length);

        for (let i = 0; i < queries.length; i++) {
            const start = queries[i][0];
            const step = queries[i][1];
            if (step <= limit) {
                if (dp[step] === null) {
                    const suffix = new Int32Array(n);
                    for (let pos = n - 1; pos >= 0; pos--) {
                        let total = nums[pos];
                        if (pos + step < n) {
                            total += suffix[pos + step];
                        }
                        suffix[pos] = total % MOD;
                    }
                    dp[step] = suffix;
                }
                ans[i] = dp[step][start];
            } else {
                let total = 0;
                for (let pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] Solve(int[] nums, int[][] queries) {
        const int MOD = 1_000_000_007;
        int n = nums.Length;
        int limit = (int)Math.Sqrt(n);
        int[][] dp = new int[limit + 1][];
        int[] ans = new int[queries.Length];

        for (int i = 0; i < queries.Length; i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                if (dp[step] == null) {
                    int[] suffix = new int[n];
                    for (int pos = n - 1; pos >= 0; pos--) {
                        long total = nums[pos];
                        if (pos + step < n) {
                            total += suffix[pos + step];
                        }
                        suffix[pos] = (int)(total % MOD);
                    }
                    dp[step] = suffix;
                }
                ans[i] = dp[step][start];
            } else {
                long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = (int)total;
            }
        }

        return ans;
    }
}
```

```go
func solve(nums []int, queries [][]int) []int {
    const MOD = 1_000_000_007
    n := len(nums)
    limit := 1
    for (limit+1)*(limit+1) <= n {
        limit++
    }

    dp := make([][]int, limit+1)
    ans := make([]int, len(queries))

    for i, q := range queries {
        start, step := q[0], q[1]
        if step <= limit {
            if dp[step] == nil {
                suffix := make([]int, n)
                for pos := n - 1; pos >= 0; pos-- {
                    total := nums[pos]
                    if pos+step < n {
                        total += suffix[pos+step]
                    }
                    suffix[pos] = total % MOD
                }
                dp[step] = suffix
            }
            ans[i] = dp[step][start]
        } else {
            total := 0
            for pos := start; pos < n; pos += step {
                total = (total + nums[pos]) % MOD
            }
            ans[i] = total
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun solve(nums: IntArray, queries: Array<IntArray>): IntArray {
        val mod = 1_000_000_007L
        val n = nums.size
        var limit = 1
        while ((limit + 1) * (limit + 1) <= n) {
            limit++
        }

        val dp = arrayOfNulls<IntArray>(limit + 1)
        val ans = IntArray(queries.size)

        for (i in queries.indices) {
            val start = queries[i][0]
            val step = queries[i][1]
            if (step <= limit) {
                if (dp[step] == null) {
                    val suffix = IntArray(n)
                    for (pos in n - 1 downTo 0) {
                        var total = nums[pos].toLong()
                        if (pos + step < n) {
                            total += suffix[pos + step]
                        }
                        suffix[pos] = (total % mod).toInt()
                    }
                    dp[step] = suffix
                }
                ans[i] = dp[step]!![start]
            } else {
                var total = 0L
                var pos = start
                while (pos < n) {
                    total = (total + nums[pos]) % mod
                    pos += step
                }
                ans[i] = total.toInt()
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func solve(_ nums: [Int], _ queries: [[Int]]) -> [Int] {
        let mod = 1_000_000_007
        let n = nums.count
        var limit = 1
        while (limit + 1) * (limit + 1) <= n {
            limit += 1
        }

        var dp: [[Int]?] = Array(repeating: nil, count: limit + 1)
        var ans = Array(repeating: 0, count: queries.count)

        for i in 0..<queries.count {
            let start = queries[i][0]
            let step = queries[i][1]
            if step <= limit {
                if dp[step] == nil {
                    var suffix = Array(repeating: 0, count: n)
                    for pos in stride(from: n - 1, through: 0, by: -1) {
                        var total = nums[pos]
                        if pos + step < n {
                            total += suffix[pos + step]
                        }
                        suffix[pos] = total % mod
                    }
                    dp[step] = suffix
                }
                ans[i] = dp[step]![start]
            } else {
                var total = 0
                for pos in stride(from: start, to: n, by: step) {
                    total = (total + nums[pos]) % mod
                }
                ans[i] = total
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn solve(nums: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut limit = 1usize;
        while (limit + 1) * (limit + 1) <= n {
            limit += 1;
        }

        let mut dp: Vec<Option<Vec<i32>>> = vec![None; limit + 1];
        let mut ans = vec![0i32; queries.len()];

        for (i, q) in queries.iter().enumerate() {
            let start = q[0] as usize;
            let step = q[1] as usize;
            if step <= limit {
                if dp[step].is_none() {
                    let mut suffix = vec![0i32; n];
                    for pos in (0..n).rev() {
                        let mut total = nums[pos] as i64;
                        if pos + step < n {
                            total += suffix[pos + step] as i64;
                        }
                        suffix[pos] = (total % MOD) as i32;
                    }
                    dp[step] = Some(suffix);
                }
                ans[i] = dp[step].as_ref().unwrap()[start];
            } else {
                let mut total = 0i64;
                for pos in (start..n).step_by(step) {
                    total = (total + nums[pos] as i64) % MOD;
                }
                ans[i] = total as i32;
            }
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    solve(nums: number[], queries: number[][]): number[] {
        const MOD = 1000000007;
        const n = nums.length;
        const limit = Math.floor(Math.sqrt(n));
        const dp: (Int32Array | null)[] = new Array(limit + 1).fill(null);
        const ans: number[] = new Array(queries.length);

        for (let i = 0; i < queries.length; i++) {
            const start = queries[i][0];
            const step = queries[i][1];
            if (step <= limit) {
                if (dp[step] === null) {
                    const suffix = new Int32Array(n);
                    for (let pos = n - 1; pos >= 0; pos--) {
                        let total = nums[pos];
                        if (pos + step < n) {
                            total += suffix[pos + step];
                        }
                        suffix[pos] = total % MOD;
                    }
                    dp[step] = suffix;
                }
                ans[i] = dp[step]![start];
            } else {
                let total = 0;
                for (let pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + q)\sqrt{n})$
- Space complexity: $O(n\sqrt{n} + q)$

> Where $n$ is the length of `nums` and $q$ is the number of queries. At most $\sqrt{n}$ distinct small steps are computed in $O(n)$ time and $O(n)$ space each, while each large-step query takes $O(\sqrt{n})$ time.

---

## 2. Square Root Decomposition (Offline Grouping)

### Intuition

Because all queries are given up front, we do not need to keep all $\sqrt{n}$ suffix arrays in memory simultaneously. Instead, we can process queries **offline**:

- Answer every large-step query (`step > sqrt(n)`) immediately by direct traversal.
- Bucket the indices of all small-step queries (`step <= sqrt(n)`) by their `step` value.
- Then iterate over each small `step` from `1` to `limit` that has at least one query, overwrite a **single reusable** `suffix` array of length `n`, and answer every query in that bucket in $O(1)$ time.

This preserves the exact same $O((n + q)\sqrt{n})$ time complexity while slashing the DP memory footprint from $O(n\sqrt{n})$ down to $O(n)$.

### Algorithm

1. Let `MOD = 10^9 + 7` and `limit = floor(sqrt(n))`.
2. Create an answer array `ans` of length `queries.length` and `limit + 1` empty buckets `buckets[1..limit]`.
3. Loop through each query `i` with `(start, step)`:
   - If `step <= limit`, append `i` to `buckets[step]`.
   - Otherwise, directly sum `nums[start], nums[start + step], ...` modulo `MOD` and store the result in `ans[i]`.
4. Allocate a single `suffix` array of length `n`.
5. For each `step` from `1` to `limit`:
   - If `buckets[step]` is empty, skip it.
   - Fill `suffix[pos] = (nums[pos] + (suffix[pos + step] if pos + step < n else 0)) % MOD` for `pos = n - 1` down to `0`.
   - For each query index `i` in `buckets[step]`, set `ans[i] = suffix[queries[i][0]]`.
6. Return `ans`.

::tabs-start

```python
class Solution:
    def solve(self, nums: List[int], queries: List[List[int]]) -> List[int]:
        MOD = 10**9 + 7
        n = len(nums)
        limit = int(n**0.5)
        buckets = [[] for _ in range(limit + 1)]
        ans = [0] * len(queries)

        for idx, (start, step) in enumerate(queries):
            if step <= limit:
                buckets[step].append(idx)
            else:
                ans[idx] = sum(nums[start::step]) % MOD

        suffix = [0] * n
        for step in range(1, limit + 1):
            if not buckets[step]:
                continue
            for pos in range(n - 1, -1, -1):
                nxt = suffix[pos + step] if pos + step < n else 0
                suffix[pos] = (nums[pos] + nxt) % MOD
            for idx in buckets[step]:
                ans[idx] = suffix[queries[idx][0]]

        return ans
```

```java
class Solution {
    public int[] solve(int[] nums, int[][] queries) {
        final int MOD = 1_000_000_007;
        int n = nums.length;
        int limit = (int) Math.sqrt(n);
        List<Integer>[] buckets = new ArrayList[limit + 1];
        int[] ans = new int[queries.length];

        for (int i = 0; i < queries.length; i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                if (buckets[step] == null) {
                    buckets[step] = new ArrayList<>();
                }
                buckets[step].add(i);
            } else {
                long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = (int) total;
            }
        }

        int[] suffix = new int[n];
        for (int step = 1; step <= limit; step++) {
            if (buckets[step] == null) {
                continue;
            }
            for (int pos = n - 1; pos >= 0; pos--) {
                long total = nums[pos];
                if (pos + step < n) {
                    total += suffix[pos + step];
                }
                suffix[pos] = (int) (total % MOD);
            }
            for (int idx : buckets[step]) {
                ans[idx] = suffix[queries[idx][0]];
            }
        }

        return ans;
    }
}
```

```cpp
class Solution {
public:
    vector<int> solve(vector<int>& nums, vector<vector<int>>& queries) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        int limit = static_cast<int>(sqrt(n));
        vector<vector<int>> buckets(limit + 1);
        vector<int> ans(queries.size());

        for (int i = 0; i < (int)queries.size(); i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                buckets[step].push_back(i);
            } else {
                long long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        vector<int> suffix(n);
        for (int step = 1; step <= limit; step++) {
            if (buckets[step].empty()) {
                continue;
            }
            for (int pos = n - 1; pos >= 0; pos--) {
                long long total = nums[pos];
                if (pos + step < n) {
                    total += suffix[pos + step];
                }
                suffix[pos] = total % MOD;
            }
            for (int idx : buckets[step]) {
                ans[idx] = suffix[queries[idx][0]];
            }
        }

        return ans;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    solve(nums, queries) {
        const MOD = 1000000007;
        const n = nums.length;
        const limit = Math.floor(Math.sqrt(n));
        const buckets = Array.from({ length: limit + 1 }, () => []);
        const ans = new Array(queries.length);

        for (let i = 0; i < queries.length; i++) {
            const start = queries[i][0];
            const step = queries[i][1];
            if (step <= limit) {
                buckets[step].push(i);
            } else {
                let total = 0;
                for (let pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        const suffix = new Int32Array(n);
        for (let step = 1; step <= limit; step++) {
            if (buckets[step].length === 0) continue;
            for (let pos = n - 1; pos >= 0; pos--) {
                let total = nums[pos];
                if (pos + step < n) {
                    total += suffix[pos + step];
                }
                suffix[pos] = total % MOD;
            }
            for (const idx of buckets[step]) {
                ans[idx] = suffix[queries[idx][0]];
            }
        }

        return ans;
    }
}
```

```csharp
public class Solution {
    public int[] Solve(int[] nums, int[][] queries) {
        const int MOD = 1_000_000_007;
        int n = nums.Length;
        int limit = (int)Math.Sqrt(n);
        List<int>[] buckets = new List<int>[limit + 1];
        int[] ans = new int[queries.Length];

        for (int i = 0; i < queries.Length; i++) {
            int start = queries[i][0];
            int step = queries[i][1];
            if (step <= limit) {
                if (buckets[step] == null) {
                    buckets[step] = new List<int>();
                }
                buckets[step].Add(i);
            } else {
                long total = 0;
                for (int pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = (int)total;
            }
        }

        int[] suffix = new int[n];
        for (int step = 1; step <= limit; step++) {
            if (buckets[step] == null) {
                continue;
            }
            for (int pos = n - 1; pos >= 0; pos--) {
                long total = nums[pos];
                if (pos + step < n) {
                    total += suffix[pos + step];
                }
                suffix[pos] = (int)(total % MOD);
            }
            foreach (int idx in buckets[step]) {
                ans[idx] = suffix[queries[idx][0]];
            }
        }

        return ans;
    }
}
```

```go
func solve(nums []int, queries [][]int) []int {
    const MOD = 1_000_000_007
    n := len(nums)
    limit := 1
    for (limit+1)*(limit+1) <= n {
        limit++
    }

    buckets := make([][]int, limit+1)
    ans := make([]int, len(queries))

    for i, q := range queries {
        start, step := q[0], q[1]
        if step <= limit {
            buckets[step] = append(buckets[step], i)
        } else {
            total := 0
            for pos := start; pos < n; pos += step {
                total = (total + nums[pos]) % MOD
            }
            ans[i] = total
        }
    }

    suffix := make([]int, n)
    for step := 1; step <= limit; step++ {
        if len(buckets[step]) == 0 {
            continue
        }
        for pos := n - 1; pos >= 0; pos-- {
            total := nums[pos]
            if pos+step < n {
                total += suffix[pos+step]
            }
            suffix[pos] = total % MOD
        }
        for _, idx := range buckets[step] {
            ans[idx] = suffix[queries[idx][0]]
        }
    }

    return ans
}
```

```kotlin
class Solution {
    fun solve(nums: IntArray, queries: Array<IntArray>): IntArray {
        val mod = 1_000_000_007L
        val n = nums.size
        var limit = 1
        while ((limit + 1) * (limit + 1) <= n) {
            limit++
        }

        val buckets = Array<MutableList<Int>?>(limit + 1) { null }
        val ans = IntArray(queries.size)

        for (i in queries.indices) {
            val start = queries[i][0]
            val step = queries[i][1]
            if (step <= limit) {
                val list = buckets[step] ?: mutableListOf<Int>().also { buckets[step] = it }
                list.add(i)
            } else {
                var total = 0L
                var pos = start
                while (pos < n) {
                    total = (total + nums[pos]) % mod
                    pos += step
                }
                ans[i] = total.toInt()
            }
        }

        val suffix = IntArray(n)
        for (step in 1..limit) {
            val list = buckets[step] ?: continue
            for (pos in n - 1 downTo 0) {
                var total = nums[pos].toLong()
                if (pos + step < n) {
                    total += suffix[pos + step]
                }
                suffix[pos] = (total % mod).toInt()
            }
            for (idx in list) {
                ans[idx] = suffix[queries[idx][0]]
            }
        }

        return ans
    }
}
```

```swift
class Solution {
    func solve(_ nums: [Int], _ queries: [[Int]]) -> [Int] {
        let mod = 1_000_000_007
        let n = nums.count
        var limit = 1
        while (limit + 1) * (limit + 1) <= n {
            limit += 1
        }

        var buckets = Array(repeating: [Int](), count: limit + 1)
        var ans = Array(repeating: 0, count: queries.count)

        for i in 0..<queries.count {
            let start = queries[i][0]
            let step = queries[i][1]
            if step <= limit {
                buckets[step].append(i)
            } else {
                var total = 0
                for pos in stride(from: start, to: n, by: step) {
                    total = (total + nums[pos]) % mod
                }
                ans[i] = total
            }
        }

        var suffix = Array(repeating: 0, count: n)
        for step in 1...limit {
            if buckets[step].isEmpty { continue }
            for pos in stride(from: n - 1, through: 0, by: -1) {
                var total = nums[pos]
                if pos + step < n {
                    total += suffix[pos + step]
                }
                suffix[pos] = total % mod
            }
            for idx in buckets[step] {
                ans[idx] = suffix[queries[idx][0]]
            }
        }

        return ans
    }
}
```

```rust
impl Solution {
    pub fn solve(nums: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut limit = 1usize;
        while (limit + 1) * (limit + 1) <= n {
            limit += 1;
        }

        let mut buckets: Vec<Vec<usize>> = vec![Vec::new(); limit + 1];
        let mut ans = vec![0i32; queries.len()];

        for (i, q) in queries.iter().enumerate() {
            let start = q[0] as usize;
            let step = q[1] as usize;
            if step <= limit {
                buckets[step].push(i);
            } else {
                let mut total = 0i64;
                for pos in (start..n).step_by(step) {
                    total = (total + nums[pos] as i64) % MOD;
                }
                ans[i] = total as i32;
            }
        }

        let mut suffix = vec![0i32; n];
        for step in 1..=limit {
            if buckets[step].is_empty() {
                continue;
            }
            for pos in (0..n).rev() {
                let mut total = nums[pos] as i64;
                if pos + step < n {
                    total += suffix[pos + step] as i64;
                }
                suffix[pos] = (total % MOD) as i32;
            }
            for &idx in &buckets[step] {
                ans[idx] = suffix[queries[idx][0] as usize];
            }
        }

        ans
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    solve(nums: number[], queries: number[][]): number[] {
        const MOD = 1000000007;
        const n = nums.length;
        const limit = Math.floor(Math.sqrt(n));
        const buckets: number[][] = Array.from({ length: limit + 1 }, () => []);
        const ans: number[] = new Array(queries.length);

        for (let i = 0; i < queries.length; i++) {
            const start = queries[i][0];
            const step = queries[i][1];
            if (step <= limit) {
                buckets[step].push(i);
            } else {
                let total = 0;
                for (let pos = start; pos < n; pos += step) {
                    total = (total + nums[pos]) % MOD;
                }
                ans[i] = total;
            }
        }

        const suffix = new Int32Array(n);
        for (let step = 1; step <= limit; step++) {
            if (buckets[step].length === 0) continue;
            for (let pos = n - 1; pos >= 0; pos--) {
                let total = nums[pos];
                if (pos + step < n) {
                    total += suffix[pos + step];
                }
                suffix[pos] = total % MOD;
            }
            for (const idx of buckets[step]) {
                ans[idx] = suffix[queries[idx][0]];
            }
        }

        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + q)\sqrt{n})$
- Space complexity: $O(n + q)$

> Where $n$ is the length of `nums` and $q$ is the number of queries. By grouping small-step queries offline, a single length-$n$ suffix array is reused for every small step instead of caching $\sqrt{n}$ arrays simultaneously.

---

## Common Pitfalls

### Integer Overflow When Checking `step * step <= n`

Because `step` can be as large as `50000`, computing `step * step` in a 32-bit signed integer yields `2,500,000,000`, which overflows to a negative number (`-1,794,967,296 <= n`). This tricks the algorithm into building an $O(n)$ suffix array for huge step values and causes TLE. Compare `step <= floor(sqrt(n))` or cast `step` to a 64-bit integer first.

### Eagerly Precomputing All Steps Up to `sqrt(n)`

Building suffix arrays for every `step` from `1` to `floor(sqrt(n))` unconditionally wastes time and memory on test cases that only query a handful of step sizes. Only build a suffix array for small `step` values that actually appear in `queries`.

### Forgetting Modulo Reduction on Single-Element or Intermediate Sums

Individual values in `nums` can be up to $10^9$, so summing just three elements exceeds a 32-bit signed integer. Always accumulate in a 64-bit integer (or reduce modulo $10^9 + 7$ at every addition) so neither the suffix DP nor direct summation overflows.
