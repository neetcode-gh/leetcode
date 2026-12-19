## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (Tabulation)** - Building answers for prefixes of the garden bottom-up from smaller prefixes
- **Greedy Algorithms** - Always extending coverage as far right as possible with the next chosen tap
- **Intervals** - Turning each tap into a range `[left, right]` and reasoning about overlap and gaps

---

## 1. Dynamic Programming

### Intuition

Tap `i` waters the interval `[i - ranges[i], i + ranges[i]]`. Anything outside `[0, n]` is useless, so we clamp it to `[max(0, i - ranges[i]), min(n, i + ranges[i])]`.

Let `dp[j]` be the minimum number of taps needed to water `[0, j]`. If we already know `dp[i]`, then any tap whose interval starts at or before `i` and reaches `j > i` gives `dp[j] <= dp[i] + 1`.

Among all taps that start at the same point `i`, only the one that reaches the farthest right matters, so we first record `reach[i]`, the farthest right end over taps whose clamped left end is `i`. Then we sweep from left to right. Each `dp[i]` is final before we use it, because only smaller left ends can improve it. Since every interval is at most `2 * max(ranges)` long, each position pushes its value to a bounded number of positions.

### Algorithm

1. Create `reach` of size `n + 1`, filled with `0`.
2. For each tap `i`:
    - Compute `left = max(0, i - ranges[i])` and `right = min(n, i + ranges[i])`.
    - Set `reach[left] = max(reach[left], right)`.
3. Create `dp` of size `n + 1`, filled with infinity, and set `dp[0] = 0`.
4. For each `i` from `0` to `n - 1`:
    - If `dp[i]` is infinity, skip it because `i` cannot be covered.
    - For each `j` from `i + 1` to `reach[i]`, set `dp[j] = min(dp[j], dp[i] + 1)`.
5. Return `dp[n]`, or `-1` if it is still infinity.

::tabs-start

```python
class Solution:
    def minTaps(self, n: int, ranges: List[int]) -> int:
        reach = [0] * (n + 1)
        for i, r in enumerate(ranges):
            left = max(0, i - r)
            reach[left] = max(reach[left], min(n, i + r))

        dp = [float('inf')] * (n + 1)
        dp[0] = 0

        for i in range(n):
            if dp[i] == float('inf'):
                continue
            for j in range(i + 1, reach[i] + 1):
                dp[j] = min(dp[j], dp[i] + 1)

        return -1 if dp[n] == float('inf') else dp[n]
```

```java
public class Solution {
    public int minTaps(int n, int[] ranges) {
        int[] reach = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            int left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        int[] dp = new int[n + 1];
        Arrays.fill(dp, Integer.MAX_VALUE);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == Integer.MAX_VALUE) {
                continue;
            }
            for (int j = i + 1; j <= reach[i]; j++) {
                dp[j] = Math.min(dp[j], dp[i] + 1);
            }
        }

        return dp[n] == Integer.MAX_VALUE ? -1 : dp[n];
    }
}
```

```cpp
class Solution {
public:
    int minTaps(int n, vector<int>& ranges) {
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; i++) {
            int left = max(0, i - ranges[i]);
            reach[left] = max(reach[left], min(n, i + ranges[i]));
        }

        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == INT_MAX) {
                continue;
            }
            for (int j = i + 1; j <= reach[i]; j++) {
                dp[j] = min(dp[j], dp[i] + 1);
            }
        }

        return dp[n] == INT_MAX ? -1 : dp[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} ranges
     * @return {number}
     */
    minTaps(n, ranges) {
        const reach = new Array(n + 1).fill(0);
        for (let i = 0; i <= n; i++) {
            const left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        const dp = new Array(n + 1).fill(Infinity);
        dp[0] = 0;

        for (let i = 0; i < n; i++) {
            if (dp[i] === Infinity) {
                continue;
            }
            for (let j = i + 1; j <= reach[i]; j++) {
                dp[j] = Math.min(dp[j], dp[i] + 1);
            }
        }

        return dp[n] === Infinity ? -1 : dp[n];
    }
}
```

