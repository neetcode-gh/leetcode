## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (Subset Sum / Balance State)** - Representing the difference between two running sums as a single DP state
- **Modular Arithmetic** - Keeping intermediate counts bounded modulo $10^9 + 7$
- **Space Optimization** - Rolling a 2D DP table down to two 1D states when transitions depend only on the previous index

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Instead of tracking the sum from `nums1` and the sum from `nums2` separately, we only need their difference `diff = sum1 - sum2`. Picking `nums1[i]` adds `+nums1[i]` to `diff`, while picking `nums2[i]` adds `-nums2[i]` to `diff`. A contiguous selection is balanced if and only if `diff == 0`.

Once we fix the starting index `l` and make the first choice at `l` (either `nums1[l]` or `nums2[l]`), the remaining task depends only on the current index `i` and the running difference `diff`. Define `dfs(i, diff)` as the number of ways to finish a balanced range at or after index `i - 1`:
- We can stop at `i - 1`, which contributes `1` if `diff == 0` and `0` otherwise.
- If `i < n`, we can extend the range by picking `nums1[i]` (`dfs(i + 1, diff + nums1[i])`) or `nums2[i]` (`dfs(i + 1, diff - nums2[i])`).

Caching `(i, diff)` in an array of hash maps avoids recomputing overlapping subproblems and only stores differences that are actually reachable.

### Algorithm

1. Initialize an array `memo` of `n` hash maps, where `memo[i]` maps a reachable `diff` to its cached count.
2. Define `dfs(i, diff)`:
    - If `i == n`, return `1` if `diff == 0` else `0`.
    - If `diff` is in `memo[i]`, return `memo[i][diff]`.
    - Set `res = 1` if `diff == 0` else `0`.
    - Add `dfs(i + 1, diff + nums1[i])` and `dfs(i + 1, diff - nums2[i])` to `res`, taking modulo $10^9 + 7$.
    - Cache and return `res`.
3. Sum `(dfs(l + 1, nums1[l]) + dfs(l + 1, -nums2[l]))` modulo $10^9 + 7$ across every starting index `l` from `0` to `n - 1`.

::tabs-start

```python
class Solution:
    def countSubranges(self, nums1: List[int], nums2: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums1)
        memo = [{} for _ in range(n)]

        def dfs(i: int, diff: int) -> int:
            if i == n:
                return 1 if diff == 0 else 0
            if diff in memo[i]:
                return memo[i][diff]

            res = 1 if diff == 0 else 0
            res = (res + dfs(i + 1, diff + nums1[i])) % MOD
            res = (res + dfs(i + 1, diff - nums2[i])) % MOD
            memo[i][diff] = res
            return res

        ans = 0
        for l in range(n):
            ans = (ans + dfs(l + 1, nums1[l])) % MOD
            ans = (ans + dfs(l + 1, -nums2[l])) % MOD
        return ans
```

```java
class Solution {
    private static final int MOD = 1_000_000_007;

    public int countSubranges(int[] nums1, int[] nums2) {
        int n = nums1.length;
        @SuppressWarnings("unchecked")
        Map<Integer, Integer>[] memo = new HashMap[n];
        for (int i = 0; i < n; i++) {
            memo[i] = new HashMap<>();
        }

        int ans = 0;
        for (int l = 0; l < n; l++) {
            ans = (ans + dfs(l + 1, nums1[l], nums1, nums2, memo)) % MOD;
            ans = (ans + dfs(l + 1, -nums2[l], nums1, nums2, memo)) % MOD;
        }
        return ans;
    }

    private int dfs(int i, int diff, int[] nums1, int[] nums2, Map<Integer, Integer>[] memo) {
        if (i == nums1.length) {
            return diff == 0 ? 1 : 0;
        }
        Integer cached = memo[i].get(diff);
        if (cached != null) {
            return cached;
        }

        int res = diff == 0 ? 1 : 0;
        res = (res + dfs(i + 1, diff + nums1[i], nums1, nums2, memo)) % MOD;
        res = (res + dfs(i + 1, diff - nums2[i], nums1, nums2, memo)) % MOD;
        memo[i].put(diff, res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    int countSubranges(vector<int>& nums1, vector<int>& nums2) {
        const int MOD = 1000000007;
        int n = nums1.size();
        vector<unordered_map<int, int>> memo(n);

        function<int(int, int)> dfs = [&](int i, int diff) -> int {
            if (i == n) {
                return diff == 0 ? 1 : 0;
            }
            auto it = memo[i].find(diff);
            if (it != memo[i].end()) {
                return it->second;
            }

            int res = diff == 0 ? 1 : 0;
            res = (res + dfs(i + 1, diff + nums1[i])) % MOD;
            res = (res + dfs(i + 1, diff - nums2[i])) % MOD;
            return memo[i][diff] = res;
        };

        int ans = 0;
        for (int l = 0; l < n; l++) {
            ans = (ans + dfs(l + 1, nums1[l])) % MOD;
            ans = (ans + dfs(l + 1, -nums2[l])) % MOD;
        }
        return ans;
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
    countSubranges(nums1, nums2) {
        const MOD = 1000000007;
        const n = nums1.length;
        const memo = Array.from({ length: n }, () => new Map());

        const dfs = (i, diff) => {
            if (i === n) {
                return diff === 0 ? 1 : 0;
            }
            if (memo[i].has(diff)) {
                return memo[i].get(diff);
            }

            let res = diff === 0 ? 1 : 0;
            res = (res + dfs(i + 1, diff + nums1[i])) % MOD;
            res = (res + dfs(i + 1, diff - nums2[i])) % MOD;
            memo[i].set(diff, res);
            return res;
        };

        let ans = 0;
        for (let l = 0; l < n; l++) {
            ans = (ans + dfs(l + 1, nums1[l])) % MOD;
            ans = (ans + dfs(l + 1, -nums2[l])) % MOD;
        }
        return ans;
    }
}
```

