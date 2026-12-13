## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Precomputing cumulative sums to answer subarray sum queries in $O(1)$ time
- **Fixed-Size Sliding Window** - Maintaining a running sum over a contiguous subarray of fixed length in $O(1)$ per step
- **Greedy / Invariant Reasoning** - Relating swap count to the number of misplaced elements inside a target segment

---

## 1. Prefix Sum

### Intuition

Suppose the array contains a total of `ones` elements equal to `1`. Once all `1`s are grouped together, they must occupy some contiguous subarray of length `ones`.

Consider any candidate subarray of length `ones`. Every `1` already inside this window can stay put, while every `0` inside this window must be swapped with a `1` outside the window. Because any two indices can be swapped in one move, the exact number of swaps needed to fill that window with all `1`s equals the number of `0`s inside it (`ones - windowOnes`). Therefore, minimizing swaps is equivalent to maximizing the number of `1`s inside a contiguous subarray of length `ones`. Using a prefix sum array lets us evaluate every candidate window in $O(1)$ time.

### Algorithm

1. Build a prefix sum array `prefix` of length `n + 1`, where `prefix[0] = 0` and `prefix[i + 1] = prefix[i] + data[i]`.
2. Let `ones = prefix[n]`. If `ones <= 1`, return `0` since no swaps are needed.
3. Initialize `maxOnes = 0`. For each starting index `i` from `0` to `n - ones`:
    - Compute the number of `1`s in `[i, i + ones - 1]` as `prefix[i + ones] - prefix[i]`.
    - Update `maxOnes = max(maxOnes, prefix[i + ones] - prefix[i])`.
4. Return `ones - maxOnes`.

::tabs-start

```python
class Solution:
    def minSwaps(self, data: List[int]) -> int:
        n = len(data)
        prefix = [0] * (n + 1)
        for i, val in enumerate(data):
            prefix[i + 1] = prefix[i] + val

        ones = prefix[n]
        if ones <= 1:
            return 0

        max_ones = 0
        for i in range(n - ones + 1):
            max_ones = max(max_ones, prefix[i + ones] - prefix[i])

        return ones - max_ones
```

```java
class Solution {
    public int minSwaps(int[] data) {
        int n = data.length;
        int[] prefix = new int[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + data[i];
        }

        int ones = prefix[n];
        if (ones <= 1) {
            return 0;
        }

        int maxOnes = 0;
        for (int i = 0; i <= n - ones; i++) {
            maxOnes = Math.max(maxOnes, prefix[i + ones] - prefix[i]);
        }

        return ones - maxOnes;
    }
}
```

```cpp
class Solution {
public:
    int minSwaps(vector<int>& data) {
        int n = data.size();
        vector<int> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + data[i];
        }

        int ones = prefix[n];
        if (ones <= 1) {
            return 0;
        }

        int maxOnes = 0;
        for (int i = 0; i <= n - ones; i++) {
            maxOnes = max(maxOnes, prefix[i + ones] - prefix[i]);
        }

        return ones - maxOnes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} data
     * @return {number}
     */
    minSwaps(data) {
        const n = data.length;
        const prefix = new Int32Array(n + 1);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + data[i];
        }

        const ones = prefix[n];
        if (ones <= 1) {
            return 0;
        }

        let maxOnes = 0;
        for (let i = 0; i <= n - ones; i++) {
            maxOnes = Math.max(maxOnes, prefix[i + ones] - prefix[i]);
        }

        return ones - maxOnes;
    }
}
```

```csharp
public class Solution {
    public int MinSwaps(int[] data) {
        int n = data.Length;
        int[] prefix = new int[n + 1];
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + data[i];
        }

        int ones = prefix[n];
        if (ones <= 1) {
            return 0;
        }

        int maxOnes = 0;
        for (int i = 0; i <= n - ones; i++) {
            maxOnes = Math.Max(maxOnes, prefix[i + ones] - prefix[i]);
        }

        return ones - maxOnes;
    }
}
```

```go
func minSwaps(data []int) int {
    n := len(data)
    prefix := make([]int, n+1)
    for i, val := range data {
        prefix[i+1] = prefix[i] + val
    }

    ones := prefix[n]
    if ones <= 1 {
        return 0
    }

    maxOnes := 0
    for i := 0; i <= n-ones; i++ {
        cur := prefix[i+ones] - prefix[i]
        if cur > maxOnes {
            maxOnes = cur
        }
    }

    return ones - maxOnes
}
```

