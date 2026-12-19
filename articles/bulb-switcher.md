## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Divisors** - A bulb is toggled once for every divisor of its number
- **Parity** - A bulb ends up on exactly when it is toggled an odd number of times
- **Perfect Squares** - Understanding why only square numbers have an odd number of divisors

---

## 1. Brute Force (Count Divisors)

### Intuition

Bulb `b` is toggled in round `i` exactly when `i` divides `b`. So the number of times bulb `b` is toggled equals the number of divisors of `b`. All bulbs start off, so bulb `b` finishes **on** exactly when it has an odd number of divisors.

Instead of simulating all `n` rounds, we can look at each bulb on its own and count its divisors. Divisors come in pairs `(d, b / d)`, so we only need to check `d` while `d * d <= b`. Each such `d` that divides `b` adds `2` divisors, or just `1` when `d * d == b` because the pair is the same number.

This works but is far too slow for `n` up to `10^9`.

### Algorithm

1. Initialize `res = 0`.
2. For each bulb `b` from `1` to `n`:
    - Set `divisors = 0`.
    - For each `d` from `1` while `d * d <= b`:
        - If `d` divides `b`, add `1` to `divisors` when `d * d == b`, otherwise add `2`.
    - If `divisors` is odd, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def bulbSwitch(self, n: int) -> int:
        res = 0

        for bulb in range(1, n + 1):
            divisors = 0
            d = 1
            while d * d <= bulb:
                if bulb % d == 0:
                    divisors += 1 if d * d == bulb else 2
                d += 1
            if divisors % 2 == 1:
                res += 1

        return res
```

```java
public class Solution {
    public int bulbSwitch(int n) {
        int res = 0;

        for (int bulb = 1; bulb <= n; bulb++) {
            int divisors = 0;
            for (int d = 1; d * d <= bulb; d++) {
                if (bulb % d == 0) {
                    divisors += (d * d == bulb) ? 1 : 2;
                }
            }
            if (divisors % 2 == 1) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int bulbSwitch(int n) {
        int res = 0;

        for (int bulb = 1; bulb <= n; bulb++) {
            int divisors = 0;
            for (int d = 1; d * d <= bulb; d++) {
                if (bulb % d == 0) {
                    divisors += (d * d == bulb) ? 1 : 2;
                }
            }
            if (divisors % 2 == 1) {
                res++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    bulbSwitch(n) {
        let res = 0;

        for (let bulb = 1; bulb <= n; bulb++) {
            let divisors = 0;
            for (let d = 1; d * d <= bulb; d++) {
                if (bulb % d === 0) {
                    divisors += (d * d === bulb) ? 1 : 2;
                }
            }
            if (divisors % 2 === 1) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int BulbSwitch(int n) {
        int res = 0;

        for (int bulb = 1; bulb <= n; bulb++) {
            int divisors = 0;
            for (int d = 1; d * d <= bulb; d++) {
                if (bulb % d == 0) {
                    divisors += (d * d == bulb) ? 1 : 2;
                }
            }
            if (divisors % 2 == 1) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func bulbSwitch(n int) int {
    res := 0

    for bulb := 1; bulb <= n; bulb++ {
        divisors := 0
        for d := 1; d*d <= bulb; d++ {
            if bulb%d == 0 {
                if d*d == bulb {
                    divisors++
                } else {
                    divisors += 2
                }
            }
        }
        if divisors%2 == 1 {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun bulbSwitch(n: Int): Int {
        var res = 0

        for (bulb in 1..n) {
            var divisors = 0
            var d = 1
            while (d * d <= bulb) {
                if (bulb % d == 0) {
                    divisors += if (d * d == bulb) 1 else 2
                }
                d++
            }
            if (divisors % 2 == 1) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func bulbSwitch(_ n: Int) -> Int {
        var res = 0
        if n < 1 {
            return res
        }

        for bulb in 1...n {
            var divisors = 0
            var d = 1
            while d * d <= bulb {
                if bulb % d == 0 {
                    divisors += (d * d == bulb) ? 1 : 2
                }
                d += 1
            }
            if divisors % 2 == 1 {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn bulb_switch(n: i32) -> i32 {
        let mut res = 0;

        for bulb in 1..=n as i64 {
            let mut divisors = 0;
            let mut d = 1;
            while d * d <= bulb {
                if bulb % d == 0 {
                    divisors += if d * d == bulb { 1 } else { 2 };
                }
                d += 1;
            }
            if divisors % 2 == 1 {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    bulbSwitch(n: number): number {
        let res = 0;

        for (let bulb = 1; bulb <= n; bulb++) {
            let divisors = 0;
            for (let d = 1; d * d <= bulb; d++) {
                if (bulb % d === 0) {
                    divisors += (d * d === bulb) ? 1 : 2;
                }
            }
            if (divisors % 2 === 1) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \sqrt{n})$
- Space complexity: $O(1)$

> Where $n$ is the number of bulbs.

---

## 2. Math (Count Perfect Squares)

### Intuition

A number has an odd number of divisors only when one of its divisor pairs is `(d, d)`, which means the number is a perfect square. For every other number, divisors pair up as `(d, b / d)` with `d != b / d`, giving an even count. So the bulbs left on are exactly bulbs `1, 4, 9, 16, ...`.

For `n = 5`, the perfect squares up to `5` are `1` and `4`, so `2` bulbs are on, which matches the example. The count of perfect squares in `[1, n]` is the largest `k` with `k * k <= n`, that is `floor(sqrt(n))`. For `n = 0` this gives `0`.

### Algorithm

1. Compute `k = floor(sqrt(n))`.
2. Return `k`.

::tabs-start

```python
class Solution:
    def bulbSwitch(self, n: int) -> int:
        return math.isqrt(n)
```

```java
public class Solution {
    public int bulbSwitch(int n) {
        return (int) Math.sqrt(n);
    }
}
```

```cpp
class Solution {
public:
    int bulbSwitch(int n) {
        return (int)sqrt((double)n);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    bulbSwitch(n) {
        return Math.floor(Math.sqrt(n));
    }
}
```

```csharp
public class Solution {
    public int BulbSwitch(int n) {
        return (int)Math.Sqrt(n);
    }
}
```

```go
func bulbSwitch(n int) int {
    return int(math.Sqrt(float64(n)))
}
```

```kotlin
class Solution {
    fun bulbSwitch(n: Int): Int {
        return kotlin.math.sqrt(n.toDouble()).toInt()
    }
}
```

```swift
class Solution {
    func bulbSwitch(_ n: Int) -> Int {
        return Int(Double(n).squareRoot())
    }
}
```

```rust
impl Solution {
    pub fn bulb_switch(n: i32) -> i32 {
        (n as f64).sqrt() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    bulbSwitch(n: number): number {
        return Math.floor(Math.sqrt(n));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Simulating Every Round

Toggling every multiple in every round takes about $n \ln n$ steps and an array of `n` bulbs. With `n` up to `10^9` that is both too slow and too large for memory. The answer only depends on how many divisors each bulb has, which leads to the closed form.

### Thinking Divisors Always Come in Pairs

The pairing `(d, b / d)` breaks exactly when `d == b / d`. That single unpaired divisor is what makes the count odd, so perfect squares are the only bulbs that stay on. Forgetting this case makes the count look even for every number.

### Off-by-One in the Square Root

Take the floor of the square root, not the ceiling or a rounded value. For `n = 5`, `sqrt(5)` is about `2.23` and the answer is `2`, not `3`. Also remember that `n = 0` has no bulbs and the answer is `0`.