```csharp
public class Solution {
    private const int MOD = 1000000007;

    public int CountSubranges(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        var memo = new Dictionary<int, int>[n];
        for (int i = 0; i < n; i++) {
            memo[i] = new Dictionary<int, int>();
        }

        int ans = 0;
        for (int l = 0; l < n; l++) {
            ans = (ans + Dfs(l + 1, nums1[l], nums1, nums2, memo)) % MOD;
            ans = (ans + Dfs(l + 1, -nums2[l], nums1, nums2, memo)) % MOD;
        }
        return ans;
    }

    private int Dfs(int i, int diff, int[] nums1, int[] nums2, Dictionary<int, int>[] memo) {
        if (i == nums1.Length) {
            return diff == 0 ? 1 : 0;
        }
        if (memo[i].TryGetValue(diff, out int cached)) {
            return cached;
        }

        int res = diff == 0 ? 1 : 0;
        res = (res + Dfs(i + 1, diff + nums1[i], nums1, nums2, memo)) % MOD;
        res = (res + Dfs(i + 1, diff - nums2[i], nums1, nums2, memo)) % MOD;
        memo[i][diff] = res;
        return res;
    }
}
```

```go
func countSubranges(nums1 []int, nums2 []int) int {
    const mod = 1000000007
    n := len(nums1)
    memo := make([]map[int]int, n)
    for i := 0; i < n; i++ {
        memo[i] = make(map[int]int)
    }

    var dfs func(i, diff int) int
    dfs = func(i, diff int) int {
        if i == n {
            if diff == 0 {
                return 1
            }
            return 0
        }
        if val, ok := memo[i][diff]; ok {
            return val
        }

        res := 0
        if diff == 0 {
            res = 1
        }
        res = (res + dfs(i+1, diff+nums1[i])) % mod
        res = (res + dfs(i+1, diff-nums2[i])) % mod
        memo[i][diff] = res
        return res
    }

    ans := 0
    for l := 0; l < n; l++ {
        ans = (ans + dfs(l+1, nums1[l])) % mod
        ans = (ans + dfs(l+1, -nums2[l])) % mod
    }
    return ans
}
```

```kotlin
class Solution {
    fun countSubranges(nums1: IntArray, nums2: IntArray): Int {
        val mod = 1_000_000_007
        val n = nums1.size
        val memo = Array(n) { HashMap<Int, Int>() }

        fun dfs(i: Int, diff: Int): Int {
            if (i == n) {
                return if (diff == 0) 1 else 0
            }
            memo[i][diff]?.let { return it }

            var res = if (diff == 0) 1 else 0
            res = (res + dfs(i + 1, diff + nums1[i])) % mod
            res = (res + dfs(i + 1, diff - nums2[i])) % mod
            memo[i][diff] = res
            return res
        }

        var ans = 0
        for (l in 0 until n) {
            ans = (ans + dfs(l + 1, nums1[l])) % mod
            ans = (ans + dfs(l + 1, -nums2[l])) % mod
        }
        return ans
    }
}
```