```kotlin
class Solution {
    fun minSwaps(data: IntArray): Int {
        val n = data.size
        val prefix = IntArray(n + 1)
        for (i in 0 until n) {
            prefix[i + 1] = prefix[i] + data[i]
        }

        val ones = prefix[n]
        if (ones <= 1) {
            return 0
        }

        var maxOnes = 0
        for (i in 0..(n - ones)) {
            maxOnes = maxOf(maxOnes, prefix[i + ones] - prefix[i])
        }

        return ones - maxOnes
    }
}
```

```swift
class Solution {
    func minSwaps(_ data: [Int]) -> Int {
        let n = data.count
        var prefix = [Int](repeating: 0, count: n + 1)
        for i in 0..<n {
            prefix[i + 1] = prefix[i] + data[i]
        }

        let ones = prefix[n]
        if ones <= 1 {
            return 0
        }

        var maxOnes = 0
        for i in 0...(n - ones) {
            maxOnes = max(maxOnes, prefix[i + ones] - prefix[i])
        }

        return ones - maxOnes
    }
}
```

```rust
impl Solution {
    pub fn min_swaps(data: Vec<i32>) -> i32 {
        let n = data.len();
        let mut prefix = vec![0; n + 1];
        for i in 0..n {
            prefix[i + 1] = prefix[i] + data[i];
        }

        let ones = prefix[n] as usize;
        if ones <= 1 {
            return 0;
        }

        let mut max_ones = 0;
        for i in 0..=(n - ones) {
            max_ones = max_ones.max(prefix[i + ones] - prefix[i]);
        }

        ones as i32 - max_ones
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} data
     * @return {number}
     */
    minSwaps(data: number[]): number {
        const n = data.length;
        const prefix = new Int32Array(n + 1);
        for (let i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + data[i];
        }

        const ones = prefix[n];
        if (ones <= 1) {
            return 0;
        }

        let maxOnes = 0;
        for (let i = 0; i <= n - ones; i++) {
            maxOnes = Math.max(maxOnes, prefix[i + ones] - prefix[i]);
        }

        return ones - maxOnes;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `data`.

---

## 2. Sliding Window

### Intuition

We do not need an auxiliary prefix sum array to track the number of `1`s in every window of length `ones`. Once we know the total number of `1`s, we can slide a fixed window of size `ones` across `data` using only a running sum `windowOnes`.

Moving the window one position to the right simply adds the entering element `data[i]` and subtracts the departing element `data[i - ones]`. Recording the largest `windowOnes` seen across all positions gives the minimum swaps `ones - maxOnes` in $O(1)$ extra space.

### Algorithm

1. Compute `ones`, the sum of all elements in `data`. If `ones <= 1`, return `0`.
2. Compute `windowOnes` as the sum of the first `ones` elements, and set `maxOnes = windowOnes`.
3. For each index `i` from `ones` to `n - 1`:
    - Update `windowOnes += data[i] - data[i - ones]`.
    - Update `maxOnes = max(maxOnes, windowOnes)`.
4. Return `ones - maxOnes`.

::tabs-start

```python
class Solution:
    def minSwaps(self, data: List[int]) -> int:
        ones = sum(data)
        if ones <= 1:
            return 0

        window_ones = sum(data[:ones])
        max_ones = window_ones

        for i in range(ones, len(data)):
            window_ones += data[i] - data[i - ones]
            max_ones = max(max_ones, window_ones)

        return ones - max_ones
```

```java
class Solution {
    public int minSwaps(int[] data) {
        int ones = 0;
        for (int val : data) {
            ones += val;
        }
        if (ones <= 1) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < ones; i++) {
            windowOnes += data[i];
        }

        int maxOnes = windowOnes;
        for (int i = ones; i < data.length; i++) {
            windowOnes += data[i] - data[i - ones];
            maxOnes = Math.max(maxOnes, windowOnes);
        }

        return ones - maxOnes;
    }
}
```

```cpp
class Solution {
public:
    int minSwaps(vector<int>& data) {
        int ones = 0;
        for (int val : data) {
            ones += val;
        }
        if (ones <= 1) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < ones; i++) {
            windowOnes += data[i];
        }

        int maxOnes = windowOnes;
        int n = data.size();
        for (int i = ones; i < n; i++) {
            windowOnes += data[i] - data[i - ones];
            maxOnes = max(maxOnes, windowOnes);
        }

