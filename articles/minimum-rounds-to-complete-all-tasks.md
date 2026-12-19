## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how many tasks share each difficulty level
- **Dynamic Programming (Tabulation)** - Building the answer for a count from the answers for smaller counts
- **Greedy Algorithms** - Using as many groups of three as possible
- **Ceiling Division** - Computing $\lceil c / 3 \rceil$ with integer arithmetic

---

## 1. Dynamic Programming

### Intuition

Tasks of different difficulty levels never mix, because every round uses tasks of one level. So the answer is the sum, over each level, of the minimum rounds needed to finish that many tasks. If any level can't be finished, the answer is `-1`.

For a level with `c` tasks, let `dp[c]` be the minimum number of rounds to finish exactly `c` tasks. A round takes `2` or `3` tasks, so:

- `dp[0] = 0`.
- `dp[1]` is impossible, since a round needs at least two tasks.
- For `c >= 2`: `dp[c] = 1 + min(dp[c - 2], dp[c - 3])`, where `dp[c - 3]` only applies when `c >= 3`.

We count each level with a hash map, build the table once up to the largest count, and add up the entries.

### Algorithm

1. Count the occurrences of each difficulty level in a hash map.
2. Let `maxCount` be the largest count. Create `dp` of size `maxCount + 1` filled with infinity, and set `dp[0] = 0`.
3. For each `c` from `2` to `maxCount`:
    - Start with `best = dp[c - 2]`.
    - If `c >= 3`, set `best = min(best, dp[c - 3])`.
    - Set `dp[c] = best + 1`.
4. For each count `c` in the map:
    - If `dp[c]` is infinity, return `-1`.
    - Otherwise add `dp[c]` to the result.
5. Return the result.

::tabs-start

```python
class Solution:
    def minimumRounds(self, tasks: List[int]) -> int:
        count = Counter(tasks)
        max_count = max(count.values())

        dp = [float('inf')] * (max_count + 1)
        dp[0] = 0
        for c in range(2, max_count + 1):
            best = dp[c - 2]
            if c >= 3:
                best = min(best, dp[c - 3])
            dp[c] = best + 1

        res = 0
        for c in count.values():
            if dp[c] == float('inf'):
                return -1
            res += dp[c]

        return res
```

```java
public class Solution {
    public int minimumRounds(int[] tasks) {
        Map<Integer, Integer> count = new HashMap<>();
        int maxCount = 0;
        for (int t : tasks) {
            int c = count.merge(t, 1, Integer::sum);
            maxCount = Math.max(maxCount, c);
        }

        int INF = 1_000_000_000;
        int[] dp = new int[maxCount + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        for (int c = 2; c <= maxCount; c++) {
            int best = dp[c - 2];
            if (c >= 3) {
                best = Math.min(best, dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        int res = 0;
        for (int c : count.values()) {
            if (dp[c] >= INF) {
                return -1;
            }
            res += dp[c];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumRounds(vector<int>& tasks) {
        unordered_map<int, int> count;
        int maxCount = 0;
        for (int t : tasks) {
            maxCount = max(maxCount, ++count[t]);
        }

        const int INF = 1000000000;
        vector<int> dp(maxCount + 1, INF);
        dp[0] = 0;
        for (int c = 2; c <= maxCount; c++) {
            int best = dp[c - 2];
            if (c >= 3) {
                best = min(best, dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        int res = 0;
        for (auto& [level, c] : count) {
            if (dp[c] >= INF) {
                return -1;
            }
            res += dp[c];
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} tasks
     * @return {number}
     */
    minimumRounds(tasks) {
        const count = new Map();
        let maxCount = 0;
        for (const t of tasks) {
            const c = (count.get(t) || 0) + 1;
            count.set(t, c);
            maxCount = Math.max(maxCount, c);
        }

        const dp = new Array(maxCount + 1).fill(Infinity);
        dp[0] = 0;
        for (let c = 2; c <= maxCount; c++) {
            let best = dp[c - 2];
            if (c >= 3) {
                best = Math.min(best, dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        let res = 0;
        for (const c of count.values()) {
            if (dp[c] === Infinity) {
                return -1;
            }
            res += dp[c];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumRounds(int[] tasks) {
        Dictionary<int, int> count = new Dictionary<int, int>();
        int maxCount = 0;
        foreach (int t in tasks) {
            count[t] = count.GetValueOrDefault(t, 0) + 1;
            maxCount = Math.Max(maxCount, count[t]);
        }

        int INF = 1_000_000_000;
        int[] dp = new int[maxCount + 1];
        Array.Fill(dp, INF);
        dp[0] = 0;
        for (int c = 2; c <= maxCount; c++) {
            int best = dp[c - 2];
            if (c >= 3) {
                best = Math.Min(best, dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        int res = 0;
        foreach (int c in count.Values) {
            if (dp[c] >= INF) {
                return -1;
            }
            res += dp[c];
        }

        return res;
    }
}
```

