## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Kadane's Algorithm** - Finding the maximum or minimum sum of a contiguous subarray in $O(n)$ time
- **Prefix Sums** - Expressing any contiguous subarray sum as the difference between two prefix sums
- **Greedy State Tracking** - Maintaining running extrema in a single linear pass

---

## 1. Kadane's Algorithm

### Intuition

The absolute value of a subarray sum is maximized when the subarray sum is either as positive as possible or as negative as possible. That means we only need two quantities:
- `maxSum`, the largest sum of any contiguous subarray (including the empty subarray with sum `0`).
- `minSum`, the smallest sum of any contiguous subarray (including the empty subarray with sum `0`).

Both can be computed simultaneously in a single pass using Kadane's algorithm: at each element `x`, we either extend the previous running subarray or start a fresh subarray at `x`. The answer is `max(maxSum, -minSum)`.

### Algorithm

1. Initialize `curMax = 0`, `curMin = 0`, `maxSum = 0`, and `minSum = 0`.
2. For each element `x` in `nums`:
    - Update `curMax = max(x, curMax + x)` and `maxSum = max(maxSum, curMax)`.
    - Update `curMin = min(x, curMin + x)` and `minSum = min(minSum, curMin)`.
3. Return `max(maxSum, -minSum)`.

::tabs-start

```python
class Solution:
    def maxAbsoluteSum(self, nums: List[int]) -> int:
        cur_max = cur_min = 0
        max_sum = min_sum = 0

        for x in nums:
            cur_max = max(x, cur_max + x)
            cur_min = min(x, cur_min + x)
            max_sum = max(max_sum, cur_max)
            min_sum = min(min_sum, cur_min)

        return max(max_sum, -min_sum)
```

```java
public class Solution {
    public int maxAbsoluteSum(int[] nums) {
        int curMax = 0, curMin = 0;
        int maxSum = 0, minSum = 0;

        for (int x : nums) {
            curMax = Math.max(x, curMax + x);
            curMin = Math.min(x, curMin + x);
            maxSum = Math.max(maxSum, curMax);
            minSum = Math.min(minSum, curMin);
        }

        return Math.max(maxSum, -minSum);
    }
}
```

```cpp
class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {
        int curMax = 0, curMin = 0;
        int maxSum = 0, minSum = 0;

        for (int x : nums) {
            curMax = max(x, curMax + x);
            curMin = min(x, curMin + x);
            maxSum = max(maxSum, curMax);
            minSum = min(minSum, curMin);
        }

        return max(maxSum, -minSum);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxAbsoluteSum(nums) {
        let curMax = 0,
            curMin = 0;
        let maxSum = 0,
            minSum = 0;

        for (const x of nums) {
            curMax = Math.max(x, curMax + x);
            curMin = Math.min(x, curMin + x);
            maxSum = Math.max(maxSum, curMax);
            minSum = Math.min(minSum, curMin);
        }

        return Math.max(maxSum, -minSum);
    }
}
```

```csharp
public class Solution {
    public int MaxAbsoluteSum(int[] nums) {
        int curMax = 0, curMin = 0;
        int maxSum = 0, minSum = 0;

        foreach (int x in nums) {
            curMax = Math.Max(x, curMax + x);
            curMin = Math.Min(x, curMin + x);
            maxSum = Math.Max(maxSum, curMax);
            minSum = Math.Min(minSum, curMin);
        }

        return Math.Max(maxSum, -minSum);
    }
}
```

```go
func maxAbsoluteSum(nums []int) int {
	curMax, curMin := 0, 0
	maxSum, minSum := 0, 0

	for _, x := range nums {
		if curMax+x > x {
			curMax += x
		} else {
			curMax = x
		}
		if curMin+x < x {
			curMin += x
		} else {
			curMin = x
		}
		if curMax > maxSum {
			maxSum = curMax
		}
		if curMin < minSum {
			minSum = curMin
		}
	}

	if -minSum > maxSum {
		return -minSum
	}
	return maxSum
}
```

```kotlin
class Solution {
    fun maxAbsoluteSum(nums: IntArray): Int {
        var curMax = 0
        var curMin = 0
        var maxSum = 0
        var minSum = 0

        for (x in nums) {
            curMax = maxOf(x, curMax + x)
            curMin = minOf(x, curMin + x)
            maxSum = maxOf(maxSum, curMax)
            minSum = minOf(minSum, curMin)
        }

        return maxOf(maxSum, -minSum)
    }
}
```

```swift
class Solution {
    func maxAbsoluteSum(_ nums: [Int]) -> Int {
        var curMax = 0
        var curMin = 0
        var maxSum = 0
        var minSum = 0

        for x in nums {
            curMax = max(x, curMax + x)
            curMin = min(x, curMin + x)
            maxSum = max(maxSum, curMax)
            minSum = min(minSum, curMin)
        }

        return max(maxSum, -minSum)
    }
}
```