```swift
class Solution {
    func countSubranges(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let mod = 1_000_000_007
        let n = nums1.count
        var memo = Array(repeating: [Int: Int](), count: n)

        func dfs(_ i: Int, _ diff: Int) -> Int {
            if i == n {
                return diff == 0 ? 1 : 0
            }
            if let cached = memo[i][diff] {
                return cached
            }

            var res = diff == 0 ? 1 : 0
            res = (res + dfs(i + 1, diff + nums1[i])) % mod
            res = (res + dfs(i + 1, diff - nums2[i])) % mod
            memo[i][diff] = res
            return res
        }

        var ans = 0
        for l in 0..<n {
            ans = (ans + dfs(l + 1, nums1[l])) % mod
            ans = (ans + dfs(l + 1, -nums2[l])) % mod
        }
        return ans
    }
}
```

```rust
impl Solution {
    pub fn count_subranges(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        fn dfs(
            i: usize,
            diff: i32,
            nums1: &[i32],
            nums2: &[i32],
            memo: &mut [std::collections::HashMap<i32, i32>],
        ) -> i32 {
            if i == nums1.len() {
                return if diff == 0 { 1 } else { 0 };
            }
            if let Some(&val) = memo[i].get(&diff) {
                return val;
            }

            let mut res = if diff == 0 { 1 } else { 0 };
            res = (res + dfs(i + 1, diff + nums1[i], nums1, nums2, memo)) % MOD;
            res = (res + dfs(i + 1, diff - nums2[i], nums1, nums2, memo)) % MOD;
            memo[i].insert(diff, res);
            res
        }

        let n = nums1.len();
        let mut memo = vec![std::collections::HashMap::new(); n];
        let mut ans = 0;
        for l in 0..n {
            ans = (ans + dfs(l + 1, nums1[l], &nums1, &nums2, &mut memo)) % MOD;
            ans = (ans + dfs(l + 1, -nums2[l], &nums1, &nums2, &mut memo)) % MOD;
        }
        ans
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
    countSubranges(nums1: number[], nums2: number[]): number {
        const MOD = 1000000007;
        const n = nums1.length;
        const memo: Map<number, number>[] = Array.from({ length: n }, () => new Map());

        const dfs = (i: number, diff: number): number => {
            if (i === n) {
                return diff === 0 ? 1 : 0;
            }
            if (memo[i].has(diff)) {
                return memo[i].get(diff)!;
            }

            let res = diff === 0 ? 1 : 0;
            res = (res + dfs(i + 1, diff + nums1[i])) % MOD;
            res = (res + dfs(i + 1, diff - nums2[i])) % MOD;
            memo[i].set(diff, res);
            return res;
        };

        let ans = 0;
        for (let l = 0; l < n; l++) {
            ans = (ans + dfs(l + 1, nums1[l])) % MOD;
            ans = (ans + dfs(l + 1, -nums2[l])) % MOD;
        }
        return ans;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot S)$
- Space complexity: $O(n \cdot S)$

> Where $n$ is the length of `nums1` and $S = \sum \text{nums1}[i] + \sum \text{nums2}[i]$ is the maximum span of reachable differences.

---

## 2. Dynamic Programming (Hash Map)

### Intuition

Instead of fixing the starting index and recursing forward, we can group all ranges by their **ending** index `i`. Let `dp[diff]` be the number of contiguous selections ending at index `i - 1` whose signed difference equals `diff`.

When advancing to index `i`, every selection ending at `i` either:
- Extends an existing selection from `i - 1` by picking `nums1[i]` (`diff + nums1[i]`) or `nums2[i]` (`diff - nums2[i]`), or
- Starts a brand-new single-element range `[i, i]` by picking `nums1[i]` (`+nums1[i]`) or `nums2[i]` (`-nums2[i]`).

After building `nextDp` for index `i`, `nextDp[0]` is the exact count of balanced selections ending at `i`. Since each step only needs the previous map, space drops from $O(n \cdot S)$ to $O(S)$.

### Algorithm

1. Initialize an empty hash map `dp` and `res = 0`.
2. For each index `i` from `0` to `n - 1`:
    - Create a new empty hash map `nextDp`.
    - For each `(diff, count)` in `dp`:
        - Add `count` modulo $10^9 + 7$ to `nextDp[diff + nums1[i]]`.
        - Add `count` modulo $10^9 + 7$ to `nextDp[diff - nums2[i]]`.
    - Start single-element ranges at `i`:
        - Add `1` modulo $10^9 + 7$ to `nextDp[nums1[i]]`.
        - Add `1` modulo $10^9 + 7$ to `nextDp[-nums2[i]]`.
    - Add `nextDp[0]` (if present) modulo $10^9 + 7$ to `res`.
    - Set `dp = nextDp`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def countSubranges(self, nums1: List[int], nums2: List[int]) -> int:
        MOD = 10**9 + 7
        dp = {}
        res = 0

        for a, b in zip(nums1, nums2):
            next_dp = {}
            for diff, count in dp.items():
                next_dp[diff + a] = (next_dp.get(diff + a, 0) + count) % MOD
                next_dp[diff - b] = (next_dp.get(diff - b, 0) + count) % MOD
            next_dp[a] = (next_dp.get(a, 0) + 1) % MOD
            next_dp[-b] = (next_dp.get(-b, 0) + 1) % MOD
            res = (res + next_dp.get(0, 0)) % MOD
            dp = next_dp

        return res
```