```go
func minimumRounds(tasks []int) int {
    count := make(map[int]int)
    maxCount := 0
    for _, t := range tasks {
        count[t]++
        if count[t] > maxCount {
            maxCount = count[t]
        }
    }

    inf := 1000000000
    dp := make([]int, maxCount+1)
    for i := range dp {
        dp[i] = inf
    }
    dp[0] = 0
    for c := 2; c <= maxCount; c++ {
        best := dp[c-2]
        if c >= 3 && dp[c-3] < best {
            best = dp[c-3]
        }
        dp[c] = best + 1
    }

    res := 0
    for _, c := range count {
        if dp[c] >= inf {
            return -1
        }
        res += dp[c]
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumRounds(tasks: IntArray): Int {
        val count = HashMap<Int, Int>()
        var maxCount = 0
        for (t in tasks) {
            val c = (count[t] ?: 0) + 1
            count[t] = c
            maxCount = maxOf(maxCount, c)
        }

        val inf = 1_000_000_000
        val dp = IntArray(maxCount + 1) { inf }
        dp[0] = 0
        for (c in 2..maxCount) {
            var best = dp[c - 2]
            if (c >= 3) {
                best = minOf(best, dp[c - 3])
            }
            dp[c] = best + 1
        }

        var res = 0
        for (c in count.values) {
            if (dp[c] >= inf) {
                return -1
            }
            res += dp[c]
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumRounds(_ tasks: [Int]) -> Int {
        var count = [Int: Int]()
        var maxCount = 0
        for t in tasks {
            count[t, default: 0] += 1
            maxCount = max(maxCount, count[t]!)
        }

        let inf = 1_000_000_000
        var dp = Array(repeating: inf, count: maxCount + 1)
        dp[0] = 0
        var c = 2
        while c <= maxCount {
            var best = dp[c - 2]
            if c >= 3 {
                best = min(best, dp[c - 3])
            }
            dp[c] = best + 1
            c += 1
        }

        var res = 0
        for c in count.values {
            if dp[c] >= inf {
                return -1
            }
            res += dp[c]
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_rounds(tasks: Vec<i32>) -> i32 {
        let mut count: HashMap<i32, usize> = HashMap::new();
        let mut max_count = 0;
        for &t in &tasks {
            let c = count.entry(t).or_insert(0);
            *c += 1;
            max_count = max_count.max(*c);
        }

        let inf = 1_000_000_000;
        let mut dp = vec![inf; max_count + 1];
        dp[0] = 0;
        for c in 2..=max_count {
            let mut best = dp[c - 2];
            if c >= 3 {
                best = best.min(dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        let mut res = 0;
        for &c in count.values() {
            if dp[c] >= inf {
                return -1;
            }
            res += dp[c];
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} tasks
     * @return {number}
     */
    minimumRounds(tasks: number[]): number {
        const count = new Map<number, number>();
        let maxCount = 0;
        for (const t of tasks) {
            const c = (count.get(t) || 0) + 1;
            count.set(t, c);
            maxCount = Math.max(maxCount, c);
        }

        const dp: number[] = new Array(maxCount + 1).fill(Infinity);
        dp[0] = 0;
        for (let c = 2; c <= maxCount; c++) {
            let best = dp[c - 2];
            if (c >= 3) {
                best = Math.min(best, dp[c - 3]);
            }
            dp[c] = best + 1;
        }

        let res = 0;
        for (const c of count.values()) {
            if (dp[c] === Infinity) {
                return -1;
            }
            res += dp[c];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `tasks`.

---

## 2. Greedy (Math)

### Intuition

The DP table has a clear pattern. Every count `c >= 2` can be finished, and the cheapest plan uses as many rounds of `3` as possible. Only a count of exactly `1` is impossible.

Why does ceiling division work? Write `c = 3q + r` with `r` in `{0, 1, 2}`:

- `r = 0`: `q` rounds of three.
- `r = 2`: `q` rounds of three plus one round of two, which is `q + 1` rounds.
- `r = 1` with `q >= 1`: replace one round of three with two rounds of two (`3 + 1 = 2 + 2`), which is again `q + 1` rounds.

In every case the answer is $\lceil c / 3 \rceil$, and no plan can do better because a round finishes at most three tasks. So for each level we return `-1` if `c == 1` and otherwise add `(c + 2) / 3`.

### Algorithm

1. Count the occurrences of each difficulty level in a hash map.
2. For each count `c`:
    - If `c == 1`, return `-1`.
    - Otherwise add `(c + 2) / 3` (integer division) to the result.
3. Return the result.

::tabs-start

```python
class Solution:
    def minimumRounds(self, tasks: List[int]) -> int:
        res = 0
        for count in Counter(tasks).values():
            if count == 1:
                return -1
            res += (count + 2) // 3
        return res
