## Prerequisites

- **Weighted sums** — Multiply each array element by its index and add the products.

---

## 1. Update the Score After Each Rotation

### Intuition

Moving every element one position to the right would increase the score by the array sum. One element wraps around. The last element `x` would have weight `n` after the shift, but its actual new weight is zero. Subtract `n * x` to correct that one contribution.

The elements wrap in reverse order of their original indices. This lets us evaluate all rotations without moving any values.

### Walkthrough

For `[3,-1,2]`, the total is `4` and the initial score is `3`. Moving `2` to the front changes the score to `3 + 4 - 3 * 2 = 1`. Next `-1` wraps, giving `1 + 4 - 3 * (-1) = 8`. The maximum is `8`.

### Algorithm

1. Compute the sum and the score of the original array.
2. Set the best score to the initial score.
3. Visit indices from `n - 1` down to `1`. Add the array sum and subtract `n * nums[i]`.
4. Keep the largest score seen and return it.

::tabs-start

```python
class Solution:
    def maxRotateFunction(self, nums: List[int]) -> int:
        total = sum(nums)
        score = sum(i * x for i, x in enumerate(nums))
        best = score
        for i in range(len(nums) - 1, 0, -1):
            score += total - len(nums) * nums[i]
            best = max(best, score)
        return best
```

```java
class Solution {
    public int maxRotateFunction(int[] nums) {
        long total = 0, score = 0;
        for (int i = 0; i < nums.length; i++) {
            total += nums[i];
            score += (long) i * nums[i];
        }
        long best = score;
        for (int i = nums.length - 1; i > 0; i--) {
            score += total - (long) nums.length * nums[i];
            best = Math.max(best, score);
        }
        return (int) best;
    }
}
```

```cpp
class Solution {
public:
    int maxRotateFunction(vector<int>& nums) {
        int n = nums.size();
        long long total = 0, score = 0;
        for (int i = 0; i < n; i++) {
            total += nums[i];
            score += (long long) i * nums[i];
        }
        long long best = score;
        for (int i = n - 1; i > 0; i--) {
            score += total - (long long) n * nums[i];
            best = max(best, score);
        }
        return (int) best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxRotateFunction(nums) {
        let total = 0,
            score = 0;
        for (let i = 0; i < nums.length; i++) {
            total += nums[i];
            score += i * nums[i];
        }
        let best = score;
        for (let i = nums.length - 1; i > 0; i--) {
            score += total - nums.length * nums[i];
            best = Math.max(best, score);
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public int MaxRotateFunction(int[] nums) {
        long total = 0, score = 0;
        for (int i = 0; i < nums.Length; i++) {
            total += nums[i];
            score += (long) i * nums[i];
        }
        long best = score;
        for (int i = nums.Length - 1; i > 0; i--) {
            score += total - (long) nums.Length * nums[i];
            best = Math.Max(best, score);
        }
        return (int) best;
    }
}
```

```go
func maxRotateFunction(nums []int) int {
	var total, score int64
	for i, x := range nums {
		total += int64(x)
		score += int64(i) * int64(x)
	}
	best := score
	for i := len(nums) - 1; i > 0; i-- {
		score += total - int64(len(nums))*int64(nums[i])
		if score > best {
			best = score
		}
	}
	return int(best)
}
```

```kotlin
class Solution {
    fun maxRotateFunction(nums: IntArray): Int {
        var total = 0L
        var score = 0L
        for (i in nums.indices) {
            total += nums[i]
            score += i.toLong() * nums[i]
        }
        var best = score
        for (i in nums.lastIndex downTo 1) {
            score += total - nums.size.toLong() * nums[i]
            best = maxOf(best, score)
        }
        return best.toInt()
    }
}
```

```swift
class Solution {
    func maxRotateFunction(_ nums: [Int]) -> Int {
        var total = 0, score = 0
        for (i, x) in nums.enumerated() {
            total += x
            score += i * x
        }
        var best = score
        for x in nums.dropFirst().reversed() {
            score += total - nums.count * x
            best = max(best, score)
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn max_rotate_function(nums: Vec<i32>) -> i32 {
        let mut total = 0i64;
        let mut score = 0i64;
        for (i, &x) in nums.iter().enumerate() {
            total += x as i64;
            score += i as i64 * x as i64;
        }
        let mut best = score;
        for &x in nums.iter().skip(1).rev() {
            score += total - nums.len() as i64 * x as i64;
            best = best.max(score);
        }
        best as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxRotateFunction(nums: number[]): number {
        let total = 0,
            score = 0;
        for (let i = 0; i < nums.length; i++) {
            total += nums[i];
            score += i * nums[i];
        }
        let best = score;
        for (let i = nums.length - 1; i > 0; i--) {
            score += total - nums.length * nums[i];
            best = Math.max(best, score);
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(n)$ for a constant number of scans. Each new rotation takes one constant-time update.
- **Space complexity:** $O(1)$ beyond the input.

---

## Common Pitfalls

Initialize the maximum with the original score so an all-negative set of scores works. Use a wide accumulator for intermediate scores, even though the final answer fits in a signed 32-bit integer.
