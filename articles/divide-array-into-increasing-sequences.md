## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Identifying necessary and sufficient mathematical bounds for partitioning problems
- **Hash Maps** - Counting element frequencies in linear time
- **Sorted Arrays** - Exploiting the fact that duplicate elements appear contiguously in a sorted array

---

## 1. Hash Map Frequency Count

### Intuition

Because every subsequence must be **strictly increasing**, no two copies of the same number can be placed into the same subsequence. If the most frequent number in `nums` appears `maxFreq` times, we must create at least `maxFreq` disjoint subsequences. Since each subsequence needs at least `k` elements, we need at least `maxFreq * k` elements in total, giving the necessary condition `maxFreq * k <= n` (or `maxFreq <= n / k`).

Remarkably, this condition is also **sufficient**. Suppose we create `m = maxFreq` empty subsequences and distribute the sorted array `nums` in round-robin order, assigning `nums[i]` to subsequence `i % m`. Two consecutive elements placed in the same subsequence come from indices `i` and `i + m` in `nums`. Since `nums` is sorted and no value occurs more than `m` times, `nums[i] < nums[i + m]` is guaranteed, so every subsequence is strictly increasing. Because `n >= m * k`, every subsequence receives at least `floor(n / m) >= k` elements.

### Algorithm

1. Count the frequency of every number in `nums` using a hash map and track the maximum frequency `maxFreq`.
2. Return whether `maxFreq <= len(nums) // k` (using integer division avoids 32-bit overflow that `maxFreq * k` could trigger).

::tabs-start

```python
class Solution:
    def canDivideIntoSubsequences(self, nums: List[int], k: int) -> bool:
        freq = Counter(nums)
        max_freq = max(freq.values())
        return max_freq <= len(nums) // k
```

```java
public class Solution {
    public boolean canDivideIntoSubsequences(int[] nums, int k) {
        Map<Integer, Integer> freq = new HashMap<>();
        int maxFreq = 0;
        for (int num : nums) {
            int count = freq.getOrDefault(num, 0) + 1;
            freq.put(num, count);
            maxFreq = Math.max(maxFreq, count);
        }
        return maxFreq <= nums.length / k;
    }
}
```

```cpp
class Solution {
public:
    bool canDivideIntoSubsequences(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        int maxFreq = 0;
        for (int num : nums) {
            maxFreq = max(maxFreq, ++freq[num]);
        }
        return maxFreq <= (int)nums.size() / k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    canDivideIntoSubsequences(nums, k) {
        const freq = new Map();
        let maxFreq = 0;
        for (const num of nums) {
            const count = (freq.get(num) || 0) + 1;
            freq.set(num, count);
            if (count > maxFreq) {
                maxFreq = count;
            }
        }
        return maxFreq <= Math.floor(nums.length / k);
    }
}
```

```csharp
public class Solution {
    public bool CanDivideIntoSubsequences(int[] nums, int k) {
        var freq = new Dictionary<int, int>();
        int maxFreq = 0;
        foreach (int num in nums) {
            freq.TryGetValue(num, out int count);
            count++;
            freq[num] = count;
            maxFreq = Math.Max(maxFreq, count);
        }
        return maxFreq <= nums.Length / k;
    }
}
```

```go
func canDivideIntoSubsequences(nums []int, k int) bool {
    freq := make(map[int]int)
    maxFreq := 0
    for _, num := range nums {
        freq[num]++
        if freq[num] > maxFreq {
            maxFreq = freq[num]
        }
    }
    return maxFreq <= len(nums)/k
}
```

```kotlin
class Solution {
    fun canDivideIntoSubsequences(nums: IntArray, k: Int): Boolean {
        val freq = HashMap<Int, Int>()
        var maxFreq = 0
        for (num in nums) {
            val count = (freq[num] ?: 0) + 1
            freq[num] = count
            maxFreq = maxOf(maxFreq, count)
        }
        return maxFreq <= nums.size / k
    }
}
```

```swift
class Solution {
    func canDivideIntoSubsequences(_ nums: [Int], _ k: Int) -> Bool {
        var freq = [Int: Int]()
        var maxFreq = 0
        for num in nums {
            let count = (freq[num] ?? 0) + 1
            freq[num] = count
            maxFreq = max(maxFreq, count)
        }
        return maxFreq <= nums.count / k
    }
}
```

```rust
impl Solution {
    pub fn can_divide_into_subsequences(nums: Vec<i32>, k: i32) -> bool {
        let mut freq = HashMap::new();
        let mut max_freq = 0usize;
        for &num in &nums {
            let count = freq.entry(num).or_insert(0usize);
            *count += 1;
            max_freq = max_freq.max(*count);
        }
        max_freq <= nums.len() / k as usize
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    canDivideIntoSubsequences(nums: number[], k: number): boolean {
        const freq = new Map<number, number>();
        let maxFreq = 0;
        for (const num of nums) {
            const count = (freq.get(num) ?? 0) + 1;
            freq.set(num, count);
            if (count > maxFreq) {
                maxFreq = count;
            }
        }
        return maxFreq <= Math.floor(nums.length / k);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(u)$

> Where $n$ is the length of `nums` and $u \le n$ is the number of distinct values in `nums`.

---

## 2. One-Pass Greedy (Sorted Run Length)

### Intuition

Because `nums` is already sorted in non-decreasing order, all occurrences of any given number appear consecutively as a single contiguous run. We do not need a hash map at all—we can simply scan the array from left to right, track the length of the current run of equal values, and record the longest run `maxFreq` using $O(1)$ extra space.

### Algorithm

1. Initialize `maxFreq = 1` and `run = 1`.
2. Iterate `i` from `1` to `n - 1`:
    - If `nums[i] == nums[i - 1]`, increment `run`; otherwise, reset `run = 1`.
    - Update `maxFreq = max(maxFreq, run)`.
3. Return `maxFreq <= n / k` (using integer division).

::tabs-start

```python
class Solution:
    def canDivideIntoSubsequences(self, nums: List[int], k: int) -> bool:
        max_freq = run = 1
        for i in range(1, len(nums)):
            if nums[i] == nums[i - 1]:
                run += 1
            else:
                run = 1
            max_freq = max(max_freq, run)
        return max_freq <= len(nums) // k
