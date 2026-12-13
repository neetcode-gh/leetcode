## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion & Backtracking** - Exploring include/exclude choices over a small set of candidate powers
- **Greedy Algorithms** - Selecting the largest available power of 3 whenever it fits within the remaining target
- **Base Conversion (Ternary)** - Expressing an integer in base 3 using repeated modulo and integer division

---

## 1. Backtracking

### Intuition

Since $3^{15} = 14,348,907 > 10^7$, only the `15` powers $3^0, 3^1, \dots, 3^{14}$ can possibly contribute to a sum equal to `n`. Each power can be either included once or skipped, giving at most $2^{15} = 32,768$ subsets.

We can explore these subsets recursively starting from `power = 1` and `curSum = 0`. If `curSum == n`, we found a valid representation. Otherwise, because every remaining power is at least `power`, if `curSum + power > n` it is impossible to reach `n` by including `power` or any larger power, so we prune that branch immediately.

### Algorithm

1. Define a recursive helper `backtrack(power, curSum)`:
   - If `curSum == n`, return true.
   - If `curSum + power > n`, return false.
   - Return `backtrack(power * 3, curSum + power) || backtrack(power * 3, curSum)`.
2. Call and return `backtrack(1, 0)`.

::tabs-start

```python
class Solution:
    def checkPowersOfThree(self, n: int) -> bool:
        def backtrack(power: int, curSum: int) -> bool:
            if curSum == n:
                return True
            if curSum + power > n:
                return False
            return backtrack(power * 3, curSum + power) or backtrack(
                power * 3, curSum
            )

        return backtrack(1, 0)
```

```java
public class Solution {
    public boolean checkPowersOfThree(int n) {
        return backtrack(1, 0, n);
    }

    private boolean backtrack(int power, int curSum, int n) {
        if (curSum == n) {
            return true;
        }
        if (curSum + power > n) {
            return false;
        }
        return backtrack(power * 3, curSum + power, n)
            || backtrack(power * 3, curSum, n);
    }
}
```

```cpp
class Solution {
public:
    bool checkPowersOfThree(int n) {
        return backtrack(1, 0, n);
    }

private:
    bool backtrack(int power, int curSum, int n) {
        if (curSum == n) {
            return true;
        }
        if (curSum + power > n) {
            return false;
        }
        return backtrack(power * 3, curSum + power, n) ||
               backtrack(power * 3, curSum, n);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n) {
        const backtrack = (power, curSum) => {
            if (curSum === n) {
                return true;
            }
            if (curSum + power > n) {
                return false;
            }
            return (
                backtrack(power * 3, curSum + power) ||
                backtrack(power * 3, curSum)
            );
        };

        return backtrack(1, 0);
    }
}
```

```csharp
public class Solution {
    public bool CheckPowersOfThree(int n) {
        return Backtrack(1, 0, n);
    }

    private bool Backtrack(int power, int curSum, int n) {
        if (curSum == n) {
            return true;
        }
        if (curSum + power > n) {
            return false;
        }
        return Backtrack(power * 3, curSum + power, n)
            || Backtrack(power * 3, curSum, n);
    }
}
```

```go
func checkPowersOfThree(n int) bool {
    var backtrack func(power, curSum int) bool
    backtrack = func(power, curSum int) bool {
        if curSum == n {
            return true
        }
        if curSum+power > n {
            return false
        }
        return backtrack(power*3, curSum+power) || backtrack(power*3, curSum)
    }

    return backtrack(1, 0)
}
```

```kotlin
class Solution {
    fun checkPowersOfThree(n: Int): Boolean {
        fun backtrack(power: Int, curSum: Int): Boolean {
            if (curSum == n) {
                return true
            }
            if (curSum + power > n) {
                return false
            }
            return backtrack(power * 3, curSum + power) ||
                backtrack(power * 3, curSum)
        }

        return backtrack(1, 0)
    }
}
```

```swift
class Solution {
    func checkPowersOfThree(_ n: Int) -> Bool {
        func backtrack(_ power: Int, _ curSum: Int) -> Bool {
            if curSum == n {
                return true
            }
            if curSum + power > n {
                return false
            }
            return backtrack(power * 3, curSum + power)
                || backtrack(power * 3, curSum)
        }

        return backtrack(1, 0)
    }
}
```