```csharp
public class Solution {
    public int MinTaps(int n, int[] ranges) {
        int[] reach = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            int left = Math.Max(0, i - ranges[i]);
            reach[left] = Math.Max(reach[left], Math.Min(n, i + ranges[i]));
        }

        int[] dp = new int[n + 1];
        Array.Fill(dp, int.MaxValue);
        dp[0] = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == int.MaxValue) {
                continue;
            }
            for (int j = i + 1; j <= reach[i]; j++) {
                dp[j] = Math.Min(dp[j], dp[i] + 1);
            }
        }

        return dp[n] == int.MaxValue ? -1 : dp[n];
    }
}
```

```go
func minTaps(n int, ranges []int) int {
    reach := make([]int, n+1)
    for i, r := range ranges {
        left := i - r
        if left < 0 {
            left = 0
        }
        right := i + r
        if right > n {
            right = n
        }
        if right > reach[left] {
            reach[left] = right
        }
    }

    inf := n + 2
    dp := make([]int, n+1)
    for i := range dp {
        dp[i] = inf
    }
    dp[0] = 0

    for i := 0; i < n; i++ {
        if dp[i] == inf {
            continue
        }
        for j := i + 1; j <= reach[i]; j++ {
            if dp[i]+1 < dp[j] {
                dp[j] = dp[i] + 1
            }
        }
    }

    if dp[n] == inf {
        return -1
    }
    return dp[n]
}
```

```kotlin
class Solution {
    fun minTaps(n: Int, ranges: IntArray): Int {
        val reach = IntArray(n + 1)
        for (i in 0..n) {
            val left = maxOf(0, i - ranges[i])
            reach[left] = maxOf(reach[left], minOf(n, i + ranges[i]))
        }

        val dp = IntArray(n + 1) { Int.MAX_VALUE }
        dp[0] = 0

        for (i in 0 until n) {
            if (dp[i] == Int.MAX_VALUE) {
                continue
            }
            for (j in i + 1..reach[i]) {
                dp[j] = minOf(dp[j], dp[i] + 1)
            }
        }

        return if (dp[n] == Int.MAX_VALUE) -1 else dp[n]
    }
}
```

```swift
class Solution {
    func minTaps(_ n: Int, _ ranges: [Int]) -> Int {
        var reach = Array(repeating: 0, count: n + 1)
        for i in 0...n {
            let left = max(0, i - ranges[i])
            reach[left] = max(reach[left], min(n, i + ranges[i]))
        }

        var dp = Array(repeating: Int.max, count: n + 1)
        dp[0] = 0

        for i in 0..<n {
            if dp[i] == Int.max {
                continue
            }
            var j = i + 1
            while j <= reach[i] {
                dp[j] = min(dp[j], dp[i] + 1)
                j += 1
            }
        }

        return dp[n] == Int.max ? -1 : dp[n]
    }
}
```