```java
class Solution {
    public int countSubranges(int[] nums1, int[] nums2) {
        final int MOD = 1_000_000_007;
        Map<Integer, Integer> dp = new HashMap<>();
        int res = 0;

        for (int i = 0; i < nums1.length; i++) {
            Map<Integer, Integer> nextDp = new HashMap<>();
            int a = nums1[i], b = nums2[i];
            for (Map.Entry<Integer, Integer> entry : dp.entrySet()) {
                int diff = entry.getKey();
                int count = entry.getValue();
                nextDp.put(diff + a, (nextDp.getOrDefault(diff + a, 0) + count) % MOD);
                nextDp.put(diff - b, (nextDp.getOrDefault(diff - b, 0) + count) % MOD);
            }
            nextDp.put(a, (nextDp.getOrDefault(a, 0) + 1) % MOD);
            nextDp.put(-b, (nextDp.getOrDefault(-b, 0) + 1) % MOD);
            res = (res + nextDp.getOrDefault(0, 0)) % MOD;
            dp = nextDp;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countSubranges(vector<int>& nums1, vector<int>& nums2) {
        const int MOD = 1000000007;
        unordered_map<int, int> dp;
        int res = 0;

        for (int i = 0; i < nums1.size(); i++) {
            unordered_map<int, int> nextDp;
            int a = nums1[i], b = nums2[i];
            for (const auto& [diff, count] : dp) {
                nextDp[diff + a] = (nextDp[diff + a] + count) % MOD;
                nextDp[diff - b] = (nextDp[diff - b] + count) % MOD;
            }
            nextDp[a] = (nextDp[a] + 1) % MOD;
            nextDp[-b] = (nextDp[-b] + 1) % MOD;
            if (auto it = nextDp.find(0); it != nextDp.end()) {
                res = (res + it->second) % MOD;
            }
            dp = move(nextDp);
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
    countSubranges(nums1, nums2) {
        const MOD = 1000000007;
        let dp = new Map();
        let res = 0;

        for (let i = 0; i < nums1.length; i++) {
            const nextDp = new Map();
            const a = nums1[i];
            const b = nums2[i];
            const add = (key, val) => {
                nextDp.set(key, ((nextDp.get(key) || 0) + val) % MOD);
            };
            for (const [diff, count] of dp) {
                add(diff + a, count);
                add(diff - b, count);
            }
            add(a, 1);
            add(-b, 1);
            res = (res + (nextDp.get(0) || 0)) % MOD;
            dp = nextDp;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountSubranges(int[] nums1, int[] nums2) {
        const int MOD = 1000000007;
        var dp = new Dictionary<int, int>();
        int res = 0;

        for (int i = 0; i < nums1.Length; i++) {
            var nextDp = new Dictionary<int, int>();
            int a = nums1[i], b = nums2[i];
            void Add(int key, int val) {
                nextDp.TryGetValue(key, out int cur);
                nextDp[key] = (cur + val) % MOD;
            }
            foreach (var pair in dp) {
                Add(pair.Key + a, pair.Value);
                Add(pair.Key - b, pair.Value);
            }
            Add(a, 1);
            Add(-b, 1);
            nextDp.TryGetValue(0, out int zeroCount);
            res = (res + zeroCount) % MOD;
            dp = nextDp;
        }

        return res;
    }
}
```

