## Prerequisites

- **Sorting** — Ordering numbers from largest to smallest
- **Prefix Sums** — Maintaining a running sum while scanning an array

---

## 1. Greedy Sorting

### Intuition

Suppose we only care about making the first three numbers add up to as much as possible. We would put the three largest numbers first. If we also wanted the best possible sum for the first two numbers, we could put the two largest of those three first.

Sorting in descending order does this for every prefix length at once. For any length $k$, no other arrangement can beat the sum of the $k$ largest numbers. Whenever another arrangement earns a point for a prefix of length $k$, our sorted arrangement must earn that point too.

For example, sorting `[-3, 0, 5, -4, 2]` gives `[5, 2, 0, -3, -4]`. The prefix sums are `[5, 7, 7, 4, 0]`. The zero in the middle of the array earns a point because the running sum stays positive. The final sum of zero earns nothing, so the score is `4`.

We can stop at the first nonpositive sum. The number we just added must be nonpositive, and every remaining number is at most that large.

### Algorithm

1. Sort `nums` in descending order.
2. Start the running sum and score at zero.
3. Add each number to the running sum. Stop if the sum is zero or negative. Otherwise, add one to the score.
4. Return the score.

::tabs-start

```python
class Solution:
    def maxScore(self, nums: List[int]) -> int:
        total = score = 0
        for x in sorted(nums, reverse=True):
            total += x
            if total <= 0:
                break
            score += 1
        return score
```

```java
class Solution {
    public int maxScore(int[] nums) {
        Arrays.sort(nums);
        long sum = 0;
        int score = 0;
        for (int i = nums.length - 1; i >= 0; --i) {
            sum += nums[i];
            if (sum <= 0) break;
            ++score;
        }
        return score;
    }
}
```

```cpp
class Solution {
public:
    int maxScore(vector<int>& nums) {
        sort(nums.rbegin(), nums.rend());
        long long sum = 0;
        int score = 0;
        for (int x : nums) {
            sum += x;
            if (sum <= 0) break;
            ++score;
        }
        return score;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxScore(nums) {
        nums.sort((a, b) => b - a);
        let sum = 0,
            score = 0;
        for (const x of nums) {
            sum += x;
            if (sum <= 0) break;
            ++score;
        }
        return score;
    }
}
```

```csharp
public class Solution {
    public int MaxScore(int[] nums) {
        Array.Sort(nums);
        long sum = 0;
        int score = 0;
        for (int i = nums.Length - 1; i >= 0; --i) {
            sum += nums[i];
            if (sum <= 0) break;
            ++score;
        }
        return score;
    }
}
```

```go
func maxScore(nums []int) int {
    sort.Ints(nums)
    var sum int64
    score := 0
    for i := len(nums) - 1; i >= 0; i-- {
        sum += int64(nums[i])
        if sum <= 0 { break }
        score++
    }
    return score
}
```

```kotlin
class Solution {
    fun maxScore(nums: IntArray): Int {
        nums.sortDescending()
        var sum = 0L
        var score = 0
        for (x in nums) {
            sum += x
            if (sum <= 0) break
            score++
        }
        return score
    }
}
```

```swift
class Solution {
    func maxScore(_ nums: [Int]) -> Int {
        var sum = 0, score = 0
        for x in nums.sorted(by: >) {
            sum += x
            if sum <= 0 { break }
            score += 1
        }
        return score
    }
}
```

```rust
impl Solution {
    pub fn max_score(nums: Vec<i32>) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let mut sum = 0_i64;
        let mut score = 0;
        for x in nums.into_iter().rev() {
            sum += i64::from(x);
            if sum <= 0 { break; }
            score += 1;
        }
        score
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maxScore(nums: number[]): number {
        nums.sort((a, b) => b - a);
        let sum = 0,
            score = 0;
        for (const x of nums) {
            sum += x;
            if (sum <= 0) break;
            ++score;
        }
        return score;
    }
}
```

::tabs-end

### Time & Space Complexity

- Sorting $n$ numbers takes $O(n \log n)$ time. The scan takes $O(n)$ time.
- Python and Swift allocate $O(n)$ space for a sorted copy. The other implementations sort the supplied array in place, with auxiliary space determined by the sorting routine. The scan itself uses $O(1)$ space.

---

## Common Pitfalls

### Stopping at the First Negative Number

A negative number can still contribute a point. In `[7, -3, -2]`, even the last prefix has a positive sum.

### Overflowing the Running Sum

The sum can reach $10^{11}$. Use a 64-bit integer in languages with fixed-width integer types.
