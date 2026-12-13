## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2-D Dynamic Programming** - Defining states over two dimensions (current city and current week) and building solutions via memoization or tabulation
- **Graph Representation (Adjacency Matrix)** - Reading directed transitions from an `n x n` matrix where `flights[i][j] == 1` indicates a direct edge
- **Space Optimization in DP** - Compressing a 2-D DP table into 1-D arrays when each layer depends only on the adjacent layer

---

## 1. Dynamic Programming (Top-Down)

### Intuition

At the start of Monday morning of week `week`, our future maximum vacation days depend only on two values: the `city` we are currently in and the current `week`. From `(city, week)`, we may stay in `city` or take a direct flight to any `nxt` with `flights[city][nxt] == 1`, collect `days[nxt][week]`, and continue from `(nxt, week + 1)`. Because many flight paths reach the same `(city, week)` pair, caching each subproblem's result in a 2-D memo table avoids redundant recomputation.

### Algorithm

1. Let `n = len(flights)` and `k = len(days[0])`, and create an `n x k` `memo` table initialized to `-1`.
2. Define `dfs(city, week)` to return the maximum vacation days achievable from week `week` through `k - 1`, starting Monday morning of `week` in `city`:
   - Base case: if `week == k`, return `0`.
   - If `memo[city][week] != -1`, return `memo[city][week]`.
   - Try every destination `nxt` from `0` to `n - 1`. If `nxt == city` or `flights[city][nxt] == 1`, update `best = max(best, days[nxt][week] + dfs(nxt, week + 1))`.
   - Store and return `memo[city][week] = best`.
3. Return `dfs(0, 0)`.

::tabs-start

```python
class Solution:
    def maxVacationDays(self, flights: List[List[int]], days: List[List[int]]) -> int:
        n, k = len(flights), len(days[0])
        memo = [[-1] * k for _ in range(n)]

        def dfs(city: int, week: int) -> int:
            if week == k:
                return 0
            if memo[city][week] != -1:
                return memo[city][week]

            best = 0
            for nxt in range(n):
                if nxt == city or flights[city][nxt] == 1:
                    best = max(best, days[nxt][week] + dfs(nxt, week + 1))
            memo[city][week] = best
            return best

        return dfs(0, 0)
```

```java
class Solution {
    public int maxVacationDays(int[][] flights, int[][] days) {
        int n = flights.length, k = days[0].length;
        int[][] memo = new int[n][k];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }
        return dfs(0, 0, flights, days, memo);
    }

    private int dfs(int city, int week, int[][] flights, int[][] days, int[][] memo) {
        int n = flights.length, k = days[0].length;
        if (week == k) {
            return 0;
        }
        if (memo[city][week] != -1) {
            return memo[city][week];
        }

        int best = 0;
        for (int nxt = 0; nxt < n; nxt++) {
            if (nxt == city || flights[city][nxt] == 1) {
                best = Math.max(best, days[nxt][week] + dfs(nxt, week + 1, flights, days, memo));
            }
        }
        memo[city][week] = best;
        return best;
    }
}
```

```cpp
class Solution {
    int dfs(int city, int week, vector<vector<int>>& flights,
            vector<vector<int>>& days, vector<vector<int>>& memo) {
        int n = flights.size(), k = days[0].size();
        if (week == k) {
            return 0;
        }
        if (memo[city][week] != -1) {
            return memo[city][week];
        }

        int best = 0;
        for (int nxt = 0; nxt < n; nxt++) {
            if (nxt == city || flights[city][nxt] == 1) {
                best = max(best, days[nxt][week] + dfs(nxt, week + 1, flights, days, memo));
            }
        }
        return memo[city][week] = best;
    }

public:
    int maxVacationDays(vector<vector<int>>& flights, vector<vector<int>>& days) {
        int n = flights.size(), k = days[0].size();
        vector<vector<int>> memo(n, vector<int>(k, -1));
        return dfs(0, 0, flights, days, memo);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights, days) {
        const n = flights.length;
        const k = days[0].length;
        const memo = Array.from({ length: n }, () => new Array(k).fill(-1));

        const dfs = (city, week) => {
            if (week === k) {
                return 0;
            }
            if (memo[city][week] !== -1) {
                return memo[city][week];
            }

            let best = 0;
            for (let nxt = 0; nxt < n; nxt++) {
                if (nxt === city || flights[city][nxt] === 1) {
                    best = Math.max(best, days[nxt][week] + dfs(nxt, week + 1));
                }
            }
            memo[city][week] = best;
            return best;
        };

        return dfs(0, 0);
    }
}
```

