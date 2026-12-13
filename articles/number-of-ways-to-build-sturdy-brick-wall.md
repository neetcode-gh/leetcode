## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitmask Representation** - Encoding sets of positions as integers and checking disjointness with bitwise AND (`&`)
- **Backtracking / DFS** - Generating all valid brick arrangements that sum to a target row width
- **Dynamic Programming (Memoization & Tabulation)** - Counting state transitions row by row modulo $10^9 + 7$
- **Sum over Subsets (SOS) DP** - Computing sums over all submasks of every bitmask in $O(w \cdot 2^w)$ time

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Because `width <= 10`, a single row has at most `width - 1 <= 9` internal joint positions (at coordinates `1, 2, ..., width - 1`). We can encode any valid row as a `(width - 1)`-bit integer where bit `p - 1` is `1` if there is a vertical joint at position `p`.

Two rows with bitmasks `a` and `b` can sit directly on top of each other if and only if they share no internal joints, which is simply `(a & b) == 0`. Once we generate all valid single-row bitmasks with backtracking and precompute which rows are compatible with each other, counting sturdy walls of height `height` reduces to a standard memoized DFS over `(row, prevMaskIdx)`.

### Algorithm

1. Use backtracking `buildRows(pos, mask)` to generate all valid row bitmasks that reach `pos == width` using bricks from `bricks`. Whenever a brick ends at `nxt < width`, set bit `nxt - 1` in `mask`.
2. Let `m` be the number of valid masks. If `m == 0`, return `0`.
3. Build an adjacency list `adj`, where `adj[i]` contains all indices `j` such that `(masks[i] & masks[j]) == 0`.
4. Create a memoization table `memo[height][m]` initialized to `-1`.
5. Define `dfs(row, prev)`:
   - If `row == height`, return `1`.
   - If `memo[row][prev] != -1`, return `memo[row][prev]`.
   - Sum `dfs(row + 1, nxt)` modulo $10^9 + 7$ over all `nxt` in `adj[prev]`, store in `memo[row][prev]`, and return it.
6. Return the sum of `dfs(1, i)` modulo $10^9 + 7$ over all starting rows `i` from `0` to `m - 1`.

::tabs-start

```python
class Solution:
    def buildWall(self, height: int, width: int, bricks: List[int]) -> int:
        MOD = 10**9 + 7
        masks = []

        def buildRows(pos: int, mask: int) -> None:
            if pos == width:
                masks.append(mask)
                return
            for b in bricks:
                nxt = pos + b
                if nxt < width:
                    buildRows(nxt, mask | (1 << (nxt - 1)))
                elif nxt == width:
                    buildRows(nxt, mask)

        buildRows(0, 0)
        m = len(masks)
        if m == 0:
            return 0

        adj = [
            [j for j in range(m) if (masks[i] & masks[j]) == 0]
            for i in range(m)
        ]
        memo = [[-1] * m for _ in range(height)]

        def dfs(row: int, prev: int) -> int:
            if row == height:
                return 1
            if memo[row][prev] != -1:
                return memo[row][prev]

            total = 0
            for nxt in adj[prev]:
                total = (total + dfs(row + 1, nxt)) % MOD
            memo[row][prev] = total
            return total

        res = 0
        for i in range(m):
            res = (res + dfs(1, i)) % MOD
        return res
```

```java
public class Solution {
    private static final int MOD = 1_000_000_007;

    public int buildWall(int height, int width, int[] bricks) {
        List<Integer> masks = new ArrayList<>();
        buildRows(0, 0, width, bricks, masks);

        int m = masks.size();
        if (m == 0) {
            return 0;
        }

        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            List<Integer> list = new ArrayList<>();
            for (int j = 0; j < m; j++) {
                if ((masks.get(i) & masks.get(j)) == 0) {
                    list.add(j);
                }
            }
            adj.add(list);
        }

        int[][] memo = new int[height][m];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }

        int res = 0;
        for (int i = 0; i < m; i++) {
            res = (res + dfs(1, i, height, adj, memo)) % MOD;
        }
        return res;
    }

    private void buildRows(int pos, int mask, int width, int[] bricks, List<Integer> masks) {
        if (pos == width) {
            masks.add(mask);
            return;
        }
        for (int b : bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                buildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, masks);
            } else if (nxt == width) {
                buildRows(nxt, mask, width, bricks, masks);
            }
        }
    }

    private int dfs(int row, int prev, int height, List<List<Integer>> adj, int[][] memo) {
        if (row == height) {
            return 1;
        }
        if (memo[row][prev] != -1) {
            return memo[row][prev];
        }

        int total = 0;
        for (int nxt : adj.get(prev)) {
            total = (total + dfs(row + 1, nxt, height, adj, memo)) % MOD;
        }
        memo[row][prev] = total;
        return total;
    }
}
```

