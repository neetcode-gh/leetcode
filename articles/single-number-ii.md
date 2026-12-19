## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how many times each value appears in an array
- **Bit Manipulation** - Reading individual bits with shifts and masks, and combining them with AND, OR, XOR and NOT
- **Two's Complement** - Knowing how negative 32-bit integers are stored so bit-level answers come out with the right sign

---

## 1. Hash Map

### Intuition

Every value appears three times except one that appears once. The most direct idea is to count the occurrences of each value, then return the value whose count is `1`.

This is linear in time, but the map can hold about `n / 3` entries, so it does not meet the constant extra space requirement. It is still a good baseline to check the answer against.

### Algorithm

1. Create an empty hash map `count` from value to number of occurrences.
2. For each `num` in `nums`, increase `count[num]` by `1`.
3. Scan the map and return the key whose count is `1`.

::tabs-start

```python
class Solution:
    def singleNumber(self, nums: List[int]) -> int:
        count = {}
        for num in nums:
            count[num] = count.get(num, 0) + 1

        for num, c in count.items():
            if c == 1:
                return num

        return 0
```

```java
public class Solution {
    public int singleNumber(int[] nums) {
        Map<Integer, Integer> count = new HashMap<>();
        for (int num : nums) {
            count.put(num, count.getOrDefault(num, 0) + 1);
        }

        for (Map.Entry<Integer, Integer> entry : count.entrySet()) {
            if (entry.getValue() == 1) {
                return entry.getKey();
            }
        }

        return 0;
    }
}
```

```cpp
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unordered_map<int, int> count;
        for (int num : nums) {
            count[num]++;
        }

        for (auto& [num, c] : count) {
            if (c == 1) {
                return num;
            }
        }

        return 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums) {
        const count = new Map();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        for (const [num, c] of count) {
            if (c === 1) {
                return num;
            }
        }

        return 0;
    }
}
```

```csharp
public class Solution {
    public int SingleNumber(int[] nums) {
        Dictionary<int, int> count = new Dictionary<int, int>();
        foreach (int num in nums) {
            count[num] = count.GetValueOrDefault(num, 0) + 1;
        }

        foreach (var entry in count) {
            if (entry.Value == 1) {
                return entry.Key;
            }
        }

        return 0;
    }
}
```

```go
func singleNumber(nums []int) int {
    count := make(map[int]int)
    for _, num := range nums {
        count[num]++
    }

    for num, c := range count {
        if c == 1 {
            return num
        }
    }

    return 0
}
```

```kotlin
class Solution {
    fun singleNumber(nums: IntArray): Int {
        val count = HashMap<Int, Int>()
        for (num in nums) {
            count[num] = (count[num] ?: 0) + 1
        }

        for ((num, c) in count) {
            if (c == 1) {
                return num
            }
        }

        return 0
    }
}
```

```swift
class Solution {
    func singleNumber(_ nums: [Int]) -> Int {
        var count = [Int: Int]()
        for num in nums {
            count[num, default: 0] += 1
        }

        for (num, c) in count {
            if c == 1 {
                return num
            }
        }

        return 0
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn single_number(nums: Vec<i32>) -> i32 {
        let mut count: HashMap<i32, i32> = HashMap::new();
        for &num in &nums {
            *count.entry(num).or_insert(0) += 1;
        }

        for (&num, &c) in &count {
            if c == 1 {
                return num;
            }
        }

        0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums: number[]): number {
        const count = new Map<number, number>();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        for (const [num, c] of count) {
            if (c === 1) {
                return num;
            }
        }

        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Bit Counting

### Intuition

Look at one bit position at a time. Every value that appears three times contributes `3` to the count of ones at that position when its bit is set, and `0` otherwise. So the total count of ones at a position is a multiple of `3` plus the single number's bit. Taking the count modulo `3` therefore gives exactly the bit of the answer.

Repeat this for all 32 bit positions and assemble the answer. Because the bits are read from the two's complement form, bit `31` (the sign bit) is rebuilt too, so negative answers come out right. The extra space is a few variables, which meets the constraint.

### Algorithm

1. Initialize `res = 0`.
2. For each bit position `i` from `0` to `31`:
    - Count how many numbers in `nums` have bit `i` set.
    - If that count is not divisible by `3`, set bit `i` of `res`.
3. If the language stores `res` in more than 32 bits, convert it back to a signed 32-bit value (when bit `31` is set, subtract `2^32`).
4. Return `res`.

::tabs-start

```python
class Solution:
    def singleNumber(self, nums: List[int]) -> int:
        res = 0

        for i in range(32):
            count = 0
            for num in nums:
                count += (num >> i) & 1
            if count % 3:
                res |= 1 << i

        if res >= 1 << 31:
            res -= 1 << 32

        return res
