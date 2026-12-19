## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arrays** - Scanning a row of values and grouping consecutive elements that satisfy a condition
- **Sorting** - Ordering the distinct bloom days so candidate answers can be tried from smallest to largest
- **Binary Search on the Answer** - Searching a range of possible values when a yes/no check changes from `false` to `true` exactly once

---

## 1. Brute Force (Try Every Bloom Day)

### Intuition

The answer must be one of the values in `bloomDay`, because the set of open flowers only changes on those days. So we can try the bloom days in increasing order and ask: on this day, can we form `m` bouquets?

To answer that, walk through the row and keep a counter of consecutive open flowers. When the counter reaches `k`, one bouquet is complete, so we count it and reset the counter. When we hit a closed flower, the run is broken and the counter resets to `0`. The first day that gives at least `m` bouquets is the answer.

If the garden has fewer than `m * k` flowers, no day works. We compare `m > n / k` using integer division instead of multiplying, which avoids overflow since `m * k` can reach $10^{11}$.

### Algorithm

1. If `m > n / k`, return `-1`.
2. Sort the bloom days in increasing order (repeated days can be skipped).
3. For each day `d` in that order:
    - Set `bouquets = 0` and `run = 0`.
    - For each flower, if `bloomDay[i] <= d`, increment `run`. If `run == k`, increment `bouquets` and reset `run = 0`. If `bloomDay[i] > d`, reset `run = 0`.
    - If `bouquets >= m`, return `d`.
4. Return `-1`.

::tabs-start

```python
class Solution:
    def minDays(self, bloomDay: List[int], m: int, k: int) -> int:
        if m > len(bloomDay) // k:
            return -1

        for day in sorted(set(bloomDay)):
            bouquets = 0
            run = 0
            for b in bloomDay:
                if b <= day:
                    run += 1
                    if run == k:
                        bouquets += 1
                        run = 0
                else:
                    run = 0

            if bouquets >= m:
                return day

        return -1
```

```java
public class Solution {
    public int minDays(int[] bloomDay, int m, int k) {
        int n = bloomDay.length;
        if (m > n / k) {
            return -1;
        }

        int[] days = bloomDay.clone();
        Arrays.sort(days);

        for (int day : days) {
            int bouquets = 0;
            int run = 0;
            for (int b : bloomDay) {
                if (b <= day) {
                    run++;
                    if (run == k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if (bouquets >= m) {
                return day;
            }
        }

        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        if (m > n / k) {
            return -1;
        }

        vector<int> days = bloomDay;
        sort(days.begin(), days.end());

        for (int day : days) {
            int bouquets = 0;
            int run = 0;
            for (int b : bloomDay) {
                if (b <= day) {
                    run++;
                    if (run == k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if (bouquets >= m) {
                return day;
            }
        }

        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} bloomDay
     * @param {number} m
     * @param {number} k
     * @return {number}
     */
    minDays(bloomDay, m, k) {
        const n = bloomDay.length;
        if (m > Math.floor(n / k)) {
            return -1;
        }

        const days = [...bloomDay].sort((a, b) => a - b);

        for (const day of days) {
            let bouquets = 0;
            let run = 0;
            for (const b of bloomDay) {
                if (b <= day) {
                    run++;
                    if (run === k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if (bouquets >= m) {
                return day;
            }
        }

        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinDays(int[] bloomDay, int m, int k) {
        int n = bloomDay.Length;
        if (m > n / k) {
            return -1;
        }

        int[] days = (int[])bloomDay.Clone();
        Array.Sort(days);

        foreach (int day in days) {
            int bouquets = 0;
            int run = 0;
            foreach (int b in bloomDay) {
                if (b <= day) {
                    run++;
                    if (run == k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if (bouquets >= m) {
                return day;
            }
        }

        return -1;
    }
}
```

