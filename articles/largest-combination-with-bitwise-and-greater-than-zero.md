## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Representation** - Understanding how integers are represented as sums of powers of two
- **Bitwise AND & Bit Shifts** - Checking whether a specific bit is set using `num & (1 << bit)` or right-shifting with `num >>= 1`
- **Greedy Observation** - Reducing a subset selection problem to an independent check per bit position

---

## 1. Bit Frequency Array

### Intuition

The bitwise AND of a group of numbers is greater than `0` if and only if there is at least one bit position where every chosen number has a `1`. Conversely, for any fixed bit position `b`, all numbers in `candidates` that have bit `b` set form a valid combination whose bitwise AND is at least $2^b > 0$.

Therefore, the largest valid combination size is simply the maximum number of elements in `candidates` that share a `1` at the same bit position. Since every element satisfies $\text{candidates}[i] \le 10^7 < 2^{24} = 16{,}777{,}216$, only 24 bit positions (`0` through `23`) can ever be set. We can tally set bits for every number into a 24-element frequency array by repeatedly shifting each number right until it becomes `0`, then return the largest tally.

### Algorithm

1. Initialize an integer array `bitCount` of length `24` filled with `0`.
2. For each `num` in `candidates`:
   - Set `i = 0` and copy `x = num`.
   - While `x > 0`:
     - Add `x & 1` to `bitCount[i]`.
     - Right-shift `x >>= 1` and increment `i`.
3. Return the maximum value in `bitCount`.

::tabs-start

```python
class Solution:
    def largestCombination(self, candidates: List[int]) -> int:
        bit_count = [0] * 24
        for num in candidates:
            i = 0
            while num > 0:
                bit_count[i] += num & 1
                num >>= 1
                i += 1
        return max(bit_count)
```

```java
public class Solution {
    public int largestCombination(int[] candidates) {
        int[] bitCount = new int[24];
        for (int num : candidates) {
            int x = num;
            int i = 0;
            while (x > 0) {
                bitCount[i] += x & 1;
                x >>= 1;
                i++;
            }
        }
        int res = 0;
        for (int count : bitCount) {
            res = Math.max(res, count);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int largestCombination(vector<int>& candidates) {
        int bitCount[24] = {0};
        for (int num : candidates) {
            int x = num;
            int i = 0;
            while (x > 0) {
                bitCount[i] += x & 1;
                x >>= 1;
                i++;
            }
        }
        return *max_element(bitCount, bitCount + 24);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} candidates
     * @return {number}
     */
    largestCombination(candidates) {
        const bitCount = new Array(24).fill(0);
        for (const num of candidates) {
            let x = num;
            let i = 0;
            while (x > 0) {
                bitCount[i] += x & 1;
                x >>= 1;
                i++;
            }
        }
        return Math.max(...bitCount);
    }
}
```

```csharp
public class Solution {
    public int LargestCombination(int[] candidates) {
        int[] bitCount = new int[24];
        foreach (int num in candidates) {
            int x = num;
            int i = 0;
            while (x > 0) {
                bitCount[i] += x & 1;
                x >>= 1;
                i++;
            }
        }
        int res = 0;
        foreach (int count in bitCount) {
            res = Math.Max(res, count);
        }
        return res;
    }
}
```

```go
func largestCombination(candidates []int) int {
    var bitCount [24]int
    for _, num := range candidates {
        for i := 0; num > 0; i++ {
            bitCount[i] += num & 1
            num >>= 1
        }
    }
    res := 0
    for _, count := range bitCount {
        if count > res {
            res = count
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun largestCombination(candidates: IntArray): Int {
        val bitCount = IntArray(24)
        for (num in candidates) {
            var x = num
            var i = 0
            while (x > 0) {
                bitCount[i] += x and 1
                x = x shr 1
                i++
            }
        }
        var res = 0
        for (count in bitCount) {
            res = maxOf(res, count)
        }
        return res
    }
}
```

```swift
class Solution {
    func largestCombination(_ candidates: [Int]) -> Int {
        var bitCount = Array(repeating: 0, count: 24)
        for num in candidates {
            var x = num
            var i = 0
            while x > 0 {
                bitCount[i] += x & 1
                x >>= 1
                i += 1
            }
        }
        return bitCount.max() ?? 0
    }
}
```

