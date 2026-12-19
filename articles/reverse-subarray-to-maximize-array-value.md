## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Absolute Value and Number Lines** - Reading `|x - y|` as the distance between two points on a line
- **Case Analysis** - Splitting a problem into cases (a reversal at an end of the array, or fully inside) and handling each separately
- **Prefix Maximums** - Tracking a running best value while scanning the array once

---

## 1. Brute Force

### Intuition

Reversing `nums[l..r]` only changes the neighbor pairs at the two cuts. Inside the reversed part every pair of neighbors is still a pair of neighbors, just in the opposite order, and `|x - y| = |y - x|`. So the value changes only at:

- the left cut: the pair `(nums[l - 1], nums[l])` becomes `(nums[l - 1], nums[r])`, if `l > 0`;
- the right cut: the pair `(nums[r], nums[r + 1])` becomes `(nums[l], nums[r + 1])`, if `r < n - 1`.

That means we can price any reversal in $O(1)$. Try every `l < r`, keep the largest change (never less than `0`, since we may skip reversing), and add it to the original value.

### Algorithm

1. Compute `total`, the sum of `|nums[i] - nums[i + 1]|`, and set `gain = 0`.
2. For every pair `l < r`:
    - Set `delta = 0`.
    - If `l > 0`, add `|nums[l - 1] - nums[r]| - |nums[l - 1] - nums[l]|`.
    - If `r < n - 1`, add `|nums[l] - nums[r + 1]| - |nums[r] - nums[r + 1]|`.
    - Update `gain = max(gain, delta)`.
3. Return `total + gain`.

::tabs-start

```python
class Solution:
    def maxValueAfterReverse(self, nums: List[int]) -> int:
        n = len(nums)
        total = 0
        for i in range(n - 1):
            total += abs(nums[i] - nums[i + 1])

        gain = 0
        for l in range(n):
            for r in range(l + 1, n):
                delta = 0
                if l > 0:
                    delta += abs(nums[l - 1] - nums[r]) - abs(nums[l - 1] - nums[l])
                if r < n - 1:
                    delta += abs(nums[l] - nums[r + 1]) - abs(nums[r] - nums[r + 1])
                gain = max(gain, delta)

        return total + gain
```

```java
public class Solution {
    public int maxValueAfterReverse(int[] nums) {
        int n = nums.length;
        int total = 0;
        for (int i = 0; i < n - 1; i++) {
            total += Math.abs(nums[i] - nums[i + 1]);
        }

        int gain = 0;
        for (int l = 0; l < n; l++) {
            for (int r = l + 1; r < n; r++) {
                int delta = 0;
                if (l > 0) {
                    delta += Math.abs(nums[l - 1] - nums[r]) - Math.abs(nums[l - 1] - nums[l]);
                }
                if (r < n - 1) {
                    delta += Math.abs(nums[l] - nums[r + 1]) - Math.abs(nums[r] - nums[r + 1]);
                }
                gain = Math.max(gain, delta);
            }
        }

        return total + gain;
    }
}
```

```cpp
class Solution {
public:
    int maxValueAfterReverse(vector<int>& nums) {
        int n = nums.size();
        int total = 0;
        for (int i = 0; i < n - 1; i++) {
            total += abs(nums[i] - nums[i + 1]);
        }

        int gain = 0;
        for (int l = 0; l < n; l++) {
            for (int r = l + 1; r < n; r++) {
                int delta = 0;
                if (l > 0) {
                    delta += abs(nums[l - 1] - nums[r]) - abs(nums[l - 1] - nums[l]);
                }
                if (r < n - 1) {
                    delta += abs(nums[l] - nums[r + 1]) - abs(nums[r] - nums[r + 1]);
                }
                gain = max(gain, delta);
            }
        }

        return total + gain;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxValueAfterReverse(nums) {
        const n = nums.length;
        let total = 0;
        for (let i = 0; i < n - 1; i++) {
            total += Math.abs(nums[i] - nums[i + 1]);
        }

        let gain = 0;
        for (let l = 0; l < n; l++) {
            for (let r = l + 1; r < n; r++) {
                let delta = 0;
                if (l > 0) {
                    delta += Math.abs(nums[l - 1] - nums[r]) - Math.abs(nums[l - 1] - nums[l]);
                }
                if (r < n - 1) {
                    delta += Math.abs(nums[l] - nums[r + 1]) - Math.abs(nums[r] - nums[r + 1]);
                }
                gain = Math.max(gain, delta);
            }
        }

        return total + gain;
    }
}
```

