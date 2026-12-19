## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Building the answer for `i` laps from answers for fewer laps
- **Exponential Growth** - Seeing that a lap time that multiplies by at least `2` each lap quickly becomes too large to keep using
- **Preprocessing** - Collapsing many options into one best value per lap count so the main loop stays small

---

## 1. Dynamic Programming Over Every Tire

### Intuition

Split the race into runs. A run is a stretch of consecutive laps on one tire, and between two runs we pay `changeTime`. If `dp[i]` is the fewest seconds to finish `i` laps, then the last run covers `j` laps on some tire, so `dp[i] = dp[i - j] + changeTime + (time of j laps on that tire)`.

Charging `changeTime` for every run, including the first, overcounts by exactly one change. We fix that by setting `dp[0] = -changeTime`.

A tire is never worth keeping once a single lap costs more than `f + changeTime`: swapping to a fresh tire pays `changeTime + f`, which would be cheaper than that lap. Because each lap is at least twice as long as the previous one, a run is at most about $\log_2(\text{changeTime} + 1) + 1$ laps long, roughly `17`.

This version tries every tire for every `i`, which is correct but slow when there are many tires.

### Algorithm

1. Create `dp` of size `numLaps + 1` filled with a large value, and set `dp[0] = -changeTime`.
2. For each `i` from `1` to `numLaps`:
    - For each tire `[f, r]`, start with `lap = f` and `total = 0`.
    - For `j = 1, 2, ...` while `j <= i` and `lap <= f + changeTime`:
        - Add `lap` to `total` (the time for `j` laps on this tire).
        - Update `dp[i] = min(dp[i], dp[i - j] + changeTime + total)`.
        - Multiply `lap` by `r`.
3. Return `dp[numLaps]`.

::tabs-start

```python
class Solution:
    def minimumFinishTime(self, tires: List[List[int]], changeTime: int, numLaps: int) -> int:
        INF = 10**18
        dp = [INF] * (numLaps + 1)
        dp[0] = -changeTime

        for i in range(1, numLaps + 1):
            for f, r in tires:
                lap, total = f, 0
                for j in range(1, i + 1):
                    if lap > f + changeTime:
                        break
                    total += lap
                    dp[i] = min(dp[i], dp[i - j] + changeTime + total)
                    lap *= r

        return dp[numLaps]
```

```java
public class Solution {
    public int minimumFinishTime(int[][] tires, int changeTime, int numLaps) {
        long[] dp = new long[numLaps + 1];
        Arrays.fill(dp, Long.MAX_VALUE);
        dp[0] = -changeTime;

        for (int i = 1; i <= numLaps; i++) {
            for (int[] tire : tires) {
                long f = tire[0];
                long r = tire[1];
                long lap = f;
                long total = 0;
                for (int j = 1; j <= i && lap <= f + changeTime; j++) {
                    total += lap;
                    dp[i] = Math.min(dp[i], dp[i - j] + changeTime + total);
                    lap *= r;
                }
            }
        }

        return (int) dp[numLaps];
    }
}
```

```cpp
class Solution {
public:
    int minimumFinishTime(vector<vector<int>>& tires, int changeTime, int numLaps) {
        vector<long long> dp(numLaps + 1, LLONG_MAX);
        dp[0] = -changeTime;

        for (int i = 1; i <= numLaps; i++) {
            for (const auto& tire : tires) {
                long long f = tire[0];
                long long r = tire[1];
                long long lap = f;
                long long total = 0;
                for (int j = 1; j <= i && lap <= f + changeTime; j++) {
                    total += lap;
                    dp[i] = min(dp[i], dp[i - j] + changeTime + total);
                    lap *= r;
                }
            }
        }

        return (int) dp[numLaps];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} tires
     * @param {number} changeTime
     * @param {number} numLaps
     * @return {number}
     */
    minimumFinishTime(tires, changeTime, numLaps) {
        const dp = new Array(numLaps + 1).fill(Infinity);
        dp[0] = -changeTime;

        for (let i = 1; i <= numLaps; i++) {
            for (const [f, r] of tires) {
                let lap = f;
                let total = 0;
                for (let j = 1; j <= i && lap <= f + changeTime; j++) {
                    total += lap;
                    dp[i] = Math.min(dp[i], dp[i - j] + changeTime + total);
                    lap *= r;
                }
            }
        }

        return dp[numLaps];
    }
}
```

