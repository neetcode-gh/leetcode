## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Choosing the largest possible single-digit factors first to minimize digit count
- **Prime Factorization** - Recognizing when a number cannot be expressed solely as a product of single digits (`2` through `9`)
- **32-Bit Integer Overflow Handling** - Detecting when a constructed integer exceeds $2^{31} - 1$

---

## 1. Greedy Factorization + Digit Array

### Intuition

To make the positive integer `x` as small as possible, we must first minimize its **number of digits**, and among numbers with the same digit count, place the **smallest digits** in the most significant (leftmost) positions.

Every digit of `x` must be between `2` and `9` (using `1` never changes the product and only adds unnecessary digits, except when `num == 1`). By greedily dividing `num` by digits from `9` down to `2` as many times as possible, we merge smaller prime factors into the largest possible single digits (for example, using `8` instead of `2, 4` and `9` instead of `3, 3`), which guarantees the minimum number of digits. If `num` is still greater than `1` afterward, it has a prime factor $\ge 11$ and no solution exists. Otherwise, reversing the collected digits places them in ascending order to form the smallest possible number.

### Algorithm

1. If `num < 2`, return `num`.
2. Create an empty list `digits`.
3. For each digit `d` from `9` down to `2`:
   - While `num % d == 0`, divide `num` by `d` and append `d` to `digits`.
4. If `num > 1`, return `0` (cannot be factorized into single digits).
5. Build `res` (using a 64-bit integer) by iterating through `digits` in reverse order: `res = res * 10 + d`. If `res > 2147483647`, return `0`.
6. Return `res` as a 32-bit integer.

::tabs-start

```python
class Solution:
    def smallestFactorization(self, num: int) -> int:
        if num < 2:
            return num

        digits = []
        for d in range(9, 1, -1):
            while num % d == 0:
                num //= d
                digits.append(d)

        if num > 1:
            return 0

        res = 0
        for d in reversed(digits):
            res = res * 10 + d
            if res > 2**31 - 1:
                return 0

        return res
```

```java
class Solution {
    public int smallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        List<Integer> digits = new ArrayList<>();
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                digits.add(d);
            }
        }

        if (num > 1) {
            return 0;
        }

        long res = 0;
        for (int i = digits.size() - 1; i >= 0; i--) {
            res = res * 10 + digits.get(i);
            if (res > Integer.MAX_VALUE) {
                return 0;
            }
        }

        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int smallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        vector<int> digits;
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                digits.push_back(d);
            }
        }

        if (num > 1) {
            return 0;
        }

        long long res = 0;
        for (int i = (int)digits.size() - 1; i >= 0; i--) {
            res = res * 10 + digits[i];
            if (res > INT_MAX) {
                return 0;
            }
        }

        return (int)res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    smallestFactorization(num) {
        if (num < 2) {
            return num;
        }

        const digits = [];
        for (let d = 9; d >= 2; d--) {
            while (num % d === 0) {
                num = Math.floor(num / d);
                digits.push(d);
            }
        }

        if (num > 1) {
            return 0;
        }

        let res = 0;
        const maxInt = 2147483647;
        for (let i = digits.length - 1; i >= 0; i--) {
            res = res * 10 + digits[i];
            if (res > maxInt) {
                return 0;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int SmallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        List<int> digits = new List<int>();
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                digits.Add(d);
            }
        }

        if (num > 1) {
            return 0;
        }

        long res = 0;
        for (int i = digits.Count - 1; i >= 0; i--) {
            res = res * 10 + digits[i];
            if (res > int.MaxValue) {
                return 0;
            }
        }

        return (int)res;
    }
}
```

```go
func smallestFactorization(num int) int {
    if num < 2 {
        return num
    }

    digits := []int{}
    for d := 9; d >= 2; d-- {
        for num%d == 0 {
            num /= d
            digits = append(digits, d)
        }
    }

    if num > 1 {
        return 0
    }

    var res int64 = 0
    const maxInt int64 = 2147483647
    for i := len(digits) - 1; i >= 0; i-- {
        res = res*10 + int64(digits[i])
        if res > maxInt {
            return 0
        }
    }

    return int(res)
}
```

