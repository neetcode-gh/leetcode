## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching a monotonic integer range for a target square
- **Two Pointers** - Shrinking a search interval from both ends based on a sum comparison
- **Prime Factorization** - Trial division up to $\sqrt{c}$ and modular arithmetic properties

---

## 1. Binary Search

### Intuition

If $a^2 + b^2 = c$ with non-negative integers $a$ and $b$, we may assume without loss of generality that $0 \le a \le b \le \lfloor\sqrt{c}\rfloor$. For each candidate $a$, the remaining value `target = c - a * a` must be a perfect square $b^2$ with $b \in [a, \lfloor\sqrt{c}\rfloor]$.

Since $b^2$ increases monotonically with $b$, we can binary search for $b$ in $[a, \lfloor\sqrt{c}\rfloor]$ rather than scanning linearly.

### Algorithm

1. Compute `limit = floor(sqrt(c))` using 64-bit integers to avoid overflow when squaring.
2. Iterate `a` from `0` to `limit`:
    - Set `target = c - a * a`.
    - Run binary search on `[a, limit]` for an integer `mid` with `mid * mid == target`.
    - If found, return `true`.
3. If no valid pair is found, return `false`.

::tabs-start

```python
class Solution:
    def judgeSquareSum(self, c: int) -> bool:
        limit = math.isqrt(c)
        for a in range(limit + 1):
            target = c - a * a
            l, r = a, limit
            while l <= r:
                mid = (l + r) // 2
                sq = mid * mid
                if sq == target:
                    return True
                if sq < target:
                    l = mid + 1
                else:
                    r = mid - 1
        return False
```