```csharp
public class Solution {
    public int MaxVacationDays(int[][] flights, int[][] days) {
        int n = flights.Length, k = days[0].Length;
        int[][] memo = new int[n][];
        for (int i = 0; i < n; i++) {
            memo[i] = new int[k];
            Array.Fill(memo[i], -1);
        }
        return Dfs(0, 0, flights, days, memo);
    }

    private int Dfs(int city, int week, int[][] flights, int[][] days, int[][] memo) {
        int n = flights.Length, k = days[0].Length;
        if (week == k) {
            return 0;
        }
        if (memo[city][week] != -1) {
            return memo[city][week];
        }

        int best = 0;
        for (int nxt = 0; nxt < n; nxt++) {
            if (nxt == city || flights[city][nxt] == 1) {
                best = Math.Max(best, days[nxt][week] + Dfs(nxt, week + 1, flights, days, memo));
            }
        }
        memo[city][week] = best;
        return best;
    }
}
```

```go
func maxVacationDays(flights [][]int, days [][]int) int {
    n := len(flights)
    k := len(days[0])
    memo := make([][]int, n)
    for i := range memo {
        memo[i] = make([]int, k)
        for j := range memo[i] {
            memo[i][j] = -1
        }
    }

    var dfs func(city, week int) int
    dfs = func(city, week int) int {
        if week == k {
            return 0
        }
        if memo[city][week] != -1 {
            return memo[city][week]
        }

        best := 0
        for nxt := 0; nxt < n; nxt++ {
            if nxt == city || flights[city][nxt] == 1 {
                val := days[nxt][week] + dfs(nxt, week+1)
                if val > best {
                    best = val
                }
            }
        }
        memo[city][week] = best
        return best
    }

    return dfs(0, 0)
}
```

```kotlin
class Solution {
    fun maxVacationDays(flights: Array<IntArray>, days: Array<IntArray>): Int {
        val n = flights.size
        val k = days[0].size
        val memo = Array(n) { IntArray(k) { -1 } }

        fun dfs(city: Int, week: Int): Int {
            if (week == k) {
                return 0
            }
            if (memo[city][week] != -1) {
                return memo[city][week]
            }

            var best = 0
            for (nxt in 0 until n) {
                if (nxt == city || flights[city][nxt] == 1) {
                    best = maxOf(best, days[nxt][week] + dfs(nxt, week + 1))
                }
            }
            memo[city][week] = best
            return best
        }

        return dfs(0, 0)
    }
}
```

```swift
class Solution {
    func maxVacationDays(_ flights: [[Int]], _ days: [[Int]]) -> Int {
        let n = flights.count
        let k = days[0].count
        var memo = Array(repeating: Array(repeating: -1, count: k), count: n)

        func dfs(_ city: Int, _ week: Int) -> Int {
            if week == k {
                return 0
            }
            if memo[city][week] != -1 {
                return memo[city][week]
            }

            var best = 0
            for nxt in 0..<n {
                if nxt == city || flights[city][nxt] == 1 {
                    best = max(best, days[nxt][week] + dfs(nxt, week + 1))
                }
            }
            memo[city][week] = best
            return best
        }

        return dfs(0, 0)
    }
}
```

