## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sprague-Grundy Theorem** - Modeling impartial two-player games using Grundy numbers (nimbers) and combining independent subgames with bitwise XOR
- **Colon Principle (Green Hackenbush)** - Understanding that attaching a single edge beneath a rooted tree increases its Grundy value by `1`
- **Dynamic Programming & Bitwise XOR** - Computing recurrences iteratively and recognizing parity/periodicity patterns under XOR

---

## 1. Dynamic Programming (Sprague-Grundy)

### Intuition

Since removing the original root causes an immediate loss, a rational player will only remove the root when no other nodes exist. The game is therefore equivalent to normal-play **Green Hackenbush** on the rooted tree: each move picks a non-root node and removes its entire subtree (equivalently cutting the edge between that node and its parent), and a player with no legal move loses.

Let $G(k)$ be the Grundy value of the Fibonacci tree of order $k$ when its root cannot be removed, and let $B(k)$ be the Grundy value of that same tree when it is attached to a parent by one stem edge (so its root *can* be removed). By the **Colon Principle**, adding a single stem edge increments the Grundy value by `1`: $B(k) = G(k) + 1$ for $k \ge 1$, with $B(0) = 0$ for an empty subtree. Because a tree of order $k \ge 2$ splits at the root into two independent branches of orders $k - 2$ and $k - 1$, the Sprague-Grundy theorem gives $G(k) = B(k - 2) \oplus B(k - 1)$, so $B(k) = (B(k - 2) \oplus B(k - 1)) + 1$. Alice wins if and only if $G(n) \neq 0$, which is equivalent to $B(n) \neq 1$.

### Algorithm

1. Allocate an array `grundy` of size `n + 1` to store branch Grundy values $B(k)$.
2. Initialize the base cases `grundy[0] = 0` and `grundy[1] = 1`.
3. For each `i` from `2` to `n`:
   - Set `grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1`.
4. Return `grundy[n] != 1` (true when $G(n) = B(n) - 1 \neq 0$).

::tabs-start

```python
class Solution:
    def findGameWinner(self, n: int) -> bool:
        grundy = [0] * (n + 1)
        grundy[1] = 1
        for i in range(2, n + 1):
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1
        return grundy[n] != 1
```

```java
public class Solution {
    public boolean findGameWinner(int n) {
        int[] grundy = new int[n + 1];
        grundy[1] = 1;
        for (int i = 2; i <= n; i++) {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        return grundy[n] != 1;
    }
}
```

```cpp
class Solution {
public:
    bool findGameWinner(int n) {
        vector<int> grundy(n + 1, 0);
        grundy[1] = 1;
        for (int i = 2; i <= n; i++) {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        return grundy[n] != 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n) {
        const grundy = new Array(n + 1).fill(0);
        grundy[1] = 1;
        for (let i = 2; i <= n; i++) {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        return grundy[n] !== 1;
    }
}
```

```csharp
public class Solution {
    public bool FindGameWinner(int n) {
        int[] grundy = new int[n + 1];
        grundy[1] = 1;
        for (int i = 2; i <= n; i++) {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        return grundy[n] != 1;
    }
}
```

```go
func findGameWinner(n int) bool {
    grundy := make([]int, n+1)
    grundy[1] = 1
    for i := 2; i <= n; i++ {
        grundy[i] = (grundy[i-2] ^ grundy[i-1]) + 1
    }
    return grundy[n] != 1
}
```

```kotlin
class Solution {
    fun findGameWinner(n: Int): Boolean {
        val grundy = IntArray(n + 1)
        grundy[1] = 1
        for (i in 2..n) {
            grundy[i] = (grundy[i - 2] xor grundy[i - 1]) + 1
        }
        return grundy[n] != 1
    }
}
```

```swift
class Solution {
    func findGameWinner(_ n: Int) -> Bool {
        var grundy = Array(repeating: 0, count: n + 1)
        grundy[1] = 1
        if n >= 2 {
            for i in 2...n {
                grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1
            }
        }
        return grundy[n] != 1
    }
}
```

```rust
impl Solution {
    pub fn find_game_winner(n: i32) -> bool {
        let n = n as usize;
        let mut grundy = vec![0; n + 1];
        grundy[1] = 1;
        for i in 2..=n {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        grundy[n] != 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n: number): boolean {
        const grundy: number[] = new Array(n + 1).fill(0);
        grundy[1] = 1;
        for (let i = 2; i <= n; i++) {
            grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1;
        }
        return grundy[n] !== 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the order of the Fibonacci tree.

---

## 2. Space-Optimized DP

### Intuition

Just like the standard Fibonacci recurrence, each state $B(i) = (B(i - 2) \oplus B(i - 1)) + 1$ depends only on the two immediately preceding values. Instead of allocating an entire array of size $n + 1$, we can track just two rolling integers `prev2` and `prev1` to compute $B(n)$ in constant space.

### Algorithm

1. Initialize `prev2 = 0` ($B(0)$) and `prev1 = 1` ($B(1)$).
2. For each `i` from `2` to `n`:
   - Compute `curr = (prev2 ^ prev1) + 1`.
   - Shift `prev2 = prev1` and `prev1 = curr`.
3. Return `prev1 != 1`.

::tabs-start

```python
class Solution:
    def findGameWinner(self, n: int) -> bool:
        prev2, prev1 = 0, 1
        for _ in range(2, n + 1):
            prev2, prev1 = prev1, (prev2 ^ prev1) + 1
        return prev1 != 1