```go
func countSubranges(nums1 []int, nums2 []int) int {
    const mod = 1000000007
    dp := make(map[int]int)
    res := 0

    for i, a := range nums1 {
        b := nums2[i]
        nextDp := make(map[int]int)
        for diff, count := range dp {
            nextDp[diff+a] = (nextDp[diff+a] + count) % mod
            nextDp[diff-b] = (nextDp[diff-b] + count) % mod
        }
        nextDp[a] = (nextDp[a] + 1) % mod
        nextDp[-b] = (nextDp[-b] + 1) % mod
        res = (res + nextDp[0]) % mod
        dp = nextDp
    }

    return res
}
```

```kotlin
class Solution {
    fun countSubranges(nums1: IntArray, nums2: IntArray): Int {
        val mod = 1_000_000_007
        var dp = HashMap<Int, Int>()
        var res = 0

        for (i in nums1.indices) {
            val a = nums1[i]
            val b = nums2[i]
            val nextDp = HashMap<Int, Int>()
            for ((diff, count) in dp) {
                nextDp[diff + a] = ((nextDp[diff + a] ?: 0) + count) % mod
                nextDp[diff - b] = ((nextDp[diff - b] ?: 0) + count) % mod
            }
            nextDp[a] = ((nextDp[a] ?: 0) + 1) % mod
            nextDp[-b] = ((nextDp[-b] ?: 0) + 1) % mod
            res = (res + (nextDp[0] ?: 0)) % mod
            dp = nextDp
        }

        return res
    }
}
```

```swift
class Solution {
    func countSubranges(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let mod = 1_000_000_007
        var dp: [Int: Int] = [:]
        var res = 0

        for i in nums1.indices {
            let a = nums1[i]
            let b = nums2[i]
            var nextDp: [Int: Int] = [:]
            for (diff, count) in dp {
                nextDp[diff + a] = (nextDp[diff + a, default: 0] + count) % mod
                nextDp[diff - b] = (nextDp[diff - b, default: 0] + count) % mod
            }
            nextDp[a] = (nextDp[a, default: 0] + 1) % mod
            nextDp[-b] = (nextDp[-b, default: 0] + 1) % mod
            res = (res + nextDp[0, default: 0]) % mod
            dp = nextDp
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_subranges(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let mut dp: std::collections::HashMap<i32, i32> = std::collections::HashMap::new();
        let mut res = 0;

        for (a, b) in nums1.into_iter().zip(nums2) {
            let mut next_dp: std::collections::HashMap<i32, i32> =
                std::collections::HashMap::with_capacity(dp.len() * 2 + 2);
            for (diff, count) in dp {
                let e1 = next_dp.entry(diff + a).or_insert(0);
                *e1 = (*e1 + count) % MOD;
                let e2 = next_dp.entry(diff - b).or_insert(0);
                *e2 = (*e2 + count) % MOD;
            }
            let e1 = next_dp.entry(a).or_insert(0);
            *e1 = (*e1 + 1) % MOD;
            let e2 = next_dp.entry(-b).or_insert(0);
            *e2 = (*e2 + 1) % MOD;

            if let Some(&zero_count) = next_dp.get(&0) {
                res = (res + zero_count) % MOD;
            }
            dp = next_dp;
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
    countSubranges(nums1: number[], nums2: number[]): number {
        const MOD = 1000000007;
        let dp = new Map<number, number>();
        let res = 0;

        for (let i = 0; i < nums1.length; i++) {
            const nextDp = new Map<number, number>();
            const a = nums1[i];
            const b = nums2[i];
            const add = (key: number, val: number): void => {
                nextDp.set(key, ((nextDp.get(key) || 0) + val) % MOD);
            };
            for (const [diff, count] of dp) {
                add(diff + a, count);
                add(diff - b, count);
            }
            add(a, 1);
            add(-b, 1);
            res = (res + (nextDp.get(0) || 0)) % MOD;
            dp = nextDp;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot S)$
- Space complexity: $O(S)$

> Where $n$ is the length of `nums1` and $S = \sum \text{nums1}[i] + \sum \text{nums2}[i]$ is the maximum span of reachable differences.

---

## 3. Dynamic Programming (Space-Optimized Array)

### Intuition

Because `nums1[i], nums2[i] <= 100` and `n <= 100`, every reachable difference lies inside `[-sum2, +sum1]`, where `sum1 = sum(nums1)` and `sum2 = sum(nums2)`. By shifting all differences by `offset = sum2`, we can store counts in two flat arrays `dp` and `nextDp` of length `sum1 + sum2 + 1`, avoiding hash-table allocations and lookups on every transition.

Even better, at step `i`, all nonzero entries in `dp` lie within the active prefix range `[offset - pref2, offset + pref1]`. Clearing `dp[d] = 0` as we read each active entry leaves `dp` completely zeroed and ready to swap with `nextDp` for the next index.

### Algorithm

1. Compute `sum1 = sum(nums1)` and `sum2 = sum(nums2)`, and set `offset = sum2`.
2. Allocate two zero-filled arrays `dp` and `nextDp` of size `sum1 + sum2 + 1`.
3. Initialize `pref1 = 0`, `pref2 = 0`, and `res = 0`.
4. For each index `i` from `0` to `n - 1`:
    - Let `a = nums1[i]` and `b = nums2[i]`.
    - For `d` from `offset - pref2` to `offset + pref1`:
        - If `dp[d] != 0`:
            - Add `dp[d]` modulo $10^9 + 7$ to `nextDp[d + a]` and `nextDp[d - b]`.
            - Reset `dp[d] = 0`.
    - Add `1` modulo $10^9 + 7$ to `nextDp[offset + a]` and `nextDp[offset - b]`.
    - Add `nextDp[offset]` modulo $10^9 + 7$ to `res`.
    - Update `pref1 += a`, `pref2 += b`, and swap `dp` with `nextDp`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def countSubranges(self, nums1: List[int], nums2: List[int]) -> int:
        MOD = 10**9 + 7
        sum1 = sum(nums1)
        sum2 = sum(nums2)
        offset = sum2
        size = sum1 + sum2 + 1

        dp = [0] * size
        next_dp = [0] * size
        pref1 = 0
        pref2 = 0
        res = 0

        for a, b in zip(nums1, nums2):
            for d in range(offset - pref2, offset + pref1 + 1):
                count = dp[d]
                if count:
                    next_dp[d + a] = (next_dp[d + a] + count) % MOD
                    next_dp[d - b] = (next_dp[d - b] + count) % MOD
                    dp[d] = 0
            next_dp[offset + a] = (next_dp[offset + a] + 1) % MOD
            next_dp[offset - b] = (next_dp[offset - b] + 1) % MOD
            res = (res + next_dp[offset]) % MOD
            pref1 += a
            pref2 += b
            dp, next_dp = next_dp, dp

        return res
```

