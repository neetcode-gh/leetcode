## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window (Fixed Size)** - Evaluating every contiguous subarray of a fixed length $k$ in $O(n)$ time
- **Prefix Sums** - Querying subarray sums in $O(1)$ time after $O(n)$ preprocessing
- **Circular Arrays** - Handling wrap-around indices by either doubling the array or using modulo arithmetic

---

## 1. Prefix Sum on Doubled Array

### Intuition

Suppose `nums` contains `totalOnes` ones in total. Once all ones are grouped together into a single consecutive circular block, they must occupy some circular subarray of length `totalOnes`.

For any candidate window of length `totalOnes`, suppose it currently holds `onesInWindow` ones and `totalOnes - onesInWindow` zeros. Because we can swap any two positions in the array, each zero inside the window can be swapped directly with one of the `totalOnes - onesInWindow` ones sitting outside the window. Thus, the minimum swaps needed to fill that specific window with all ones is exactly `totalOnes - onesInWindow`.

To handle circular wrap-around cleanly, we can conceptually concatenate `nums` with itself and build a prefix sum array of length $2n + 1$. Then every circular window starting at index $i \in [0, n - 1]$ has its count of ones given in $O(1)$ time by `prefix[i + totalOnes] - prefix[i]`.

### Algorithm

1. Count `totalOnes`, the total number of `1`s in `nums`.
2. If `totalOnes <= 1` or `totalOnes == n`, all ones are already grouped, so return `0`.
3. Build a prefix sum array `prefix` of length `2 * n + 1` where `prefix[i + 1] = prefix[i] + nums[i % n]`.
4. Initialize `maxOnes = 0`. For each starting index `i` from `0` to `n - 1`:
    - Compute `onesInWindow = prefix[i + totalOnes] - prefix[i]`.
    - Update `maxOnes = max(maxOnes, onesInWindow)`.
5. Return `totalOnes - maxOnes`.

::tabs-start

```python
class Solution:
    def minSwaps(self, nums: List[int]) -> int:
        n = len(nums)
        total_ones = sum(nums)
        if total_ones <= 1 or total_ones == n:
            return 0

        prefix = [0] * (2 * n + 1)
        for i in range(2 * n):
            prefix[i + 1] = prefix[i] + nums[i % n]

        max_ones = 0
        for i in range(n):
            ones_in_window = prefix[i + total_ones] - prefix[i]
            max_ones = max(max_ones, ones_in_window)

        return total_ones - max_ones
```

```java
public class Solution {
    public int minSwaps(int[] nums) {
        int n = nums.length;
        int totalOnes = 0;
        for (int x : nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        int[] prefix = new int[2 * n + 1];
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        int maxOnes = 0;
        for (int i = 0; i < n; i++) {
            int onesInWindow = prefix[i + totalOnes] - prefix[i];
            maxOnes = Math.max(maxOnes, onesInWindow);
        }

        return totalOnes - maxOnes;
    }
}
```

```cpp
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        int totalOnes = 0;
        for (int x : nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        vector<int> prefix(2 * n + 1, 0);
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        int maxOnes = 0;
        for (int i = 0; i < n; i++) {
            int onesInWindow = prefix[i + totalOnes] - prefix[i];
            maxOnes = max(maxOnes, onesInWindow);
        }

        return totalOnes - maxOnes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minSwaps(nums) {
        const n = nums.length;
        let totalOnes = 0;
        for (const x of nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        const prefix = new Int32Array(2 * n + 1);
        for (let i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        let maxOnes = 0;
        for (let i = 0; i < n; i++) {
            const onesInWindow = prefix[i + totalOnes] - prefix[i];
            if (onesInWindow > maxOnes) {
                maxOnes = onesInWindow;
            }
        }

        return totalOnes - maxOnes;
    }
}
```

```csharp
public class Solution {
    public int MinSwaps(int[] nums) {
        int n = nums.Length;
        int totalOnes = 0;
        foreach (int x in nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        int[] prefix = new int[2 * n + 1];
        for (int i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        int maxOnes = 0;
        for (int i = 0; i < n; i++) {
            int onesInWindow = prefix[i + totalOnes] - prefix[i];
            maxOnes = Math.Max(maxOnes, onesInWindow);
        }

        return totalOnes - maxOnes;
    }
}
```

```go
func minSwaps(nums []int) int {
	n := len(nums)
	totalOnes := 0
	for _, x := range nums {
		totalOnes += x
	}
	if totalOnes <= 1 || totalOnes == n {
		return 0
	}

	prefix := make([]int, 2*n+1)
	for i := 0; i < 2*n; i++ {
		prefix[i+1] = prefix[i] + nums[i%n]
	}

	maxOnes := 0
	for i := 0; i < n; i++ {
		onesInWindow := prefix[i+totalOnes] - prefix[i]
		if onesInWindow > maxOnes {
			maxOnes = onesInWindow
		}
	}

	return totalOnes - maxOnes
}
```