```java
public class Solution {
    public boolean judgeSquareSum(int c) {
        long limit = (long) Math.sqrt(c);
        for (long a = 0; a <= limit; a++) {
            long target = c - a * a;
            long l = a, r = limit;
            while (l <= r) {
                long mid = l + (r - l) / 2;
                long sq = mid * mid;
                if (sq == target) {
                    return true;
                }
                if (sq < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool judgeSquareSum(int c) {
        long long limit = (long long)sqrt(c);
        for (long long a = 0; a <= limit; a++) {
            long long target = c - a * a;
            long long l = a, r = limit;
            while (l <= r) {
                long long mid = l + (r - l) / 2;
                long long sq = mid * mid;
                if (sq == target) {
                    return true;
                }
                if (sq < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c) {
        const limit = Math.floor(Math.sqrt(c));
        for (let a = 0; a <= limit; a++) {
            const target = c - a * a;
            let l = a,
                r = limit;
            while (l <= r) {
                const mid = Math.floor((l + r) / 2);
                const sq = mid * mid;
                if (sq === target) {
                    return true;
                }
                if (sq < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool JudgeSquareSum(int c) {
        long limit = (long)Math.Sqrt(c);
        for (long a = 0; a <= limit; a++) {
            long target = c - a * a;
            long l = a, r = limit;
            while (l <= r) {
                long mid = l + (r - l) / 2;
                long sq = mid * mid;
                if (sq == target) {
                    return true;
                }
                if (sq < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

```go
func judgeSquareSum(c int) bool {
    limit := int64(math.Sqrt(float64(c)))
    targetC := int64(c)
    for a := int64(0); a <= limit; a++ {
        target := targetC - a*a
        l, r := a, limit
        for l <= r {
            mid := l + (r-l)/2
            sq := mid * mid
            if sq == target {
                return true
            }
            if sq < target {
                l = mid + 1
            } else {
                r = mid - 1
            }
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun judgeSquareSum(c: Int): Boolean {
        val limit = kotlin.math.sqrt(c.toDouble()).toLong()
        val targetC = c.toLong()
        for (a in 0L..limit) {
            val target = targetC - a * a
            var l = a
            var r = limit
            while (l <= r) {
                val mid = l + (r - l) / 2
                val sq = mid * mid
                if (sq == target) {
                    return true
                }
                if (sq < target) {
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func judgeSquareSum(_ c: Int) -> Bool {
        let limit = Int64(sqrt(Double(c)))
        let targetC = Int64(c)
        for a in 0...limit {
            let target = targetC - a * a
            var l = a, r = limit
            while l <= r {
                let mid = l + (r - l) / 2
                let sq = mid * mid
                if sq == target {
                    return true
                }
                if sq < target {
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn judge_square_sum(c: i32) -> bool {
        let limit = (c as f64).sqrt() as i64;
        let target_c = c as i64;
        for a in 0..=limit {
            let target = target_c - a * a;
            let (mut l, mut r) = (a, limit);
            while l <= r {
                let mid = l + (r - l) / 2;
                let sq = mid * mid;
                if sq == target {
                    return true;
                }
                if sq < target {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c: number): boolean {
        const limit = Math.floor(Math.sqrt(c));
        for (let a = 0; a <= limit; a++) {
            const target = c - a * a;
            let l = a,
                r = limit;
            while (l <= r) {
                const mid = Math.floor((l + r) / 2);
                const sq = mid * mid;
                if (sq === target) {
                    return true;
                }
                if (sq < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\sqrt{c} \log c)$
- Space complexity: $O(1)$

---

## 2. Two Pointers

### Intuition

Notice that the candidate squares $0^2, 1^2, 2^2, \dots, \lfloor\sqrt{c}\rfloor^2$ form a sorted sequence. Finding two elements in a sorted sequence that sum to `c` (allowing the same element to be picked twice) is the classic two-pointer problem.

Starting with `left = 0` and `right = floor(sqrt(c))`, if `left^2 + right^2` is too small, we must increase `left`; if it is too large, we must decrease `right`. Each step eliminates one candidate from the search range in $O(1)$ time.

### Algorithm

1. Initialize 64-bit pointers `left = 0` and `right = floor(sqrt(c))`.
2. While `left <= right`:
    - Compute `total = left * left + right * right`.
    - If `total == c`, return `true`.
    - If `total < c`, increment `left`.
    - Otherwise, decrement `right`.
3. Return `false`.

::tabs-start

```python
class Solution:
    def judgeSquareSum(self, c: int) -> bool:
        left, right = 0, math.isqrt(c)
        while left <= right:
            total = left * left + right * right
            if total == c:
                return True
            if total < c:
                left += 1
            else:
                right -= 1
        return False
```

```java
public class Solution {
    public boolean judgeSquareSum(int c) {
        long left = 0, right = (long) Math.sqrt(c);
        while (left <= right) {
            long total = left * left + right * right;
            if (total == c) {
                return true;
            }
            if (total < c) {
                left++;
            } else {
                right--;
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool judgeSquareSum(int c) {
        long long left = 0, right = (long long)sqrt(c);
        while (left <= right) {
            long long total = left * left + right * right;
            if (total == c) {
                return true;
            }
            if (total < c) {
                left++;
            } else {
                right--;
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c) {
        let left = 0,
            right = Math.floor(Math.sqrt(c));
        while (left <= right) {
            const total = left * left + right * right;
            if (total === c) {
                return true;
            }
            if (total < c) {
                left++;
            } else {
                right--;
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public bool JudgeSquareSum(int c) {
        long left = 0, right = (long)Math.Sqrt(c);
        while (left <= right) {
            long total = left * left + right * right;
            if (total == c) {
                return true;
            }
            if (total < c) {
                left++;
            } else {
                right--;
            }
        }
        return false;
    }
}
```

```go
func judgeSquareSum(c int) bool {
    left, right := int64(0), int64(math.Sqrt(float64(c)))
    target := int64(c)
    for left <= right {
        total := left*left + right*right
        if total == target {
            return true
        }
        if total < target {
            left++
        } else {
            right--
        }
    }
    return false
}
```

```kotlin
class Solution {
    fun judgeSquareSum(c: Int): Boolean {
        var left = 0L
        var right = kotlin.math.sqrt(c.toDouble()).toLong()
        val target = c.toLong()
        while (left <= right) {
            val total = left * left + right * right
            if (total == target) {
                return true
            }
            if (total < target) {
                left++
            } else {
                right--
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func judgeSquareSum(_ c: Int) -> Bool {
        var left: Int64 = 0
        var right = Int64(sqrt(Double(c)))
        let target = Int64(c)
        while left <= right {
            let total = left * left + right * right
            if total == target {
                return true
            }
            if total < target {
                left += 1
            } else {
                right -= 1
            }
        }
        return false
    }
}
```

```rust
impl Solution {
    pub fn judge_square_sum(c: i32) -> bool {
        let (mut left, mut right) = (0i64, (c as f64).sqrt() as i64);
        let target = c as i64;
        while left <= right {
            let total = left * left + right * right;
            if total == target {
                return true;
            }
            if total < target {
                left += 1;
            } else {
                right -= 1;
            }
        }
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c: number): boolean {
        let left = 0,
            right = Math.floor(Math.sqrt(c));
        while (left <= right) {
            const total = left * left + right * right;
            if (total === c) {
                return true;
            }
            if (total < c) {
                left++;
            } else {
                right--;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\sqrt{c})$
- Space complexity: $O(1)$

---

## 3. Fermat's Theorem on Sums of Two Squares

### Intuition

By Fermat's theorem on sums of two squares, a non-negative integer $c$ can be written as $a^2 + b^2$ if and only if every prime factor $p \equiv 3 \pmod 4$ in the prime factorization of $c$ appears with an **even** exponent.

We can factor `c` by trial division up to $\sqrt{c}$. Whenever a prime factor congruent to `3 (mod 4)` divides `c` an odd number of times, we can return `false` immediately. Because dividing out factors shrinks `c` as we go, this approach often terminates far earlier than $\sqrt{c}$ on composite numbers.

### Algorithm

1. Copy `n = c` and iterate `i = 2, 3, ...` while `i <= n / i` (which avoids 32-bit overflow in `i * i`).
2. If `n % i == 0`:
    - Count how many times `i` divides `n`, dividing `n` by `i` each time.
    - If `i % 4 == 3` and `count % 2 != 0`, return `false`.
3. After the loop, any remaining `n > 1` is a prime factor with exponent `1`. Return `n % 4 != 3` (which also handles `n = 0` and `n = 1` by returning `true`).

::tabs-start

```python
class Solution:
    def judgeSquareSum(self, c: int) -> bool:
        n = c
        i = 2
        while i * i <= n:
            if n % i == 0:
                count = 0
                while n % i == 0:
                    count += 1
                    n //= i
                if i % 4 == 3 and count % 2 != 0:
                    return False
            i += 1
        return n % 4 != 3
```

```java
public class Solution {
    public boolean judgeSquareSum(int c) {
        int n = c;
        for (int i = 2; i <= n / i; i++) {
            if (n % i == 0) {
                int count = 0;
                while (n % i == 0) {
                    count++;
                    n /= i;
                }
                if (i % 4 == 3 && count % 2 != 0) {
                    return false;
                }
            }
        }
        return n % 4 != 3;
    }
}
```

```cpp
class Solution {
public:
    bool judgeSquareSum(int c) {
        int n = c;
        for (int i = 2; i <= n / i; i++) {
            if (n % i == 0) {
                int count = 0;
                while (n % i == 0) {
                    count++;
                    n /= i;
                }
                if (i % 4 == 3 && count % 2 != 0) {
                    return false;
                }
            }
        }
        return n % 4 != 3;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c) {
        let n = c;
        for (let i = 2; i * i <= n; i++) {
            if (n % i === 0) {
                let count = 0;
                while (n % i === 0) {
                    count++;
                    n = Math.floor(n / i);
                }
                if (i % 4 === 3 && count % 2 !== 0) {
                    return false;
                }
            }
        }
        return n % 4 !== 3;
    }
}
```

```csharp
public class Solution {
    public bool JudgeSquareSum(int c) {
        int n = c;
        for (int i = 2; i <= n / i; i++) {
            if (n % i == 0) {
                int count = 0;
                while (n % i == 0) {
                    count++;
                    n /= i;
                }
                if (i % 4 == 3 && count % 2 != 0) {
                    return false;
                }
            }
        }
        return n % 4 != 3;
    }
}
```

```go
func judgeSquareSum(c int) bool {
    n := c
    for i := 2; i <= n/i; i++ {
        if n%i == 0 {
            count := 0
            for n%i == 0 {
                count++
                n /= i
            }
            if i%4 == 3 && count%2 != 0 {
                return false
            }
        }
    }
    return n%4 != 3
}
```

```kotlin
class Solution {
    fun judgeSquareSum(c: Int): Boolean {
        var n = c
        var i = 2
        while (i <= n / i) {
            if (n % i == 0) {
                var count = 0
                while (n % i == 0) {
                    count++
                    n /= i
                }
                if (i % 4 == 3 && count % 2 != 0) {
                    return false
                }
            }
            i++
        }
        return n % 4 != 3
    }
}
```

```swift
class Solution {
    func judgeSquareSum(_ c: Int) -> Bool {
        var n = c
        var i = 2
        while i <= n / i {
            if n % i == 0 {
                var count = 0
                while n % i == 0 {
                    count += 1
                    n /= i
                }
                if i % 4 == 3 && count % 2 != 0 {
                    return false
                }
            }
            i += 1
        }
        return n % 4 != 3
    }
}
```

```rust
impl Solution {
    pub fn judge_square_sum(c: i32) -> bool {
        let mut n = c;
        let mut i = 2;
        while i <= n / i {
            if n % i == 0 {
                let mut count = 0;
                while n % i == 0 {
                    count += 1;
                    n /= i;
                }
                if i % 4 == 3 && count % 2 != 0 {
                    return false;
                }
            }
            i += 1;
        }
        n % 4 != 3
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} c
     * @return {boolean}
     */
    judgeSquareSum(c: number): boolean {
        let n = c;
        for (let i = 2; i * i <= n; i++) {
            if (n % i === 0) {
                let count = 0;
                while (n % i === 0) {
                    count++;
                    n = Math.floor(n / i);
                }
                if (i % 4 === 3 && count % 2 !== 0) {
                    return false;
                }
            }
        }
        return n % 4 !== 3;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\sqrt{c})$
- Space complexity: $O(1)$

---

## Common Pitfalls

### 32-Bit Integer Overflow When Squaring

Since `c` can be as large as $2^{31} - 1 = 2147483647$, computing `left * left + right * right` in 32-bit signed arithmetic can overflow (for example, $46340^2 + 46340^2 > 2^{31} - 1$), and checking `i * i <= n` overflows at $i = 46341$. Use 64-bit integers (`long`, `long long`, `int64`, `i64`) for sums of squares, and write `i <= n / i` for trial division bounds.

### Disallowing Equal Integers (`left < right` Instead of `left <= right`)

The problem allows `a` and `b` to be equal (for example, `c = 2` with `1^2 + 1^2` or `c = 0` with `0^2 + 0^2`). Using `while left < right` instead of `while left <= right` skips all pairs where `a == b` and returns the wrong answer.
