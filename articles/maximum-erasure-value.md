## Prerequisites

- **Sliding Window** - Grow and shrink a contiguous range while maintaining its sum.
- **Hash Sets** - Quickly test whether a value already occurs in the window.

---

## 1. Sliding Window With a Hash Set

### Intuition

Fix the right endpoint of a subarray. Once we find the longest distinct subarray ending there, every shorter candidate is a suffix of it. Removing a value can only lower the score because all values are positive. So we only need to score the longest valid window at each right endpoint.

When a new value duplicates one in the window, the left endpoint must move past its previous occurrence. Stopping as soon as the duplicate leaves preserves every other value we can still use.

For `nums = [3,7,2,7,9]`, the first three values form a valid window worth `12`. The next `7` forces us to remove `3` and the old `7`. We keep `2`, append the new `7`, and get a sum of `9`. Appending `9` gives `[2,7,9]` with the best score of `18`.

### Algorithm

1. Initialize an empty set `seen`. Set the left index, running sum, and best score to zero.
2. For each incoming value, remove elements from the left while the value is in `seen`. For every removal, subtract that element from the running sum, erase it from the set, and advance the left index.
3. Insert the incoming value, add it to the sum, and update the best score.
4. Return the best score after scanning the array.

::tabs-start

```python
class Solution:
    def maximumUniqueSubarray(self, nums: List[int]) -> int:
        seen = set()
        left = total = best = 0
        for v in nums:
            while v in seen:
                seen.remove(nums[left])
                total -= nums[left]
                left += 1
            seen.add(v)
            total += v
            best = max(best, total)
        return best
```

```java
class Solution {
    public int maximumUniqueSubarray(int[] nums) {
        Set<Integer> seen = new HashSet<>();
        int left = 0, total = 0, best = 0;
        for (int v : nums) {
            while (seen.contains(v)) {
                seen.remove(nums[left]);
                total -= nums[left++];
            }
            seen.add(v);
            total += v;
            best = Math.max(best, total);
        }
        return best;
    }
}
```

```cpp
class Solution {
public:
    int maximumUniqueSubarray(vector<int>& nums) {
        unordered_set<int> seen;
        int left = 0, total = 0, best = 0;
        for (int v : nums) {
            while (seen.count(v)) {
                seen.erase(nums[left]);
                total -= nums[left++];
            }
            seen.insert(v);
            total += v;
            best = max(best, total);
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumUniqueSubarray(nums) {
        const seen = new Set();
        let left = 0,
            total = 0,
            best = 0;
        for (const v of nums) {
            while (seen.has(v)) {
                seen.delete(nums[left]);
                total -= nums[left++];
            }
            seen.add(v);
            total += v;
            best = Math.max(best, total);
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public int MaximumUniqueSubarray(int[] nums) {
        var seen = new HashSet<int>();
        int left = 0, total = 0, best = 0;
        foreach (int v in nums) {
            while (seen.Contains(v)) {
                seen.Remove(nums[left]);
                total -= nums[left++];
            }
            seen.Add(v);
            total += v;
            best = Math.Max(best, total);
        }
        return best;
    }
}
```

```go
func maximumUniqueSubarray(nums []int) int {
    seen := make(map[int]bool)
    left, total, best := 0, 0, 0
    for _, v := range nums {
        for seen[v] {
            delete(seen, nums[left])
            total -= nums[left]
            left++
        }
        seen[v] = true
        total += v
        if total > best {
            best = total
        }
    }
    return best
}
```

```kotlin
class Solution {
    fun maximumUniqueSubarray(nums: IntArray): Int {
        val seen = mutableSetOf<Int>()
        var left = 0
        var total = 0
        var best = 0
        for (v in nums) {
            while (v in seen) {
                seen.remove(nums[left])
                total -= nums[left++]
            }
            seen.add(v)
            total += v
            best = maxOf(best, total)
        }
        return best
    }
}
```

```swift
class Solution {
    func maximumUniqueSubarray(_ nums: [Int]) -> Int {
        var seen = Set<Int>()
        var left = 0, total = 0, best = 0
        for v in nums {
            while seen.contains(v) {
                seen.remove(nums[left])
                total -= nums[left]
                left += 1
            }
            seen.insert(v)
            total += v
            best = max(best, total)
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn maximum_unique_subarray(nums: Vec<i32>) -> i32 {
        let mut seen = HashSet::new();
        let (mut left, mut total, mut best) = (0, 0, 0);
        for &v in &nums {
            while seen.contains(&v) {
                seen.remove(&nums[left]);
                total -= nums[left];
                left += 1;
            }
            seen.insert(v);
            total += v;
            best = best.max(total);
        }
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumUniqueSubarray(nums: number[]): number {
        const seen = new Set();
        let left = 0,
            total = 0,
            best = 0;
        for (const v of nums) {
            while (seen.has(v)) {
                seen.delete(nums[left]);
                total -= nums[left++];
            }
            seen.add(v);
            total += v;
            best = Math.max(best, total);
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n)$ on average. Each element enters the window once and leaves at most once.
- Space complexity is $O(\min(n,U))$ for the set.

> Here $n$ is the length of `nums` and $U$ is the number of possible values, which is $10^4$.

---

## Common Pitfalls

### Removing Only the Duplicate

Deleting the old `7` from `[3,7,2]` while keeping `3` and `2` would skip over an element in the middle of the array. Remove the entire prefix through the old `7`.

### Clearing the Whole Window

Discarding all of `[3,7,2]` would lose the `2` that belongs in the optimal window. Stop shrinking as soon as the incoming value is absent.