```cpp
class Solution {
public:
    int buildWall(int height, int width, vector<int>& bricks) {
        vector<int> masks;
        buildRows(0, 0, width, bricks, masks);

        int m = masks.size();
        if (m == 0) {
            return 0;
        }

        vector<vector<int>> adj(m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) == 0) {
                    adj[i].push_back(j);
                }
            }
        }

        vector<vector<int>> memo(height, vector<int>(m, -1));
        int res = 0;
        for (int i = 0; i < m; i++) {
            res = (res + dfs(1, i, height, adj, memo)) % MOD;
        }
        return res;
    }

private:
    static constexpr int MOD = 1000000007;

    void buildRows(int pos, int mask, int width, const vector<int>& bricks, vector<int>& masks) {
        if (pos == width) {
            masks.push_back(mask);
            return;
        }
        for (int b : bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                buildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, masks);
            } else if (nxt == width) {
                buildRows(nxt, mask, width, bricks, masks);
            }
        }
    }

    int dfs(int row, int prev, int height, const vector<vector<int>>& adj, vector<vector<int>>& memo) {
        if (row == height) {
            return 1;
        }
        if (memo[row][prev] != -1) {
            return memo[row][prev];
        }

        int total = 0;
        for (int nxt : adj[prev]) {
            total = (total + dfs(row + 1, nxt, height, adj, memo)) % MOD;
        }
        memo[row][prev] = total;
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height, width, bricks) {
        const MOD = 1000000007;
        const masks = [];

        const buildRows = (pos, mask) => {
            if (pos === width) {
                masks.push(mask);
                return;
            }
            for (const b of bricks) {
                const nxt = pos + b;
                if (nxt < width) {
                    buildRows(nxt, mask | (1 << (nxt - 1)));
                } else if (nxt === width) {
                    buildRows(nxt, mask);
                }
            }
        };

        buildRows(0, 0);
        const m = masks.length;
        if (m === 0) {
            return 0;
        }

        const adj = Array.from({ length: m }, () => []);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) === 0) {
                    adj[i].push(j);
                }
            }
        }

        const memo = Array.from({ length: height }, () => Array(m).fill(-1));

        const dfs = (row, prev) => {
            if (row === height) {
                return 1;
            }
            if (memo[row][prev] !== -1) {
                return memo[row][prev];
            }

            let total = 0;
            for (const nxt of adj[prev]) {
                total = (total + dfs(row + 1, nxt)) % MOD;
            }
            memo[row][prev] = total;
            return total;
        };

        let res = 0;
        for (let i = 0; i < m; i++) {
            res = (res + dfs(1, i)) % MOD;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    private const int MOD = 1000000007;

    public int BuildWall(int height, int width, int[] bricks) {
        List<int> masks = new List<int>();
        BuildRows(0, 0, width, bricks, masks);

        int m = masks.Count;
        if (m == 0) {
            return 0;
        }

        List<int>[] adj = new List<int>[m];
        for (int i = 0; i < m; i++) {
            adj[i] = new List<int>();
            for (int j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) == 0) {
                    adj[i].Add(j);
                }
            }
        }

        int[,] memo = new int[height, m];
        for (int r = 0; r < height; r++) {
            for (int i = 0; i < m; i++) {
                memo[r, i] = -1;
            }
        }

        int res = 0;
        for (int i = 0; i < m; i++) {
            res = (res + Dfs(1, i, height, adj, memo)) % MOD;
        }
        return res;
    }

    private void BuildRows(int pos, int mask, int width, int[] bricks, List<int> masks) {
        if (pos == width) {
            masks.Add(mask);
            return;
        }
        foreach (int b in bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                BuildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, masks);
            } else if (nxt == width) {
                BuildRows(nxt, mask, width, bricks, masks);
            }
        }
    }

    private int Dfs(int row, int prev, int height, List<int>[] adj, int[,] memo) {
        if (row == height) {
            return 1;
        }
        if (memo[row, prev] != -1) {
            return memo[row, prev];
        }

        int total = 0;
        foreach (int nxt in adj[prev]) {
            total = (total + Dfs(row + 1, nxt, height, adj, memo)) % MOD;
        }
        memo[row, prev] = total;
        return total;
    }
}
```

```go
func buildWall(height int, width int, bricks []int) int {
    const mod = 1000000007
    masks := []int{}

    var buildRows func(pos, mask int)
    buildRows = func(pos, mask int) {
        if pos == width {
            masks = append(masks, mask)
            return
        }
        for _, b := range bricks {
            nxt := pos + b
            if nxt < width {
                buildRows(nxt, mask|(1<<(nxt-1)))
            } else if nxt == width {
                buildRows(nxt, mask)
            }
        }
    }

    buildRows(0, 0)
    m := len(masks)
    if m == 0 {
        return 0
    }

    adj := make([][]int, m)
    for i := 0; i < m; i++ {
        for j := 0; j < m; j++ {
            if masks[i]&masks[j] == 0 {
                adj[i] = append(adj[i], j)
            }
        }
    }

    memo := make([][]int, height)
    for r := range memo {
        memo[r] = make([]int, m)
        for i := range memo[r] {
            memo[r][i] = -1
        }
    }

    var dfs func(row, prev int) int
    dfs = func(row, prev int) int {
        if row == height {
            return 1
        }
        if memo[row][prev] != -1 {
            return memo[row][prev]
        }

        total := 0
        for _, nxt := range adj[prev] {
            total = (total + dfs(row+1, nxt)) % mod
        }
        memo[row][prev] = total
        return total
    }

    res := 0
    for i := 0; i < m; i++ {
        res = (res + dfs(1, i)) % mod
    }
    return res
}
```

```kotlin
class Solution {
    fun buildWall(height: Int, width: Int, bricks: IntArray): Int {
        val mod = 1_000_000_007
        val masks = ArrayList<Int>()

        fun buildRows(pos: Int, mask: Int) {
            if (pos == width) {
                masks.add(mask)
                return
            }
            for (b in bricks) {
                val nxt = pos + b
                if (nxt < width) {
                    buildRows(nxt, mask or (1 shl (nxt - 1)))
                } else if (nxt == width) {
                    buildRows(nxt, mask)
                }
            }
        }

        buildRows(0, 0)
        val m = masks.size
        if (m == 0) return 0

        val adj = Array(m) { i ->
            val list = ArrayList<Int>()
            for (j in 0 until m) {
                if ((masks[i] and masks[j]) == 0) {
                    list.add(j)
                }
            }
            list
        }

        val memo = Array(height) { IntArray(m) { -1 } }

        fun dfs(row: Int, prev: Int): Int {
            if (row == height) return 1
            if (memo[row][prev] != -1) return memo[row][prev]

            var total = 0
            for (nxt in adj[prev]) {
                total = (total + dfs(row + 1, nxt)) % mod
            }
            memo[row][prev] = total
            return total
        }

        var res = 0
        for (i in 0 until m) {
            res = (res + dfs(1, i)) % mod
        }
        return res
    }
}
```