```

```java
public class Solution {
    public int minimumRounds(int[] tasks) {
        Map<Integer, Integer> count = new HashMap<>();
        for (int t : tasks) {
            count.merge(t, 1, Integer::sum);
        }

        int res = 0;
        for (int c : count.values()) {
            if (c == 1) {
                return -1;
            }
            res += (c + 2) / 3;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumRounds(vector<int>& tasks) {
        unordered_map<int, int> count;
        for (int t : tasks) {
            count[t]++;
        }

        int res = 0;
        for (auto& [level, c] : count) {
            if (c == 1) {
                return -1;
            }
            res += (c + 2) / 3;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} tasks
     * @return {number}
     */
    minimumRounds(tasks) {
        const count = new Map();
        for (const t of tasks) {
            count.set(t, (count.get(t) || 0) + 1);
        }

        let res = 0;
        for (const c of count.values()) {
            if (c === 1) {
                return -1;
            }
            res += Math.floor((c + 2) / 3);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumRounds(int[] tasks) {
        Dictionary<int, int> count = new Dictionary<int, int>();
        foreach (int t in tasks) {
            count[t] = count.GetValueOrDefault(t, 0) + 1;
        }

        int res = 0;
        foreach (int c in count.Values) {
            if (c == 1) {
                return -1;
            }
            res += (c + 2) / 3;
        }

        return res;
    }
}
```

```go
func minimumRounds(tasks []int) int {
    count := make(map[int]int)
    for _, t := range tasks {
        count[t]++
    }

    res := 0
    for _, c := range count {
        if c == 1 {
            return -1
        }
        res += (c + 2) / 3
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumRounds(tasks: IntArray): Int {
        val count = HashMap<Int, Int>()
        for (t in tasks) {
            count[t] = (count[t] ?: 0) + 1
        }

        var res = 0
        for (c in count.values) {
            if (c == 1) {
                return -1
            }
            res += (c + 2) / 3
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumRounds(_ tasks: [Int]) -> Int {
        var count = [Int: Int]()
        for t in tasks {
            count[t, default: 0] += 1
        }

        var res = 0
        for c in count.values {
            if c == 1 {
                return -1
            }
            res += (c + 2) / 3
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_rounds(tasks: Vec<i32>) -> i32 {
        let mut count: HashMap<i32, i32> = HashMap::new();
        for &t in &tasks {
            *count.entry(t).or_insert(0) += 1;
        }

        let mut res = 0;
        for &c in count.values() {
            if c == 1 {
                return -1;
            }
            res += (c + 2) / 3;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} tasks
     * @return {number}
     */
    minimumRounds(tasks: number[]): number {
        const count = new Map<number, number>();
        for (const t of tasks) {
            count.set(t, (count.get(t) || 0) + 1);
        }

        let res = 0;
        for (const c of count.values()) {
            if (c === 1) {
                return -1;
            }
            res += Math.floor((c + 2) / 3);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `tasks`.

---

## Common Pitfalls

### Mixing Difficulty Levels in One Round

Every task in a round must have the same difficulty, so counts are independent. Computing something like `len(tasks) / 3` over the whole array ignores this and gives wrong answers. Group by level first, then solve each group on its own.

### Treating a Count of 1 as Solvable

A level with a single task can never be finished, because a round needs two or three tasks of that level. Check `c == 1` for every level, and return `-1` for the whole input as soon as one is found. Counts of `2` and above are always possible.

### Using Floor Division Instead of Ceiling

For `c = 4`, `c / 3` is `1`, but one round can't finish four tasks. The right answer is `2` (two rounds of two). Use `(c + 2) / 3` for the ceiling. Using the remainder alone (`r = 1` means impossible) is also wrong, since `4` and `7` can be split as `2 + 2` and `3 + 2 + 2`.