```csharp
public class Solution {
    public int MinimumFinishTime(int[][] tires, int changeTime, int numLaps) {
        long[] dp = new long[numLaps + 1];
        Array.Fill(dp, long.MaxValue);
        dp[0] = -changeTime;

        for (int i = 1; i <= numLaps; i++) {
            foreach (int[] tire in tires) {
                long f = tire[0];
                long r = tire[1];
                long lap = f;
                long total = 0;
                for (int j = 1; j <= i && lap <= f + changeTime; j++) {
                    total += lap;
                    dp[i] = Math.Min(dp[i], dp[i - j] + changeTime + total);
                    lap *= r;
                }
            }
        }

        return (int) dp[numLaps];
    }
}
```

```go
func minimumFinishTime(tires [][]int, changeTime int, numLaps int) int {
    dp := make([]int, numLaps+1)
    for i := range dp {
        dp[i] = math.MaxInt64
    }
    dp[0] = -changeTime

    for i := 1; i <= numLaps; i++ {
        for _, tire := range tires {
            f, r := tire[0], tire[1]
            lap, total := f, 0
            for j := 1; j <= i && lap <= f+changeTime; j++ {
                total += lap
                dp[i] = min(dp[i], dp[i-j]+changeTime+total)
                lap *= r
            }
        }
    }

    return dp[numLaps]
}
```

```kotlin
class Solution {
    fun minimumFinishTime(tires: Array<IntArray>, changeTime: Int, numLaps: Int): Int {
        val dp = LongArray(numLaps + 1) { Long.MAX_VALUE }
        dp[0] = -changeTime.toLong()

        for (i in 1..numLaps) {
            for (tire in tires) {
                val f = tire[0].toLong()
                val r = tire[1].toLong()
                var lap = f
                var total = 0L
                var j = 1
                while (j <= i && lap <= f + changeTime) {
                    total += lap
                    dp[i] = minOf(dp[i], dp[i - j] + changeTime + total)
                    lap *= r
                    j++
                }
            }
        }

        return dp[numLaps].toInt()
    }
}
```

```swift
class Solution {
    func minimumFinishTime(_ tires: [[Int]], _ changeTime: Int, _ numLaps: Int) -> Int {
        var dp = Array(repeating: Int.max, count: numLaps + 1)
        dp[0] = -changeTime

        for i in 1...numLaps {
            for tire in tires {
                let f = tire[0]
                let r = tire[1]
                var lap = f
                var total = 0
                var j = 1
                while j <= i && lap <= f + changeTime {
                    total += lap
                    dp[i] = min(dp[i], dp[i - j] + changeTime + total)
                    lap *= r
                    j += 1
                }
            }
        }

        return dp[numLaps]
    }
}
```