```go
func minDays(bloomDay []int, m int, k int) int {
    n := len(bloomDay)
    if m > n/k {
        return -1
    }

    days := make([]int, n)
    copy(days, bloomDay)
    sort.Ints(days)

    for _, day := range days {
        bouquets := 0
        run := 0
        for _, b := range bloomDay {
            if b <= day {
                run++
                if run == k {
                    bouquets++
                    run = 0
                }
            } else {
                run = 0
            }
        }

        if bouquets >= m {
            return day
        }
    }

    return -1
}
```

```kotlin
class Solution {
    fun minDays(bloomDay: IntArray, m: Int, k: Int): Int {
        val n = bloomDay.size
        if (m > n / k) {
            return -1
        }

        val days = bloomDay.sortedArray()

        for (day in days) {
            var bouquets = 0
            var run = 0
            for (b in bloomDay) {
                if (b <= day) {
                    run++
                    if (run == k) {
                        bouquets++
                        run = 0
                    }
                } else {
                    run = 0
                }
            }

            if (bouquets >= m) {
                return day
            }
        }

        return -1
    }
}
```

```swift
class Solution {
    func minDays(_ bloomDay: [Int], _ m: Int, _ k: Int) -> Int {
        let n = bloomDay.count
        if m > n / k {
            return -1
        }

        let days = bloomDay.sorted()

        for day in days {
            var bouquets = 0
            var run = 0
            for b in bloomDay {
                if b <= day {
                    run += 1
                    if run == k {
                        bouquets += 1
                        run = 0
                    }
                } else {
                    run = 0
                }
            }

            if bouquets >= m {
                return day
            }
        }

        return -1
    }
}
```

```rust
impl Solution {
    pub fn min_days(bloom_day: Vec<i32>, m: i32, k: i32) -> i32 {
        let n = bloom_day.len() as i32;
        if m > n / k {
            return -1;
        }

        let mut days = bloom_day.clone();
        days.sort();

        for &day in &days {
            let mut bouquets = 0;
            let mut run = 0;
            for &b in &bloom_day {
                if b <= day {
                    run += 1;
                    if run == k {
                        bouquets += 1;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if bouquets >= m {
                return day;
            }
        }

        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} bloomDay
     * @param {number} m
     * @param {number} k
     * @return {number}
     */
    minDays(bloomDay: number[], m: number, k: number): number {
        const n = bloomDay.length;
        if (m > Math.floor(n / k)) {
            return -1;
        }

        const days = [...bloomDay].sort((a, b) => a - b);

        for (const day of days) {
            let bouquets = 0;
            let run = 0;
            for (const b of bloomDay) {
                if (b <= day) {
                    run++;
                    if (run === k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }

            if (bouquets >= m) {
                return day;
            }
        }

        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `bloomDay`.

---

## 2. Binary Search on the Answer

### Intuition

The check "can we make `m` bouquets by day `d`?" is monotonic. If it works on day `d`, it also works on any later day, because flowers never close again. So the days split into a block of failures followed by a block of successes, and the answer is the first success.

That shape is exactly what binary search needs. We search between the earliest and the latest bloom day. For a middle day, we run the same linear scan as before. If it succeeds, the answer is `mid` or earlier, so we move the right end to `mid`. If it fails, we need a later day, so we move the left end to `mid + 1`.

The `m > n / k` check up front guarantees the latest bloom day always succeeds, so the search always ends on a valid day.

### Algorithm

1. If `m > n / k`, return `-1`.
2. Set `l` to the minimum of `bloomDay` and `r` to the maximum.
3. While `l < r`:
    - Compute `mid = l + (r - l) / 2`.
    - Scan the garden to count bouquets using flowers with `bloomDay[i] <= mid`.
    - If the count is at least `m`, set `r = mid`. Otherwise set `l = mid + 1`.
4. Return `l`.

::tabs-start

```python
class Solution:
    def minDays(self, bloomDay: List[int], m: int, k: int) -> int:
        if m > len(bloomDay) // k:
            return -1

        def can_make(day):
            bouquets = 0
            run = 0
            for b in bloomDay:
                if b <= day:
                    run += 1
                    if run == k:
                        bouquets += 1
                        run = 0
                else:
                    run = 0
            return bouquets >= m

        l, r = min(bloomDay), max(bloomDay)
        while l < r:
            mid = l + (r - l) // 2
            if can_make(mid):
                r = mid
            else:
                l = mid + 1

        return l