        return ones - maxOnes;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} data
     * @return {number}
     */
    minSwaps(data) {
        let ones = 0;
        for (const val of data) {
            ones += val;
        }
        if (ones <= 1) {
            return 0;
        }

        let windowOnes = 0;
        for (let i = 0; i < ones; i++) {
            windowOnes += data[i];
        }

        let maxOnes = windowOnes;
        for (let i = ones; i < data.length; i++) {
            windowOnes += data[i] - data[i - ones];
            maxOnes = Math.max(maxOnes, windowOnes);
        }

        return ones - maxOnes;
    }
}
```

```csharp
public class Solution {
    public int MinSwaps(int[] data) {
        int ones = 0;
        foreach (int val in data) {
            ones += val;
        }
        if (ones <= 1) {
            return 0;
        }

        int windowOnes = 0;
        for (int i = 0; i < ones; i++) {
            windowOnes += data[i];
        }

        int maxOnes = windowOnes;
        for (int i = ones; i < data.Length; i++) {
            windowOnes += data[i] - data[i - ones];
            maxOnes = Math.Max(maxOnes, windowOnes);
        }

        return ones - maxOnes;
    }
}
```

```go
func minSwaps(data []int) int {
    ones := 0
    for _, val := range data {
        ones += val
    }
    if ones <= 1 {
        return 0
    }

    windowOnes := 0
    for i := 0; i < ones; i++ {
        windowOnes += data[i]
    }

    maxOnes := windowOnes
    for i := ones; i < len(data); i++ {
        windowOnes += data[i] - data[i-ones]
        if windowOnes > maxOnes {
            maxOnes = windowOnes
        }
    }

    return ones - maxOnes
}
```

```kotlin
class Solution {
    fun minSwaps(data: IntArray): Int {
        val ones = data.sum()
        if (ones <= 1) {
            return 0
        }

        var windowOnes = 0
        for (i in 0 until ones) {
            windowOnes += data[i]
        }

        var maxOnes = windowOnes
        for (i in ones until data.size) {
            windowOnes += data[i] - data[i - ones]
            maxOnes = maxOf(maxOnes, windowOnes)
        }

        return ones - maxOnes
    }
}
```

```swift
class Solution {
    func minSwaps(_ data: [Int]) -> Int {
        let ones = data.reduce(0, +)
        if ones <= 1 {
            return 0
        }

        var windowOnes = 0
        for i in 0..<ones {
            windowOnes += data[i]
        }

        var maxOnes = windowOnes
        for i in ones..<data.count {
            windowOnes += data[i] - data[i - ones]
            maxOnes = max(maxOnes, windowOnes)
        }

        return ones - maxOnes
    }
}
```

```rust
impl Solution {
    pub fn min_swaps(data: Vec<i32>) -> i32 {
        let ones = data.iter().sum::<i32>() as usize;
        if ones <= 1 {
            return 0;
        }

        let mut window_ones: i32 = data[..ones].iter().sum();
        let mut max_ones = window_ones;

        for i in ones..data.len() {
            window_ones += data[i] - data[i - ones];
            max_ones = max_ones.max(window_ones);
        }

        ones as i32 - max_ones
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} data
     * @return {number}
     */
    minSwaps(data: number[]): number {
        let ones = 0;
        for (const val of data) {
            ones += val;
        }
        if (ones <= 1) {
            return 0;
        }

        let windowOnes = 0;
        for (let i = 0; i < ones; i++) {
            windowOnes += data[i];
        }

        let maxOnes = windowOnes;
        for (let i = ones; i < data.length; i++) {
            windowOnes += data[i] - data[i - ones];
            maxOnes = Math.max(maxOnes, windowOnes);
        }

        return ones - maxOnes;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `data`.

---

## Common Pitfalls

### Confusing Arbitrary Swaps With Adjacent Swaps

This problem allows swapping any two indices in one move, not just adjacent elements. Trying to compute inversion counts or move `1`s toward the median solves the adjacent-swaps variant instead and will overcount moves whenever two distant elements can be exchanged directly.

### Treating the Array as Circular

Unlike the circular version of this problem, the final block of `1`s cannot wrap around from the end of `data` back to index `0`. Stopping the window loop at `n - 1` (without concatenating `data` to itself or taking indices modulo `n`) ensures only valid linear windows are considered.

### Mishandling Arrays With Zero or One `1`

If `data` contains no `1`s (`ones == 0`), a loop that assumes a positive window length or indexes `data[i - 1]` without guarding `ones <= 1` can go out of bounds or produce a wrong count. Returning `0` early whenever `ones <= 1` avoids every degenerate window case.