```kotlin
class Solution {
    fun minSwaps(nums: IntArray): Int {
        val n = nums.size
        var totalOnes = 0
        for (x in nums) {
            totalOnes += x
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0
        }

        val prefix = IntArray(2 * n + 1)
        for (i in 0 until 2 * n) {
            prefix[i + 1] = prefix[i] + nums[i % n]
        }

        var maxOnes = 0
        for (i in 0 until n) {
            val onesInWindow = prefix[i + totalOnes] - prefix[i]
            maxOnes = maxOf(maxOnes, onesInWindow)
        }

        return totalOnes - maxOnes
    }
}
```

```swift
class Solution {
    func minSwaps(_ nums: [Int]) -> Int {
        let n = nums.count
        let totalOnes = nums.reduce(0, +)
        if totalOnes <= 1 || totalOnes == n {
            return 0
        }

        var prefix = Array(repeating: 0, count: 2 * n + 1)
        for i in 0..<(2 * n) {
            prefix[i + 1] = prefix[i] + nums[i % n]
        }

        var maxOnes = 0
        for i in 0..<n {
            let onesInWindow = prefix[i + totalOnes] - prefix[i]
            maxOnes = max(maxOnes, onesInWindow)
        }

        return totalOnes - maxOnes
    }
}
```

```rust
impl Solution {
    pub fn min_swaps(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let total_ones = nums.iter().sum::<i32>() as usize;
        if total_ones <= 1 || total_ones == n {
            return 0;
        }

        let mut prefix = vec![0i32; 2 * n + 1];
        for i in 0..(2 * n) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        let mut max_ones = 0;
        for i in 0..n {
            let ones_in_window = prefix[i + total_ones] - prefix[i];
            max_ones = max_ones.max(ones_in_window);
        }

        total_ones as i32 - max_ones
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minSwaps(nums: number[]): number {
        const n = nums.length;
        let totalOnes = 0;
        for (const x of nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes === n) {
            return 0;
        }

        const prefix = new Int32Array(2 * n + 1);
        for (let i = 0; i < 2 * n; i++) {
            prefix[i + 1] = prefix[i] + nums[i % n];
        }

        let maxOnes = 0;
        for (let i = 0; i < n; i++) {
            const onesInWindow = prefix[i + totalOnes] - prefix[i];
            if (onesInWindow > maxOnes) {
                maxOnes = onesInWindow;
            }
        }

        return totalOnes - maxOnes;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Circular Sliding Window

### Intuition

We do not need to allocate an extra prefix sum array because consecutive windows of length `totalOnes` differ by only two elements. When sliding the window one step to the right from starting index `start - 1` to `start`:
- The element `nums[start - 1]` leaves the window.
- The element `nums[(start + totalOnes - 1) % n]` enters the window, wrapping around to the beginning of `nums` via modulo arithmetic.

Updating the running count of ones in $O(1)$ per step evaluates all $n$ circular windows in $O(n)$ time and $O(1)$ extra space.

### Algorithm

1. Count `totalOnes`, the total number of `1`s in `nums`.
2. If `totalOnes <= 1` or `totalOnes == n`, return `0`.
3. Compute `windowOnes`, the sum of the initial window `nums[0 .. totalOnes - 1]`, and set `maxOnes = windowOnes`.
4. For `start` from `1` to `n - 1`:
    - Update `windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1]`.
    - Update `maxOnes = max(maxOnes, windowOnes)`.
5. Return `totalOnes - maxOnes`.

::tabs-start

```python
class Solution:
    def minSwaps(self, nums: List[int]) -> int:
        n = len(nums)
        total_ones = sum(nums)
        if total_ones <= 1 or total_ones == n:
            return 0

        window_ones = sum(nums[:total_ones])
        max_ones = window_ones

        for start in range(1, n):
            window_ones += nums[(start + total_ones - 1) % n] - nums[start - 1]
            max_ones = max(max_ones, window_ones)

        return total_ones - max_ones