```kotlin
class Solution {
    fun smallestFactorization(num: Int): Int {
        if (num < 2) {
            return num
        }

        var n = num
        val digits = mutableListOf<Int>()
        for (d in 9 downTo 2) {
            while (n % d == 0) {
                n /= d
                digits.add(d)
            }
        }

        if (n > 1) {
            return 0
        }

        var res = 0L
        for (i in digits.size - 1 downTo 0) {
            res = res * 10 + digits[i]
            if (res > Int.MAX_VALUE) {
                return 0
            }
        }

        return res.toInt()
    }
}
```

```swift
class Solution {
    func smallestFactorization(_ num: Int) -> Int {
        if num < 2 {
            return num
        }

        var n = num
        var digits = [Int]()
        for d in stride(from: 9, through: 2, by: -1) {
            while n % d == 0 {
                n /= d
                digits.append(d)
            }
        }

        if n > 1 {
            return 0
        }

        var res: Int64 = 0
        for d in digits.reversed() {
            res = res * 10 + Int64(d)
            if res > Int64(Int32.max) {
                return 0
            }
        }

        return Int(res)
    }
}
```

```rust
impl Solution {
    pub fn smallest_factorization(mut num: i32) -> i32 {
        if num < 2 {
            return num;
        }

        let mut digits = Vec::new();
        for d in (2..=9).rev() {
            while num % d == 0 {
                num /= d;
                digits.push(d);
            }
        }

        if num > 1 {
            return 0;
        }

        let mut res: i64 = 0;
        for &d in digits.iter().rev() {
            res = res * 10 + d as i64;
            if res > i32::MAX as i64 {
                return 0;
            }
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    smallestFactorization(num: number): number {
        if (num < 2) {
            return num;
        }

        const digits: number[] = [];
        for (let d = 9; d >= 2; d--) {
            while (num % d === 0) {
                num = Math.floor(num / d);
                digits.push(d);
            }
        }

        if (num > 1) {
            return 0;
        }

        let res = 0;
        const maxInt = 2147483647;
        for (let i = digits.length - 1; i >= 0; i--) {
            res = res * 10 + digits[i];
            if (res > maxInt) {
                return 0;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(\log n)$

> Where $n$ is `num` (each division reduces `num` by at least a factor of $2$, producing at most $\lfloor \log_2 n \rfloor$ digits).

---

## 2. Greedy Factorization (Constant Space)

### Intuition

Because we extract digits from `9` down to `2`, we already discover them in exact right-to-left order (largest digits go in the ones, tens, hundreds places, while smaller digits go in the most significant places).

We can skip storing the digits in a list altogether by maintaining a place-value multiplier `mul` (starting at `1` and multiplying by `10` each time a factor is extracted) and adding `mul * d` directly into a 64-bit result `res`. Returning `0` immediately whenever `res` exceeds $2^{31} - 1$ also guarantees that `mul` never overflows.

### Algorithm

1. If `num < 2`, return `num`.
2. Initialize 64-bit integers `res = 0` and `mul = 1`.
3. For each digit `d` from `9` down to `2`:
   - While `num % d == 0`:
     - Divide `num` by `d`.
     - Add `mul * d` to `res`.
     - If `res > 2147483647`, return `0`.
     - Multiply `mul` by `10`.
4. Return `res` (as a 32-bit integer) if `num == 1`, otherwise return `0`.

::tabs-start

```python
class Solution:
    def smallestFactorization(self, num: int) -> int:
        if num < 2:
            return num

        res, mul = 0, 1
        max_int = 2**31 - 1

        for d in range(9, 1, -1):
            while num % d == 0:
                num //= d
                res += mul * d
                if res > max_int:
                    return 0
                mul *= 10

        return res if num == 1 else 0
