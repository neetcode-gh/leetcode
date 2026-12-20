## Prerequisites

- **Bitwise Operations** — Using XOR to flip selected bits and shifts to isolate a position
- **Greedy Algorithms** — Deciding the most significant bits first

---

## 1. Greedy Bit Assignment

### Intuition

Call the two factors `left` and `right`. The highest bits of `x` are forced to be zero, so bits at positions `n` and above in the two factors are already fixed. For each lower position, we can flip both input bits together or leave both alone.

When the two input bits agree, we can make both output bits one. That increases both factors compared with leaving both output bits zero.

When the input bits differ, exactly one factor gets a one. Every such choice preserves the sum of the factors. For a fixed sum, the product is largest when the difference between the factors is smallest, since

$$
4LR = (L+R)^2 - (L-R)^2.
$$

Work downward from the highest undecided bit. If its value is $b$ and the partial factors differ, their gap is at least $2b$ because only higher bits have been decided. All remaining lower bits together are worth less than $b$. Even giving every remaining bit to the smaller factor cannot reverse the order. We should give it the current bit to reduce the gap. If the factors are tied, either choice works by symmetry.

For `a = 4`, `b = 6` and `n = 2`, the fixed parts are `(4, 4)`. The bits worth two differ, so we choose `(6, 4)`. The low bits agree, so we set both to one, giving `(7, 5)`. The product is `35`, achieved by `x = 3`.

### Algorithm

1. Clear the lowest `n` bits of each input to initialize the two factors.
2. Visit positions `n - 1` through zero in descending order.
3. Use `a ^ b` to check whether the original bits differ. Set the current bit in both factors if they agree, or in the smaller factor if they differ.
4. Return the product modulo $10^9 + 7$.

::tabs-start

```python
class Solution:
    def maximumXorProduct(self, a: int, b: int, n: int) -> int:
        left, right = (a >> n) << n, (b >> n) << n
        for i in range(n - 1, -1, -1):
            bit = 1 << i
            if (a ^ b) & bit == 0:
                left |= bit
                right |= bit
            elif left <= right:
                left |= bit
            else:
                right |= bit
        return left * right % 1_000_000_007
```

```java
class Solution {
    public int maximumXorProduct(long a, long b, int n) {
        long left = a >> n << n, right = b >> n << n;
        for (int i = n - 1; i >= 0; --i) {
            long bit = 1L << i;
            if (((a ^ b) & bit) == 0) {
                left |= bit;
                right |= bit;
            } else if (left <= right) {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        long mod = 1000000007;
        return (int)((left % mod) * (right % mod) % mod);
    }
}
```

```cpp
class Solution {
public:
    int maximumXorProduct(long long a, long long b, int n) {
        long long left = a >> n << n, right = b >> n << n;
        for (int i = n - 1; i >= 0; --i) {
            long long bit = 1LL << i;
            if (((a ^ b) & bit) == 0) {
                left |= bit;
                right |= bit;
            } else if (left <= right) {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        long long mod = 1000000007;
        return (int)((left % mod) * (right % mod) % mod);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} a
     * @param {number} b
     * @param {number} n
     * @return {number}
     */
    maximumXorProduct(a, b, n) {
        const u = BigInt(a),
            v = BigInt(b),
            bits = BigInt(n);
        let left = (u >> bits) << bits,
            right = (v >> bits) << bits;
        for (let i = n - 1; i >= 0; --i) {
            const bit = BigInt(1) << BigInt(i);
            if (((u ^ v) & bit) === BigInt(0)) {
                left |= bit;
                right |= bit;
            } else if (left <= right) {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        return Number((left * right) % BigInt(1000000007));
    }
}
```

```csharp
public class Solution {
    public int MaximumXorProduct(long a, long b, int n) {
        long left = a >> n << n, right = b >> n << n;
        for (int i = n - 1; i >= 0; --i) {
            long bit = 1L << i;
            if (((a ^ b) & bit) == 0) {
                left |= bit;
                right |= bit;
            } else if (left <= right) {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        long mod = 1000000007;
        return (int)((left % mod) * (right % mod) % mod);
    }
}
```

```go
func maximumXorProduct(a int64, b int64, n int) int {
    left, right := a >> n << n, b >> n << n
    for i := n - 1; i >= 0; i-- {
        bit := int64(1) << i
        if (a ^ b) & bit == 0 {
            left |= bit
            right |= bit
        } else if left <= right {
            left |= bit
        } else {
            right |= bit
        }
    }
    const mod = 1000000007
    return int((left % mod) * (right % mod) % mod)
}
```

```kotlin
class Solution {
    fun maximumXorProduct(a: Long, b: Long, n: Int): Int {
        var left = a shr n shl n
        var right = b shr n shl n
        for (i in n - 1 downTo 0) {
            val bit = 1L shl i
            if (((a xor b) and bit) == 0L) {
                left = left or bit
                right = right or bit
            } else if (left <= right) {
                left = left or bit
            } else {
                right = right or bit
            }
        }
        val mod = 1_000_000_007L
        return ((left % mod) * (right % mod) % mod).toInt()
    }
}
```

```swift
class Solution {
    func maximumXorProduct(_ a: Int, _ b: Int, _ n: Int) -> Int {
        var left = (a >> n) << n
        var right = (b >> n) << n
        for i in (0..<n).reversed() {
            let bit = 1 << i
            if ((a ^ b) & bit) == 0 {
                left |= bit
                right |= bit
            } else if left <= right {
                left |= bit
            } else {
                right |= bit
            }
        }
        let mod = 1_000_000_007
        return (left % mod) * (right % mod) % mod
    }
}
```

```rust
impl Solution {
    pub fn maximum_xor_product(a: i64, b: i64, n: i32) -> i32 {
        let mut left = a >> n << n;
        let mut right = b >> n << n;
        for i in (0..n).rev() {
            let bit = 1_i64 << i;
            if (a ^ b) & bit == 0 {
                left |= bit;
                right |= bit;
            } else if left <= right {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        let modulus = 1_000_000_007;
        ((left % modulus) * (right % modulus) % modulus) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} a
     * @param {number} b
     * @param {number} n
     * @return {number}
     */
    maximumXorProduct(a: number, b: number, n: number): number {
        const u = BigInt(a),
            v = BigInt(b),
            bits = BigInt(n);
        let left = (u >> bits) << bits,
            right = (v >> bits) << bits;
        for (let i = n - 1; i >= 0; --i) {
            const bit = BigInt(1) << BigInt(i);
            if (((u ^ v) & bit) === BigInt(0)) {
                left |= bit;
                right |= bit;
            } else if (left <= right) {
                left |= bit;
            } else {
                right |= bit;
            }
        }
        return Number((left * right) % BigInt(1000000007));
    }
}
```

::tabs-end

### Time & Space Complexity

- We process $n$ bit positions in $O(n)$ time.
- The factors and bit masks use $O(1)$ space under the given bounds.

---

## Common Pitfalls

### Comparing the Wrong Values

Use the partial factors to decide which is smaller. The undecided low bits of the original inputs may change completely.

### Applying the Modulus Too Early

Reducing either factor during the loop can change their order. Finish assigning the bits first. To avoid overflowing a 64-bit product, reduce both completed factors modulo $10^9 + 7$ before multiplying them.
