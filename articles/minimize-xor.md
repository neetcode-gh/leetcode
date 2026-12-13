## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation** - Testing, setting, and clearing individual bits using bitwise operators (`&`, `|`, `^`, `<<`)
- **XOR Properties** - Understanding that matching bits cancel to `0` under XOR (`1 ^ 1 = 0`, `0 ^ 0 = 0`)
- **Greedy Algorithms** - Prioritizing higher-order bits first because $2^k > \sum_{i=0}^{k-1} 2^i$

---

## 1. Greedy Bit Construction

### Intuition

To minimize `x XOR num1`, we want the most significant bits of `x XOR num1` to be `0`. A single `1` at bit position $k$ contributes $2^k$, which is strictly greater than the sum of all lower bits combined ($2^k - 1$).

We first count how many set bits `x` must have (equal to the set-bit count of `num2`), then construct `res` from scratch in two passes. In the first pass from the most significant bit down to bit `0`, we copy `num1`'s highest set bits into `res` so they cancel out in the XOR. If we still have set bits left to place, a second pass from bit `0` upward fills the lowest unset positions in `res`, adding the smallest possible value to `x XOR num1`.

### Algorithm

1. Count the number of set bits in `num2` and store it in `targetBits`.
2. Initialize `res = 0`.
3. Iterate `bit` from `30` down to `0`:
   - If `targetBits > 0` and bit `bit` of `num1` is `1`, set bit `bit` in `res` and decrement `targetBits`.
4. Iterate `bit` from `0` up to `30`:
   - If `targetBits > 0` and bit `bit` of `res` is `0`, set bit `bit` in `res` and decrement `targetBits`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minimizeXor(self, num1: int, num2: int) -> int:
        targetBits = num2.bit_count()
        res = 0

        for bit in range(30, -1, -1):
            if targetBits > 0 and (num1 & (1 << bit)):
                res |= 1 << bit
                targetBits -= 1

        for bit in range(31):
            if targetBits > 0 and not (res & (1 << bit)):
                res |= 1 << bit
                targetBits -= 1

        return res
