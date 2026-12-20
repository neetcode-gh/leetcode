## Prerequisites

- **Subarrays** — Identifying the endpoints and interior of a contiguous range
- **Prefix and Suffix Maxima** — Tracking the largest value seen from either end of an array

---

## 1. Two Directional Scans

### Intuition

Instead of choosing both endpoints of a bowl, pick the tallest element in its interior. Since all values are distinct, every bowl has exactly one such element.

Suppose that element is `nums[j]`. Each endpoint must be taller than `nums[j]`. On the left, the endpoint has to be the **nearest** taller element. If we went any farther, that nearer tall element would be inside the bowl and `nums[j]` would no longer be the tallest interior value. The same reasoning applies on the right.

Conversely, if `nums[j]` has a taller element on each side, choosing the nearest ones gives a valid bowl. Everything between them except `nums[j]` is shorter than `nums[j]`. So each index with a taller value on both sides gives us exactly one bowl.

We can count those indices without finding the endpoints. Locate the global maximum. For any index to its left, we already have a taller value on the right. We only need to check whether the largest value seen so far on the left is taller. A scan from the other end handles indices to the right of the maximum.

In `[9, 2, 5, 1, 7]` the maximum is at the start. Scanning from the right, `7` has no taller neighbor to its right. Each of `1`, `5` and `2` has `7` to its right and `9` to its left. The corresponding bowls are `[5, 1, 7]`, `[9, 2, 5, 1, 7]` and `[9, 2, 5]`.

### Algorithm

1. Find the index of the maximum element.
2. Scan from the left up to the maximum, excluding it. Count each value below the running maximum, then update that maximum.
3. Reset the running maximum and repeat from the right, stopping before the global maximum.
4. Return the total count.

::tabs-start

```python
class Solution:
    def bowlSubarrays(self, nums: List[int]) -> int:
        peak = nums.index(max(nums))
        count = high = 0
        for i in range(peak):
            if nums[i] < high:
                count += 1
            high = max(high, nums[i])
        high = 0
        for i in range(len(nums) - 1, peak, -1):
            if nums[i] < high:
                count += 1
            high = max(high, nums[i])
        return count
```

```java
class Solution {
    public long bowlSubarrays(int[] nums) {
        int peak = 0;
        for (int i = 1; i < nums.length; i++) {
            if (nums[i] > nums[peak]) peak = i;
        }
        long count = 0;
        int high = 0;
        for (int i = 0; i < peak; i++) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        high = 0;
        for (int i = nums.length - 1; i > peak; i--) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    long long bowlSubarrays(vector<int>& nums) {
        int peak = 0;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] > nums[peak]) peak = i;
        }
        long long count = 0;
        int high = 0;
        for (int i = 0; i < peak; i++) {
            if (nums[i] < high) count++;
            high = max(high, nums[i]);
        }
        high = 0;
        for (int i = (int)nums.size() - 1; i > peak; i--) {
            if (nums[i] < high) count++;
            high = max(high, nums[i]);
        }
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    bowlSubarrays(nums) {
        let peak = 0;
        for (let i = 1; i < nums.length; i++) {
            if (nums[i] > nums[peak]) peak = i;
        }
        let count = 0;
        let high = 0;
        for (let i = 0; i < peak; i++) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        high = 0;
        for (let i = nums.length - 1; i > peak; i--) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        return count;
    }
}
```

```csharp
public class Solution {
    public long BowlSubarrays(int[] nums) {
        int peak = 0;
        for (int i = 1; i < nums.Length; i++) {
            if (nums[i] > nums[peak]) peak = i;
        }
        long count = 0;
        int high = 0;
        for (int i = 0; i < peak; i++) {
            if (nums[i] < high) count++;
            high = Math.Max(high, nums[i]);
        }
        high = 0;
        for (int i = nums.Length - 1; i > peak; i--) {
            if (nums[i] < high) count++;
            high = Math.Max(high, nums[i]);
        }
        return count;
    }
}
```

```go
func bowlSubarrays(nums []int) int64 {
    peak := 0
    for i := range nums {
        if nums[i] > nums[peak] { peak = i }
    }
    var count int64
    high := 0
    for i := 0; i < peak; i++ {
        if nums[i] < high { count++ }
        if nums[i] > high { high = nums[i] }
    }
    high = 0
    for i := len(nums) - 1; i > peak; i-- {
        if nums[i] < high { count++ }
        if nums[i] > high { high = nums[i] }
    }
    return count
}
```

```kotlin
class Solution {
    fun bowlSubarrays(nums: IntArray): Long {
        val peak = nums.indices.maxByOrNull { nums[it] }!!
        var count = 0L
        var high = 0
        for (i in 0 until peak) {
            if (nums[i] < high) count++
            high = maxOf(high, nums[i])
        }
        high = 0
        for (i in nums.lastIndex downTo peak + 1) {
            if (nums[i] < high) count++
            high = maxOf(high, nums[i])
        }
        return count
    }
}
```

```swift
class Solution {
    func bowlSubarrays(_ nums: [Int]) -> Int {
        let peak = nums.indices.max { nums[$0] < nums[$1] }!
        var count = 0, high = 0
        for i in 0..<peak {
            if nums[i] < high { count += 1 }
            high = max(high, nums[i])
        }
        high = 0
        for i in stride(from: nums.count - 1, to: peak, by: -1) {
            if nums[i] < high { count += 1 }
            high = max(high, nums[i])
        }
        return count
    }
}
```

```rust
impl Solution {
    pub fn bowl_subarrays(nums: Vec<i32>) -> i64 {
        let peak = (0..nums.len()).max_by_key(|&i| nums[i]).unwrap();
        let mut count = 0;
        let mut high = 0;
        for &x in &nums[..peak] {
            if x < high { count += 1; }
            high = high.max(x);
        }
        high = 0;
        for &x in nums[peak+1..].iter().rev() {
            if x < high { count += 1; }
            high = high.max(x);
        }
        count
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    bowlSubarrays(nums: number[]): number {
        let peak = 0;
        for (let i = 1; i < nums.length; i++) {
            if (nums[i] > nums[peak]) peak = i;
        }
        let count = 0;
        let high = 0;
        for (let i = 0; i < peak; i++) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        high = 0;
        for (let i = nums.length - 1; i > peak; i--) {
            if (nums[i] < high) count++;
            high = Math.max(high, nums[i]);
        }
        return count;
    }
}
```

::tabs-end

### Time & Space Complexity

- Finding the maximum and scanning the two sides take $O(n)$ time for $n$ elements.
- The counters and running maximum use $O(1)$ extra space.

---

## Common Pitfalls

### Counting Every Pair of Taller Endpoints

Several taller values may appear on one side. Only the nearest can serve as the endpoint for this particular tallest interior element.

### Carrying the Maximum Across Scans

Reset the running maximum before starting from the other end. Otherwise, values from the wrong side could make even the last element appear to qualify.