```rust
impl Solution {
    pub fn minimum_finish_time(tires: Vec<Vec<i32>>, change_time: i32, num_laps: i32) -> i32 {
        let laps_total = num_laps as usize;
        let change = change_time as i64;
        let mut dp = vec![i64::MAX; laps_total + 1];
        dp[0] = -change;

        for i in 1..=laps_total {
            for tire in &tires {
                let (f, r) = (tire[0] as i64, tire[1] as i64);
                let (mut lap, mut total) = (f, 0i64);
                let mut j = 1;
                while j <= i && lap <= f + change {
                    total += lap;
                    dp[i] = dp[i].min(dp[i - j] + change + total);
                    lap *= r;
                    j += 1;
                }
            }
        }

        dp[laps_total] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} tires
     * @param {number} changeTime
     * @param {number} numLaps
     * @return {number}
     */
    minimumFinishTime(
        tires: number[][],
        changeTime: number,
        numLaps: number,
    ): number {
        const dp: number[] = new Array(numLaps + 1).fill(Infinity);
        dp[0] = -changeTime;

        for (let i = 1; i <= numLaps; i++) {
            for (const [f, r] of tires) {
                let lap = f;
                let total = 0;
                for (let j = 1; j <= i && lap <= f + changeTime; j++) {
                    total += lap;
                    dp[i] = Math.min(dp[i], dp[i - j] + changeTime + total);
                    lap *= r;
                }
            }
        }

        return dp[numLaps];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\text{numLaps} \cdot m \cdot \log(\text{changeTime}))$
- Space complexity: $O(\text{numLaps})$

> Where $m$ is the number of tires, $\text{numLaps}$ is the number of laps and $\text{changeTime}$ is the time to change tires. A run never exceeds $O(\log(\text{changeTime}))$ laps, because every lap takes at least twice as long as the one before.

---

## 2. Dynamic Programming With Best Run Per Length

### Intuition

The inner work in the first approach repeats for every `i`: it asks each tire how long `j` laps take, but that answer does not depend on `i`. So compute it once. For each run length `j`, `best[j]` is the smallest time any single tire needs for `j` consecutive laps.

Each tire contributes at most about `17` entries to `best`, since we stop as soon as a lap would cost more than `f + changeTime`. After that, tires are out of the picture and `dp[i] = min(dp[i - j] + changeTime + best[j])` only looks at run lengths `j` where `best[j]` exists. As soon as `best[j]` is missing, every longer `j` is missing too, so we can stop.

### Algorithm

1. Create `best` of size `numLaps + 1` filled with a large value.
2. For each tire `[f, r]`:
    - Start with `lap = f` and `total = 0`.
    - For `laps = 1, 2, ...` while `laps <= numLaps` and `lap <= f + changeTime`, add `lap` to `total`, set `best[laps] = min(best[laps], total)`, then multiply `lap` by `r`.
3. Create `dp` with `dp[0] = -changeTime` and every other entry large.
4. For each `i` from `1` to `numLaps`, and for `j` from `1` to `i` while `best[j]` exists:
    - Update `dp[i] = min(dp[i], dp[i - j] + changeTime + best[j])`.
5. Return `dp[numLaps]`.

::tabs-start

```python
class Solution:
    def minimumFinishTime(self, tires: List[List[int]], changeTime: int, numLaps: int) -> int:
        INF = 10**18
        best = [INF] * (numLaps + 1)
        for f, r in tires:
            lap, total = f, 0
            for laps in range(1, numLaps + 1):
                if lap > f + changeTime:
                    break
                total += lap
                best[laps] = min(best[laps], total)
                lap *= r

        dp = [INF] * (numLaps + 1)
        dp[0] = -changeTime
        for i in range(1, numLaps + 1):
            for j in range(1, i + 1):
                if best[j] == INF:
                    break
                dp[i] = min(dp[i], dp[i - j] + changeTime + best[j])

        return dp[numLaps]