```csharp
public class Solution {
    public int MaxValueAfterReverse(int[] nums) {
        int n = nums.Length;
        int total = 0;
        for (int i = 0; i < n - 1; i++) {
            total += Math.Abs(nums[i] - nums[i + 1]);
        }

        int gain = 0;
        for (int l = 0; l < n; l++) {
            for (int r = l + 1; r < n; r++) {
                int delta = 0;
                if (l > 0) {
                    delta += Math.Abs(nums[l - 1] - nums[r]) - Math.Abs(nums[l - 1] - nums[l]);
                }
                if (r < n - 1) {
                    delta += Math.Abs(nums[l] - nums[r + 1]) - Math.Abs(nums[r] - nums[r + 1]);
                }
                gain = Math.Max(gain, delta);
            }
        }

        return total + gain;
    }
}
```

```go
func maxValueAfterReverse(nums []int) int {
    abs := func(x int) int {
        if x < 0 {
            return -x
        }
        return x
    }
    n := len(nums)
    total := 0
    for i := 0; i < n-1; i++ {
        total += abs(nums[i] - nums[i+1])
    }

    gain := 0
    for l := 0; l < n; l++ {
        for r := l + 1; r < n; r++ {
            delta := 0
            if l > 0 {
                delta += abs(nums[l-1]-nums[r]) - abs(nums[l-1]-nums[l])
            }
            if r < n-1 {
                delta += abs(nums[l]-nums[r+1]) - abs(nums[r]-nums[r+1])
            }
            gain = max(gain, delta)
        }
    }

    return total + gain
}
```

```kotlin
class Solution {
    fun maxValueAfterReverse(nums: IntArray): Int {
        val n = nums.size
        var total = 0
        for (i in 0 until n - 1) {
            total += Math.abs(nums[i] - nums[i + 1])
        }

        var gain = 0
        for (l in 0 until n) {
            for (r in l + 1 until n) {
                var delta = 0
                if (l > 0) {
                    delta += Math.abs(nums[l - 1] - nums[r]) - Math.abs(nums[l - 1] - nums[l])
                }
                if (r < n - 1) {
                    delta += Math.abs(nums[l] - nums[r + 1]) - Math.abs(nums[r] - nums[r + 1])
                }
                gain = maxOf(gain, delta)
            }
        }

        return total + gain
    }
}
```

```swift
class Solution {
    func maxValueAfterReverse(_ nums: [Int]) -> Int {
        let n = nums.count
        var total = 0
        for i in 0..<(n - 1) {
            total += abs(nums[i] - nums[i + 1])
        }

        var gain = 0
        for l in 0..<n {
            for r in (l + 1)..<n {
                var delta = 0
                if l > 0 {
                    delta += abs(nums[l - 1] - nums[r]) - abs(nums[l - 1] - nums[l])
                }
                if r < n - 1 {
                    delta += abs(nums[l] - nums[r + 1]) - abs(nums[r] - nums[r + 1])
                }
                gain = max(gain, delta)
            }
        }

        return total + gain
    }
}
```