```java
class Solution {
    public int countSubranges(int[] nums1, int[] nums2) {
        final int MOD = 1_000_000_007;
        int sum1 = 0, sum2 = 0;
        for (int x : nums1) sum1 += x;
        for (int x : nums2) sum2 += x;

        int offset = sum2;
        int size = sum1 + sum2 + 1;
        int[] dp = new int[size];
        int[] nextDp = new int[size];
        int pref1 = 0, pref2 = 0, res = 0;

        for (int i = 0; i < nums1.length; i++) {
            int a = nums1[i], b = nums2[i];
            int lo = offset - pref2, hi = offset + pref1;
            for (int d = lo; d <= hi; d++) {
                int count = dp[d];
                if (count != 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % MOD;
                    nextDp[d - b] = (nextDp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % MOD;
            nextDp[offset - b] = (nextDp[offset - b] + 1) % MOD;
            res = (res + nextDp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            int[] tmp = dp;
            dp = nextDp;
            nextDp = tmp;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int countSubranges(vector<int>& nums1, vector<int>& nums2) {
        const int MOD = 1000000007;
        int sum1 = 0, sum2 = 0;
        for (int x : nums1) sum1 += x;
        for (int x : nums2) sum2 += x;

        int offset = sum2;
        int size = sum1 + sum2 + 1;
        vector<int> dp(size, 0), nextDp(size, 0);
        int pref1 = 0, pref2 = 0, res = 0;

        for (int i = 0; i < nums1.size(); i++) {
            int a = nums1[i], b = nums2[i];
            int lo = offset - pref2, hi = offset + pref1;
            for (int d = lo; d <= hi; d++) {
                int count = dp[d];
                if (count != 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % MOD;
                    nextDp[d - b] = (nextDp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % MOD;
            nextDp[offset - b] = (nextDp[offset - b] + 1) % MOD;
            res = (res + nextDp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            swap(dp, nextDp);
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
    countSubranges(nums1, nums2) {
        const MOD = 1000000007;
        let sum1 = 0;
        let sum2 = 0;
        for (let i = 0; i < nums1.length; i++) {
            sum1 += nums1[i];
            sum2 += nums2[i];
        }

        const offset = sum2;
        const size = sum1 + sum2 + 1;
        let dp = new Int32Array(size);
        let nextDp = new Int32Array(size);
        let pref1 = 0;
        let pref2 = 0;
        let res = 0;

        for (let i = 0; i < nums1.length; i++) {
            const a = nums1[i];
            const b = nums2[i];
            const lo = offset - pref2;
            const hi = offset + pref1;
            for (let d = lo; d <= hi; d++) {
                const count = dp[d];
                if (count !== 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % MOD;
                    nextDp[d - b] = (nextDp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % MOD;
            nextDp[offset - b] = (nextDp[offset - b] + 1) % MOD;
            res = (res + nextDp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            const tmp = dp;
            dp = nextDp;
            nextDp = tmp;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CountSubranges(int[] nums1, int[] nums2) {
        const int MOD = 1000000007;
        int sum1 = 0, sum2 = 0;
        for (int i = 0; i < nums1.Length; i++) {
            sum1 += nums1[i];
            sum2 += nums2[i];
        }

        int offset = sum2;
        int size = sum1 + sum2 + 1;
        int[] dp = new int[size];
        int[] nextDp = new int[size];
        int pref1 = 0, pref2 = 0, res = 0;

        for (int i = 0; i < nums1.Length; i++) {
            int a = nums1[i], b = nums2[i];
            int lo = offset - pref2, hi = offset + pref1;
            for (int d = lo; d <= hi; d++) {
                int count = dp[d];
                if (count != 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % MOD;
                    nextDp[d - b] = (nextDp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % MOD;
            nextDp[offset - b] = (nextDp[offset - b] + 1) % MOD;
            res = (res + nextDp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            int[] tmp = dp;
            dp = nextDp;
            nextDp = tmp;
        }

        return res;
    }
}
```