```

```java
public class Solution {
    public boolean canDivideIntoSubsequences(int[] nums, int k) {
        int maxFreq = 1;
        int run = 1;
        for (int i = 1; i < nums.length; i++) {
            if (nums[i] == nums[i - 1]) {
                run++;
            } else {
                run = 1;
            }
            maxFreq = Math.max(maxFreq, run);
        }
        return maxFreq <= nums.length / k;
    }
}
```

```cpp
class Solution {
public:
    bool canDivideIntoSubsequences(vector<int>& nums, int k) {
        int maxFreq = 1;
        int run = 1;
        for (int i = 1; i < (int)nums.size(); i++) {
            if (nums[i] == nums[i - 1]) {
                run++;
            } else {
                run = 1;
            }
            maxFreq = max(maxFreq, run);
        }
        return maxFreq <= (int)nums.size() / k;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    canDivideIntoSubsequences(nums, k) {
        let maxFreq = 1;
        let run = 1;
        for (let i = 1; i < nums.length; i++) {
            if (nums[i] === nums[i - 1]) {
                run++;
            } else {
                run = 1;
            }
            if (run > maxFreq) {
                maxFreq = run;
            }
        }
        return maxFreq <= Math.floor(nums.length / k);
    }
}
```

```csharp
public class Solution {
    public bool CanDivideIntoSubsequences(int[] nums, int k) {
        int maxFreq = 1;
        int run = 1;
        for (int i = 1; i < nums.Length; i++) {
            if (nums[i] == nums[i - 1]) {
                run++;
            } else {
                run = 1;
            }
            maxFreq = Math.Max(maxFreq, run);
        }
        return maxFreq <= nums.Length / k;
    }
}
```

```go
func canDivideIntoSubsequences(nums []int, k int) bool {
    maxFreq, run := 1, 1
    for i := 1; i < len(nums); i++ {
        if nums[i] == nums[i-1] {
            run++
        } else {
            run = 1
        }
        if run > maxFreq {
            maxFreq = run
        }
    }
    return maxFreq <= len(nums)/k
}
```

```kotlin
class Solution {
    fun canDivideIntoSubsequences(nums: IntArray, k: Int): Boolean {
        var maxFreq = 1
        var run = 1
        for (i in 1 until nums.size) {
            run = if (nums[i] == nums[i - 1]) run + 1 else 1
            maxFreq = maxOf(maxFreq, run)
        }
        return maxFreq <= nums.size / k
    }
}
```

```swift
class Solution {
    func canDivideIntoSubsequences(_ nums: [Int], _ k: Int) -> Bool {
        var maxFreq = 1
        var run = 1
        for i in 1..<nums.count {
            run = nums[i] == nums[i - 1] ? run + 1 : 1
            maxFreq = max(maxFreq, run)
        }
        return maxFreq <= nums.count / k
    }
}
```

```rust
impl Solution {
    pub fn can_divide_into_subsequences(nums: Vec<i32>, k: i32) -> bool {
        let (mut max_freq, mut run) = (1usize, 1usize);
        for i in 1..nums.len() {
            run = if nums[i] == nums[i - 1] { run + 1 } else { 1 };
            max_freq = max_freq.max(run);
        }
        max_freq <= nums.len() / k as usize
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    canDivideIntoSubsequences(nums: number[], k: number): boolean {
        let maxFreq = 1;
        let run = 1;
        for (let i = 1; i < nums.length; i++) {
            if (nums[i] === nums[i - 1]) {
                run++;
            } else {
                run = 1;
            }
            if (run > maxFreq) {
                maxFreq = run;
            }
        }
        return maxFreq <= Math.floor(nums.length / k);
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

### Integer Overflow When Multiplying `maxFreq * k`

With `nums.length` and `k` both up to $10^5$, `maxFreq * k` can reach $10^{10}$, which overflows a 32-bit signed integer in Java, C++, C#, Kotlin, and Rust. Instead of checking `maxFreq * k <= n`, compare `maxFreq <= n / k` using integer division (or promote to a 64-bit integer).

### Floating-Point Division in JavaScript / TypeScript

In JavaScript and TypeScript, `nums.length / k` produces a floating-point number. Checking `maxFreq <= nums.length / k` actually works mathematically for exact division, or better yet, using `Math.floor(nums.length / k)` makes the integer-division bound explicit and consistent across languages.

### Trying to Construct or Simulate Subsequences Explicitly

Explicitly building subsequences with greedy matching or priority queues is unnecessary and error-prone when trying to balance subsequence lengths. The round-robin proof shows that checking the maximum element frequency against `n / k` is both necessary and sufficient.
