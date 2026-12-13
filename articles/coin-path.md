## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D)** - Computing optimal costs for each index using subproblem results
- **Path Reconstruction** - Tracking successor pointers (`next` array) to recover the actual optimal path
- **Monotonic Deque (Sliding Window Minimum)** - Maintaining the minimum value in a sliding window in $O(1)$ amortized time

---

## 1. Dynamic Programming (Top-Down)

### Intuition

To guarantee both **minimum cost** and the **lexicographically smallest** path, we should define our DP state as the minimum cost to reach the end `n - 1` starting from index `i`, rather than the cost from `0` to `i`.

Why does going backward work cleanly for lexicographical order? Suppose from index `i` two valid next jumps `j1 < j2` achieve the exact same minimum total cost to reach `n - 1`. Any path starting with `[..., i, j1, ...]` is guaranteed to be lexicographically smaller than any path starting with `[..., i, j2, ...]` because they first differ right after `i`, where `j1 < j2`. Therefore, scanning candidate jumps `j` in increasing order from `i + 1` to `min(n - 1, i + maxJump)` and updating only on strict improvement (`<`) automatically chooses the lexicographically smallest path.

### Algorithm

1. If `coins[n - 1] == -1`, index `n` is unreachable, so return an empty list immediately.
2. Create a `memo` array initialized to `-1` (uncomputed) and a `nxt` array initialized to `-1` to record the best next index from each position. Let `INF = 10^9`.
3. Define `dfs(i)` to return the minimum cost from index `i` to `n - 1`:
   - If `i == n - 1`, return `coins[n - 1]`.
   - If `memo[i] != -1`, return `memo[i]`.
   - Initialize `best = INF`.
   - For each `j` from `i + 1` to `min(n - 1, i + maxJump)`:
     - If `coins[j] == -1`, skip it.
     - Compute `sub = dfs(j)`. If `sub < INF` and `coins[i] + sub < best`, update `best = coins[i] + sub` and `nxt[i] = j`.
   - Store `memo[i] = best` and return `best`.
4. If `dfs(0) == INF`, return an empty list. Otherwise, follow `nxt` starting from `0` and collect `idx + 1` (1-indexed) until reaching `-1`.

::tabs-start

```python
class Solution:
    def cheapestJump(self, coins: List[int], maxJump: int) -> List[int]:
        n = len(coins)
        if coins[n - 1] == -1:
            return []

        INF = 10**9
        memo = [-1] * n
        nxt = [-1] * n

        def dfs(i: int) -> int:
            if i == n - 1:
                return coins[n - 1]
            if memo[i] != -1:
                return memo[i]

            best = INF
            for j in range(i + 1, min(n, i + maxJump + 1)):
                if coins[j] == -1:
                    continue
                sub = dfs(j)
                if sub < INF and coins[i] + sub < best:
                    best = coins[i] + sub
                    nxt[i] = j

            memo[i] = best
            return best

        if dfs(0) == INF:
            return []

        res = []
        cur = 0
        while cur != -1:
            res.append(cur + 1)
            cur = nxt[cur]
        return res
```

```java
class Solution {
    private static final int INF = 1_000_000_000;

    public List<Integer> cheapestJump(int[] coins, int maxJump) {
        int n = coins.length;
        if (coins[n - 1] == -1) {
            return new ArrayList<>();
        }

        int[] memo = new int[n];
        int[] nxt = new int[n];
        Arrays.fill(memo, -1);
        Arrays.fill(nxt, -1);

        if (dfs(0, coins, maxJump, memo, nxt) == INF) {
            return new ArrayList<>();
        }

        List<Integer> res = new ArrayList<>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.add(cur + 1);
        }
        return res;
    }

    private int dfs(int i, int[] coins, int maxJump, int[] memo, int[] nxt) {
        int n = coins.length;
        if (i == n - 1) {
            return coins[n - 1];
        }
        if (memo[i] != -1) {
            return memo[i];
        }

        int best = INF;
        int limit = Math.min(n - 1, i + maxJump);
        for (int j = i + 1; j <= limit; j++) {
            if (coins[j] == -1) {
                continue;
            }
            int sub = dfs(j, coins, maxJump, memo, nxt);
            if (sub < INF && coins[i] + sub < best) {
                best = coins[i] + sub;
                nxt[i] = j;
            }
        }

        return memo[i] = best;
    }
}
```