```

```java
public class Solution {
    public int minimizeXor(int num1, int num2) {
        int targetBits = Integer.bitCount(num2);
        int res = 0;

        for (int bit = 30; bit >= 0 && targetBits > 0; bit--) {
            if ((num1 & (1 << bit)) != 0) {
                res |= (1 << bit);
                targetBits--;
            }
        }

        for (int bit = 0; bit <= 30 && targetBits > 0; bit++) {
            if ((res & (1 << bit)) == 0) {
                res |= (1 << bit);
                targetBits--;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimizeXor(int num1, int num2) {
        int targetBits = __builtin_popcount(num2);
        int res = 0;

        for (int bit = 30; bit >= 0 && targetBits > 0; bit--) {
            if (num1 & (1 << bit)) {
                res |= (1 << bit);
                targetBits--;
            }
        }

        for (int bit = 0; bit <= 30 && targetBits > 0; bit++) {
            if ((res & (1 << bit)) == 0) {
                res |= (1 << bit);
                targetBits--;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num1
     * @param {number} num2
     * @return {number}
     */
    minimizeXor(num1, num2) {
        let targetBits = 0;
        let temp = num2;
        while (temp > 0) {
            temp &= temp - 1;
            targetBits++;
        }

        let res = 0;
        for (let bit = 30; bit >= 0 && targetBits > 0; bit--) {
            if ((num1 & (1 << bit)) !== 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        for (let bit = 0; bit <= 30 && targetBits > 0; bit++) {
            if ((res & (1 << bit)) === 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimizeXor(int num1, int num2) {
        int targetBits = 0;
        int temp = num2;
        while (temp > 0) {
            temp &= temp - 1;
            targetBits++;
        }

        int res = 0;
        for (int bit = 30; bit >= 0 && targetBits > 0; bit--) {
            if ((num1 & (1 << bit)) != 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        for (int bit = 0; bit <= 30 && targetBits > 0; bit++) {
            if ((res & (1 << bit)) == 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        return res;
    }
}
```

```go
func minimizeXor(num1 int, num2 int) int {
    targetBits := 0
    for temp := num2; temp > 0; temp &= temp - 1 {
        targetBits++
    }

    res := 0
    for bit := 30; bit >= 0 && targetBits > 0; bit-- {
        if (num1 & (1 << bit)) != 0 {
            res |= 1 << bit
            targetBits--
        }
    }

    for bit := 0; bit <= 30 && targetBits > 0; bit++ {
        if (res & (1 << bit)) == 0 {
            res |= 1 << bit
            targetBits--
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimizeXor(num1: Int, num2: Int): Int {
        var targetBits = Integer.bitCount(num2)
        var res = 0

        for (bit in 30 downTo 0) {
            if (targetBits > 0 && (num1 and (1 shl bit)) != 0) {
                res = res or (1 shl bit)
                targetBits--
            }
        }

        for (bit in 0..30) {
            if (targetBits > 0 && (res and (1 shl bit)) == 0) {
                res = res or (1 shl bit)
                targetBits--
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minimizeXor(_ num1: Int, _ num2: Int) -> Int {
        var targetBits = num2.nonzeroBitCount
        var res = 0

        for bit in stride(from: 30, through: 0, by: -1) {
            if targetBits > 0 && (num1 & (1 << bit)) != 0 {
                res |= 1 << bit
                targetBits -= 1
            }
        }

        for bit in 0...30 {
            if targetBits > 0 && (res & (1 << bit)) == 0 {
                res |= 1 << bit
                targetBits -= 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimize_xor(num1: i32, num2: i32) -> i32 {
        let mut target_bits = num2.count_ones();
        let mut res = 0;

        for bit in (0..=30).rev() {
            if target_bits > 0 && (num1 & (1 << bit)) != 0 {
                res |= 1 << bit;
                target_bits -= 1;
            }
        }

        for bit in 0..=30 {
            if target_bits > 0 && (res & (1 << bit)) == 0 {
                res |= 1 << bit;
                target_bits -= 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num1
     * @param {number} num2
     * @return {number}
     */
    minimizeXor(num1: number, num2: number): number {
        let targetBits = 0;
        let temp = num2;
        while (temp > 0) {
            temp &= temp - 1;
            targetBits++;
        }

        let res = 0;
        for (let bit = 30; bit >= 0 && targetBits > 0; bit--) {
            if ((num1 & (1 << bit)) !== 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        for (let bit = 0; bit <= 30 && targetBits > 0; bit++) {
            if ((res & (1 << bit)) === 0) {
                res |= 1 << bit;
                targetBits--;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log(\max(\text{num1}, \text{num2})))$
- Space complexity: $O(1)$

> Since $\text{num1}, \text{num2} \le 10^9 < 2^{30}$, the fixed 31-bit loops run in $O(1)$ time.

---

## 2. Greedy Bit Modification (In-Place Adjustment)

### Intuition

Starting directly from `res = num1` gives the optimal XOR of `0`, so we only need to adjust the number of set bits in `res` until it matches `num2`. Let `cnt1` and `cnt2` be the number of set bits in `num1` and `num2`.

If `cnt1 > cnt2`, we must clear `cnt1 - cnt2` set bits, and clearing the lowest set bits increases `res XOR num1` the least; Brian Kernighan's identity `res &= res - 1` clears the lowest `1` bit in a single step. Conversely, if `cnt1 < cnt2`, we must set `cnt2 - cnt1` unset bits at the lowest possible positions; the symmetric identity `res |= res + 1` flips the lowest `0` bit to `1` in a single step.

### Algorithm

1. Count the set bits `cnt1` in `num1` and `cnt2` in `num2`.
2. Initialize `res = num1`.
3. While `cnt1 > cnt2`:
   - Clear the lowest set bit of `res` with `res &= res - 1`.
   - Decrement `cnt1`.
4. While `cnt1 < cnt2`:
   - Set the lowest unset bit of `res` with `res |= res + 1`.
   - Increment `cnt1`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minimizeXor(self, num1: int, num2: int) -> int:
        cnt1 = num1.bit_count()
        cnt2 = num2.bit_count()
        res = num1

        while cnt1 > cnt2:
            res &= res - 1
            cnt1 -= 1

        while cnt1 < cnt2:
            res |= res + 1
            cnt1 += 1

        return res
```

```java
public class Solution {
    public int minimizeXor(int num1, int num2) {
        int cnt1 = Integer.bitCount(num1);
        int cnt2 = Integer.bitCount(num2);
        int res = num1;

        while (cnt1 > cnt2) {
            res &= res - 1;
            cnt1--;
        }

        while (cnt1 < cnt2) {
            res |= res + 1;
            cnt1++;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimizeXor(int num1, int num2) {
        int cnt1 = __builtin_popcount(num1);
        int cnt2 = __builtin_popcount(num2);
        int res = num1;

        while (cnt1 > cnt2) {
            res &= res - 1;
            cnt1--;
        }

        while (cnt1 < cnt2) {
            res |= res + 1;
            cnt1++;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num1
     * @param {number} num2
     * @return {number}
     */
    minimizeXor(num1, num2) {
        const countBits = (n) => {
            let count = 0;
            while (n > 0) {
                n &= n - 1;
                count++;
            }
            return count;
        };

        let cnt1 = countBits(num1);
        const cnt2 = countBits(num2);
        let res = num1;

        while (cnt1 > cnt2) {
            res &= res - 1;
            cnt1--;
        }

        while (cnt1 < cnt2) {
            res |= res + 1;
            cnt1++;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimizeXor(int num1, int num2) {
        int cnt1 = CountBits(num1);
        int cnt2 = CountBits(num2);
        int res = num1;

        while (cnt1 > cnt2) {
            res &= res - 1;
            cnt1--;
        }

        while (cnt1 < cnt2) {
            res |= res + 1;
            cnt1++;
        }

        return res;
    }

    private int CountBits(int n) {
        int count = 0;
        while (n > 0) {
            n &= n - 1;
            count++;
        }
        return count;
    }
}
```

```go
func minimizeXor(num1 int, num2 int) int {
    countBits := func(n int) int {
        count := 0
        for n > 0 {
            n &= n - 1
            count++
        }
        return count
    }

    cnt1 := countBits(num1)
    cnt2 := countBits(num2)
    res := num1

    for cnt1 > cnt2 {
        res &= res - 1
        cnt1--
    }

    for cnt1 < cnt2 {
        res |= res + 1
        cnt1++
    }

    return res
}
```

```kotlin
class Solution {
    fun minimizeXor(num1: Int, num2: Int): Int {
        var cnt1 = Integer.bitCount(num1)
        val cnt2 = Integer.bitCount(num2)
        var res = num1

        while (cnt1 > cnt2) {
            res = res and (res - 1)
            cnt1--
        }

        while (cnt1 < cnt2) {
            res = res or (res + 1)
            cnt1++
        }

        return res
    }
}
```

```swift
class Solution {
    func minimizeXor(_ num1: Int, _ num2: Int) -> Int {
        var cnt1 = num1.nonzeroBitCount
        let cnt2 = num2.nonzeroBitCount
        var res = num1

        while cnt1 > cnt2 {
            res &= res - 1
            cnt1 -= 1
        }

        while cnt1 < cnt2 {
            res |= res + 1
            cnt1 += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimize_xor(num1: i32, num2: i32) -> i32 {
        let mut cnt1 = num1.count_ones();
        let cnt2 = num2.count_ones();
        let mut res = num1;

        while cnt1 > cnt2 {
            res &= res - 1;
            cnt1 -= 1;
        }

        while cnt1 < cnt2 {
            res |= res + 1;
            cnt1 += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num1
     * @param {number} num2
     * @return {number}
     */
    minimizeXor(num1: number, num2: number): number {
        const countBits = (n: number): number => {
            let count = 0;
            while (n > 0) {
                n &= n - 1;
                count++;
            }
            return count;
        };

        let cnt1 = countBits(num1);
        const cnt2 = countBits(num2);
        let res = num1;

        while (cnt1 > cnt2) {
            res &= res - 1;
            cnt1--;
        }

        while (cnt1 < cnt2) {
            res |= res + 1;
            cnt1++;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log(\max(\text{num1}, \text{num2})))$
- Space complexity: $O(1)$

> Only $|\text{cnt1} - \text{cnt2}|$ bit adjustments are needed after counting set bits, which is at most $30$ operations ($O(1)$ for 32-bit integers).

---

## Common Pitfalls

### Iterating Only Up to the Highest Bit of `num1`

When `num2` has more set bits than the binary length of `num1` (for example, `num1 = 1` and `num2 = 12`), the optimal `x` must place `1`s at bit positions higher than `num1`'s most significant bit. Stopping the upward pass at `num1`'s bit length leaves required set bits unplaced and produces a wrong answer.

### Shifting Into the Sign Bit (`1 << 31`)

In languages with 32-bit signed integers (such as C++, Java, C#, Kotlin, and JavaScript bitwise operators), evaluating `1 << 31` overflows into the sign bit or invokes undefined behavior in C++. Because `num1, num2 <= 10^9 < 2^30`, iterating over bits `0` through `30` covers all possible bit positions safely.

### Returning `x XOR num1` Instead of `x`

The problem asks for the integer `x` that minimizes `x XOR num1`, not the minimized XOR value itself. Always return `res` directly rather than `res ^ num1`.
