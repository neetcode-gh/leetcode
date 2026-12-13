## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR Properties** - Understanding commutativity ($a \oplus b = b \oplus a$), associativity, identity ($a \oplus 0 = a$), and self-cancellation ($a \oplus a = 0$)
- **Hash Maps** - Counting element frequencies in linear time
- **Parity Reasoning** - Recognizing that XORing a value an even number of times yields `0`, while an odd number of times leaves the value intact

---

## 1. Hash Map (Frequency Counting)

### Intuition

If we expand the XOR of all pairwise combinations `(nums1[i] ^ nums2[j])`, every element `nums1[i]` is paired once with each of the `m` elements of `nums2`, so it appears `m` times in the combined XOR expression. Likewise, every element `nums2[j]` is paired once with each of the `n` elements of `nums1`, so it appears `n` times.

Because XOR is commutative and associative, we can group identical values together and count each value's total frequency across the full expansion. Any value with an even total count cancels out to `0`, and any value with an odd total count contributes once to the final XOR.

### Algorithm

1. Let `n` be the length of `nums1` and `m` be the length of `nums2`.
2. Initialize a hash map `freq` mapping each number to a 64-bit count (using 64-bit counts avoids overflow when duplicate values appear up to $n \cdot m \le 10^{10}$ times).
3. For each `num` in `nums1`, add `m` to `freq[num]`.
4. For each `num` in `nums2`, add `n` to `freq[num]`.
5. Initialize `res = 0`. For each `(num, count)` in `freq`, if `count % 2 == 1`, update `res ^= num`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def xorAllNums(self, nums1: List[int], nums2: List[int]) -> int:
        n, m = len(nums1), len(nums2)
        freq = {}

        for num in nums1:
            freq[num] = freq.get(num, 0) + m
        for num in nums2:
            freq[num] = freq.get(num, 0) + n

        res = 0
        for num, count in freq.items():
            if count % 2 == 1:
                res ^= num
        return res