```rust
impl Solution {
    pub fn min_taps(n: i32, ranges: Vec<i32>) -> i32 {
        let n = n as usize;
        let mut reach = vec![0usize; n + 1];
        for (i, &r) in ranges.iter().enumerate() {
            let r = r as usize;
            let left = i.saturating_sub(r);
            reach[left] = reach[left].max(n.min(i + r));
        }

        let mut dp = vec![i32::MAX; n + 1];
        dp[0] = 0;

        for i in 0..n {
            if dp[i] == i32::MAX {
                continue;
            }
            for j in i + 1..=reach[i] {
                dp[j] = dp[j].min(dp[i] + 1);
            }
        }

        if dp[n] == i32::MAX { -1 } else { dp[n] }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} ranges
     * @return {number}
     */
    minTaps(n: number, ranges: number[]): number {
        const reach: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i <= n; i++) {
            const left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        const dp: number[] = new Array(n + 1).fill(Infinity);
        dp[0] = 0;

        for (let i = 0; i < n; i++) {
            if (dp[i] === Infinity) {
                continue;
            }
            for (let j = i + 1; j <= reach[i]; j++) {
                dp[j] = Math.min(dp[j], dp[i] + 1);
            }
        }

        return dp[n] === Infinity ? -1 : dp[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n)$

> Where $n$ is the length of the garden and $m$ is the maximum value in `ranges`.

---

## 2. Greedy

### Intuition

The DP looks at every position inside every interval, but we only ever need the farthest right point we can reach. This is the same idea as jumping through an array with the fewest jumps.

Think of each tap as a jump that starts at its clamped left end `left` and lands at `reach[left]`. We scan positions from left to right while tracking two things: `end`, the right edge of the garden watered by the taps chosen so far, and `farthest`, the farthest right point any tap starting at or before the current position can reach.

When the scan arrives at `end`, the current taps can't water anything beyond it, so we must open one more tap. The best choice is the one that reaches `farthest`. If `farthest` has not moved past the current position, there is a gap that no tap can bridge, so the answer is `-1`.

### Algorithm

1. Build `reach` as before: for each tap `i`, set `reach[max(0, i - ranges[i])] = max(reach[...], min(n, i + ranges[i]))`.
2. Initialize `taps = 0`, `end = 0` and `farthest = 0`.
3. For each position `i` from `0` to `n - 1`:
    - Update `farthest = max(farthest, reach[i])`.
    - If `i == end`:
        - If `farthest <= i`, no tap bridges the gap, so return `-1`.
        - Otherwise open one more tap: increment `taps` and set `end = farthest`.
4. Return `taps`.

::tabs-start

```python
class Solution:
    def minTaps(self, n: int, ranges: List[int]) -> int:
        reach = [0] * (n + 1)
        for i, r in enumerate(ranges):
            left = max(0, i - r)
            reach[left] = max(reach[left], min(n, i + r))

        taps = end = farthest = 0
        for i in range(n):
            farthest = max(farthest, reach[i])
            if i == end:
                if farthest <= i:
                    return -1
                taps += 1
                end = farthest

        return taps
```

```java
public class Solution {
    public int minTaps(int n, int[] ranges) {
        int[] reach = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            int left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        int taps = 0, end = 0, farthest = 0;
        for (int i = 0; i < n; i++) {
            farthest = Math.max(farthest, reach[i]);
            if (i == end) {
                if (farthest <= i) {
                    return -1;
                }
                taps++;
                end = farthest;
            }
        }

        return taps;
    }
}
```

```cpp
class Solution {
public:
    int minTaps(int n, vector<int>& ranges) {
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; i++) {
            int left = max(0, i - ranges[i]);
            reach[left] = max(reach[left], min(n, i + ranges[i]));
        }

        int taps = 0, end = 0, farthest = 0;
        for (int i = 0; i < n; i++) {
            farthest = max(farthest, reach[i]);
            if (i == end) {
                if (farthest <= i) {
                    return -1;
                }
                taps++;
                end = farthest;
            }
        }

