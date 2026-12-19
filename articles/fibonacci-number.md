## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion** - Translating a recurrence relation into a function that calls itself, with base cases
- **Dynamic Programming** - Reusing answers to overlapping subproblems instead of recomputing them
- **Space Optimization** - Keeping only the last few values a recurrence needs

---

## 1. Recursion

### Intuition

The problem hands us the recurrence directly: `F(n) = F(n - 1) + F(n - 2)`, with `F(0) = 0` and `F(1) = 1`. We can code it as written. A call for `n` asks for the two smaller values, and those calls ask for still smaller ones until they hit `0` or `1`, which we answer immediately.

This recomputes the same values many times (`F(2)` is requested from several places), so the number of calls grows exponentially. With `n <= 30` that is still only about a couple of million calls, but it shows why we want something better.

### Algorithm

1. If `n <= 1`, return `n` (these are the base cases `F(0) = 0` and `F(1) = 1`).
2. Otherwise, return `fib(n - 1) + fib(n - 2)`.

::tabs-start

```python
class Solution:
    def fib(self, n: int) -> int:
        if n <= 1:
            return n
        return self.fib(n - 1) + self.fib(n - 2)
```

```java
public class Solution {
    public int fib(int n) {
        if (n <= 1) {
            return n;
        }
        return fib(n - 1) + fib(n - 2);
    }
}
```

```cpp
class Solution {
public:
    int fib(int n) {
        if (n <= 1) {
            return n;
        }
        return fib(n - 1) + fib(n - 2);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    fib(n) {
        if (n <= 1) {
            return n;
        }
        return this.fib(n - 1) + this.fib(n - 2);
    }
}
```

```csharp
public class Solution {
    public int Fib(int n) {
        if (n <= 1) {
            return n;
        }
        return Fib(n - 1) + Fib(n - 2);
    }
}
```

```go
func fib(n int) int {
    if n <= 1 {
        return n
    }
    return fib(n-1) + fib(n-2)
}
```

```kotlin
class Solution {
    fun fib(n: Int): Int {
        if (n <= 1) {
            return n
        }
        return fib(n - 1) + fib(n - 2)
    }
}
```

```swift
class Solution {
    func fib(_ n: Int) -> Int {
        if n <= 1 {
            return n
        }
        return fib(n - 1) + fib(n - 2)
    }
}
```

```rust
impl Solution {
    pub fn fib(n: i32) -> i32 {
        if n <= 1 {
            return n;
        }
        Self::fib(n - 1) + Self::fib(n - 2)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    fib(n: number): number {
        if (n <= 1) {
            return n;
        }
        return this.fib(n - 1) + this.fib(n - 2);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the input number.

---

## 2. Dynamic Programming (Space Optimized)

### Intuition

Each value only depends on the two values right before it, so we never need to remember the whole sequence. We can walk upward from `F(0)` and `F(1)`, keeping just the last two numbers. At each step the new number is their sum, and then the pair slides forward by one position.

This computes every `F(i)` exactly once and uses a constant amount of extra memory.

### Algorithm

1. If `n <= 1`, return `n`.
2. Set `prev = 0` (this is `F(0)`) and `cur = 1` (this is `F(1)`).
3. For each `i` from `2` to `n`:
    - Compute `next = prev + cur`.
    - Set `prev = cur` and `cur = next`.
4. Return `cur`.

::tabs-start

```python
class Solution:
    def fib(self, n: int) -> int:
        if n <= 1:
            return n

        prev, cur = 0, 1
        for _ in range(2, n + 1):
            prev, cur = cur, prev + cur

        return cur
```

```java
public class Solution {
    public int fib(int n) {
        if (n <= 1) {
            return n;
        }

        int prev = 0;
        int cur = 1;
        for (int i = 2; i <= n; i++) {
            int next = prev + cur;
            prev = cur;
            cur = next;
        }

        return cur;
    }
}
```

```cpp
class Solution {
public:
    int fib(int n) {
        if (n <= 1) {
            return n;
        }

        int prev = 0;
        int cur = 1;
        for (int i = 2; i <= n; i++) {
            int next = prev + cur;
            prev = cur;
            cur = next;
        }

        return cur;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    fib(n) {
        if (n <= 1) {
            return n;
        }

        let prev = 0;
        let cur = 1;
        for (let i = 2; i <= n; i++) {
            const next = prev + cur;
            prev = cur;
            cur = next;
        }

        return cur;
    }
}
```

```csharp
public class Solution {
    public int Fib(int n) {
        if (n <= 1) {
            return n;
        }

        int prev = 0;
        int cur = 1;
        for (int i = 2; i <= n; i++) {
            int next = prev + cur;
            prev = cur;
            cur = next;
        }

        return cur;
    }
}
```

```go
func fib(n int) int {
    if n <= 1 {
        return n
    }

    prev, cur := 0, 1
    for i := 2; i <= n; i++ {
        prev, cur = cur, prev+cur
    }

    return cur
}
```

```kotlin
class Solution {
    fun fib(n: Int): Int {
        if (n <= 1) {
            return n
        }

        var prev = 0
        var cur = 1
        for (i in 2..n) {
            val next = prev + cur
            prev = cur
            cur = next
        }

        return cur
    }
}
```

```swift
class Solution {
    func fib(_ n: Int) -> Int {
        if n <= 1 {
            return n
        }

        var prev = 0
        var cur = 1
        for _ in 2...n {
            let next = prev + cur
            prev = cur
            cur = next
        }

        return cur
    }
}
```

```rust
impl Solution {
    pub fn fib(n: i32) -> i32 {
        if n <= 1 {
            return n;
        }

        let mut prev = 0;
        let mut cur = 1;
        for _ in 2..=n {
            let next = prev + cur;
            prev = cur;
            cur = next;
        }

        cur
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    fib(n: number): number {
        if (n <= 1) {
            return n;
        }

        let prev = 0;
        let cur = 1;
        for (let i = 2; i <= n; i++) {
            const next = prev + cur;
            prev = cur;
            cur = next;
        }

        return cur;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the input number.

---

## Common Pitfalls

### Forgetting the Base Cases

`F(0)` is `0` and `F(1)` is `1`, and the recurrence only applies from `n = 2` onward. Without the `n <= 1` check, the recursion never stops (or the loop reads past the starting values), and `n = 0` returns the wrong answer.

### Recomputing Overlapping Subproblems

The plain recursion calls `fib(n - 2)` from both `fib(n)` and `fib(n - 1)`, and the duplication compounds at every level. It passes for `n <= 30`, but the call count grows by a factor of about $1.6$ (the golden ratio) with each increase of `n`, reaching about $2.7$ million calls for `n = 30`. Store results or iterate upward so each value is computed once.

### Overwriting a Value Before Using It

When rolling two variables forward, assigning `prev = cur` before computing the sum loses the old `prev`. Compute the new value into a temporary (or use a simultaneous assignment) first, then shift.