```swift
class Solution {
    func buildWall(_ height: Int, _ width: Int, _ bricks: [Int]) -> Int {
        let mod = 1_000_000_007
        var masks = [Int]()

        func buildRows(_ pos: Int, _ mask: Int) {
            if pos == width {
                masks.append(mask)
                return
            }
            for b in bricks {
                let nxt = pos + b
                if nxt < width {
                    buildRows(nxt, mask | (1 << (nxt - 1)))
                } else if nxt == width {
                    buildRows(nxt, mask)
                }
            }
        }

        buildRows(0, 0)
        let m = masks.count
        if m == 0 {
            return 0
        }

        var adj = Array(repeating: [Int](), count: m)
        for i in 0..<m {
            for j in 0..<m {
                if (masks[i] & masks[j]) == 0 {
                    adj[i].append(j)
                }
            }
        }

        var memo = Array(repeating: Array(repeating: -1, count: m), count: height)

        func dfs(_ row: Int, _ prev: Int) -> Int {
            if row == height {
                return 1
            }
            if memo[row][prev] != -1 {
                return memo[row][prev]
            }

            var total = 0
            for nxt in adj[prev] {
                total = (total + dfs(row + 1, nxt)) % mod
            }
            memo[row][prev] = total
            return total
        }

        var res = 0
        for i in 0..<m {
            res = (res + dfs(1, i)) % mod
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn build_wall(height: i32, width: i32, bricks: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let height = height as usize;
        let mut masks = Vec::new();

        fn build_rows(pos: i32, mask: i32, width: i32, bricks: &[i32], masks: &mut Vec<i32>) {
            if pos == width {
                masks.push(mask);
                return;
            }
            for &b in bricks {
                let nxt = pos + b;
                if nxt < width {
                    build_rows(nxt, mask | (1 << (nxt - 1)), width, bricks, masks);
                } else if nxt == width {
                    build_rows(nxt, mask, width, bricks, masks);
                }
            }
        }

        build_rows(0, 0, width, &bricks, &mut masks);
        let m = masks.len();
        if m == 0 {
            return 0;
        }

        let mut adj = vec![Vec::new(); m];
        for i in 0..m {
            for j in 0..m {
                if (masks[i] & masks[j]) == 0 {
                    adj[i].push(j);
                }
            }
        }

        let mut memo = vec![vec![-1; m]; height];

        fn dfs(
            row: usize,
            prev: usize,
            height: usize,
            adj: &[Vec<usize>],
            memo: &mut Vec<Vec<i32>>,
        ) -> i32 {
            if row == height {
                return 1;
            }
            if memo[row][prev] != -1 {
                return memo[row][prev];
            }

            let mut total = 0;
            for &nxt in &adj[prev] {
                total = (total + dfs(row + 1, nxt, height, adj, memo)) % MOD;
            }
            memo[row][prev] = total;
            total
        }

        let mut res = 0;
        for i in 0..m {
            res = (res + dfs(1, i, height, &adj, &mut memo)) % MOD;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height: number, width: number, bricks: number[]): number {
        const MOD = 1000000007;
        const masks: number[] = [];

        const buildRows = (pos: number, mask: number): void => {
            if (pos === width) {
                masks.push(mask);
                return;
            }
            for (const b of bricks) {
                const nxt = pos + b;
                if (nxt < width) {
                    buildRows(nxt, mask | (1 << (nxt - 1)));
                } else if (nxt === width) {
                    buildRows(nxt, mask);
                }
            }
        };

        buildRows(0, 0);
        const m = masks.length;
        if (m === 0) {
            return 0;
        }

        const adj: number[][] = Array.from({ length: m }, () => []);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) === 0) {
                    adj[i].push(j);
                }
            }
        }

        const memo: number[][] = Array.from({ length: height }, () => Array(m).fill(-1));

        const dfs = (row: number, prev: number): number => {
            if (row === height) {
                return 1;
            }
            if (memo[row][prev] !== -1) {
                return memo[row][prev];
            }

            let total = 0;
            for (const nxt of adj[prev]) {
                total = (total + dfs(row + 1, nxt)) % MOD;
            }
            memo[row][prev] = total;
            return total;
        };

        let res = 0;
        for (let i = 0; i < m; i++) {
            res = (res + dfs(1, i)) % MOD;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(M^2 + h \cdot E)$
- Space complexity: $O(h \cdot M + E)$

> Where $h$ is `height`, $w$ is `width`, $M \le 2^{w - 1}$ is the number of valid single-row configurations, and $E \le 3^{w - 1}$ is the number of compatible adjacent row pairs.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Each row of the wall only depends on the row immediately below it. Instead of keeping a `height x M` memoization table, we can maintain a single 1D array `dp` where `dp[i]` stores the number of sturdy walls up to the current row ending with mask `i`.

We can also discover all valid row bitmasks directly by testing every integer `mask` from `0` to `2^(width - 1) - 1` and checking whether every segment length between consecutive joints exists in `bricks`. Then we advance `dp` one row at a time using the compatibility list.

### Algorithm

1. Record all available brick lengths in a boolean lookup array `allowed` (or set).
2. Enumerate every `mask` in `[0, (1 << (width - 1)) - 1]`:
   - Walk positions `p` from `1` to `width`, checking each segment `p - prev` whenever `p == width` or bit `p - 1` is set in `mask`.
   - If every segment length is in `allowed`, append `mask` to `masks`.
3. Build the compatibility adjacency list `adj`, where `adj[i]` holds all `j` with `(masks[i] & masks[j]) == 0`.
4. Initialize `dp` of length `len(masks)` with all `1`s (each valid mask forms one wall of height `1`).
5. Repeat `height - 1` times:
   - Compute `nextDp[i] = sum(dp[j] for j in adj[i]) % MOD`.
   - Set `dp = nextDp`.
6. Return the sum of all entries in `dp` modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def buildWall(self, height: int, width: int, bricks: List[int]) -> int:
        MOD = 10**9 + 7
        allowed = set(bricks)
        masks = []

        for mask in range(1 << (width - 1)):
            prev = 0
            valid = True
            for p in range(1, width + 1):
                if p == width or (mask & (1 << (p - 1))):
                    if p - prev not in allowed:
                        valid = False
                        break
                    prev = p
            if valid:
                masks.append(mask)

        m = len(masks)
        adj = [
            [j for j in range(m) if (masks[i] & masks[j]) == 0]
            for i in range(m)
        ]

        dp = [1] * m
        for _ in range(height - 1):
            nextDp = [0] * m
            for i in range(m):
                total = 0
                for j in adj[i]:
                    total = (total + dp[j]) % MOD
                nextDp[i] = total
            dp = nextDp

        return sum(dp) % MOD
```