```

```java
public class Solution {
    public boolean findGameWinner(int n) {
        int prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            int curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1 != 1;
    }
}
```

```cpp
class Solution {
public:
    bool findGameWinner(int n) {
        int prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            int curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1 != 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n) {
        let prev2 = 0;
        let prev1 = 1;
        for (let i = 2; i <= n; i++) {
            const curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1 !== 1;
    }
}
```

```csharp
public class Solution {
    public bool FindGameWinner(int n) {
        int prev2 = 0, prev1 = 1;
        for (int i = 2; i <= n; i++) {
            int curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1 != 1;
    }
}
```

```go
func findGameWinner(n int) bool {
    prev2, prev1 := 0, 1
    for i := 2; i <= n; i++ {
        curr := (prev2 ^ prev1) + 1
        prev2 = prev1
        prev1 = curr
    }
    return prev1 != 1
}
```

```kotlin
class Solution {
    fun findGameWinner(n: Int): Boolean {
        var prev2 = 0
        var prev1 = 1
        for (i in 2..n) {
            val curr = (prev2 xor prev1) + 1
            prev2 = prev1
            prev1 = curr
        }
        return prev1 != 1
    }
}
```

```swift
class Solution {
    func findGameWinner(_ n: Int) -> Bool {
        var prev2 = 0
        var prev1 = 1
        if n >= 2 {
            for _ in 2...n {
                let curr = (prev2 ^ prev1) + 1
                prev2 = prev1
                prev1 = curr
            }
        }
        return prev1 != 1
    }
}
```

```rust
impl Solution {
    pub fn find_game_winner(n: i32) -> bool {
        let mut prev2 = 0;
        let mut prev1 = 1;
        for _ in 2..=n {
            let curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        prev1 != 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n: number): boolean {
        let prev2 = 0;
        let prev1 = 1;
        for (let i = 2; i <= n; i++) {
            const curr = (prev2 ^ prev1) + 1;
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1 !== 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the order of the Fibonacci tree.

---

## 3. Math (Modulo 6 Pattern)

### Intuition

Inspecting the sequence $B(k)$ reveals a strict period-6 structure that holds for all $m \ge 0$ by induction. Starting from $B(6m) = 4m$ (last two bits `00`) and $B(6m + 1) = 1$, the next six values follow deterministically:

- $B(6m + 2) = (4m \oplus 1) + 1 = 4m + 2$
- $B(6m + 3) = (1 \oplus (4m + 2)) + 1 = 4m + 4$
- $B(6m + 4) = x + 1$, where $x = (4m + 2) \oplus (4m + 4) \equiv 2 \pmod 4$, so $x + 1 = x \oplus 1 \ge 3$
- $B(6m + 5) = ((4m + 4) \oplus (x \oplus 1)) + 1 = ((4m + 2) \oplus 1) + 1 = 4m + 4$
- $B(6m + 6) = ((x \oplus 1) \oplus (4m + 4)) + 1 = 4m + 4 = 4(m + 1)$
- $B(6m + 7) = ((4m + 4) \oplus (4m + 4)) + 1 = 1$

Every index $k \equiv 1 \pmod 6$ has $B(k) = 1$ (so $G(k) = 0$ and Alice loses), while every other index has $B(k) \ge 2$ (so $G(k) \neq 0$ and Alice wins).

### Algorithm

1. Check if `n % 6 != 1` and return the boolean result directly.

::tabs-start

```python
class Solution:
    def findGameWinner(self, n: int) -> bool:
        return n % 6 != 1
```

```java
public class Solution {
    public boolean findGameWinner(int n) {
        return n % 6 != 1;
    }
}
```

```cpp
class Solution {
public:
    bool findGameWinner(int n) {
        return n % 6 != 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n) {
        return n % 6 !== 1;
    }
}
```

```csharp
public class Solution {
    public bool FindGameWinner(int n) {
        return n % 6 != 1;
    }
}
```

```go
func findGameWinner(n int) bool {
    return n%6 != 1
}
```

```kotlin
class Solution {
    fun findGameWinner(n: Int): Boolean {
        return n % 6 != 1
    }
}
```

```swift
class Solution {
    func findGameWinner(_ n: Int) -> Bool {
        return n % 6 != 1
    }
}
```

```rust
impl Solution {
    pub fn find_game_winner(n: i32) -> bool {
        n % 6 != 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {boolean}
     */
    findGameWinner(n: number): boolean {
        return n % 6 !== 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Confusing $G(k)$ with $B(k)$

A frequent mistake is returning `grundy[n] != 0` instead of `grundy[n] != 1`. In the recurrence `grundy[i] = (grundy[i - 2] ^ grundy[i - 1]) + 1`, `grundy[i]` stores the *branch* Grundy value $B(i) = G(i) + 1$ (which includes the parent edge). Because the original root cannot be removed, the losing state is $G(n) = 0$, which corresponds to $B(n) = 1$.

### Forgetting Parentheses Around Bitwise XOR

In C++, Java, C#, JavaScript, TypeScript, and Rust, `+` has higher precedence than `^`. Writing `grundy[i - 2] ^ grundy[i - 1] + 1` evaluates as `grundy[i - 2] ^ (grundy[i - 1] + 1)` instead of `(grundy[i - 2] ^ grundy[i - 1]) + 1`, completely breaking the recurrence.

### Attempting to Build the Tree Explicitly

The number of nodes in a Fibonacci tree of order $n$ grows exponentially like $F_{n + 2} - 1$ (exceeding $10^{20}$ for $n = 100$). Any approach that constructs the tree or runs minimax/DFS on tree nodes will immediately run out of memory and time.