```cpp
class Solution {
public:
    vector<int> cheapestJump(vector<int>& coins, int maxJump) {
        int n = coins.size();
        if (coins[n - 1] == -1) {
            return {};
        }

        const int INF = 1e9;
        vector<int> memo(n, -1);
        vector<int> nxt(n, -1);

        auto dfs = [&](auto& self, int i) -> int {
            if (i == n - 1) {
                return coins[n - 1];
            }
            if (memo[i] != -1) {
                return memo[i];
            }

            int best = INF;
            int limit = min(n - 1, i + maxJump);
            for (int j = i + 1; j <= limit; j++) {
                if (coins[j] == -1) {
                    continue;
                }
                int sub = self(self, j);
                if (sub < INF && coins[i] + sub < best) {
                    best = coins[i] + sub;
                    nxt[i] = j;
                }
            }

            return memo[i] = best;
        };

        if (dfs(dfs, 0) == INF) {
            return {};
        }

        vector<int> res;
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.push_back(cur + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins, maxJump) {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const memo = new Array(n).fill(-1);
        const nxt = new Array(n).fill(-1);

        const dfs = (i) => {
            if (i === n - 1) return coins[n - 1];
            if (memo[i] !== -1) return memo[i];

            let best = INF;
            const limit = Math.min(n - 1, i + maxJump);
            for (let j = i + 1; j <= limit; j++) {
                if (coins[j] === -1) continue;
                const sub = dfs(j);
                if (sub < INF && coins[i] + sub < best) {
                    best = coins[i] + sub;
                    nxt[i] = j;
                }
            }

            memo[i] = best;
            return best;
        };

        if (dfs(0) === INF) return [];

        const res = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    private const int INF = 1_000_000_000;

    public List<int> CheapestJump(int[] coins, int maxJump) {
        int n = coins.Length;
        if (coins[n - 1] == -1) {
            return new List<int>();
        }

        int[] memo = new int[n];
        int[] nxt = new int[n];
        for (int i = 0; i < n; i++) {
            memo[i] = -1;
            nxt[i] = -1;
        }

        if (Dfs(0, coins, maxJump, memo, nxt) == INF) {
            return new List<int>();
        }

        List<int> res = new List<int>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.Add(cur + 1);
        }
        return res;
    }

    private int Dfs(int i, int[] coins, int maxJump, int[] memo, int[] nxt) {
        int n = coins.Length;
        if (i == n - 1) {
            return coins[n - 1];
        }
        if (memo[i] != -1) {
            return memo[i];
        }

        int best = INF;
        int limit = Math.Min(n - 1, i + maxJump);
        for (int j = i + 1; j <= limit; j++) {
            if (coins[j] == -1) {
                continue;
            }
            int sub = Dfs(j, coins, maxJump, memo, nxt);
            if (sub < INF && coins[i] + sub < best) {
                best = coins[i] + sub;
                nxt[i] = j;
            }
        }

        memo[i] = best;
        return best;
    }
}
```

```go
func cheapestJump(coins []int, maxJump int) []int {
    n := len(coins)
    if coins[n-1] == -1 {
        return []int{}
    }

    const INF = 1_000_000_000
    memo := make([]int, n)
    nxt := make([]int, n)
    for i := range memo {
        memo[i] = -1
        nxt[i] = -1
    }

    var dfs func(i int) int
    dfs = func(i int) int {
        if i == n-1 {
            return coins[n-1]
        }
        if memo[i] != -1 {
            return memo[i]
        }

        best := INF
        limit := i + maxJump
        if limit >= n {
            limit = n - 1
        }
        for j := i + 1; j <= limit; j++ {
            if coins[j] == -1 {
                continue
            }
            sub := dfs(j)
            if sub < INF && coins[i]+sub < best {
                best = coins[i] + sub
                nxt[i] = j
            }
        }

        memo[i] = best
        return best
    }

    if dfs(0) == INF {
        return []int{}
    }

    res := []int{}
    for cur := 0; cur != -1; cur = nxt[cur] {
        res = append(res, cur+1)
    }
    return res
}
```

```kotlin
class Solution {
    fun cheapestJump(coins: IntArray, maxJump: Int): List<Int> {
        val n = coins.size
        if (coins[n - 1] == -1) return emptyList()

        val inf = 1_000_000_000
        val memo = IntArray(n) { -1 }
        val nxt = IntArray(n) { -1 }

        fun dfs(i: Int): Int {
            if (i == n - 1) return coins[n - 1]
            if (memo[i] != -1) return memo[i]

            var best = inf
            val limit = minOf(n - 1, i + maxJump)
            for (j in i + 1..limit) {
                if (coins[j] == -1) continue
                val sub = dfs(j)
                if (sub < inf && coins[i] + sub < best) {
                    best = coins[i] + sub
                    nxt[i] = j
                }
            }

            memo[i] = best
            return best
        }

        if (dfs(0) == inf) return emptyList()

        val res = mutableListOf<Int>()
        var cur = 0
        while (cur != -1) {
            res.add(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```swift