```go
func countSubranges(nums1 []int, nums2 []int) int {
    const mod = 1000000007
    sum1, sum2 := 0, 0
    for i := range nums1 {
        sum1 += nums1[i]
        sum2 += nums2[i]
    }

    offset := sum2
    size := sum1 + sum2 + 1
    dp := make([]int, size)
    nextDp := make([]int, size)
    pref1, pref2, res := 0, 0, 0

    for i := range nums1 {
        a, b := nums1[i], nums2[i]
        lo, hi := offset-pref2, offset+pref1
        for d := lo; d <= hi; d++ {
            count := dp[d]
            if count != 0 {
                nextDp[d+a] = (nextDp[d+a] + count) % mod
                nextDp[d-b] = (nextDp[d-b] + count) % mod
                dp[d] = 0
            }
        }
        nextDp[offset+a] = (nextDp[offset+a] + 1) % mod
        nextDp[offset-b] = (nextDp[offset-b] + 1) % mod
        res = (res + nextDp[offset]) % mod
        pref1 += a
        pref2 += b
        dp, nextDp = nextDp, dp
    }

    return res
}
```

```kotlin
class Solution {
    fun countSubranges(nums1: IntArray, nums2: IntArray): Int {
        val mod = 1_000_000_007
        var sum1 = 0
        var sum2 = 0
        for (i in nums1.indices) {
            sum1 += nums1[i]
            sum2 += nums2[i]
        }

        val offset = sum2
        val size = sum1 + sum2 + 1
        var dp = IntArray(size)
        var nextDp = IntArray(size)
        var pref1 = 0
        var pref2 = 0
        var res = 0

        for (i in nums1.indices) {
            val a = nums1[i]
            val b = nums2[i]
            val lo = offset - pref2
            val hi = offset + pref1
            for (d in lo..hi) {
                val count = dp[d]
                if (count != 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % mod
                    nextDp[d - b] = (nextDp[d - b] + count) % mod
                    dp[d] = 0
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % mod
            nextDp[offset - b] = (nextDp[offset - b] + 1) % mod
            res = (res + nextDp[offset]) % mod
            pref1 += a
            pref2 += b
            val tmp = dp
            dp = nextDp
            nextDp = tmp
        }

        return res
    }
}
```