```rust
impl Solution {
    pub fn max_value_after_reverse(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut total = 0;
        for i in 0..n - 1 {
            total += (nums[i] - nums[i + 1]).abs();
        }

        let mut gain = 0;
        for l in 0..n {
            for r in l + 1..n {
                let mut delta = 0;
                if l > 0 {
                    delta += (nums[l - 1] - nums[r]).abs() - (nums[l - 1] - nums[l]).abs();
                }
                if r < n - 1 {
                    delta += (nums[l] - nums[r + 1]).abs() - (nums[r] - nums[r + 1]).abs();
                }
                gain = gain.max(delta);
            }
        }

        total + gain
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxValueAfterReverse(nums: number[]): number {
        const n = nums.length;
        let total = 0;
        for (let i = 0; i < n - 1; i++) {
            total += Math.abs(nums[i] - nums[i + 1]);
        }

        let gain = 0;
        for (let l = 0; l < n; l++) {
            for (let r = l + 1; r < n; r++) {
                let delta = 0;
                if (l > 0) {
                    delta += Math.abs(nums[l - 1] - nums[r]) - Math.abs(nums[l - 1] - nums[l]);
                }
                if (r < n - 1) {
                    delta += Math.abs(nums[l] - nums[r + 1]) - Math.abs(nums[r] - nums[r + 1]);
                }
                gain = Math.max(gain, delta);
            }
        }

        return total + gain;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 2. Case Analysis in One Pass

### Intuition

From the first approach, a reversal only swaps out the edges at its two cuts, so we can reason about each kind of reversal directly.

**The reversal touches an end of the array.** If it covers `nums[0..i]`, there is a single cut, and the edge `(nums[i], nums[i + 1])` becomes `(nums[0], nums[i + 1])`. If it covers `nums[i + 1..n - 1]`, the edge becomes `(nums[i], nums[n - 1])`. For every edge `(a, b)`, we try both and take the best gain `|nums[0] - b| - |a - b|` or `|nums[n - 1] - a| - |a - b|`.

**The reversal is strictly inside.** Two edges `(a, b)` and `(c, d)` are replaced by `(a, c)` and `(b, d)`. Think of each original edge as an interval on the number line, `[min(a, b), max(a, b)]`. If the two intervals overlap, the change is never positive, so skipping the reversal is no worse. If they are disjoint, say the first lies fully below the second, then every one of `a, b` is at most every one of `c, d`. The new edges cost `(c + d) - (a + b)` in total, and the old edges cost `(hi1 - lo1) + (hi2 - lo2)`, so the change is exactly `2 * (lo2 - hi1)`: twice the gap between the intervals.

The best such gap uses the interval with the highest lower end and the interval with the lowest upper end: `2 * (max over edges of min(a, b) - min over edges of max(a, b))`. If that is negative or zero, the intervals overlap and the plain `gain` of `0` wins. If both extremes come from the same edge, their difference is `min - max <= 0`, which also loses to `0`, so we do not have to keep them apart. Because the formula is symmetric in the two edges, it does not matter which one is on the left.

### Algorithm

1. Set `total = 0`, `gain = 0`, `highLow = -infinity` and `lowHigh = +infinity`.
2. For each `i` from `0` to `n - 2`, with `a = nums[i]` and `b = nums[i + 1]`:
    - Let `edge = |a - b|` and add it to `total`.
    - Update `gain = max(gain, |nums[0] - b| - edge, |nums[n - 1] - a| - edge)`.
    - Update `highLow = max(highLow, min(a, b))` and `lowHigh = min(lowHigh, max(a, b))`.
3. Return `total + max(gain, 2 * (highLow - lowHigh))`.

::tabs-start

```python
class Solution:
    def maxValueAfterReverse(self, nums: List[int]) -> int:
        n = len(nums)
        total = 0
        gain = 0
        high_low = float('-inf')
        low_high = float('inf')

        for i in range(n - 1):
            a, b = nums[i], nums[i + 1]
            edge = abs(a - b)
            total += edge
            gain = max(gain, abs(nums[0] - b) - edge, abs(nums[-1] - a) - edge)
            high_low = max(high_low, min(a, b))
            low_high = min(low_high, max(a, b))

        return total + max(gain, 2 * (high_low - low_high))