        return taps;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} ranges
     * @return {number}
     */
    minTaps(n, ranges) {
        const reach = new Array(n + 1).fill(0);
        for (let i = 0; i <= n; i++) {
            const left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        let taps = 0, end = 0, farthest = 0;
        for (let i = 0; i < n; i++) {
            farthest = Math.max(farthest, reach[i]);
            if (i === end) {
                if (farthest <= i) {
                    return -1;
                }
                taps++;
                end = farthest;
            }
        }

        return taps;
    }
}
```

```csharp
public class Solution {
    public int MinTaps(int n, int[] ranges) {
        int[] reach = new int[n + 1];
        for (int i = 0; i <= n; i++) {
            int left = Math.Max(0, i - ranges[i]);
            reach[left] = Math.Max(reach[left], Math.Min(n, i + ranges[i]));
        }

        int taps = 0, end = 0, farthest = 0;
        for (int i = 0; i < n; i++) {
            farthest = Math.Max(farthest, reach[i]);
            if (i == end) {
                if (farthest <= i) {
                    return -1;
                }
                taps++;
                end = farthest;
            }
        }

        return taps;
    }
}
```

```go
func minTaps(n int, ranges []int) int {
    reach := make([]int, n+1)
    for i, r := range ranges {
        left := i - r
        if left < 0 {
            left = 0
        }
        right := i + r
        if right > n {
            right = n
        }
        if right > reach[left] {
            reach[left] = right
        }
    }

    taps, end, farthest := 0, 0, 0
    for i := 0; i < n; i++ {
        if reach[i] > farthest {
            farthest = reach[i]
        }
        if i == end {
            if farthest <= i {
                return -1
            }
            taps++
            end = farthest
        }
    }

    return taps
}
```

```kotlin
class Solution {
    fun minTaps(n: Int, ranges: IntArray): Int {
        val reach = IntArray(n + 1)
        for (i in 0..n) {
            val left = maxOf(0, i - ranges[i])
            reach[left] = maxOf(reach[left], minOf(n, i + ranges[i]))
        }

        var taps = 0
        var end = 0
        var farthest = 0
        for (i in 0 until n) {
            farthest = maxOf(farthest, reach[i])
            if (i == end) {
                if (farthest <= i) {
                    return -1
                }
                taps++
                end = farthest
            }
        }

        return taps
    }
}
```

```swift
class Solution {
    func minTaps(_ n: Int, _ ranges: [Int]) -> Int {
        var reach = Array(repeating: 0, count: n + 1)
        for i in 0...n {
            let left = max(0, i - ranges[i])
            reach[left] = max(reach[left], min(n, i + ranges[i]))
        }

        var taps = 0
        var end = 0
        var farthest = 0
        for i in 0..<n {
            farthest = max(farthest, reach[i])
            if i == end {
                if farthest <= i {
                    return -1
                }
                taps += 1
                end = farthest
            }
        }

        return taps
    }
}
```

```rust
impl Solution {
    pub fn min_taps(n: i32, ranges: Vec<i32>) -> i32 {
        let n = n as usize;
        let mut reach = vec![0usize; n + 1];
        for (i, &r) in ranges.iter().enumerate() {
            let r = r as usize;
            let left = i.saturating_sub(r);
            reach[left] = reach[left].max(n.min(i + r));
        }

        let mut taps = 0;
        let mut end = 0;
        let mut farthest = 0;
        for i in 0..n {
            farthest = farthest.max(reach[i]);
            if i == end {
                if farthest <= i {
                    return -1;
                }
                taps += 1;
                end = farthest;
            }
        }

        taps
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number[]} ranges
     * @return {number}
     */
    minTaps(n: number, ranges: number[]): number {
        const reach: number[] = new Array(n + 1).fill(0);
        for (let i = 0; i <= n; i++) {
            const left = Math.max(0, i - ranges[i]);
            reach[left] = Math.max(reach[left], Math.min(n, i + ranges[i]));
        }

        let taps = 0, end = 0, farthest = 0;
        for (let i = 0; i < n; i++) {
            farthest = Math.max(farthest, reach[i]);
            if (i === end) {
                if (farthest <= i) {
                    return -1;
                }
                taps++;
                end = farthest;
            }
        }

        return taps;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the garden.

---

## Common Pitfalls

### Forgetting to Clamp the Interval to the Garden

A tap near the edge can water `[i - ranges[i], i + ranges[i]]` with a negative left end or a right end beyond `n`. Using a negative index into `reach` is a bug, and an unclamped right end makes the loops run past the array. Clamp the left end with `max(0, ...)` and the right end with `min(n, ...)`.

### Treating Touching Intervals as a Gap

The garden is continuous, so intervals that meet end to end, such as `[-1,1]` and `[1,3]`, leave no dry ground between them. The `-1` check is therefore `farthest <= i`: only when no tap reaches past the current position is there a real gap. Using `farthest < i` would miss gaps, and requiring `farthest > i + 1` would reject valid neighbors.

### Only Keeping the First Tap for Each Left End

Several taps can clamp to the same left end, for example a large tap clamped to `0` and a small tap at point `0`. Overwriting `reach[left]` instead of taking the maximum can discard the best tap and give a wrong count or a false `-1`.