```rust
impl Solution {
    pub fn check_powers_of_three(n: i32) -> bool {
        fn backtrack(power: i32, cur_sum: i32, n: i32) -> bool {
            if cur_sum == n {
                return true;
            }
            if cur_sum + power > n {
                return false;
            }
            backtrack(power * 3, cur_sum + power, n)
                || backtrack(power * 3, cur_sum, n)
        }

        backtrack(1, 0, n)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n: number): boolean {
        const backtrack = (power: number, curSum: number): boolean => {
            if (curSum === n) {
                return true;
            }
            if (curSum + power > n) {
                return false;
            }
            return (
                backtrack(power * 3, curSum + power) ||
                backtrack(power * 3, curSum)
            );
        };

        return backtrack(1, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^{\log_3 n})$
- Space complexity: $O(\log_3 n)$

> There are $O(\log_3 n)$ powers of 3 not exceeding $n$, leading to at most $2^{\lceil \log_3 n \rceil}$ recursive states and a recursion depth of $O(\log_3 n)$.

---

## 2. Greedy (Largest Powers of Three)

### Intuition

Notice a key property of powers of 3: the sum of all powers strictly smaller than $3^k$ is $1 + 3 + 9 + \dots + 3^{k-1} = \frac{3^k - 1}{2}$, which is strictly less than $3^k$.

Therefore, if the remaining target `n` is at least `power`, we *must* include `power`—skipping it makes it mathematically impossible to reach `n` using only smaller distinct powers. Working from the largest power of 3 not exceeding `n` down to `1`, we greedily subtract each power whenever `n >= power`. If `n` reaches `0` at the end, a valid representation exists; otherwise, some power would have needed to be used twice.

### Algorithm

1. Find the largest power of 3 less than or equal to `n` by starting with `power = 1` and multiplying by `3` while `power <= n // 3`.
2. While `power > 0`:
   - If `n >= power`, subtract `power` from `n`.
   - Divide `power` by `3` (integer division).
3. Return `n == 0`.

::tabs-start

```python
class Solution:
    def checkPowersOfThree(self, n: int) -> bool:
        power = 1
        while power <= n // 3:
            power *= 3

        while power > 0:
            if n >= power:
                n -= power
            power //= 3

        return n == 0
```

```java
public class Solution {
    public boolean checkPowersOfThree(int n) {
        int power = 1;
        while (power <= n / 3) {
            power *= 3;
        }

        while (power > 0) {
            if (n >= power) {
                n -= power;
            }
            power /= 3;
        }

        return n == 0;
    }
}
```

```cpp
class Solution {
public:
    bool checkPowersOfThree(int n) {
        int power = 1;
        while (power <= n / 3) {
            power *= 3;
        }

        while (power > 0) {
            if (n >= power) {
                n -= power;
            }
            power /= 3;
        }

        return n == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n) {
        let power = 1;
        while (power <= Math.floor(n / 3)) {
            power *= 3;
        }

        while (power > 0) {
            if (n >= power) {
                n -= power;
            }
            power = Math.floor(power / 3);
        }

        return n === 0;
    }
}
```

```csharp
public class Solution {
    public bool CheckPowersOfThree(int n) {
        int power = 1;
        while (power <= n / 3) {
            power *= 3;
        }

        while (power > 0) {
            if (n >= power) {
                n -= power;
            }
            power /= 3;
        }

        return n == 0;
    }
}
```

```go
func checkPowersOfThree(n int) bool {
    power := 1
    for power <= n/3 {
        power *= 3
    }

    for power > 0 {
        if n >= power {
            n -= power
        }
        power /= 3
    }

    return n == 0
}
```

```kotlin
class Solution {
    fun checkPowersOfThree(n: Int): Boolean {
        var remaining = n
        var power = 1
        while (power <= remaining / 3) {
            power *= 3
        }

        while (power > 0) {
            if (remaining >= power) {
                remaining -= power
            }
            power /= 3
        }

        return remaining == 0
    }
}
```

```swift
class Solution {
    func checkPowersOfThree(_ n: Int) -> Bool {
        var remaining = n
        var power = 1
        while power <= remaining / 3 {
            power *= 3
        }

        while power > 0 {
            if remaining >= power {
                remaining -= power
            }
            power /= 3
        }

        return remaining == 0
    }
}
```