```

```java
public class Solution {
    public int maxValueAfterReverse(int[] nums) {
        int n = nums.length;
        int total = 0;
        int gain = 0;
        int highLow = Integer.MIN_VALUE;
        int lowHigh = Integer.MAX_VALUE;

        for (int i = 0; i + 1 < n; i++) {
            int a = nums[i];
            int b = nums[i + 1];
            int edge = Math.abs(a - b);
            total += edge;
            gain = Math.max(gain, Math.max(Math.abs(nums[0] - b) - edge, Math.abs(nums[n - 1] - a) - edge));
            highLow = Math.max(highLow, Math.min(a, b));
            lowHigh = Math.min(lowHigh, Math.max(a, b));
        }

        return total + Math.max(gain, 2 * (highLow - lowHigh));
    }
}
```

```cpp
class Solution {
public:
    int maxValueAfterReverse(vector<int>& nums) {
        int n = nums.size();
        int total = 0;
        int gain = 0;
        int highLow = INT_MIN;
        int lowHigh = INT_MAX;

        for (int i = 0; i + 1 < n; i++) {
            int a = nums[i];
            int b = nums[i + 1];
            int edge = abs(a - b);
            total += edge;
            gain = max({gain, abs(nums[0] - b) - edge, abs(nums[n - 1] - a) - edge});
            highLow = max(highLow, min(a, b));
            lowHigh = min(lowHigh, max(a, b));
        }

        return total + max(gain, 2 * (highLow - lowHigh));
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxValueAfterReverse(nums) {
        const n = nums.length;
        let total = 0;
        let gain = 0;
        let highLow = -Infinity;
        let lowHigh = Infinity;

        for (let i = 0; i + 1 < n; i++) {
            const a = nums[i];
            const b = nums[i + 1];
            const edge = Math.abs(a - b);
            total += edge;
            gain = Math.max(
                gain,
                Math.abs(nums[0] - b) - edge,
                Math.abs(nums[n - 1] - a) - edge
            );
            highLow = Math.max(highLow, Math.min(a, b));
            lowHigh = Math.min(lowHigh, Math.max(a, b));
        }

        return total + Math.max(gain, 2 * (highLow - lowHigh));
    }
}
```

```csharp
public class Solution {
    public int MaxValueAfterReverse(int[] nums) {
        int n = nums.Length;
        int total = 0;
        int gain = 0;
        int highLow = int.MinValue;
        int lowHigh = int.MaxValue;

        for (int i = 0; i + 1 < n; i++) {
            int a = nums[i];
            int b = nums[i + 1];
            int edge = Math.Abs(a - b);
            total += edge;
            gain = Math.Max(gain, Math.Max(Math.Abs(nums[0] - b) - edge, Math.Abs(nums[n - 1] - a) - edge));
            highLow = Math.Max(highLow, Math.Min(a, b));
            lowHigh = Math.Min(lowHigh, Math.Max(a, b));
        }

        return total + Math.Max(gain, 2 * (highLow - lowHigh));
    }
}
```

```go
func maxValueAfterReverse(nums []int) int {
    abs := func(x int) int {
        if x < 0 {
            return -x
        }
        return x
    }
    n := len(nums)
    total, gain := 0, 0
    highLow, lowHigh := math.MinInt, math.MaxInt

    for i := 0; i+1 < n; i++ {
        a, b := nums[i], nums[i+1]
        edge := abs(a - b)
        total += edge
        gain = max(gain, abs(nums[0]-b)-edge, abs(nums[n-1]-a)-edge)
        highLow = max(highLow, min(a, b))
        lowHigh = min(lowHigh, max(a, b))
    }

    return total + max(gain, 2*(highLow-lowHigh))
}
```

```kotlin
class Solution {
    fun maxValueAfterReverse(nums: IntArray): Int {
        val n = nums.size
        var total = 0
        var gain = 0
        var highLow = Int.MIN_VALUE
        var lowHigh = Int.MAX_VALUE

        for (i in 0 until n - 1) {
            val a = nums[i]
            val b = nums[i + 1]
            val edge = Math.abs(a - b)
            total += edge
            gain = maxOf(gain, Math.abs(nums[0] - b) - edge, Math.abs(nums[n - 1] - a) - edge)
            highLow = maxOf(highLow, minOf(a, b))
            lowHigh = minOf(lowHigh, maxOf(a, b))
        }

        return total + maxOf(gain, 2 * (highLow - lowHigh))
    }
}
```

```swift
class Solution {
    func maxValueAfterReverse(_ nums: [Int]) -> Int {
        let n = nums.count
        var total = 0
        var gain = 0
        var highLow = Int.min
        var lowHigh = Int.max

        for i in 0..<(n - 1) {
            let a = nums[i]
            let b = nums[i + 1]
            let edge = abs(a - b)
            total += edge
            gain = max(gain, abs(nums[0] - b) - edge, abs(nums[n - 1] - a) - edge)
            highLow = max(highLow, min(a, b))
            lowHigh = min(lowHigh, max(a, b))
        }

        return total + max(gain, 2 * (highLow - lowHigh))
    }
}
```

```rust
impl Solution {
    pub fn max_value_after_reverse(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut total = 0;
        let mut gain = 0;
        let mut high_low = i32::MIN;
        let mut low_high = i32::MAX;

        for pair in nums.windows(2) {
            let (a, b) = (pair[0], pair[1]);
            let edge = (a - b).abs();
            total += edge;
            gain = gain
                .max((nums[0] - b).abs() - edge)
                .max((nums[n - 1] - a).abs() - edge);
            high_low = high_low.max(a.min(b));
            low_high = low_high.min(a.max(b));
        }

        total + gain.max(2 * (high_low - low_high))
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxValueAfterReverse(nums: number[]): number {
        const n = nums.length;
        let total = 0;
        let gain = 0;
        let highLow = -Infinity;
        let lowHigh = Infinity;

        for (let i = 0; i + 1 < n; i++) {
            const a = nums[i];
            const b = nums[i + 1];
            const edge = Math.abs(a - b);
            total += edge;
            gain = Math.max(
                gain,
                Math.abs(nums[0] - b) - edge,
                Math.abs(nums[n - 1] - a) - edge,
            );
            highLow = Math.max(highLow, Math.min(a, b));
            lowHigh = Math.min(lowHigh, Math.max(a, b));
        }

        return total + Math.max(gain, 2 * (highLow - lowHigh));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Recomputing the Whole Array After Each Reversal

Actually reversing a subarray and re-summing the differences costs $O(n)$ per candidate, which makes the brute force $O(n^3)$. Only the one or two neighbor pairs at the cuts change, so each candidate can be priced in $O(1)$.

### Forgetting Reversals That Touch an End

A reversal that starts at index `0` or ends at index `n - 1` has only one cut, and its gain is not captured by the two-interval formula. Always compare against `|nums[0] - b|` and `|nums[n - 1] - a|` as well.

### Taking a Negative Gain

Reversing is optional, and the interior formula `2 * (highLow - lowHigh)` is negative when the edge intervals overlap. Take the maximum with the end-reversal gain, which starts at `0`, instead of adding the formula's value directly.