```

```java
public class Solution {
    public int minSwaps(int[] nums) {
        int n = nums.length;
        int totalOnes = 0;
        for (int x : nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < totalOnes; i++) {
            windowOnes += nums[i];
        }
        int maxOnes = windowOnes;

        for (int start = 1; start < n; start++) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1];
            maxOnes = Math.max(maxOnes, windowOnes);
        }

        return totalOnes - maxOnes;
    }
}
```

```cpp
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        int totalOnes = 0;
        for (int x : nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < totalOnes; i++) {
            windowOnes += nums[i];
        }
        int maxOnes = windowOnes;

        for (int start = 1; start < n; start++) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1];
            maxOnes = max(maxOnes, windowOnes);
        }

        return totalOnes - maxOnes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minSwaps(nums) {
        const n = nums.length;
        let totalOnes = 0;
        for (const x of nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes === n) {
            return 0;
        }

        let windowOnes = 0;
        for (let i = 0; i < totalOnes; i++) {
            windowOnes += nums[i];
        }
        let maxOnes = windowOnes;

        for (let start = 1; start < n; start++) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1];
            if (windowOnes > maxOnes) {
                maxOnes = windowOnes;
            }
        }

        return totalOnes - maxOnes;
    }
}
```

```csharp
public class Solution {
    public int MinSwaps(int[] nums) {
        int n = nums.Length;
        int totalOnes = 0;
        foreach (int x in nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < totalOnes; i++) {
            windowOnes += nums[i];
        }
        int maxOnes = windowOnes;

        for (int start = 1; start < n; start++) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1];
            maxOnes = Math.Max(maxOnes, windowOnes);
        }

        return totalOnes - maxOnes;
    }
}
```

```go
func minSwaps(nums []int) int {
	n := len(nums)
	totalOnes := 0
	for _, x := range nums {
		totalOnes += x
	}
	if totalOnes <= 1 || totalOnes == n {
		return 0
	}

	windowOnes := 0
	for i := 0; i < totalOnes; i++ {
		windowOnes += nums[i]
	}
	maxOnes := windowOnes

	for start := 1; start < n; start++ {
		windowOnes += nums[(start+totalOnes-1)%n] - nums[start-1]
		if windowOnes > maxOnes {
			maxOnes = windowOnes
		}
	}

	return totalOnes - maxOnes
}
```

```kotlin
class Solution {
    fun minSwaps(nums: IntArray): Int {
        val n = nums.size
        var totalOnes = 0
        for (x in nums) {
            totalOnes += x
        }
        if (totalOnes <= 1 || totalOnes == n) {
            return 0
        }

        var windowOnes = 0
        for (i in 0 until totalOnes) {
            windowOnes += nums[i]
        }
        var maxOnes = windowOnes

        for (start in 1 until n) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1]
            maxOnes = maxOf(maxOnes, windowOnes)
        }

        return totalOnes - maxOnes
    }
}
```

```swift
class Solution {
    func minSwaps(_ nums: [Int]) -> Int {
        let n = nums.count
        let totalOnes = nums.reduce(0, +)
        if totalOnes <= 1 || totalOnes == n {
            return 0
        }

        var windowOnes = 0
        for i in 0..<totalOnes {
            windowOnes += nums[i]
        }
        var maxOnes = windowOnes

        for start in 1..<n {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1]
            maxOnes = max(maxOnes, windowOnes)
        }

        return totalOnes - maxOnes
    }
}
```

```rust
impl Solution {
    pub fn min_swaps(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let total_ones = nums.iter().sum::<i32>() as usize;
        if total_ones <= 1 || total_ones == n {
            return 0;
        }

        let mut window_ones: i32 = nums[..total_ones].iter().sum();
        let mut max_ones = window_ones;

        for start in 1..n {
            window_ones += nums[(start + total_ones - 1) % n] - nums[start - 1];
            max_ones = max_ones.max(window_ones);
        }

        total_ones as i32 - max_ones
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    minSwaps(nums: number[]): number {
        const n = nums.length;
        let totalOnes = 0;
        for (const x of nums) {
            totalOnes += x;
        }
        if (totalOnes <= 1 || totalOnes === n) {
            return 0;
        }

        let windowOnes = 0;
        for (let i = 0; i < totalOnes; i++) {
            windowOnes += nums[i];
        }
        let maxOnes = windowOnes;

        for (let start = 1; start < n; start++) {
            windowOnes += nums[(start + totalOnes - 1) % n] - nums[start - 1];
            if (windowOnes > maxOnes) {
                maxOnes = windowOnes;
            }
        }

        return totalOnes - maxOnes;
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

### Stopping the Window Before Wrap-Around Positions

If you only slide the window up to `n - totalOnes` (as in a non-circular array), you miss valid circular blocks that span the end and beginning of `nums` — for example, `[1, 0, 0, 1]` already has both ones adjacent circularly and needs `0` swaps. Always test all `n` starting positions using modulo arithmetic or a doubled array.

### Mishandling Arrays with Zero Ones

When `nums` contains only zeros (`totalOnes == 0`), a window of size `0` can trigger out-of-bounds indexing or unsigned integer underflow (for example, `start + total_ones - 1` when `start == 0` in Rust). Returning `0` early whenever `totalOnes <= 1 || totalOnes == n` cleanly handles all trivial edge cases.