```rust
impl Solution {
    pub fn check_powers_of_three(n: i32) -> bool {
        let mut remaining = n;
        let mut power = 1;
        while power <= remaining / 3 {
            power *= 3;
        }

        while power > 0 {
            if remaining >= power {
                remaining -= power;
            }
            power /= 3;
        }

        remaining == 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n: number): boolean {
        let power = 1;
        while (power <= Math.floor(n / 3)) {
            power *= 3;
        }

        while (power > 0) {
            if (n >= power) {
                n -= power;
            }
            power = Math.floor(power / 3);
        }

        return n === 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_3 n)$
- Space complexity: $O(1)$

> Both loops iterate at most $\lfloor \log_3 n \rfloor + 1$ times and use only constant extra variables.

---

## 3. Base-3 Representation (Ternary)

### Intuition

Every positive integer has a unique base-3 (ternary) representation $n = \sum d_k \cdot 3^k$ where each digit $d_k \in \{0, 1, 2\}$.

Writing `n` as a sum of *distinct* powers of 3 means each power $3^k$ is used either `0` times or `1` time—never `2` times. Thus, `n` is a sum of distinct powers of 3 if and only if no digit in its base-3 representation equals `2`. We can inspect the ternary digits from least significant to most significant by repeatedly checking `n % 3` and dividing `n` by `3`.

### Algorithm

1. While `n > 0`:
   - If `n % 3 == 2`, return false.
   - Divide `n` by `3` (integer division).
2. Return true.

::tabs-start

```python
class Solution:
    def checkPowersOfThree(self, n: int) -> bool:
        while n > 0:
            if n % 3 == 2:
                return False
            n //= 3
        return True
```

```java
public class Solution {
    public boolean checkPowersOfThree(int n) {
        while (n > 0) {
            if (n % 3 == 2) {
                return false;
            }
            n /= 3;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool checkPowersOfThree(int n) {
        while (n > 0) {
            if (n % 3 == 2) {
                return false;
            }
            n /= 3;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n) {
        while (n > 0) {
            if (n % 3 === 2) {
                return false;
            }
            n = Math.floor(n / 3);
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool CheckPowersOfThree(int n) {
        while (n > 0) {
            if (n % 3 == 2) {
                return false;
            }
            n /= 3;
        }
        return true;
    }
}
```

```go
func checkPowersOfThree(n int) bool {
    for n > 0 {
        if n%3 == 2 {
            return false
        }
        n /= 3
    }
    return true
}
```

```kotlin
class Solution {
    fun checkPowersOfThree(n: Int): Boolean {
        var remaining = n
        while (remaining > 0) {
            if (remaining % 3 == 2) {
                return false
            }
            remaining /= 3
        }
        return true
    }
}
```

```swift
class Solution {
    func checkPowersOfThree(_ n: Int) -> Bool {
        var remaining = n
        while remaining > 0 {
            if remaining % 3 == 2 {
                return false
            }
            remaining /= 3
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn check_powers_of_three(n: i32) -> bool {
        let mut remaining = n;
        while remaining > 0 {
            if remaining % 3 == 2 {
                return false;
            }
            remaining /= 3;
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    checkPowersOfThree(n: number): boolean {
        while (n > 0) {
            if (n % 3 === 2) {
                return false;
            }
            n = Math.floor(n / 3);
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_3 n)$
- Space complexity: $O(1)$

> Each iteration divides $n$ by 3, taking at most $\lfloor \log_3 n \rfloor + 1$ iterations with constant extra space.

---

## Common Pitfalls

### Confusing "Sum of Distinct Powers of 3" with "Power of 3"

Checking only whether `n` is divisible by 3 (as in the Power of Three problem) rejects valid sums like `4 = 3^0 + 3^1` or `10 = 3^0 + 3^2`, where `n % 3 == 1`. Only a remainder of `2` is invalid in base 3.

### Floating-Point Division in JavaScript and TypeScript

JavaScript's `/` operator performs floating-point division rather than integer division. Writing `n /= 3` instead of `n = Math.floor(n / 3)` produces fractional values so `n > 0` loops far longer and `n % 3 === 2` fails to detect ternary digits accurately.

### Overflowing `power * 3` When Searching for the Largest Power

In fixed-width 32-bit integer languages, writing `while (power * 3 <= n)` can overflow if `n` is near `INT_MAX`. Prefer `while (power <= n / 3)` so the multiplication never overflows regardless of `n`.