```

```java
public class Solution {
    public int singleNumber(int[] nums) {
        int res = 0;

        for (int i = 0; i < 32; i++) {
            int count = 0;
            for (int num : nums) {
                count += (num >> i) & 1;
            }
            if (count % 3 != 0) {
                res |= 1 << i;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unsigned int res = 0;

        for (int i = 0; i < 32; i++) {
            int count = 0;
            for (int num : nums) {
                count += (num >> i) & 1;
            }
            if (count % 3 != 0) {
                res |= 1u << i;
            }
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums) {
        let res = 0;

        for (let i = 0; i < 32; i++) {
            let count = 0;
            for (const num of nums) {
                count += (num >> i) & 1;
            }
            if (count % 3 !== 0) {
                res |= 1 << i;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int SingleNumber(int[] nums) {
        int res = 0;

        for (int i = 0; i < 32; i++) {
            int count = 0;
            foreach (int num in nums) {
                count += (num >> i) & 1;
            }
            if (count % 3 != 0) {
                res |= 1 << i;
            }
        }

        return res;
    }
}
```

```go
func singleNumber(nums []int) int {
    res := 0

    for i := 0; i < 32; i++ {
        count := 0
        for _, num := range nums {
            count += (num >> i) & 1
        }
        if count%3 != 0 {
            res |= 1 << i
        }
    }

    if res >= 1<<31 {
        res -= 1 << 32
    }

    return res
}
```

```kotlin
class Solution {
    fun singleNumber(nums: IntArray): Int {
        var res = 0

        for (i in 0 until 32) {
            var count = 0
            for (num in nums) {
                count += (num shr i) and 1
            }
            if (count % 3 != 0) {
                res = res or (1 shl i)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func singleNumber(_ nums: [Int]) -> Int {
        var res = 0

        for i in 0..<32 {
            var count = 0
            for num in nums {
                count += (num >> i) & 1
            }
            if count % 3 != 0 {
                res |= 1 << i
            }
        }

        if res >= 1 << 31 {
            res -= 1 << 32
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn single_number(nums: Vec<i32>) -> i32 {
        let mut res: i32 = 0;

        for i in 0..32 {
            let mut count = 0;
            for &num in &nums {
                count += (num >> i) & 1;
            }
            if count % 3 != 0 {
                res |= 1 << i;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums: number[]): number {
        let res = 0;

        for (let i = 0; i < 32; i++) {
            let count = 0;
            for (const num of nums) {
                count += (num >> i) & 1;
            }
            if (count % 3 !== 0) {
                res |= 1 << i;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(32 \cdot n)$, which is $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`.

---

## 3. Bitwise State Machine

### Intuition

Instead of counting bits separately, we can track every bit position at once with two integers. For each bit, we want to remember how many times (mod 3) we have seen it set: `0`, `1` or `2`. Two bits are enough to store that, so we keep `ones` for the low bit of the count and `twos` for the high bit.

For one bit position, the count cycles `0 -> 1 -> 2 -> 0` each time a set bit arrives. Writing the transition with bit operations:

- `ones = (ones ^ num) & ~twos` toggles the low bit when the incoming bit is `1`, unless the count was already `2` (the state where the next arrival should wrap to `0`).
- `twos = (twos ^ num) & ~ones` does the same for the high bit, using the freshly updated `ones`.

Values seen three times return to count `0` and vanish. The single number was seen once, so it is left in `ones`.

### Algorithm

1. Initialize `ones = 0` and `twos = 0`.
2. For each `num` in `nums`:
    - Set `ones = (ones ^ num) & ~twos`.
    - Set `twos = (twos ^ num) & ~ones`.
3. Return `ones`.

::tabs-start

```python
class Solution:
    def singleNumber(self, nums: List[int]) -> int:
        ones, twos = 0, 0

        for num in nums:
            ones = (ones ^ num) & ~twos
            twos = (twos ^ num) & ~ones

        return ones
```

```java
public class Solution {
    public int singleNumber(int[] nums) {
        int ones = 0, twos = 0;

        for (int num : nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }

        return ones;
    }
}
```

```cpp
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ones = 0, twos = 0;

        for (int num : nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }

        return ones;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums) {
        let ones = 0, twos = 0;

        for (const num of nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }

        return ones;
    }
}
```

```csharp
public class Solution {
    public int SingleNumber(int[] nums) {
        int ones = 0, twos = 0;

        foreach (int num in nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }

        return ones;
    }
}
```

```go
func singleNumber(nums []int) int {
    ones, twos := 0, 0

    for _, num := range nums {
        ones = (ones ^ num) &^ twos
        twos = (twos ^ num) &^ ones
    }

    return ones
}
```

```kotlin
class Solution {
    fun singleNumber(nums: IntArray): Int {
        var ones = 0
        var twos = 0

        for (num in nums) {
            ones = (ones xor num) and twos.inv()
            twos = (twos xor num) and ones.inv()
        }

        return ones
    }
}
```

```swift
class Solution {
    func singleNumber(_ nums: [Int]) -> Int {
        var ones = 0
        var twos = 0

        for num in nums {
            ones = (ones ^ num) & ~twos
            twos = (twos ^ num) & ~ones
        }

        return ones
    }
}
```

```rust
impl Solution {
    pub fn single_number(nums: Vec<i32>) -> i32 {
        let mut ones = 0;
        let mut twos = 0;

        for &num in &nums {
            ones = (ones ^ num) & !twos;
            twos = (twos ^ num) & !ones;
        }

        ones
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleNumber(nums: number[]): number {
        let ones = 0, twos = 0;

        for (const num of nums) {
            ones = (ones ^ num) & ~twos;
            twos = (twos ^ num) & ~ones;
        }

        return ones;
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

### Using XOR of All Elements

XOR cancels pairs, not triples. XOR-ing every element leaves the single number mixed with every value that appears three times (since `x ^ x ^ x = x`), so the result is wrong. Counting bits modulo `3` or tracking a two-bit state per bit position is what handles triples.

### Mishandling Negative Numbers in Wider Integers

Bit counting reads 32 positions. In languages where the integer type is wider than 32 bits (Python, Go, Swift), setting bit `31` produces a large positive number instead of a negative one. Subtract `2^32` when bit `31` is set so values like `-2147483648` and `-1` come out correctly.

### Updating `twos` Before `ones`

The state machine depends on the order of the two updates: `twos` must use the already updated `ones`. Computing both from the old values breaks the `0 -> 1 -> 2 -> 0` cycle, and neither variable ends up holding the answer (on `[6,1,6,6]` both end at `0`). Swapping the order still cancels the triples, but the single number ends up in `twos`, so returning `ones` gives `0`.

### Calling the Hash Map Solution Constant Space

The map stores one entry per distinct value, which is about `n / 3` entries. It is correct and linear in time, but it does not satisfy the `O(1)` extra space requirement.