```java
public class Solution {
    public int buildWall(int height, int width, int[] bricks) {
        final int MOD = 1_000_000_007;
        boolean[] allowed = new boolean[11];
        for (int b : bricks) {
            allowed[b] = true;
        }

        List<Integer> masks = new ArrayList<>();
        for (int mask = 0; mask < (1 << (width - 1)); mask++) {
            int prev = 0;
            boolean valid = true;
            for (int p = 1; p <= width; p++) {
                if (p == width || (mask & (1 << (p - 1))) != 0) {
                    if (!allowed[p - prev]) {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if (valid) {
                masks.add(mask);
            }
        }

        int m = masks.size();
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < m; i++) {
            List<Integer> list = new ArrayList<>();
            for (int j = 0; j < m; j++) {
                if ((masks.get(i) & masks.get(j)) == 0) {
                    list.add(j);
                }
            }
            adj.add(list);
        }

        int[] dp = new int[m];
        Arrays.fill(dp, 1);

        for (int row = 1; row < height; row++) {
            int[] nextDp = new int[m];
            for (int i = 0; i < m; i++) {
                int total = 0;
                for (int j : adj.get(i)) {
                    total = (total + dp[j]) % MOD;
                }
                nextDp[i] = total;
            }
            dp = nextDp;
        }

        int res = 0;
        for (int val : dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int buildWall(int height, int width, vector<int>& bricks) {
        const int MOD = 1000000007;
        bool allowed[11] = {};
        for (int b : bricks) {
            allowed[b] = true;
        }

        vector<int> masks;
        for (int mask = 0; mask < (1 << (width - 1)); mask++) {
            int prev = 0;
            bool valid = true;
            for (int p = 1; p <= width; p++) {
                if (p == width || (mask & (1 << (p - 1)))) {
                    if (!allowed[p - prev]) {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if (valid) {
                masks.push_back(mask);
            }
        }

        int m = masks.size();
        vector<vector<int>> adj(m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) == 0) {
                    adj[i].push_back(j);
                }
            }
        }

        vector<int> dp(m, 1);
        for (int row = 1; row < height; row++) {
            vector<int> nextDp(m, 0);
            for (int i = 0; i < m; i++) {
                for (int j : adj[i]) {
                    nextDp[i] = (nextDp[i] + dp[j]) % MOD;
                }
            }
            dp = move(nextDp);
        }

        int res = 0;
        for (int val : dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height, width, bricks) {
        const MOD = 1000000007;
        const allowed = new Set(bricks);
        const masks = [];

        for (let mask = 0; mask < (1 << (width - 1)); mask++) {
            let prev = 0;
            let valid = true;
            for (let p = 1; p <= width; p++) {
                if (p === width || (mask & (1 << (p - 1))) !== 0) {
                    if (!allowed.has(p - prev)) {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if (valid) {
                masks.push(mask);
            }
        }

        const m = masks.length;
        const adj = Array.from({ length: m }, () => []);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) === 0) {
                    adj[i].push(j);
                }
            }
        }

        let dp = Array(m).fill(1);
        for (let row = 1; row < height; row++) {
            const nextDp = Array(m).fill(0);
            for (let i = 0; i < m; i++) {
                let total = 0;
                for (const j of adj[i]) {
                    total = (total + dp[j]) % MOD;
                }
                nextDp[i] = total;
            }
            dp = nextDp;
        }

        let res = 0;
        for (const val of dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BuildWall(int height, int width, int[] bricks) {
        const int MOD = 1000000007;
        bool[] allowed = new bool[11];
        foreach (int b in bricks) {
            allowed[b] = true;
        }

        List<int> masks = new List<int>();
        for (int mask = 0; mask < (1 << (width - 1)); mask++) {
            int prev = 0;
            bool valid = true;
            for (int p = 1; p <= width; p++) {
                if (p == width || (mask & (1 << (p - 1))) != 0) {
                    if (!allowed[p - prev]) {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if (valid) {
                masks.Add(mask);
            }
        }

        int m = masks.Count;
        List<int>[] adj = new List<int>[m];
        for (int i = 0; i < m; i++) {
            adj[i] = new List<int>();
            for (int j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) == 0) {
                    adj[i].Add(j);
                }
            }
        }

        int[] dp = new int[m];
        Array.Fill(dp, 1);

        for (int row = 1; row < height; row++) {
            int[] nextDp = new int[m];
            for (int i = 0; i < m; i++) {
                int total = 0;
                foreach (int j in adj[i]) {
                    total = (total + dp[j]) % MOD;
                }
                nextDp[i] = total;
            }
            dp = nextDp;
        }

        int res = 0;
        foreach (int val in dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

```go
func buildWall(height int, width int, bricks []int) int {
    const mod = 1000000007
    allowed := [11]bool{}
    for _, b := range bricks {
        allowed[b] = true
    }

    masks := []int{}
    for mask := 0; mask < (1 << (width - 1)); mask++ {
        prev := 0
        valid := true
        for p := 1; p <= width; p++ {
            if p == width || mask&(1<<(p-1)) != 0 {
                if !allowed[p-prev] {
                    valid = false
                    break
                }
                prev = p
            }
        }
        if valid {
            masks = append(masks, mask)
        }
    }

    m := len(masks)
    adj := make([][]int, m)
    for i := 0; i < m; i++ {
        for j := 0; j < m; j++ {
            if masks[i]&masks[j] == 0 {
                adj[i] = append(adj[i], j)
            }
        }
    }

    dp := make([]int, m)
    for i := range dp {
        dp[i] = 1
    }

    for row := 1; row < height; row++ {
        nextDp := make([]int, m)
        for i, list := range adj {
            total := 0
            for _, j := range list {
                total = (total + dp[j]) % mod
            }
            nextDp[i] = total
        }
        dp = nextDp
    }

    res := 0
    for _, val := range dp {
        res = (res + val) % mod
    }
    return res
}
```

```kotlin
class Solution {
    fun buildWall(height: Int, width: Int, bricks: IntArray): Int {
        val mod = 1_000_000_007
        val allowed = BooleanArray(11)
        for (b in bricks) {
            allowed[b] = true
        }

        val masks = ArrayList<Int>()
        for (mask in 0 until (1 shl (width - 1))) {
            var prev = 0
            var valid = true
            for (p in 1..width) {
                if (p == width || (mask and (1 shl (p - 1))) != 0) {
                    if (!allowed[p - prev]) {
                        valid = false
                        break
                    }
                    prev = p
                }
            }
            if (valid) {
                masks.add(mask)
            }
        }

        val m = masks.size
        val adj = Array(m) { i ->
            val list = ArrayList<Int>()
            for (j in 0 until m) {
                if ((masks[i] and masks[j]) == 0) {
                    list.add(j)
                }
            }
            list
        }

        var dp = IntArray(m) { 1 }
        for (row in 1 until height) {
            val nextDp = IntArray(m)
            for (i in 0 until m) {
                var total = 0
                for (j in adj[i]) {
                    total = (total + dp[j]) % mod
                }
                nextDp[i] = total
            }
            dp = nextDp
        }

        var res = 0
        for (valItem in dp) {
            res = (res + valItem) % mod
        }
        return res
    }
}
```

```swift
class Solution {
    func buildWall(_ height: Int, _ width: Int, _ bricks: [Int]) -> Int {
        let mod = 1_000_000_007
        var allowed = Array(repeating: false, count: 11)
        for b in bricks {
            allowed[b] = true
        }

        var masks = [Int]()
        for mask in 0..<(1 << (width - 1)) {
            var prev = 0
            var valid = true
            for p in 1...width {
                if p == width || (mask & (1 << (p - 1))) != 0 {
                    if !allowed[p - prev] {
                        valid = false
                        break
                    }
                    prev = p
                }
            }
            if valid {
                masks.append(mask)
            }
        }

        let m = masks.count
        var adj = Array(repeating: [Int](), count: m)
        for i in 0..<m {
            for j in 0..<m {
                if (masks[i] & masks[j]) == 0 {
                    adj[i].append(j)
                }
            }
        }

        var dp = Array(repeating: 1, count: m)
        for _ in 1..<height {
            var nextDp = Array(repeating: 0, count: m)
            for i in 0..<m {
                var total = 0
                for j in adj[i] {
                    total = (total + dp[j]) % mod
                }
                nextDp[i] = total
            }
            dp = nextDp
        }

        var res = 0
        for val in dp {
            res = (res + val) % mod
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn build_wall(height: i32, width: i32, bricks: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let mut allowed = [false; 11];
        for b in bricks {
            allowed[b as usize] = true;
        }

        let mut masks = Vec::new();
        for mask in 0..(1 << (width - 1)) {
            let mut prev = 0;
            let mut valid = true;
            for p in 1..=width {
                if p == width || (mask & (1 << (p - 1))) != 0 {
                    if !allowed[(p - prev) as usize] {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if valid {
                masks.push(mask);
            }
        }

        let m = masks.len();
        let mut adj = vec![Vec::new(); m];
        for i in 0..m {
            for j in 0..m {
                if (masks[i] & masks[j]) == 0 {
                    adj[i].push(j);
                }
            }
        }

        let mut dp = vec![1; m];
        for _ in 1..height {
            let mut next_dp = vec![0; m];
            for i in 0..m {
                let mut total = 0;
                for &j in &adj[i] {
                    total = (total + dp[j]) % MOD;
                }
                next_dp[i] = total;
            }
            dp = next_dp;
        }

        let mut res = 0;
        for val in dp {
            res = (res + val) % MOD;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height: number, width: number, bricks: number[]): number {
        const MOD = 1000000007;
        const allowed = new Set<number>(bricks);
        const masks: number[] = [];

        for (let mask = 0; mask < (1 << (width - 1)); mask++) {
            let prev = 0;
            let valid = true;
            for (let p = 1; p <= width; p++) {
                if (p === width || (mask & (1 << (p - 1))) !== 0) {
                    if (!allowed.has(p - prev)) {
                        valid = false;
                        break;
                    }
                    prev = p;
                }
            }
            if (valid) {
                masks.push(mask);
            }
        }

        const m = masks.length;
        const adj: number[][] = Array.from({ length: m }, () => []);
        for (let i = 0; i < m; i++) {
            for (let j = 0; j < m; j++) {
                if ((masks[i] & masks[j]) === 0) {
                    adj[i].push(j);
                }
            }
        }

        let dp: number[] = Array(m).fill(1);
        for (let row = 1; row < height; row++) {
            const nextDp: number[] = Array(m).fill(0);
            for (let i = 0; i < m; i++) {
                let total = 0;
                for (const j of adj[i]) {
                    total = (total + dp[j]) % MOD;
                }
                nextDp[i] = total;
            }
            dp = nextDp;
        }

        let res = 0;
        for (const val of dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(w \cdot 2^w + M^2 + h \cdot E)$
- Space complexity: $O(M + E)$

> Where $h$ is `height`, $w$ is `width`, $M \le 2^{w - 1}$ is the number of valid single-row configurations, and $E \le 3^{w - 1}$ is the number of compatible adjacent row pairs.

---

## 3. Dynamic Programming (Sum over Subsets)

### Intuition

Notice what the row transition actually computes: for a valid row mask `m`, a previous row mask `other` is compatible iff `(m & other) == 0`, which means `other` is a submask of the bitwise complement `full ^ m` (where `full = (1 << (width - 1)) - 1`).

Instead of storing an $O(3^w)$ compatibility graph, we can keep `dp` indexed directly by all `2^(width - 1)` bitmasks (with `0` for invalid masks) and apply Sum over Subsets (SOS) DP at each row. After running the `width - 1` bit-dimension prefix sums on `dp`, `sos[sub]` equals the sum of `dp[x]` over all submasks `x` of `sub`, so `nextDp[m] = sos[full ^ m]` in $O(1)$ per mask! This cuts both time and space dramatically.

### Algorithm

1. Let `size = 1 << (width - 1)` and `full = size - 1`.
2. Use backtracking `buildRows(pos, mask)` to mark `valid[mask] = true` for every valid row bitmask.
3. Initialize `dp[m] = 1` if `valid[m]` is true, else `0`.
4. Repeat `height - 1` times:
   - Copy `dp` into `sos`.
   - For each `bit` from `0` to `width - 2`:
     - For each `mask` from `0` to `size - 1`:
       - If bit `bit` is set in `mask`, add `sos[mask ^ (1 << bit)]` to `sos[mask]` modulo $10^9 + 7$.
   - Set `nextDp[m] = sos[full ^ m]` if `valid[m]` is true, else `0`, and assign `dp = nextDp`.
5. Return the sum of all entries in `dp` modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def buildWall(self, height: int, width: int, bricks: List[int]) -> int:
        MOD = 10**9 + 7
        size = 1 << (width - 1)
        full = size - 1
        valid = [False] * size

        def buildRows(pos: int, mask: int) -> None:
            if pos == width:
                valid[mask] = True
                return
            for b in bricks:
                nxt = pos + b
                if nxt < width:
                    buildRows(nxt, mask | (1 << (nxt - 1)))
                elif nxt == width:
                    buildRows(nxt, mask)

        buildRows(0, 0)
        dp = [1 if valid[m] else 0 for m in range(size)]

        for _ in range(height - 1):
            sos = dp[:]
            for bit in range(width - 1):
                step = 1 << bit
                for mask in range(size):
                    if mask & step:
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD
            dp = [sos[full ^ m] if valid[m] else 0 for m in range(size)]

        return sum(dp) % MOD
```

```java
public class Solution {
    public int buildWall(int height, int width, int[] bricks) {
        final int MOD = 1_000_000_007;
        int size = 1 << (width - 1);
        int full = size - 1;
        boolean[] valid = new boolean[size];
        buildRows(0, 0, width, bricks, valid);

        int[] dp = new int[size];
        for (int m = 0; m < size; m++) {
            if (valid[m]) {
                dp[m] = 1;
            }
        }

        for (int row = 1; row < height; row++) {
            int[] sos = dp.clone();
            for (int bit = 0; bit < width - 1; bit++) {
                int step = 1 << bit;
                for (int mask = 0; mask < size; mask++) {
                    if ((mask & step) != 0) {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            int[] nextDp = new int[size];
            for (int m = 0; m < size; m++) {
                if (valid[m]) {
                    nextDp[m] = sos[full ^ m];
                }
            }
            dp = nextDp;
        }

        int res = 0;
        for (int val : dp) {
            res = (res + val) % MOD;
        }
        return res;
    }

    private void buildRows(int pos, int mask, int width, int[] bricks, boolean[] valid) {
        if (pos == width) {
            valid[mask] = true;
            return;
        }
        for (int b : bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                buildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, valid);
            } else if (nxt == width) {
                buildRows(nxt, mask, width, bricks, valid);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    int buildWall(int height, int width, vector<int>& bricks) {
        const int MOD = 1000000007;
        int size = 1 << (width - 1);
        int full = size - 1;
        vector<bool> valid(size, false);
        buildRows(0, 0, width, bricks, valid);

        vector<int> dp(size, 0);
        for (int m = 0; m < size; m++) {
            if (valid[m]) {
                dp[m] = 1;
            }
        }

        for (int row = 1; row < height; row++) {
            vector<int> sos = dp;
            for (int bit = 0; bit < width - 1; bit++) {
                int step = 1 << bit;
                for (int mask = 0; mask < size; mask++) {
                    if (mask & step) {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            vector<int> nextDp(size, 0);
            for (int m = 0; m < size; m++) {
                if (valid[m]) {
                    nextDp[m] = sos[full ^ m];
                }
            }
            dp = move(nextDp);
        }

        int res = 0;
        for (int val : dp) {
            res = (res + val) % MOD;
        }
        return res;
    }

private:
    void buildRows(int pos, int mask, int width, const vector<int>& bricks, vector<bool>& valid) {
        if (pos == width) {
            valid[mask] = true;
            return;
        }
        for (int b : bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                buildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, valid);
            } else if (nxt == width) {
                buildRows(nxt, mask, width, bricks, valid);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height, width, bricks) {
        const MOD = 1000000007;
        const size = 1 << (width - 1);
        const full = size - 1;
        const valid = Array(size).fill(false);

        const buildRows = (pos, mask) => {
            if (pos === width) {
                valid[mask] = true;
                return;
            }
            for (const b of bricks) {
                const nxt = pos + b;
                if (nxt < width) {
                    buildRows(nxt, mask | (1 << (nxt - 1)));
                } else if (nxt === width) {
                    buildRows(nxt, mask);
                }
            }
        };

        buildRows(0, 0);
        let dp = Array(size).fill(0);
        for (let m = 0; m < size; m++) {
            if (valid[m]) {
                dp[m] = 1;
            }
        }

        for (let row = 1; row < height; row++) {
            const sos = dp.slice();
            for (let bit = 0; bit < width - 1; bit++) {
                const step = 1 << bit;
                for (let mask = 0; mask < size; mask++) {
                    if ((mask & step) !== 0) {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            const nextDp = Array(size).fill(0);
            for (let m = 0; m < size; m++) {
                if (valid[m]) {
                    nextDp[m] = sos[full ^ m];
                }
            }
            dp = nextDp;
        }

        let res = 0;
        for (const val of dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int BuildWall(int height, int width, int[] bricks) {
        const int MOD = 1000000007;
        int size = 1 << (width - 1);
        int full = size - 1;
        bool[] valid = new bool[size];
        BuildRows(0, 0, width, bricks, valid);

        int[] dp = new int[size];
        for (int m = 0; m < size; m++) {
            if (valid[m]) {
                dp[m] = 1;
            }
        }

        for (int row = 1; row < height; row++) {
            int[] sos = (int[])dp.Clone();
            for (int bit = 0; bit < width - 1; bit++) {
                int step = 1 << bit;
                for (int mask = 0; mask < size; mask++) {
                    if ((mask & step) != 0) {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            int[] nextDp = new int[size];
            for (int m = 0; m < size; m++) {
                if (valid[m]) {
                    nextDp[m] = sos[full ^ m];
                }
            }
            dp = nextDp;
        }

        int res = 0;
        foreach (int val in dp) {
            res = (res + val) % MOD;
        }
        return res;
    }

    private void BuildRows(int pos, int mask, int width, int[] bricks, bool[] valid) {
        if (pos == width) {
            valid[mask] = true;
            return;
        }
        foreach (int b in bricks) {
            int nxt = pos + b;
            if (nxt < width) {
                BuildRows(nxt, mask | (1 << (nxt - 1)), width, bricks, valid);
            } else if (nxt == width) {
                BuildRows(nxt, mask, width, bricks, valid);
            }
        }
    }
}
```

```go
func buildWall(height int, width int, bricks []int) int {
    const mod = 1000000007
    size := 1 << (width - 1)
    full := size - 1
    valid := make([]bool, size)

    var buildRows func(pos, mask int)
    buildRows = func(pos, mask int) {
        if pos == width {
            valid[mask] = true
            return
        }
        for _, b := range bricks {
            nxt := pos + b
            if nxt < width {
                buildRows(nxt, mask|(1<<(nxt-1)))
            } else if nxt == width {
                buildRows(nxt, mask)
            }
        }
    }

    buildRows(0, 0)
    dp := make([]int, size)
    for m := 0; m < size; m++ {
        if valid[m] {
            dp[m] = 1
        }
    }

    for row := 1; row < height; row++ {
        sos := make([]int, size)
        copy(sos, dp)
        for bit := 0; bit < width-1; bit++ {
            step := 1 << bit
            for mask := 0; mask < size; mask++ {
                if mask&step != 0 {
                    sos[mask] = (sos[mask] + sos[mask^step]) % mod
                }
            }
        }
        nextDp := make([]int, size)
        for m := 0; m < size; m++ {
            if valid[m] {
                nextDp[m] = sos[full^m]
            }
        }
        dp = nextDp
    }

    res := 0
    for _, val := range dp {
        res = (res + val) % mod
    }
    return res
}
```

```kotlin
class Solution {
    fun buildWall(height: Int, width: Int, bricks: IntArray): Int {
        val mod = 1_000_000_007
        val size = 1 shl (width - 1)
        val full = size - 1
        val valid = BooleanArray(size)

        fun buildRows(pos: Int, mask: Int) {
            if (pos == width) {
                valid[mask] = true
                return
            }
            for (b in bricks) {
                val nxt = pos + b
                if (nxt < width) {
                    buildRows(nxt, mask or (1 shl (nxt - 1)))
                } else if (nxt == width) {
                    buildRows(nxt, mask)
                }
            }
        }

        buildRows(0, 0)
        var dp = IntArray(size) { if (valid[it]) 1 else 0 }

        for (row in 1 until height) {
            val sos = dp.copyOf()
            for (bit in 0 until width - 1) {
                val step = 1 shl bit
                for (mask in 0 until size) {
                    if ((mask and step) != 0) {
                        sos[mask] = (sos[mask] + sos[mask xor step]) % mod
                    }
                }
            }
            val nextDp = IntArray(size)
            for (m in 0 until size) {
                if (valid[m]) {
                    nextDp[m] = sos[full xor m]
                }
            }
            dp = nextDp
        }

        var res = 0
        for (valItem in dp) {
            res = (res + valItem) % mod
        }
        return res
    }
}
```

```swift
class Solution {
    func buildWall(_ height: Int, _ width: Int, _ bricks: [Int]) -> Int {
        let mod = 1_000_000_007
        let size = 1 << (width - 1)
        let full = size - 1
        var valid = Array(repeating: false, count: size)

        func buildRows(_ pos: Int, _ mask: Int) {
            if pos == width {
                valid[mask] = true
                return
            }
            for b in bricks {
                let nxt = pos + b
                if nxt < width {
                    buildRows(nxt, mask | (1 << (nxt - 1)))
                } else if nxt == width {
                    buildRows(nxt, mask)
                }
            }
        }

        buildRows(0, 0)
        var dp = Array(repeating: 0, count: size)
        for m in 0..<size {
            if valid[m] {
                dp[m] = 1
            }
        }

        for _ in 1..<height {
            var sos = dp
            for bit in 0..<(width - 1) {
                let step = 1 << bit
                for mask in 0..<size {
                    if (mask & step) != 0 {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % mod
                    }
                }
            }
            var nextDp = Array(repeating: 0, count: size)
            for m in 0..<size {
                if valid[m] {
                    nextDp[m] = sos[full ^ m]
                }
            }
            dp = nextDp
        }

        var res = 0
        for val in dp {
            res = (res + val) % mod
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn build_wall(height: i32, width: i32, bricks: Vec<i32>) -> i32 {
        const MOD: i32 = 1_000_000_007;
        let bits = (width - 1) as usize;
        let size = 1usize << bits;
        let full = size - 1;
        let mut valid = vec![false; size];

        fn build_rows(pos: i32, mask: usize, width: i32, bricks: &[i32], valid: &mut [bool]) {
            if pos == width {
                valid[mask] = true;
                return;
            }
            for &b in bricks {
                let nxt = pos + b;
                if nxt < width {
                    build_rows(nxt, mask | (1 << ((nxt - 1) as usize)), width, bricks, valid);
                } else if nxt == width {
                    build_rows(nxt, mask, width, bricks, valid);
                }
            }
        }

        build_rows(0, 0, width, &bricks, &mut valid);
        let mut dp = vec![0; size];
        for m in 0..size {
            if valid[m] {
                dp[m] = 1;
            }
        }

        for _ in 1..height {
            let mut sos = dp.clone();
            for bit in 0..bits {
                let step = 1 << bit;
                for mask in 0..size {
                    if (mask & step) != 0 {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            let mut next_dp = vec![0; size];
            for m in 0..size {
                if valid[m] {
                    next_dp[m] = sos[full ^ m];
                }
            }
            dp = next_dp;
        }

        let mut res = 0;
        for val in dp {
            res = (res + val) % MOD;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} height
     * @param {number} width
     * @param {number[]} bricks
     * @return {number}
     */
    buildWall(height: number, width: number, bricks: number[]): number {
        const MOD = 1000000007;
        const size = 1 << (width - 1);
        const full = size - 1;
        const valid: boolean[] = Array(size).fill(false);

        const buildRows = (pos: number, mask: number): void => {
            if (pos === width) {
                valid[mask] = true;
                return;
            }
            for (const b of bricks) {
                const nxt = pos + b;
                if (nxt < width) {
                    buildRows(nxt, mask | (1 << (nxt - 1)));
                } else if (nxt === width) {
                    buildRows(nxt, mask);
                }
            }
        };

        buildRows(0, 0);
        let dp: number[] = Array(size).fill(0);
        for (let m = 0; m < size; m++) {
            if (valid[m]) {
                dp[m] = 1;
            }
        }

        for (let row = 1; row < height; row++) {
            const sos: number[] = dp.slice();
            for (let bit = 0; bit < width - 1; bit++) {
                const step = 1 << bit;
                for (let mask = 0; mask < size; mask++) {
                    if ((mask & step) !== 0) {
                        sos[mask] = (sos[mask] + sos[mask ^ step]) % MOD;
                    }
                }
            }
            const nextDp: number[] = Array(size).fill(0);
            for (let m = 0; m < size; m++) {
                if (valid[m]) {
                    nextDp[m] = sos[full ^ m];
                }
            }
            dp = nextDp;
        }

        let res = 0;
        for (const val of dp) {
            res = (res + val) % MOD;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(h \cdot w \cdot 2^w)$
- Space complexity: $O(2^w)$

> Where $h$ is `height` and $w$ is `width`.

---

## Common Pitfalls

### Including Outer Wall Edges in the Joint Bitmask

The left boundary (`position = 0`) and right boundary (`position = width`) are allowed to align across adjacent rows. If you set a bit at `position = width`, then `(a & b) == 0` will fail for every pair of rows and always return `0` whenever `height > 1`. Only encode strictly internal joints at positions `1` through `width - 1`.

### Ignoring the Single-Brick Full-Width Row (`mask == 0`)

A single brick of length equal to `width` has no internal joints at all, so its bitmask is `0`. Because `0 & other == 0` for every `other`, two full-width single-brick rows can legally be stacked directly on top of each other (including when `width == 1` and `bricks` contains `1`). Make sure `mask = 0` is allowed to transition to itself.