```

```java
public class Solution {
    public int xorAllNums(int[] nums1, int[] nums2) {
        long n = nums1.length;
        long m = nums2.length;
        Map<Integer, Long> freq = new HashMap<>();

        for (int num : nums1) {
            freq.put(num, freq.getOrDefault(num, 0L) + m);
        }
        for (int num : nums2) {
            freq.put(num, freq.getOrDefault(num, 0L) + n);
        }

        int res = 0;
        for (Map.Entry<Integer, Long> entry : freq.entrySet()) {
            if (entry.getValue() % 2 == 1) {
                res ^= entry.getKey();
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int xorAllNums(vector<int>& nums1, vector<int>& nums2) {
        long long n = nums1.size();
        long long m = nums2.size();
        unordered_map<int, long long> freq;

        for (int num : nums1) {
            freq[num] += m;
        }
        for (int num : nums2) {
            freq[num] += n;
        }

        int res = 0;
        for (const auto& [num, count] : freq) {
            if (count % 2 == 1) {
                res ^= num;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    xorAllNums(nums1, nums2) {
        const n = nums1.length;
        const m = nums2.length;
        const freq = new Map();

        for (const num of nums1) {
            freq.set(num, (freq.get(num) || 0) + m);
        }
        for (const num of nums2) {
            freq.set(num, (freq.get(num) || 0) + n);
        }

        let res = 0;
        for (const [num, count] of freq.entries()) {
            if (count % 2 === 1) {
                res ^= num;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int XorAllNums(int[] nums1, int[] nums2) {
        long n = nums1.Length;
        long m = nums2.Length;
        var freq = new Dictionary<int, long>();

        foreach (int num in nums1) {
            freq.TryGetValue(num, out long count);
            freq[num] = count + m;
        }
        foreach (int num in nums2) {
            freq.TryGetValue(num, out long count);
            freq[num] = count + n;
        }

        int res = 0;
        foreach (var kvp in freq) {
            if (kvp.Value % 2 == 1) {
                res ^= kvp.Key;
            }
        }
        return res;
    }
}
```

```go
func xorAllNums(nums1 []int, nums2 []int) int {
    n, m := int64(len(nums1)), int64(len(nums2))
    freq := make(map[int]int64)

    for _, num := range nums1 {
        freq[num] += m
    }
    for _, num := range nums2 {
        freq[num] += n
    }

    res := 0
    for num, count := range freq {
        if count%2 == 1 {
            res ^= num
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun xorAllNums(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size.toLong()
        val m = nums2.size.toLong()
        val freq = HashMap<Int, Long>()

        for (num in nums1) {
            freq[num] = (freq[num] ?: 0L) + m
        }
        for (num in nums2) {
            freq[num] = (freq[num] ?: 0L) + n
        }

        var res = 0
        for ((num, count) in freq) {
            if (count % 2L == 1L) {
                res = res xor num
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func xorAllNums(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        let m = nums2.count
        var freq = [Int: Int]()

        for num in nums1 {
            freq[num, default: 0] += m
        }
        for num in nums2 {
            freq[num, default: 0] += n
        }

        var res = 0
        for (num, count) in freq {
            if count % 2 == 1 {
                res ^= num
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn xor_all_nums(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len() as i64;
        let m = nums2.len() as i64;
        let mut freq: HashMap<i32, i64> = HashMap::new();

        for &num in &nums1 {
            *freq.entry(num).or_insert(0) += m;
        }
        for &num in &nums2 {
            *freq.entry(num).or_insert(0) += n;
        }

        let mut res = 0;
        for (num, count) in freq {
            if count % 2 == 1 {
                res ^= num;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    xorAllNums(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const m = nums2.length;
        const freq = new Map<number, number>();

        for (const num of nums1) {
            freq.set(num, (freq.get(num) ?? 0) + m);
        }
        for (const num of nums2) {
            freq.set(num, (freq.get(num) ?? 0) + n);
        }

        let res = 0;
        for (const [num, count] of freq.entries()) {
            if (count % 2 === 1) {
                res ^= num;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `nums1` and $m$ is the length of `nums2`.

---

## 2. Bit Manipulation (Parity of Array Lengths)

### Intuition

We do not need to track per-value frequencies at all. Since every element of `nums1` is XORed `m` times in the full pairwise expansion, all elements of `nums1` cancel out whenever `m` is even, and each element of `nums1` contributes once whenever `m` is odd (any duplicate values inside `nums1` will naturally cancel themselves out when XORed together).

By the exact same reasoning, all elements of `nums2` contribute once if and only if `n` is odd. Thus, we only need to check the parity of each array's length and XOR the other array's elements into `res` when that length is odd.

### Algorithm

1. Initialize `res = 0`.
2. If `len(nums2)` is odd, XOR every element of `nums1` into `res`.
3. If `len(nums1)` is odd, XOR every element of `nums2` into `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def xorAllNums(self, nums1: List[int], nums2: List[int]) -> int:
        res = 0
        if len(nums2) % 2 == 1:
            for num in nums1:
                res ^= num
        if len(nums1) % 2 == 1:
            for num in nums2:
                res ^= num
        return res
```

```java
public class Solution {
    public int xorAllNums(int[] nums1, int[] nums2) {
        int res = 0;
        if (nums2.length % 2 == 1) {
            for (int num : nums1) {
                res ^= num;
            }
        }
        if (nums1.length % 2 == 1) {
            for (int num : nums2) {
                res ^= num;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int xorAllNums(vector<int>& nums1, vector<int>& nums2) {
        int res = 0;
        if (nums2.size() % 2 == 1) {
            for (int num : nums1) {
                res ^= num;
            }
        }
        if (nums1.size() % 2 == 1) {
            for (int num : nums2) {
                res ^= num;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    xorAllNums(nums1, nums2) {
        let res = 0;
        if (nums2.length % 2 === 1) {
            for (const num of nums1) {
                res ^= num;
            }
        }
        if (nums1.length % 2 === 1) {
            for (const num of nums2) {
                res ^= num;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int XorAllNums(int[] nums1, int[] nums2) {
        int res = 0;
        if (nums2.Length % 2 == 1) {
            foreach (int num in nums1) {
                res ^= num;
            }
        }
        if (nums1.Length % 2 == 1) {
            foreach (int num in nums2) {
                res ^= num;
            }
        }
        return res;
    }
}
```

```go
func xorAllNums(nums1 []int, nums2 []int) int {
    res := 0
    if len(nums2)%2 == 1 {
        for _, num := range nums1 {
            res ^= num
        }
    }
    if len(nums1)%2 == 1 {
        for _, num := range nums2 {
            res ^= num
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun xorAllNums(nums1: IntArray, nums2: IntArray): Int {
        var res = 0
        if (nums2.size % 2 == 1) {
            for (num in nums1) {
                res = res xor num
            }
        }
        if (nums1.size % 2 == 1) {
            for (num in nums2) {
                res = res xor num
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func xorAllNums(_ nums1: [Int], _ nums2: [Int]) -> Int {
        var res = 0
        if nums2.count % 2 == 1 {
            for num in nums1 {
                res ^= num
            }
        }
        if nums1.count % 2 == 1 {
            for num in nums2 {
                res ^= num
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn xor_all_nums(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let mut res = 0;
        if nums2.len() % 2 == 1 {
            for &num in &nums1 {
                res ^= num;
            }
        }
        if nums1.len() % 2 == 1 {
            for &num in &nums2 {
                res ^= num;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    xorAllNums(nums1: number[], nums2: number[]): number {
        let res = 0;
        if (nums2.length % 2 === 1) {
            for (const num of nums1) {
                res ^= num;
            }
        }
        if (nums1.length % 2 === 1) {
            for (const num of nums2) {
                res ^= num;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums1` and $m$ is the length of `nums2`.

---

## Common Pitfalls

### Checking the Wrong Array's Length Parity

Each element of `nums1` is paired with every element of `nums2`, so `nums1`'s elements survive when `nums2.length` is odd—not when `nums1.length` is odd. Swapping the two parity checks returns the wrong result whenever one array has odd length and the other has even length.

### 32-Bit Frequency Overflow in Hash Map Counting

When using the frequency-counting approach, a repeated value in an array of size $10^5$ can accumulate a total count of up to $2 \times 10^{10}$, which overflows a 32-bit signed integer. Always store counts in a 64-bit integer type (or simply avoid counting altogether with the $O(1)$-space parity approach).