```rust
impl Solution {
    pub fn max_absolute_sum(nums: Vec<i32>) -> i32 {
        let (mut cur_max, mut cur_min) = (0, 0);
        let (mut max_sum, mut min_sum) = (0, 0);

        for x in nums {
            cur_max = x.max(cur_max + x);
            cur_min = x.min(cur_min + x);
            max_sum = max_sum.max(cur_max);
            min_sum = min_sum.min(cur_min);
        }

        max_sum.max(-min_sum)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxAbsoluteSum(nums: number[]): number {
        let curMax = 0,
            curMin = 0;
        let maxSum = 0,
            minSum = 0;

        for (const x of nums) {
            curMax = Math.max(x, curMax + x);
            curMin = Math.min(x, curMin + x);
            maxSum = Math.max(maxSum, curMax);
            minSum = Math.min(minSum, curMin);
        }

        return Math.max(maxSum, -minSum);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 2. Prefix Sum (Max Prefix Minus Min Prefix)

### Intuition

Define the prefix sum $P[k] = \sum_{t=0}^{k-1} \text{nums}[t]$ with $P[0] = 0$. The sum of any contiguous subarray `nums[l..r]` is $P[r + 1] - P[l]$, so its absolute sum is $|P[r + 1] - P[l]|$.

Notice that absolute difference is symmetric: whether the maximum prefix sum occurs after the minimum prefix sum (giving a positive subarray sum) or before it (giving a negative subarray sum), the pair `(minPrefix, maxPrefix)` always defines a valid subarray whose absolute sum is `maxPrefix - minPrefix`. Because `prefix = 0` is included as $P[0]$, subarrays starting at index `0` and the empty subarray are handled automatically.

### Algorithm

1. Initialize `prefix = 0`, `minPrefix = 0`, and `maxPrefix = 0`.
2. For each element `x` in `nums`:
    - Add `x` to `prefix`.
    - Update `minPrefix = min(minPrefix, prefix)`.
    - Update `maxPrefix = max(maxPrefix, prefix)`.
3. Return `maxPrefix - minPrefix`.

::tabs-start

```python
class Solution:
    def maxAbsoluteSum(self, nums: List[int]) -> int:
        prefix = 0
        min_prefix = 0
        max_prefix = 0

        for x in nums:
            prefix += x
            min_prefix = min(min_prefix, prefix)
            max_prefix = max(max_prefix, prefix)

        return max_prefix - min_prefix
```

```java
public class Solution {
    public int maxAbsoluteSum(int[] nums) {
        int prefix = 0;
        int minPrefix = 0;
        int maxPrefix = 0;

        for (int x : nums) {
            prefix += x;
            minPrefix = Math.min(minPrefix, prefix);
            maxPrefix = Math.max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
    }
}
```

```cpp
class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {
        int prefix = 0;
        int minPrefix = 0;
        int maxPrefix = 0;

        for (int x : nums) {
            prefix += x;
            minPrefix = min(minPrefix, prefix);
            maxPrefix = max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxAbsoluteSum(nums) {
        let prefix = 0;
        let minPrefix = 0;
        let maxPrefix = 0;

        for (const x of nums) {
            prefix += x;
            minPrefix = Math.min(minPrefix, prefix);
            maxPrefix = Math.max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
    }
}
```

```csharp
public class Solution {
    public int MaxAbsoluteSum(int[] nums) {
        int prefix = 0;
        int minPrefix = 0;
        int maxPrefix = 0;

        foreach (int x in nums) {
            prefix += x;
            minPrefix = Math.Min(minPrefix, prefix);
            maxPrefix = Math.Max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
    }
}
```

```go
func maxAbsoluteSum(nums []int) int {
	prefix := 0
	minPrefix := 0
	maxPrefix := 0

	for _, x := range nums {
		prefix += x
		if prefix < minPrefix {
			minPrefix = prefix
		}
		if prefix > maxPrefix {
			maxPrefix = prefix
		}
	}

	return maxPrefix - minPrefix
}
```

```kotlin
class Solution {
    fun maxAbsoluteSum(nums: IntArray): Int {
        var prefix = 0
        var minPrefix = 0
        var maxPrefix = 0

        for (x in nums) {
            prefix += x
            minPrefix = minOf(minPrefix, prefix)
            maxPrefix = maxOf(maxPrefix, prefix)
        }

        return maxPrefix - minPrefix
    }
}
```

```swift
class Solution {
    func maxAbsoluteSum(_ nums: [Int]) -> Int {
        var prefix = 0
        var minPrefix = 0
        var maxPrefix = 0

        for x in nums {
            prefix += x
            minPrefix = min(minPrefix, prefix)
            maxPrefix = max(maxPrefix, prefix)
        }

        return maxPrefix - minPrefix
    }
}
```

```rust
impl Solution {
    pub fn max_absolute_sum(nums: Vec<i32>) -> i32 {
        let mut prefix = 0;
        let mut min_prefix = 0;
        let mut max_prefix = 0;

        for x in nums {
            prefix += x;
            min_prefix = min_prefix.min(prefix);
            max_prefix = max_prefix.max(prefix);
        }

        max_prefix - min_prefix
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxAbsoluteSum(nums: number[]): number {
        let prefix = 0;
        let minPrefix = 0;
        let maxPrefix = 0;

        for (const x of nums) {
            prefix += x;
            minPrefix = Math.min(minPrefix, prefix);
            maxPrefix = Math.max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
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

### Forgetting to Include Prefix Sum 0

In the prefix sum approach, initializing `minPrefix` and `maxPrefix` to `nums[0]` (or `±∞`) instead of `0` misses subarrays that start at index `0`. For example, on `nums = [4, 2, 3]`, the prefix sums after index `0` are `4, 6, 9`, giving `9 - 4 = 5` instead of `9 - 0 = 9`. Always include the empty prefix `P[0] = 0`.

### Trying to Track Only `abs(curSum)` in Kadane's Algorithm

Taking `abs()` inside a single Kadane variable fails because a large positive running sum and a large negative running sum evolve differently as new numbers arrive. You must track the maximum and minimum subarray sums independently (or track prefix sum extrema) and compare their magnitudes at the end.