```

```java
class Solution {
    public int smallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        long res = 0, mul = 1;
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                res += mul * d;
                if (res > Integer.MAX_VALUE) {
                    return 0;
                }
                mul *= 10;
            }
        }

        return num == 1 ? (int) res : 0;
    }
}
```

```cpp
class Solution {
public:
    int smallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        long long res = 0, mul = 1;
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                res += mul * d;
                if (res > INT_MAX) {
                    return 0;
                }
                mul *= 10;
            }
        }

        return num == 1 ? (int)res : 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    smallestFactorization(num) {
        if (num < 2) {
            return num;
        }

        let res = 0,
            mul = 1;
        const maxInt = 2147483647;

        for (let d = 9; d >= 2; d--) {
            while (num % d === 0) {
                num = Math.floor(num / d);
                res += mul * d;
                if (res > maxInt) {
                    return 0;
                }
                mul *= 10;
            }
        }

        return num === 1 ? res : 0;
    }
}
```

```csharp
public class Solution {
    public int SmallestFactorization(int num) {
        if (num < 2) {
            return num;
        }

        long res = 0, mul = 1;
        for (int d = 9; d >= 2; d--) {
            while (num % d == 0) {
                num /= d;
                res += mul * d;
                if (res > int.MaxValue) {
                    return 0;
                }
                mul *= 10;
            }
        }

        return num == 1 ? (int)res : 0;
    }
}
```

```go
func smallestFactorization(num int) int {
    if num < 2 {
        return num
    }

    var res, mul int64 = 0, 1
    const maxInt int64 = 2147483647

    for d := 9; d >= 2; d-- {
        for num%d == 0 {
            num /= d
            res += mul * int64(d)
            if res > maxInt {
                return 0
            }
            mul *= 10
        }
    }

    if num == 1 {
        return int(res)
    }
    return 0
}
```

```kotlin
class Solution {
    fun smallestFactorization(num: Int): Int {
        if (num < 2) {
            return num
        }

        var n = num
        var res = 0L
        var mul = 1L
        for (d in 9 downTo 2) {
            while (n % d == 0) {
                n /= d
                res += mul * d
                if (res > Int.MAX_VALUE) {
                    return 0
                }
                mul *= 10
            }
        }

        return if (n == 1) res.toInt() else 0
    }
}
```

```swift
class Solution {
    func smallestFactorization(_ num: Int) -> Int {
        if num < 2 {
            return num
        }

        var n = num
        var res: Int64 = 0
        var mul: Int64 = 1
        for d in stride(from: 9, through: 2, by: -1) {
            while n % d == 0 {
                n /= d
                res += mul * Int64(d)
                if res > Int64(Int32.max) {
                    return 0
                }
                mul *= 10
            }
        }

        return n == 1 ? Int(res) : 0
    }
}
```

```rust
impl Solution {
    pub fn smallest_factorization(mut num: i32) -> i32 {
        if num < 2 {
            return num;
        }

        let mut res: i64 = 0;
        let mut mul: i64 = 1;
        for d in (2..=9).rev() {
            while num % d == 0 {
                num /= d;
                res += mul * d as i64;
                if res > i32::MAX as i64 {
                    return 0;
                }
                mul *= 10;
            }
        }

        if num == 1 {
            res as i32
        } else {
            0
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} num
     * @return {number}
     */
    smallestFactorization(num: number): number {
        if (num < 2) {
            return num;
        }

        let res = 0,
            mul = 1;
        const maxInt = 2147483647;

        for (let d = 9; d >= 2; d--) {
            while (num % d === 0) {
                num = Math.floor(num / d);
                res += mul * d;
                if (res > maxInt) {
                    return 0;
                }
                mul *= 10;
            }
        }

        return num === 1 ? res : 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(1)$

> Where $n$ is `num`.

---

## Common Pitfalls

### Mishandling `num == 1`

If you skip the base case `if (num < 2) return num`, the loop from `9` down to `2` extracts no digits and leaves `res = 0`, returning `0` instead of `1`. Always handle `num < 2` explicitly before starting the factorization loop.

### Dividing From `2` Up to `9` Instead of `9` Down to `2`

Trying smaller divisors first splits composite digits apart—for example, `48` would factor into `2, 2, 2, 2, 3` (`22223`) instead of `6, 8` (`68`). Always try divisors from `9` down to `2` so you minimize the total number of digits.

### Overlooking 32-Bit Signed Integer Overflow

Even when `num` fits in a 32-bit signed integer and only has prime factors in `{2, 3, 5, 7}` (such as `2000000000`), the smallest factorization `555555555888` exceeds $2^{31} - 1$. Accumulate the answer in a 64-bit integer and return `0` whenever `res > 2147483647`.