```

```java
public class Solution {
    public int minDays(int[] bloomDay, int m, int k) {
        int n = bloomDay.length;
        if (m > n / k) {
            return -1;
        }

        int l = Integer.MAX_VALUE;
        int r = 0;
        for (int b : bloomDay) {
            l = Math.min(l, b);
            r = Math.max(r, b);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (canMake(bloomDay, m, k, mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }

    private boolean canMake(int[] bloomDay, int m, int k, int day) {
        int bouquets = 0;
        int run = 0;
        for (int b : bloomDay) {
            if (b <= day) {
                run++;
                if (run == k) {
                    bouquets++;
                    run = 0;
                }
            } else {
                run = 0;
            }
        }
        return bouquets >= m;
    }
}
```

```cpp
class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        if (m > n / k) {
            return -1;
        }

        int l = *min_element(bloomDay.begin(), bloomDay.end());
        int r = *max_element(bloomDay.begin(), bloomDay.end());

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (canMake(bloomDay, m, k, mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }

private:
    bool canMake(vector<int>& bloomDay, int m, int k, int day) {
        int bouquets = 0;
        int run = 0;
        for (int b : bloomDay) {
            if (b <= day) {
                run++;
                if (run == k) {
                    bouquets++;
                    run = 0;
                }
            } else {
                run = 0;
            }
        }
        return bouquets >= m;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} bloomDay
     * @param {number} m
     * @param {number} k
     * @return {number}
     */
    minDays(bloomDay, m, k) {
        const n = bloomDay.length;
        if (m > Math.floor(n / k)) {
            return -1;
        }

        const canMake = (day) => {
            let bouquets = 0;
            let run = 0;
            for (const b of bloomDay) {
                if (b <= day) {
                    run++;
                    if (run === k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }
            return bouquets >= m;
        };

        let l = Infinity;
        let r = 0;
        for (const b of bloomDay) {
            l = Math.min(l, b);
            r = Math.max(r, b);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            if (canMake(mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public int MinDays(int[] bloomDay, int m, int k) {
        int n = bloomDay.Length;
        if (m > n / k) {
            return -1;
        }

        int l = int.MaxValue;
        int r = 0;
        foreach (int b in bloomDay) {
            l = Math.Min(l, b);
            r = Math.Max(r, b);
        }

        while (l < r) {
            int mid = l + (r - l) / 2;
            if (CanMake(bloomDay, m, k, mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }

    private bool CanMake(int[] bloomDay, int m, int k, int day) {
        int bouquets = 0;
        int run = 0;
        foreach (int b in bloomDay) {
            if (b <= day) {
                run++;
                if (run == k) {
                    bouquets++;
                    run = 0;
                }
            } else {
                run = 0;
            }
        }
        return bouquets >= m;
    }
}
```

```go
func minDays(bloomDay []int, m int, k int) int {
    n := len(bloomDay)
    if m > n/k {
        return -1
    }

    l, r := bloomDay[0], bloomDay[0]
    for _, b := range bloomDay {
        if b < l {
            l = b
        }
        if b > r {
            r = b
        }
    }

    for l < r {
        mid := l + (r-l)/2
        if canMake(bloomDay, m, k, mid) {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}

func canMake(bloomDay []int, m int, k int, day int) bool {
    bouquets := 0
    run := 0
    for _, b := range bloomDay {
        if b <= day {
            run++
            if run == k {
                bouquets++
                run = 0
            }
        } else {
            run = 0
        }
    }
    return bouquets >= m
}
```

```kotlin
class Solution {
    fun minDays(bloomDay: IntArray, m: Int, k: Int): Int {
        val n = bloomDay.size
        if (m > n / k) {
            return -1
        }

        var l = bloomDay.min()
        var r = bloomDay.max()

        while (l < r) {
            val mid = l + (r - l) / 2
            if (canMake(bloomDay, m, k, mid)) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }

    private fun canMake(bloomDay: IntArray, m: Int, k: Int, day: Int): Boolean {
        var bouquets = 0
        var run = 0
        for (b in bloomDay) {
            if (b <= day) {
                run++
                if (run == k) {
                    bouquets++
                    run = 0
                }
            } else {
                run = 0
            }
        }
        return bouquets >= m
    }
}
```

```swift
class Solution {
    func minDays(_ bloomDay: [Int], _ m: Int, _ k: Int) -> Int {
        let n = bloomDay.count
        if m > n / k {
            return -1
        }

        var l = bloomDay.min()!
        var r = bloomDay.max()!

        while l < r {
            let mid = l + (r - l) / 2
            if canMake(bloomDay, m, k, mid) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }

    private func canMake(_ bloomDay: [Int], _ m: Int, _ k: Int, _ day: Int) -> Bool {
        var bouquets = 0
        var run = 0
        for b in bloomDay {
            if b <= day {
                run += 1
                if run == k {
                    bouquets += 1
                    run = 0
                }
            } else {
                run = 0
            }
        }
        return bouquets >= m
    }
}
```

```rust
impl Solution {
    pub fn min_days(bloom_day: Vec<i32>, m: i32, k: i32) -> i32 {
        let n = bloom_day.len() as i32;
        if m > n / k {
            return -1;
        }

        let mut l = *bloom_day.iter().min().unwrap();
        let mut r = *bloom_day.iter().max().unwrap();

        while l < r {
            let mid = l + (r - l) / 2;
            if Self::can_make(&bloom_day, m, k, mid) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
    }

    fn can_make(bloom_day: &[i32], m: i32, k: i32, day: i32) -> bool {
        let mut bouquets = 0;
        let mut run = 0;
        for &b in bloom_day {
            if b <= day {
                run += 1;
                if run == k {
                    bouquets += 1;
                    run = 0;
                }
            } else {
                run = 0;
            }
        }
        bouquets >= m
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} bloomDay
     * @param {number} m
     * @param {number} k
     * @return {number}
     */
    minDays(bloomDay: number[], m: number, k: number): number {
        const n = bloomDay.length;
        if (m > Math.floor(n / k)) {
            return -1;
        }

        const canMake = (day: number): boolean => {
            let bouquets = 0;
            let run = 0;
            for (const b of bloomDay) {
                if (b <= day) {
                    run++;
                    if (run === k) {
                        bouquets++;
                        run = 0;
                    }
                } else {
                    run = 0;
                }
            }
            return bouquets >= m;
        };

        let l = Infinity;
        let r = 0;
        for (const b of bloomDay) {
            l = Math.min(l, b);
            r = Math.max(r, b);
        }

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            if (canMake(mid)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(\max(bloomDay)))$
- Space complexity: $O(1)$

> Where $n$ is the length of `bloomDay`.

---

## Common Pitfalls

### Overflow When Checking for Enough Flowers

The number of flowers needed is `m * k`, which can reach $10^{11}$ and overflow a 32-bit integer. Compare `m > n / k` with integer division instead, or use a 64-bit type for the product.

### Not Resetting the Run at a Closed Flower

Bouquets need adjacent open flowers. If the running count is not set back to `0` when you reach a flower that has not bloomed yet, flowers on both sides of it get merged into one bouquet, and the count comes out too high.

### Forgetting to Reset After Completing a Bouquet

Each flower can be used only once. After a group of `k` flowers becomes a bouquet, the run counter must restart at `0`. Otherwise the next flower would be counted as part of a second bouquet that reuses flowers from the first.