```rust
impl Solution {
    pub fn max_vacation_days(flights: Vec<Vec<i32>>, days: Vec<Vec<i32>>) -> i32 {
        let n = flights.len();
        let k = days[0].len();
        let mut memo = vec![vec![-1; k]; n];

        fn dfs(
            city: usize,
            week: usize,
            flights: &[Vec<i32>],
            days: &[Vec<i32>],
            memo: &mut [Vec<i32>],
        ) -> i32 {
            let n = flights.len();
            let k = days[0].len();
            if week == k {
                return 0;
            }
            if memo[city][week] != -1 {
                return memo[city][week];
            }

            let mut best = 0;
            for nxt in 0..n {
                if nxt == city || flights[city][nxt] == 1 {
                    best = best.max(days[nxt][week] + dfs(nxt, week + 1, flights, days, memo));
                }
            }
            memo[city][week] = best;
            best
        }

        dfs(0, 0, &flights, &days, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights: number[][], days: number[][]): number {
        const n = flights.length;
        const k = days[0].length;
        const memo: number[][] = Array.from({ length: n }, () => new Array(k).fill(-1));

        const dfs = (city: number, week: number): number => {
            if (week === k) {
                return 0;
            }
            if (memo[city][week] !== -1) {
                return memo[city][week];
            }

            let best = 0;
            for (let nxt = 0; nxt < n; nxt++) {
                if (nxt === city || flights[city][nxt] === 1) {
                    best = Math.max(best, days[nxt][week] + dfs(nxt, week + 1));
                }
            }
            memo[city][week] = best;
            return best;
        };

        return dfs(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot k)$
- Space complexity: $O(n \cdot k)$

> Where $n$ is the number of cities and $k$ is the number of weeks. There are $n \cdot k$ states `(city, week)` and each state iterates over up to $n$ candidate next cities.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

We can eliminate recursion by filling a 2-D table `dp[week][city]` backward from the last week to week `0`. Here `dp[week][city]` stores the maximum vacation days obtainable from `week` through `k - 1` when starting Monday morning of `week` in `city`. Working backward avoids tracking unreachable cities with sentinel values because reading `dp[0][0]` at the end automatically uses only paths reachable from city `0`.

### Algorithm

1. Let `n = len(flights)` and `k = len(days[0])`, and create a `(k + 1) x n` table `dp` initialized to `0` (so the base row `dp[k]` is all `0`s).
2. Iterate `week` from `k - 1` down to `0`:
   - For each `city` from `0` to `n - 1`:
     - Initialize `best = 0`.
     - For each `nxt` from `0` to `n - 1`:
       - If `nxt == city` or `flights[city][nxt] == 1`, update `best = max(best, days[nxt][week] + dp[week + 1][nxt])`.
     - Set `dp[week][city] = best`.
3. Return `dp[0][0]`.

::tabs-start

```python
class Solution:
    def maxVacationDays(self, flights: List[List[int]], days: List[List[int]]) -> int:
        n, k = len(flights), len(days[0])
        dp = [[0] * n for _ in range(k + 1)]

        for week in range(k - 1, -1, -1):
            for city in range(n):
                best = 0
                for nxt in range(n):
                    if nxt == city or flights[city][nxt] == 1:
                        best = max(best, days[nxt][week] + dp[week + 1][nxt])
                dp[week][city] = best

        return dp[0][0]