```rust
impl Solution {
    pub fn largest_combination(candidates: Vec<i32>) -> i32 {
        let mut bit_count = [0; 24];
        for &num in &candidates {
            let mut x = num;
            let mut i = 0;
            while x > 0 {
                bit_count[i] += x & 1;
                x >>= 1;
                i += 1;
            }
        }
        *bit_count.iter().max().unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} candidates
     * @return {number}
     */
    largestCombination(candidates: number[]): number {
        const bitCount: number[] = new Array(24).fill(0);
        for (const num of candidates) {
            let x = num;
            let i = 0;
            while (x > 0) {
                bitCount[i] += x & 1;
                x >>= 1;
                i++;
            }
        }
        return Math.max(...bitCount);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log M)$
- Space complexity: $O(1)$

> Where $n$ is the length of `candidates` and $M = \max(\text{candidates}) \le 10^7$ (at most $24$ bits, so time is bounded by $O(24n) = O(n)$ and the count array has fixed size $24$).

---

## 2. Bit-by-Bit Counting

### Intuition

Instead of allocating a frequency array, we can invert the loops: fix each bit position `bit` from `0` to `23` in the outer loop, scan `candidates` with the bitmask `1 << bit` to count how many elements have that bit set, and update a single running maximum `res`. This evaluates each bit independently with only a couple of integer variables.

### Algorithm

1. Initialize `res = 0`.
2. For `bit` from `0` to `23`:
   - Initialize `count = 0` and `mask = 1 << bit`.
   - For each `num` in `candidates`, if `(num & mask) != 0`, increment `count`.
   - Update `res = max(res, count)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def largestCombination(self, candidates: List[int]) -> int:
        res = 0
        for bit in range(24):
            mask = 1 << bit
            count = 0
            for num in candidates:
                if num & mask:
                    count += 1
            res = max(res, count)
        return res
```

```java
public class Solution {
    public int largestCombination(int[] candidates) {
        int res = 0;
        for (int bit = 0; bit < 24; bit++) {
            int mask = 1 << bit;
            int count = 0;
            for (int num : candidates) {
                if ((num & mask) != 0) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int largestCombination(vector<int>& candidates) {
        int res = 0;
        for (int bit = 0; bit < 24; bit++) {
            int mask = 1 << bit;
            int count = 0;
            for (int num : candidates) {
                if (num & mask) {
                    count++;
                }
            }
            res = max(res, count);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} candidates
     * @return {number}
     */
    largestCombination(candidates) {
        let res = 0;
        for (let bit = 0; bit < 24; bit++) {
            const mask = 1 << bit;
            let count = 0;
            for (const num of candidates) {
                if (num & mask) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LargestCombination(int[] candidates) {
        int res = 0;
        for (int bit = 0; bit < 24; bit++) {
            int mask = 1 << bit;
            int count = 0;
            foreach (int num in candidates) {
                if ((num & mask) != 0) {
                    count++;
                }
            }
            res = Math.Max(res, count);
        }
        return res;
    }
}
```

```go
func largestCombination(candidates []int) int {
    res := 0
    for bit := 0; bit < 24; bit++ {
        mask := 1 << bit
        count := 0
        for _, num := range candidates {
            if num&mask != 0 {
                count++
            }
        }
        if count > res {
            res = count
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun largestCombination(candidates: IntArray): Int {
        var res = 0
        for (bit in 0 until 24) {
            val mask = 1 shl bit
            var count = 0
            for (num in candidates) {
                if ((num and mask) != 0) {
                    count++
                }
            }
            res = maxOf(res, count)
        }
        return res
    }
}
```

```swift
class Solution {
    func largestCombination(_ candidates: [Int]) -> Int {
        var res = 0
        for bit in 0..<24 {
            let mask = 1 << bit
            var count = 0
            for num in candidates {
                if (num & mask) != 0 {
                    count += 1
                }
            }
            res = max(res, count)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn largest_combination(candidates: Vec<i32>) -> i32 {
        let mut res = 0;
        for bit in 0..24 {
            let mask = 1 << bit;
            let mut count = 0;
            for &num in &candidates {
                if (num & mask) != 0 {
                    count += 1;
                }
            }
            res = res.max(count);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} candidates
     * @return {number}
     */
    largestCombination(candidates: number[]): number {
        let res = 0;
        for (let bit = 0; bit < 24; bit++) {
            const mask = 1 << bit;
            let count = 0;
            for (const num of candidates) {
                if (num & mask) {
                    count++;
                }
            }
            res = Math.max(res, count);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 24) = O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `candidates`. Since $\text{candidates}[i] \le 10^7 < 2^{24}$, checking $24$ bit positions covers every possible set bit.

---

## Common Pitfalls

### Checking Too Few Bit Positions

Because `candidates[i]` can be up to $10^7$ and $2^{23} = 8{,}388{,}608 \le 10^7 < 2^{24}$, stopping the loop at 20 or 23 bits misses bit `23` (value `8388608`). Always check at least 24 bit positions (`0` through `23`) so the highest possible bit is included.

### Treating the Problem as Subarrays Instead of Subsets

The chosen positions do not need to be contiguous, and duplicate values at distinct indices can all be selected together. Using a sliding window or deduplicating `candidates` into a set will undercount valid combinations.