```

```java
public class Solution {
    public int minimumFinishTime(int[][] tires, int changeTime, int numLaps) {
        long[] best = new long[numLaps + 1];
        Arrays.fill(best, Long.MAX_VALUE);
        for (int[] tire : tires) {
            long f = tire[0];
            long r = tire[1];
            long lap = f;
            long total = 0;
            for (int laps = 1; laps <= numLaps && lap <= f + changeTime; laps++) {
                total += lap;
                best[laps] = Math.min(best[laps], total);
                lap *= r;
            }
        }

        long[] dp = new long[numLaps + 1];
        Arrays.fill(dp, Long.MAX_VALUE);
        dp[0] = -changeTime;
        for (int i = 1; i <= numLaps; i++) {
            for (int j = 1; j <= i && best[j] != Long.MAX_VALUE; j++) {
                dp[i] = Math.min(dp[i], dp[i - j] + changeTime + best[j]);
            }
        }

        return (int) dp[numLaps];
    }
}
```

```cpp
class Solution {
public:
    int minimumFinishTime(vector<vector<int>>& tires, int changeTime, int numLaps) {
        vector<long long> best(numLaps + 1, LLONG_MAX);
        for (const auto& tire : tires) {
            long long f = tire[0];
            long long r = tire[1];
            long long lap = f;
            long long total = 0;
            for (int laps = 1; laps <= numLaps && lap <= f + changeTime; laps++) {
                total += lap;
                best[laps] = min(best[laps], total);
                lap *= r;
            }
        }

        vector<long long> dp(numLaps + 1, LLONG_MAX);
        dp[0] = -changeTime;
        for (int i = 1; i <= numLaps; i++) {
            for (int j = 1; j <= i && best[j] != LLONG_MAX; j++) {
                dp[i] = min(dp[i], dp[i - j] + changeTime + best[j]);
            }
        }

        return (int) dp[numLaps];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} tires
     * @param {number} changeTime
     * @param {number} numLaps
     * @return {number}
     */
    minimumFinishTime(tires, changeTime, numLaps) {
        const best = new Array(numLaps + 1).fill(Infinity);
        for (const [f, r] of tires) {
            let lap = f;
            let total = 0;
            for (let laps = 1; laps <= numLaps && lap <= f + changeTime; laps++) {
                total += lap;
                best[laps] = Math.min(best[laps], total);
                lap *= r;
            }
        }

        const dp = new Array(numLaps + 1).fill(Infinity);
        dp[0] = -changeTime;
        for (let i = 1; i <= numLaps; i++) {
            for (let j = 1; j <= i && best[j] !== Infinity; j++) {
                dp[i] = Math.min(dp[i], dp[i - j] + changeTime + best[j]);
            }
        }

        return dp[numLaps];
    }
}
```

```csharp
public class Solution {
    public int MinimumFinishTime(int[][] tires, int changeTime, int numLaps) {
        long[] best = new long[numLaps + 1];
        Array.Fill(best, long.MaxValue);
        foreach (int[] tire in tires) {
            long f = tire[0];
            long r = tire[1];
            long lap = f;
            long total = 0;
            for (int laps = 1; laps <= numLaps && lap <= f + changeTime; laps++) {
                total += lap;
                best[laps] = Math.Min(best[laps], total);
                lap *= r;
            }
        }

        long[] dp = new long[numLaps + 1];
        Array.Fill(dp, long.MaxValue);
        dp[0] = -changeTime;
        for (int i = 1; i <= numLaps; i++) {
            for (int j = 1; j <= i && best[j] != long.MaxValue; j++) {
                dp[i] = Math.Min(dp[i], dp[i - j] + changeTime + best[j]);
            }
        }

        return (int) dp[numLaps];
    }
}
```

```go
func minimumFinishTime(tires [][]int, changeTime int, numLaps int) int {
    best := make([]int, numLaps+1)
    for i := range best {
        best[i] = math.MaxInt64
    }
    for _, tire := range tires {
        f, r := tire[0], tire[1]
        lap, total := f, 0
        for laps := 1; laps <= numLaps && lap <= f+changeTime; laps++ {
            total += lap
            best[laps] = min(best[laps], total)
            lap *= r
        }
    }

    dp := make([]int, numLaps+1)
    dp[0] = -changeTime
    for i := 1; i <= numLaps; i++ {
        dp[i] = math.MaxInt64
        for j := 1; j <= i && best[j] != math.MaxInt64; j++ {
            dp[i] = min(dp[i], dp[i-j]+changeTime+best[j])
        }
    }

    return dp[numLaps]
}
```

```kotlin
class Solution {
    fun minimumFinishTime(tires: Array<IntArray>, changeTime: Int, numLaps: Int): Int {
        val best = LongArray(numLaps + 1) { Long.MAX_VALUE }
        for (tire in tires) {
            val f = tire[0].toLong()
            val r = tire[1].toLong()
            var lap = f
            var total = 0L
            var laps = 1
            while (laps <= numLaps && lap <= f + changeTime) {
                total += lap
                best[laps] = minOf(best[laps], total)
                lap *= r
                laps++
            }
        }

        val dp = LongArray(numLaps + 1) { Long.MAX_VALUE }
        dp[0] = -changeTime.toLong()
        for (i in 1..numLaps) {
            var j = 1
            while (j <= i && best[j] != Long.MAX_VALUE) {
                dp[i] = minOf(dp[i], dp[i - j] + changeTime + best[j])
                j++
            }
        }

        return dp[numLaps].toInt()
    }
}
```

```swift
class Solution {
    func minimumFinishTime(_ tires: [[Int]], _ changeTime: Int, _ numLaps: Int) -> Int {
        var best = Array(repeating: Int.max, count: numLaps + 1)
        for tire in tires {
            let f = tire[0]
            let r = tire[1]
            var lap = f
            var total = 0
            var laps = 1
            while laps <= numLaps && lap <= f + changeTime {
                total += lap
                best[laps] = min(best[laps], total)
                lap *= r
                laps += 1
            }
        }

        var dp = Array(repeating: Int.max, count: numLaps + 1)
        dp[0] = -changeTime
        for i in 1...numLaps {
            var j = 1
            while j <= i && best[j] != Int.max {
                dp[i] = min(dp[i], dp[i - j] + changeTime + best[j])
                j += 1
            }
        }

        return dp[numLaps]
    }
}
```

```rust
impl Solution {
    pub fn minimum_finish_time(tires: Vec<Vec<i32>>, change_time: i32, num_laps: i32) -> i32 {
        let laps_total = num_laps as usize;
        let change = change_time as i64;
        let mut best = vec![i64::MAX; laps_total + 1];
        for tire in &tires {
            let (f, r) = (tire[0] as i64, tire[1] as i64);
            let (mut lap, mut total) = (f, 0i64);
            let mut laps = 1;
            while laps <= laps_total && lap <= f + change {
                total += lap;
                best[laps] = best[laps].min(total);
                lap *= r;
                laps += 1;
            }
        }

        let mut dp = vec![i64::MAX; laps_total + 1];
        dp[0] = -change;
        for i in 1..=laps_total {
            for j in 1..=i {
                if best[j] == i64::MAX {
                    break;
                }
                dp[i] = dp[i].min(dp[i - j] + change + best[j]);
            }
        }

        dp[laps_total] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} tires
     * @param {number} changeTime
     * @param {number} numLaps
     * @return {number}
     */
    minimumFinishTime(
        tires: number[][],
        changeTime: number,
        numLaps: number,
    ): number {
        const best: number[] = new Array(numLaps + 1).fill(Infinity);
        for (const [f, r] of tires) {
            let lap = f;
            let total = 0;
            for (let laps = 1; laps <= numLaps && lap <= f + changeTime; laps++) {
                total += lap;
                best[laps] = Math.min(best[laps], total);
                lap *= r;
            }
        }

        const dp: number[] = new Array(numLaps + 1).fill(Infinity);
        dp[0] = -changeTime;
        for (let i = 1; i <= numLaps; i++) {
            for (let j = 1; j <= i && best[j] !== Infinity; j++) {
                dp[i] = Math.min(dp[i], dp[i - j] + changeTime + best[j]);
            }
        }

        return dp[numLaps];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \cdot \log(\text{changeTime}) + \text{numLaps} \cdot \log(\text{changeTime}))$
- Space complexity: $O(\text{numLaps})$

> Where $m$ is the number of tires, $\text{numLaps}$ is the number of laps and $\text{changeTime}$ is the time to change tires. Each tire fills at most $O(\log(\text{changeTime}))$ entries of `best`, and `best[j]` is missing for every $j$ beyond that, so the inner loop of the DP also stops after $O(\log(\text{changeTime}))$ steps.

---

## Common Pitfalls

### Overflowing While Growing the Lap Time

The lap time is multiplied by `r` each lap, and `r` can be as large as `10^5`. Even though we stop once a lap exceeds `f + changeTime`, the last multiplication can reach about `10^10` (for example with `f = r = 10^5`), which does not fit in a 32-bit integer. Use a 64-bit type for the lap time.

### Counting the First Tire as a Change

Every run is charged `changeTime` in the recurrence, but you do not pay to put on the very first tire. Starting `dp[0]` at `0` overcounts by one change, so start it at `-changeTime` (or subtract `changeTime` from the final answer).

### Letting a Tire Run Too Long

Without a cutoff, you would compute a tire's time for up to `numLaps` laps, and the values explode. A lap that costs more than `f + changeTime` is never worth keeping, since a fresh tire would be faster even after paying for the swap. Stopping there keeps each run to about `17` laps and keeps the numbers small.