```

```java
class Solution {
    public int maxVacationDays(int[][] flights, int[][] days) {
        int n = flights.length, k = days[0].length;
        int[][] dp = new int[k + 1][n];

        for (int week = k - 1; week >= 0; week--) {
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = Math.max(best, days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        return dp[0][0];
    }
}
```

```cpp
class Solution {
public:
    int maxVacationDays(vector<vector<int>>& flights, vector<vector<int>>& days) {
        int n = flights.size(), k = days[0].size();
        vector<vector<int>> dp(k + 1, vector<int>(n, 0));

        for (int week = k - 1; week >= 0; week--) {
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = max(best, days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        return dp[0][0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights, days) {
        const n = flights.length;
        const k = days[0].length;
        const dp = Array.from({ length: k + 1 }, () => new Array(n).fill(0));

        for (let week = k - 1; week >= 0; week--) {
            for (let city = 0; city < n; city++) {
                let best = 0;
                for (let nxt = 0; nxt < n; nxt++) {
                    if (nxt === city || flights[city][nxt] === 1) {
                        best = Math.max(best, days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        return dp[0][0];
    }
}
```

```csharp
public class Solution {
    public int MaxVacationDays(int[][] flights, int[][] days) {
        int n = flights.Length, k = days[0].Length;
        int[][] dp = new int[k + 1][];
        for (int w = 0; w <= k; w++) {
            dp[w] = new int[n];
        }

        for (int week = k - 1; week >= 0; week--) {
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = Math.Max(best, days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        return dp[0][0];
    }
}
```

```go
func maxVacationDays(flights [][]int, days [][]int) int {
    n := len(flights)
    k := len(days[0])
    dp := make([][]int, k+1)
    for w := range dp {
        dp[w] = make([]int, n)
    }

    for week := k - 1; week >= 0; week-- {
        for city := 0; city < n; city++ {
            best := 0
            for nxt := 0; nxt < n; nxt++ {
                if nxt == city || flights[city][nxt] == 1 {
                    val := days[nxt][week] + dp[week+1][nxt]
                    if val > best {
                        best = val
                    }
                }
            }
            dp[week][city] = best
        }
    }

    return dp[0][0]
}
```

```kotlin
class Solution {
    fun maxVacationDays(flights: Array<IntArray>, days: Array<IntArray>): Int {
        val n = flights.size
        val k = days[0].size
        val dp = Array(k + 1) { IntArray(n) }

        for (week in k - 1 downTo 0) {
            for (city in 0 until n) {
                var best = 0
                for (nxt in 0 until n) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = maxOf(best, days[nxt][week] + dp[week + 1][nxt])
                    }
                }
                dp[week][city] = best
            }
        }

        return dp[0][0]
    }
}
```

```swift
class Solution {
    func maxVacationDays(_ flights: [[Int]], _ days: [[Int]]) -> Int {
        let n = flights.count
        let k = days[0].count
        var dp = Array(repeating: Array(repeating: 0, count: n), count: k + 1)

        for week in stride(from: k - 1, through: 0, by: -1) {
            for city in 0..<n {
                var best = 0
                for nxt in 0..<n {
                    if nxt == city || flights[city][nxt] == 1 {
                        best = max(best, days[nxt][week] + dp[week + 1][nxt])
                    }
                }
                dp[week][city] = best
            }
        }

        return dp[0][0]
    }
}
```

```rust
impl Solution {
    pub fn max_vacation_days(flights: Vec<Vec<i32>>, days: Vec<Vec<i32>>) -> i32 {
        let n = flights.len();
        let k = days[0].len();
        let mut dp = vec![vec![0; n]; k + 1];

        for week in (0..k).rev() {
            for city in 0..n {
                let mut best = 0;
                for nxt in 0..n {
                    if nxt == city || flights[city][nxt] == 1 {
                        best = best.max(days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        dp[0][0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights: number[][], days: number[][]): number {
        const n = flights.length;
        const k = days[0].length;
        const dp: number[][] = Array.from({ length: k + 1 }, () => new Array(n).fill(0));

        for (let week = k - 1; week >= 0; week--) {
            for (let city = 0; city < n; city++) {
                let best = 0;
                for (let nxt = 0; nxt < n; nxt++) {
                    if (nxt === city || flights[city][nxt] === 1) {
                        best = Math.max(best, days[nxt][week] + dp[week + 1][nxt]);
                    }
                }
                dp[week][city] = best;
            }
        }

        return dp[0][0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot k)$
- Space complexity: $O(n \cdot k)$

> Where $n$ is the number of cities and $k$ is the number of weeks.

---

## 3. Dynamic Programming (Space Optimized)

### Intuition

In the bottom-up tabulation, computing row `dp[week]` only requires values from the immediately following row `dp[week + 1]`. Instead of storing all `k + 1` rows, we can maintain a single 1-D array `dp` of length `n` representing the next week and compute the current week into a temporary array `curr` before swapping.

### Algorithm

1. Let `n = len(flights)` and `k = len(days[0])`, and initialize a 1-D array `dp` of size `n` filled with `0`.
2. Iterate `week` from `k - 1` down to `0`:
   - Create an array `curr` of size `n` filled with `0`.
   - For each `city` from `0` to `n - 1`:
     - Initialize `best = 0`.
     - For each `nxt` from `0` to `n - 1`:
       - If `nxt == city` or `flights[city][nxt] == 1`, update `best = max(best, days[nxt][week] + dp[nxt])`.
     - Set `curr[city] = best`.
   - Replace `dp` with `curr`.
3. Return `dp[0]`.

::tabs-start

```python
class Solution:
    def maxVacationDays(self, flights: List[List[int]], days: List[List[int]]) -> int:
        n, k = len(flights), len(days[0])
        dp = [0] * n

        for week in range(k - 1, -1, -1):
            curr = [0] * n
            for city in range(n):
                best = 0
                for nxt in range(n):
                    if nxt == city or flights[city][nxt] == 1:
                        best = max(best, days[nxt][week] + dp[nxt])
                curr[city] = best
            dp = curr

        return dp[0]
```

```java
class Solution {
    public int maxVacationDays(int[][] flights, int[][] days) {
        int n = flights.length, k = days[0].length;
        int[] dp = new int[n];

        for (int week = k - 1; week >= 0; week--) {
            int[] curr = new int[n];
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = Math.max(best, days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp = curr;
        }

        return dp[0];
    }
}
```

```cpp
class Solution {
public:
    int maxVacationDays(vector<vector<int>>& flights, vector<vector<int>>& days) {
        int n = flights.size(), k = days[0].size();
        vector<int> dp(n, 0);

        for (int week = k - 1; week >= 0; week--) {
            vector<int> curr(n, 0);
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = max(best, days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp.swap(curr);
        }

        return dp[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights, days) {
        const n = flights.length;
        const k = days[0].length;
        let dp = new Array(n).fill(0);

        for (let week = k - 1; week >= 0; week--) {
            const curr = new Array(n).fill(0);
            for (let city = 0; city < n; city++) {
                let best = 0;
                for (let nxt = 0; nxt < n; nxt++) {
                    if (nxt === city || flights[city][nxt] === 1) {
                        best = Math.max(best, days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp = curr;
        }

        return dp[0];
    }
}
```

```csharp
public class Solution {
    public int MaxVacationDays(int[][] flights, int[][] days) {
        int n = flights.Length, k = days[0].Length;
        int[] dp = new int[n];

        for (int week = k - 1; week >= 0; week--) {
            int[] curr = new int[n];
            for (int city = 0; city < n; city++) {
                int best = 0;
                for (int nxt = 0; nxt < n; nxt++) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = Math.Max(best, days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp = curr;
        }

        return dp[0];
    }
}
```

```go
func maxVacationDays(flights [][]int, days [][]int) int {
    n := len(flights)
    k := len(days[0])
    dp := make([]int, n)

    for week := k - 1; week >= 0; week-- {
        curr := make([]int, n)
        for city := 0; city < n; city++ {
            best := 0
            for nxt := 0; nxt < n; nxt++ {
                if nxt == city || flights[city][nxt] == 1 {
                    val := days[nxt][week] + dp[nxt]
                    if val > best {
                        best = val
                    }
                }
            }
            curr[city] = best
        }
        dp = curr
    }

    return dp[0]
}
```

```kotlin
class Solution {
    fun maxVacationDays(flights: Array<IntArray>, days: Array<IntArray>): Int {
        val n = flights.size
        val k = days[0].size
        var dp = IntArray(n)

        for (week in k - 1 downTo 0) {
            val curr = IntArray(n)
            for (city in 0 until n) {
                var best = 0
                for (nxt in 0 until n) {
                    if (nxt == city || flights[city][nxt] == 1) {
                        best = maxOf(best, days[nxt][week] + dp[nxt])
                    }
                }
                curr[city] = best
            }
            dp = curr
        }

        return dp[0]
    }
}
```

```swift
class Solution {
    func maxVacationDays(_ flights: [[Int]], _ days: [[Int]]) -> Int {
        let n = flights.count
        let k = days[0].count
        var dp = Array(repeating: 0, count: n)

        for week in stride(from: k - 1, through: 0, by: -1) {
            var curr = Array(repeating: 0, count: n)
            for city in 0..<n {
                var best = 0
                for nxt in 0..<n {
                    if nxt == city || flights[city][nxt] == 1 {
                        best = max(best, days[nxt][week] + dp[nxt])
                    }
                }
                curr[city] = best
            }
            dp = curr
        }

        return dp[0]
    }
}
```

```rust
impl Solution {
    pub fn max_vacation_days(flights: Vec<Vec<i32>>, days: Vec<Vec<i32>>) -> i32 {
        let n = flights.len();
        let k = days[0].len();
        let mut dp = vec![0; n];

        for week in (0..k).rev() {
            let mut curr = vec![0; n];
            for city in 0..n {
                let mut best = 0;
                for nxt in 0..n {
                    if nxt == city || flights[city][nxt] == 1 {
                        best = best.max(days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp = curr;
        }

        dp[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} flights
     * @param {number[][]} days
     * @return {number}
     */
    maxVacationDays(flights: number[][], days: number[][]): number {
        const n = flights.length;
        const k = days[0].length;
        let dp: number[] = new Array(n).fill(0);

        for (let week = k - 1; week >= 0; week--) {
            const curr: number[] = new Array(n).fill(0);
            for (let city = 0; city < n; city++) {
                let best = 0;
                for (let nxt = 0; nxt < n; nxt++) {
                    if (nxt === city || flights[city][nxt] === 1) {
                        best = Math.max(best, days[nxt][week] + dp[nxt]);
                    }
                }
                curr[city] = best;
            }
            dp = curr;
        }

        return dp[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \cdot k)$
- Space complexity: $O(n)$

> Where $n$ is the number of cities and $k$ is the number of weeks.

---

## Common Pitfalls

### Forgetting You Can Fly Before Week 0

A frequent mistake is assuming you must spend week `0` in city `0` and only start taking flights on week `1`. Because you begin in city `0` on Monday morning of week `0`, you are allowed to take one direct flight from city `0` before collecting week `0`'s vacation days.

### Forgetting You Can Stay in the Same City

Every diagonal entry of `flights` is `0` (`flights[i][i] == 0`), so checking only `flights[city][nxt] == 1` mistakenly forbids staying put. Always allow `nxt == city` alongside `flights[city][nxt] == 1` in your transition check.

### Treating Unreachable Cities as Valid Starting Points

If you implement a forward DP from week `0` to `k - 1` and initialize every city in `dp` to `0`, cities with no valid flight path from city `0` will incorrectly accumulate vacation days. Either mark unreachable cities with a negative sentinel (such as `-1`) and skip them during transitions, or build the DP backward from week `k - 1` down to `0` and return `dp[0]`.