```swift
class Solution {
    func countSubranges(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let mod = 1_000_000_007
        var sum1 = 0
        var sum2 = 0
        for i in nums1.indices {
            sum1 += nums1[i]
            sum2 += nums2[i]
        }

        let offset = sum2
        let size = sum1 + sum2 + 1
        var dp = Array(repeating: 0, count: size)
        var nextDp = Array(repeating: 0, count: size)
        var pref1 = 0
        var pref2 = 0
        var res = 0

        for i in nums1.indices {
            let a = nums1[i]
            let b = nums2[i]
            let lo = offset - pref2
            let hi = offset + pref1
            for d in lo...hi {
                let count = dp[d]
                if count != 0 {
                    nextDp[d + a] = (nextDp[d + a] + count) % mod
                    nextDp[d - b] = (nextDp[d - b] + count) % mod
                    dp[d] = 0
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % mod
            nextDp[offset - b] = (nextDp[offset - b] + 1) % mod
            res = (res + nextDp[offset]) % mod
            pref1 += a
            pref2 += b
            swap(&dp, &nextDp)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_subranges(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let sum1: usize = nums1.iter().map(|&x| x as usize).sum();
        let sum2: usize = nums2.iter().map(|&x| x as usize).sum();
        let offset = sum2;
        let size = sum1 + sum2 + 1;

        let mut dp = vec![0i32; size];
        let mut next_dp = vec![0i32; size];
        let mut pref1 = 0usize;
        let mut pref2 = 0usize;
        let mut res = 0i32;

        for (&a, &b) in nums1.iter().zip(nums2.iter()) {
            let a = a as usize;
            let b = b as usize;
            let lo = offset - pref2;
            let hi = offset + pref1;
            for d in lo..=hi {
                let count = dp[d];
                if count != 0 {
                    next_dp[d + a] = (next_dp[d + a] + count) % MOD;
                    next_dp[d - b] = (next_dp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            next_dp[offset + a] = (next_dp[offset + a] + 1) % MOD;
            next_dp[offset - b] = (next_dp[offset - b] + 1) % MOD;
            res = (res + next_dp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            std::mem::swap(&mut dp, &mut next_dp);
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
    countSubranges(nums1: number[], nums2: number[]): number {
        const MOD = 1000000007;
        let sum1 = 0;
        let sum2 = 0;
        for (let i = 0; i < nums1.length; i++) {
            sum1 += nums1[i];
            sum2 += nums2[i];
        }

        const offset = sum2;
        const size = sum1 + sum2 + 1;
        let dp = new Int32Array(size);
        let nextDp = new Int32Array(size);
        let pref1 = 0;
        let pref2 = 0;
        let res = 0;

        for (let i = 0; i < nums1.length; i++) {
            const a = nums1[i];
            const b = nums2[i];
            const lo = offset - pref2;
            const hi = offset + pref1;
            for (let d = lo; d <= hi; d++) {
                const count = dp[d];
                if (count !== 0) {
                    nextDp[d + a] = (nextDp[d + a] + count) % MOD;
                    nextDp[d - b] = (nextDp[d - b] + count) % MOD;
                    dp[d] = 0;
                }
            }
            nextDp[offset + a] = (nextDp[offset + a] + 1) % MOD;
            nextDp[offset - b] = (nextDp[offset - b] + 1) % MOD;
            res = (res + nextDp[offset]) % MOD;
            pref1 += a;
            pref2 += b;
            const tmp = dp;
            dp = nextDp;
            nextDp = tmp;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot S)$
- Space complexity: $O(S)$

> Where $n$ is the length of `nums1` and $S = \sum \text{nums1}[i] + \sum \text{nums2}[i]$ is the maximum span of reachable differences.

---

## Common Pitfalls

### Overwriting Instead of Adding When `nums1[i] == 0` and `nums2[i] == 0`

When `nums1[i] == 0` and `nums2[i] == 0`, picking `nums1[i]` and picking `nums2[i]` both produce a difference of `0`, yet they count as two distinct selections. Always accumulate (`+= 1`) for both `nums1[i]` and `-nums2[i]` instead of assigning `= 1`, and never collapse them into a single branch.

### Counting the Empty Selection

A valid range must be nonempty. If you initialize `dp[0] = 1` before index `0` and read `dp[0]` as a valid answer, or add `1` for an empty range before choosing any element, you will overcount. Only add `1` for starting a new range at index `i` via `nums1[i]` and `-nums2[i]`.

### Forgetting Negative Differences When Indexing an Array

Because `sum1 - sum2` can be negative (down to `-sum(nums2)`), directly indexing an array by `diff` will cause out-of-bounds errors or wrap around in Python. Shift every difference by `offset = sum(nums2)` so all array indices remain in `[0, sum(nums1) + sum(nums2)]`.