class Solution {
    func cheapestJump(_ coins: [Int], _ maxJump: Int) -> [Int] {
        let n = coins.count
        if coins[n - 1] == -1 { return [] }

        let inf = 1_000_000_000
        var memo = Array(repeating: -1, count: n)
        var nxt = Array(repeating: -1, count: n)

        func dfs(_ i: Int) -> Int {
            if i == n - 1 { return coins[n - 1] }
            if memo[i] != -1 { return memo[i] }

            var best = inf
            let limit = min(n - 1, i + maxJump)
            if i + 1 <= limit {
                for j in (i + 1)...limit {
                    if coins[j] == -1 { continue }
                    let sub = dfs(j)
                    if sub < inf && coins[i] + sub < best {
                        best = coins[i] + sub
                        nxt[i] = j
                    }
                }
            }

            memo[i] = best
            return best
        }

        if dfs(0) == inf { return [] }

        var res: [Int] = []
        var cur = 0
        while cur != -1 {
            res.append(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn cheapest_jump(coins: Vec<i32>, max_jump: i32) -> Vec<i32> {
        let n = coins.len();
        if coins[n - 1] == -1 {
            return vec![];
        }

        const INF: i32 = 1_000_000_000;
        let max_jump = max_jump as usize;
        let mut memo = vec![-1; n];
        let mut nxt = vec![-1i32; n];

        fn dfs(
            i: usize,
            coins: &[i32],
            max_jump: usize,
            memo: &mut [i32],
            nxt: &mut [i32],
        ) -> i32 {
            let n = coins.len();
            if i == n - 1 {
                return coins[n - 1];
            }
            if memo[i] != -1 {
                return memo[i];
            }

            let mut best = INF;
            let limit = (n - 1).min(i + max_jump);
            for j in (i + 1)..=limit {
                if coins[j] == -1 {
                    continue;
                }
                let sub = dfs(j, coins, max_jump, memo, nxt);
                if sub < INF && coins[i] + sub < best {
                    best = coins[i] + sub;
                    nxt[i] = j as i32;
                }
            }

            memo[i] = best;
            best
        }

        if dfs(0, &coins, max_jump, &mut memo, &mut nxt) == INF {
            return vec![];
        }

        let mut res = Vec::new();
        let mut cur = 0i32;
        while cur != -1 {
            res.push(cur + 1);
            cur = nxt[cur as usize];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins: number[], maxJump: number): number[] {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const memo: number[] = new Array(n).fill(-1);
        const nxt: number[] = new Array(n).fill(-1);

        const dfs = (i: number): number => {
            if (i === n - 1) return coins[n - 1];
            if (memo[i] !== -1) return memo[i];

            let best = INF;
            const limit = Math.min(n - 1, i + maxJump);
            for (let j = i + 1; j <= limit; j++) {
                if (coins[j] === -1) continue;
                const sub = dfs(j);
                if (sub < INF && coins[i] + sub < best) {
                    best = coins[i] + sub;
                    nxt[i] = j;
                }
            }

            memo[i] = best;
            return best;
        };

        if (dfs(0) === INF) return [];

        const res: number[] = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n)$

> Where $n$ is the length of `coins` and $m$ is `maxJump`. Each of the $n$ states is computed once and inspects at most $m$ reachable next indices.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Instead of recursion, we can fill `dp[i]` iteratively from right to left (`i = n - 2` down to `0`). At each reachable index `i`, every future state `dp[j]` for `j > i` is already finalized, so we scan `j` from `i + 1` to `min(n - 1, i + maxJump)` and pick the smallest `j` with the lowest total cost `coins[i] + dp[j]`.

### Algorithm

1. If `coins[n - 1] == -1`, return an empty list.
2. Initialize `dp` of length `n` with `INF`, setting `dp[n - 1] = coins[n - 1]`, and initialize `nxt` of length `n` with `-1`.
3. Iterate `i` from `n - 2` down to `0`:
   - If `coins[i] == -1`, skip `i`.
   - For `j` from `i + 1` to `min(n - 1, i + maxJump)`:
     - If `dp[j] < INF` and `coins[i] + dp[j] < dp[i]`, set `dp[i] = coins[i] + dp[j]` and `nxt[i] = j`.
4. If `dp[0] == INF`, return an empty list. Otherwise, reconstruct the 1-indexed path by following `nxt` from `0`.

::tabs-start

```python
class Solution:
    def cheapestJump(self, coins: List[int], maxJump: int) -> List[int]:
        n = len(coins)
        if coins[n - 1] == -1:
            return []

        INF = 10**9
        dp = [INF] * n
        nxt = [-1] * n
        dp[n - 1] = coins[n - 1]

        for i in range(n - 2, -1, -1):
            if coins[i] == -1:
                continue
            for j in range(i + 1, min(n, i + maxJump + 1)):
                if dp[j] < INF and coins[i] + dp[j] < dp[i]:
                    dp[i] = coins[i] + dp[j]
                    nxt[i] = j

        if dp[0] == INF:
            return []

        res = []
        cur = 0
        while cur != -1:
            res.append(cur + 1)
            cur = nxt[cur]
        return res
```

```java
class Solution {
    public List<Integer> cheapestJump(int[] coins, int maxJump) {
        int n = coins.length;
        if (coins[n - 1] == -1) {
            return new ArrayList<>();
        }

        int inf = 1_000_000_000;
        int[] dp = new int[n];
        int[] nxt = new int[n];
        Arrays.fill(dp, inf);
        Arrays.fill(nxt, -1);
        dp[n - 1] = coins[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            if (coins[i] == -1) {
                continue;
            }
            int limit = Math.min(n - 1, i + maxJump);
            for (int j = i + 1; j <= limit; j++) {
                if (dp[j] < inf && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j;
                }
            }
        }

        if (dp[0] == inf) {
            return new ArrayList<>();
        }

        List<Integer> res = new ArrayList<>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.add(cur + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> cheapestJump(vector<int>& coins, int maxJump) {
        int n = coins.size();
        if (coins[n - 1] == -1) {
            return {};
        }

        const int INF = 1e9;
        vector<int> dp(n, INF);
        vector<int> nxt(n, -1);
        dp[n - 1] = coins[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            if (coins[i] == -1) {
                continue;
            }
            int limit = min(n - 1, i + maxJump);
            for (int j = i + 1; j <= limit; j++) {
                if (dp[j] < INF && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j;
                }
            }
        }

        if (dp[0] == INF) {
            return {};
        }

        vector<int> res;
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.push_back(cur + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins, maxJump) {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const dp = new Array(n).fill(INF);
        const nxt = new Array(n).fill(-1);
        dp[n - 1] = coins[n - 1];

        for (let i = n - 2; i >= 0; i--) {
            if (coins[i] === -1) continue;
            const limit = Math.min(n - 1, i + maxJump);
            for (let j = i + 1; j <= limit; j++) {
                if (dp[j] < INF && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j;
                }
            }
        }

        if (dp[0] === INF) return [];

        const res = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public List<int> CheapestJump(int[] coins, int maxJump) {
        int n = coins.Length;
        if (coins[n - 1] == -1) {
            return new List<int>();
        }

        int inf = 1_000_000_000;
        int[] dp = new int[n];
        int[] nxt = new int[n];
        for (int i = 0; i < n; i++) {
            dp[i] = inf;
            nxt[i] = -1;
        }
        dp[n - 1] = coins[n - 1];

        for (int i = n - 2; i >= 0; i--) {
            if (coins[i] == -1) {
                continue;
            }
            int limit = Math.Min(n - 1, i + maxJump);
            for (int j = i + 1; j <= limit; j++) {
                if (dp[j] < inf && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j;
                }
            }
        }

        if (dp[0] == inf) {
            return new List<int>();
        }

        List<int> res = new List<int>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.Add(cur + 1);
        }
        return res;
    }
}
```

```go
func cheapestJump(coins []int, maxJump int) []int {
    n := len(coins)
    if coins[n-1] == -1 {
        return []int{}
    }

    const INF = 1_000_000_000
    dp := make([]int, n)
    nxt := make([]int, n)
    for i := range dp {
        dp[i] = INF
        nxt[i] = -1
    }
    dp[n-1] = coins[n-1]

    for i := n - 2; i >= 0; i-- {
        if coins[i] == -1 {
            continue
        }
        limit := i + maxJump
        if limit >= n {
            limit = n - 1
        }
        for j := i + 1; j <= limit; j++ {
            if dp[j] < INF && coins[i]+dp[j] < dp[i] {
                dp[i] = coins[i] + dp[j]
                nxt[i] = j
            }
        }
    }

    if dp[0] == INF {
        return []int{}
    }

    res := []int{}
    for cur := 0; cur != -1; cur = nxt[cur] {
        res = append(res, cur+1)
    }
    return res
}
```

```kotlin
class Solution {
    fun cheapestJump(coins: IntArray, maxJump: Int): List<Int> {
        val n = coins.size
        if (coins[n - 1] == -1) return emptyList()

        val inf = 1_000_000_000
        val dp = IntArray(n) { inf }
        val nxt = IntArray(n) { -1 }
        dp[n - 1] = coins[n - 1]

        for (i in n - 2 downTo 0) {
            if (coins[i] == -1) continue
            val limit = minOf(n - 1, i + maxJump)
            for (j in i + 1..limit) {
                if (dp[j] < inf && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j]
                    nxt[i] = j
                }
            }
        }

        if (dp[0] == inf) return emptyList()

        val res = mutableListOf<Int>()
        var cur = 0
        while (cur != -1) {
            res.add(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```swift
class Solution {
    func cheapestJump(_ coins: [Int], _ maxJump: Int) -> [Int] {
        let n = coins.count
        if coins[n - 1] == -1 { return [] }

        let inf = 1_000_000_000
        var dp = Array(repeating: inf, count: n)
        var nxt = Array(repeating: -1, count: n)
        dp[n - 1] = coins[n - 1]

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                if coins[i] == -1 { continue }
                let limit = min(n - 1, i + maxJump)
                for j in (i + 1)...limit {
                    if dp[j] < inf && coins[i] + dp[j] < dp[i] {
                        dp[i] = coins[i] + dp[j]
                        nxt[i] = j
                    }
                }
            }
        }

        if dp[0] == inf { return [] }

        var res: [Int] = []
        var cur = 0
        while cur != -1 {
            res.append(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn cheapest_jump(coins: Vec<i32>, max_jump: i32) -> Vec<i32> {
        let n = coins.len();
        if coins[n - 1] == -1 {
            return vec![];
        }

        const INF: i32 = 1_000_000_000;
        let max_jump = max_jump as usize;
        let mut dp = vec![INF; n];
        let mut nxt = vec![-1i32; n];
        dp[n - 1] = coins[n - 1];

        for i in (0..n - 1).rev() {
            if coins[i] == -1 {
                continue;
            }
            let limit = (n - 1).min(i + max_jump);
            for j in (i + 1)..=limit {
                if dp[j] < INF && coins[i] + dp[j] < dp[i] {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j as i32;
                }
            }
        }

        if dp[0] == INF {
            return vec![];
        }

        let mut res = Vec::new();
        let mut cur = 0i32;
        while cur != -1 {
            res.push(cur + 1);
            cur = nxt[cur as usize];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins: number[], maxJump: number): number[] {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const dp: number[] = new Array(n).fill(INF);
        const nxt: number[] = new Array(n).fill(-1);
        dp[n - 1] = coins[n - 1];

        for (let i = n - 2; i >= 0; i--) {
            if (coins[i] === -1) continue;
            const limit = Math.min(n - 1, i + maxJump);
            for (let j = i + 1; j <= limit; j++) {
                if (dp[j] < INF && coins[i] + dp[j] < dp[i]) {
                    dp[i] = coins[i] + dp[j];
                    nxt[i] = j;
                }
            }
        }

        if (dp[0] === INF) return [];

        const res: number[] = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n)$

> Where $n$ is the length of `coins` and $m$ is `maxJump`.

---

## 3. Dynamic Programming + Monotonic Deque

### Intuition

At each index `i` moving from right to left, the bottom-up DP simply queries the minimum `dp[j]` over the sliding window `j in [i + 1, min(n - 1, i + maxJump)]`, breaking ties in favor of the smallest `j`.

We can compute this sliding window minimum in $O(1)$ amortized time using a monotonic deque of reachable indices:

- Indices in the deque decrease from front to back (because we scan `i` from right to left), while their `dp` values **strictly increase** from front to back.
- Before evaluating `i`, we discard expired indices at the front where `dq.front() > i + maxJump`.
- The front of the deque is then guaranteed to be the unique minimum-cost next jump — and if there were any tie in `dp` cost, the smaller index already evicted the larger index when it was inserted using `>=`.
- After computing `dp[i]`, we pop from the back while `dp[dq.back()] >= dp[i]` (since `i` is both cheaper-or-equal and smaller-indexed, so it dominates those entries for all earlier positions), then push `i` to the back.

### Algorithm

1. If `coins[n - 1] == -1`, return an empty list.
2. Initialize `dp` with `INF`, `dp[n - 1] = coins[n - 1]`, `nxt` with `-1`, and a deque `dq` containing `n - 1`.
3. For `i` from `n - 2` down to `0`:
   - While `dq` is not empty and `dq.front() > i + maxJump`, pop from the front of `dq`.
   - If `coins[i] == -1` or `dq` is empty, continue (`i` cannot reach the end).
   - Let `bestJ = dq.front()`. Set `dp[i] = coins[i] + dp[bestJ]` and `nxt[i] = bestJ`.
   - While `dq` is not empty and `dp[dq.back()] >= dp[i]`, pop from the back of `dq`.
   - Push `i` to the back of `dq`.
4. If `dp[0] == INF`, return an empty list. Otherwise, reconstruct the 1-indexed path from `0` using `nxt`.

::tabs-start

```python
class Solution:
    def cheapestJump(self, coins: List[int], maxJump: int) -> List[int]:
        n = len(coins)
        if coins[n - 1] == -1:
            return []

        INF = 10**9
        dp = [INF] * n
        nxt = [-1] * n
        dp[n - 1] = coins[n - 1]
        dq = deque([n - 1])

        for i in range(n - 2, -1, -1):
            while dq and dq[0] > i + maxJump:
                dq.popleft()
            if coins[i] == -1 or not dq:
                continue

            best_j = dq[0]
            dp[i] = coins[i] + dp[best_j]
            nxt[i] = best_j

            while dq and dp[dq[-1]] >= dp[i]:
                dq.pop()
            dq.append(i)

        if dp[0] == INF:
            return []

        res = []
        cur = 0
        while cur != -1:
            res.append(cur + 1)
            cur = nxt[cur]
        return res
```

```java
class Solution {
    public List<Integer> cheapestJump(int[] coins, int maxJump) {
        int n = coins.length;
        if (coins[n - 1] == -1) {
            return new ArrayList<>();
        }

        int inf = 1_000_000_000;
        int[] dp = new int[n];
        int[] nxt = new int[n];
        Arrays.fill(dp, inf);
        Arrays.fill(nxt, -1);
        dp[n - 1] = coins[n - 1];

        Deque<Integer> dq = new ArrayDeque<>();
        dq.offerLast(n - 1);

        for (int i = n - 2; i >= 0; i--) {
            while (!dq.isEmpty() && dq.peekFirst() > i + maxJump) {
                dq.pollFirst();
            }
            if (coins[i] == -1 || dq.isEmpty()) {
                continue;
            }

            int bestJ = dq.peekFirst();
            dp[i] = coins[i] + dp[bestJ];
            nxt[i] = bestJ;

            while (!dq.isEmpty() && dp[dq.peekLast()] >= dp[i]) {
                dq.pollLast();
            }
            dq.offerLast(i);
        }

        if (dp[0] == inf) {
            return new ArrayList<>();
        }

        List<Integer> res = new ArrayList<>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.add(cur + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> cheapestJump(vector<int>& coins, int maxJump) {
        int n = coins.size();
        if (coins[n - 1] == -1) {
            return {};
        }

        const int INF = 1e9;
        vector<int> dp(n, INF);
        vector<int> nxt(n, -1);
        dp[n - 1] = coins[n - 1];

        deque<int> dq;
        dq.push_back(n - 1);

        for (int i = n - 2; i >= 0; i--) {
            while (!dq.empty() && dq.front() > i + maxJump) {
                dq.pop_front();
            }
            if (coins[i] == -1 || dq.empty()) {
                continue;
            }

            int bestJ = dq.front();
            dp[i] = coins[i] + dp[bestJ];
            nxt[i] = bestJ;

            while (!dq.empty() && dp[dq.back()] >= dp[i]) {
                dq.pop_back();
            }
            dq.push_back(i);
        }

        if (dp[0] == INF) {
            return {};
        }

        vector<int> res;
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.push_back(cur + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins, maxJump) {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const dp = new Array(n).fill(INF);
        const nxt = new Array(n).fill(-1);
        dp[n - 1] = coins[n - 1];

        const dq = new Int32Array(n);
        let head = 0;
        let tail = 0;
        dq[tail++] = n - 1;

        for (let i = n - 2; i >= 0; i--) {
            while (head < tail && dq[head] > i + maxJump) {
                head++;
            }
            if (coins[i] === -1 || head === tail) continue;

            const bestJ = dq[head];
            dp[i] = coins[i] + dp[bestJ];
            nxt[i] = bestJ;

            while (head < tail && dp[dq[tail - 1]] >= dp[i]) {
                tail--;
            }
            dq[tail++] = i;
        }

        if (dp[0] === INF) return [];

        const res = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public List<int> CheapestJump(int[] coins, int maxJump) {
        int n = coins.Length;
        if (coins[n - 1] == -1) {
            return new List<int>();
        }

        int inf = 1_000_000_000;
        int[] dp = new int[n];
        int[] nxt = new int[n];
        for (int i = 0; i < n; i++) {
            dp[i] = inf;
            nxt[i] = -1;
        }
        dp[n - 1] = coins[n - 1];

        int[] dq = new int[n];
        int head = 0, tail = 0;
        dq[tail++] = n - 1;

        for (int i = n - 2; i >= 0; i--) {
            while (head < tail && dq[head] > i + maxJump) {
                head++;
            }
            if (coins[i] == -1 || head == tail) {
                continue;
            }

            int bestJ = dq[head];
            dp[i] = coins[i] + dp[bestJ];
            nxt[i] = bestJ;

            while (head < tail && dp[dq[tail - 1]] >= dp[i]) {
                tail--;
            }
            dq[tail++] = i;
        }

        if (dp[0] == inf) {
            return new List<int>();
        }

        List<int> res = new List<int>();
        for (int cur = 0; cur != -1; cur = nxt[cur]) {
            res.Add(cur + 1);
        }
        return res;
    }
}
```

```go
func cheapestJump(coins []int, maxJump int) []int {
    n := len(coins)
    if coins[n-1] == -1 {
        return []int{}
    }

    const INF = 1_000_000_000
    dp := make([]int, n)
    nxt := make([]int, n)
    for i := range dp {
        dp[i] = INF
        nxt[i] = -1
    }
    dp[n-1] = coins[n-1]

    dq := make([]int, n)
    head, tail := 0, 0
    dq[tail] = n - 1
    tail++

    for i := n - 2; i >= 0; i-- {
        for head < tail && dq[head] > i+maxJump {
            head++
        }
        if coins[i] == -1 || head == tail {
            continue
        }

        bestJ := dq[head]
        dp[i] = coins[i] + dp[bestJ]
        nxt[i] = bestJ

        for head < tail && dp[dq[tail-1]] >= dp[i] {
            tail--
        }
        dq[tail] = i
        tail++
    }

    if dp[0] == INF {
        return []int{}
    }

    res := []int{}
    for cur := 0; cur != -1; cur = nxt[cur] {
        res = append(res, cur+1)
    }
    return res
}
```

```kotlin
class Solution {
    fun cheapestJump(coins: IntArray, maxJump: Int): List<Int> {
        val n = coins.size
        if (coins[n - 1] == -1) return emptyList()

        val inf = 1_000_000_000
        val dp = IntArray(n) { inf }
        val nxt = IntArray(n) { -1 }
        dp[n - 1] = coins[n - 1]

        val dq = IntArray(n)
        var head = 0
        var tail = 0
        dq[tail++] = n - 1

        for (i in n - 2 downTo 0) {
            while (head < tail && dq[head] > i + maxJump) {
                head++
            }
            if (coins[i] == -1 || head == tail) continue

            val bestJ = dq[head]
            dp[i] = coins[i] + dp[bestJ]
            nxt[i] = bestJ

            while (head < tail && dp[dq[tail - 1]] >= dp[i]) {
                tail--
            }
            dq[tail++] = i
        }

        if (dp[0] == inf) return emptyList()

        val res = mutableListOf<Int>()
        var cur = 0
        while (cur != -1) {
            res.add(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```swift
class Solution {
    func cheapestJump(_ coins: [Int], _ maxJump: Int) -> [Int] {
        let n = coins.count
        if coins[n - 1] == -1 { return [] }

        let inf = 1_000_000_000
        var dp = Array(repeating: inf, count: n)
        var nxt = Array(repeating: -1, count: n)
        dp[n - 1] = coins[n - 1]

        var dq = Array(repeating: 0, count: n)
        var head = 0
        var tail = 0
        dq[tail] = n - 1
        tail += 1

        if n >= 2 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                while head < tail && dq[head] > i + maxJump {
                    head += 1
                }
                if coins[i] == -1 || head == tail { continue }

                let bestJ = dq[head]
                dp[i] = coins[i] + dp[bestJ]
                nxt[i] = bestJ

                while head < tail && dp[dq[tail - 1]] >= dp[i] {
                    tail -= 1
                }
                dq[tail] = i
                tail += 1
            }
        }

        if dp[0] == inf { return [] }

        var res: [Int] = []
        var cur = 0
        while cur != -1 {
            res.append(cur + 1)
            cur = nxt[cur]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn cheapest_jump(coins: Vec<i32>, max_jump: i32) -> Vec<i32> {
        let n = coins.len();
        if coins[n - 1] == -1 {
            return vec![];
        }

        const INF: i32 = 1_000_000_000;
        let max_jump = max_jump as usize;
        let mut dp = vec![INF; n];
        let mut nxt = vec![-1i32; n];
        dp[n - 1] = coins[n - 1];

        let mut dq = std::collections::VecDeque::new();
        dq.push_back(n - 1);

        for i in (0..n - 1).rev() {
            while let Some(&front) = dq.front() {
                if front > i + max_jump {
                    dq.pop_front();
                } else {
                    break;
                }
            }
            if coins[i] == -1 || dq.is_empty() {
                continue;
            }

            let best_j = *dq.front().unwrap();
            dp[i] = coins[i] + dp[best_j];
            nxt[i] = best_j as i32;

            while let Some(&back) = dq.back() {
                if dp[back] >= dp[i] {
                    dq.pop_back();
                } else {
                    break;
                }
            }
            dq.push_back(i);
        }

        if dp[0] == INF {
            return vec![];
        }

        let mut res = Vec::new();
        let mut cur = 0i32;
        while cur != -1 {
            res.push(cur + 1);
            cur = nxt[cur as usize];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} coins
     * @param {number} maxJump
     * @return {number[]}
     */
    cheapestJump(coins: number[], maxJump: number): number[] {
        const n = coins.length;
        if (coins[n - 1] === -1) return [];

        const INF = 1e9;
        const dp: number[] = new Array(n).fill(INF);
        const nxt: number[] = new Array(n).fill(-1);
        dp[n - 1] = coins[n - 1];

        const dq = new Int32Array(n);
        let head = 0;
        let tail = 0;
        dq[tail++] = n - 1;

        for (let i = n - 2; i >= 0; i--) {
            while (head < tail && dq[head] > i + maxJump) {
                head++;
            }
            if (coins[i] === -1 || head === tail) continue;

            const bestJ = dq[head];
            dp[i] = coins[i] + dp[bestJ];
            nxt[i] = bestJ;

            while (head < tail && dp[dq[tail - 1]] >= dp[i]) {
                tail--;
            }
            dq[tail++] = i;
        }

        if (dp[0] === INF) return [];

        const res: number[] = [];
        for (let cur = 0; cur !== -1; cur = nxt[cur]) {
            res.push(cur + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `coins`. Each index is pushed onto and popped from the deque at most once, reducing the sliding window query from $O(m)$ to $O(1)$ amortized.

---

## Common Pitfalls

### Using Forward DP Instead of Backward DP

Computing `dp[i]` from left to right (cost from index `0` to `i`) makes lexicographical tie-breaking tricky. For example, on `coins = [0, 0, 0]` with `maxJump = 2`, both `[1, 2, 3]` and `[1, 3]` have cost `0`, and `[1, 2, 3]` is lexicographically smaller (`2 < 3`) even though its predecessor `2` is larger than `1`. Computing DP backward from `n - 1` to `0` ensures the smallest next index `j` always wins ties.

### Forgetting Zero-Cost Cells and Strict Inequality

Because `coins[i]` can be `0`, a longer path can tie a shorter path in total cost while being lexicographically smaller. In backward DP, always use strict `<` (`coins[i] + dp[j] < dp[i]`) when iterating `j` in ascending order, and in the monotonic deque use `>=` (`dp[dq.back()] >= dp[i]`) so smaller indices evict equal-cost larger indices.

### Returning 0-Indexed Positions or Missing Unreachable Endpoints

The problem specifies 1-indexed output paths (`[1, 3, 5]`, not `[0, 2, 4]`), and `coins[n - 1]` may itself be `-1`. Always check `coins[n - 1] == -1` (and `dp[0] == INF`) before reconstructing the path, and add `1` to each index appended to the result.
