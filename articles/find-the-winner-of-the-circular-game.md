## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - Wrapping indices around a circular sequence using the modulo operator
- **Simulation** - Tracking state step by step as elements are removed from a dynamic list
- **Recursion & Dynamic Programming** - Expressing the answer for $n$ players in terms of the subproblem for $n - 1$ players (the Josephus problem)

---

## 1. Simulation

### Intuition

With $n \le 500$, we can directly simulate the game using a list of the remaining players `[1, 2, ..., n]`. Starting at index `idx = 0`, counting `k` players inclusive of the starting player means advancing `k - 1` positions clockwise, wrapping around the current list length via modulo.

Once we remove the player at `idx`, every player to their right shifts left by one slot, which places the next clockwise player right at `idx` (or wraps naturally on the next modulo operation if we deleted the last element). Repeating until one player remains gives the winner.

### Algorithm

1. Initialize a list `circle` containing the integers `1` through `n`, and set `idx = 0`.
2. While `circle` has more than $1$ player:
    - Compute the next player to eliminate: `idx = (idx + k - 1) % len(circle)`.
    - Remove the element at `idx` from `circle`.
3. Return the single remaining element `circle[0]`.

::tabs-start

```python
class Solution:
    def findTheWinner(self, n: int, k: int) -> int:
        circle = list(range(1, n + 1))
        idx = 0
        while len(circle) > 1:
            idx = (idx + k - 1) % len(circle)
            circle.pop(idx)
        return circle[0]
```

```java
public class Solution {
    public int findTheWinner(int n, int k) {
        List<Integer> circle = new ArrayList<>();
        for (int i = 1; i <= n; i++) {
            circle.add(i);
        }
        int idx = 0;
        while (circle.size() > 1) {
            idx = (idx + k - 1) % circle.size();
            circle.remove(idx);
        }
        return circle.get(0);
    }
}
```

```cpp
class Solution {
public:
    int findTheWinner(int n, int k) {
        vector<int> circle;
        circle.reserve(n);
        for (int i = 1; i <= n; i++) {
            circle.push_back(i);
        }
        int idx = 0;
        while (circle.size() > 1) {
            idx = (idx + k - 1) % circle.size();
            circle.erase(circle.begin() + idx);
        }
        return circle[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n, k) {
        const circle = [];
        for (let i = 1; i <= n; i++) {
            circle.push(i);
        }
        let idx = 0;
        while (circle.length > 1) {
            idx = (idx + k - 1) % circle.length;
            circle.splice(idx, 1);
        }
        return circle[0];
    }
}
```

```csharp
public class Solution {
    public int FindTheWinner(int n, int k) {
        var circle = new List<int>(n);
        for (int i = 1; i <= n; i++) {
            circle.Add(i);
        }
        int idx = 0;
        while (circle.Count > 1) {
            idx = (idx + k - 1) % circle.Count;
            circle.RemoveAt(idx);
        }
        return circle[0];
    }
}
```

```go
func findTheWinner(n int, k int) int {
    circle := make([]int, n)
    for i := 0; i < n; i++ {
        circle[i] = i + 1
    }
    idx := 0
    for len(circle) > 1 {
        idx = (idx + k - 1) % len(circle)
        circle = append(circle[:idx], circle[idx+1:]...)
    }
    return circle[0]
}
```

```kotlin
class Solution {
    fun findTheWinner(n: Int, k: Int): Int {
        val circle = MutableList(n) { it + 1 }
        var idx = 0
        while (circle.size > 1) {
            idx = (idx + k - 1) % circle.size
            circle.removeAt(idx)
        }
        return circle[0]
    }
}
```

```swift
class Solution {
    func findTheWinner(_ n: Int, _ k: Int) -> Int {
        var circle = Array(1...n)
        var idx = 0
        while circle.count > 1 {
            idx = (idx + k - 1) % circle.count
            circle.remove(at: idx)
        }
        return circle[0]
    }
}
```

```rust
impl Solution {
    pub fn find_the_winner(n: i32, k: i32) -> i32 {
        let mut circle: Vec<i32> = (1..=n).collect();
        let mut idx = 0usize;
        let step = (k - 1) as usize;
        while circle.len() > 1 {
            idx = (idx + step) % circle.len();
            circle.remove(idx);
        }
        circle[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n: number, k: number): number {
        const circle: number[] = [];
        for (let i = 1; i <= n; i++) {
            circle.push(i);
        }
        let idx = 0;
        while (circle.length > 1) {
            idx = (idx + k - 1) % circle.length;
            circle.splice(idx, 1);
        }
        return circle[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of players. We perform $n - 1$ removals, and each removal from a contiguous list takes $O(n)$ time in the worst case.

---

## 2. Recursion (Josephus Problem)

### Intuition

Label the $n$ players using 0-based indices `0, 1, ..., n - 1`. In the first round, the player at index `(k - 1) % n` is eliminated, and counting resumes from the next player at index `k % n` among the remaining $n - 1$ players.

This smaller game is identical to a fresh game of size $n - 1$, except its starting position `0` corresponds to index `k % n` in the original circle of size $n$. Therefore, if the 0-indexed winner of the $(n - 1)$-player subproblem sits at position $w$, their index in the $n$-player circle is simply $(w + k) \bmod n$. With base case $f(1, k) = 0$, we obtain the classic Josephus recurrence $f(n, k) = (f(n - 1, k) + k) \bmod n$, and we add $1$ at the end to convert back to 1-based player numbers.

### Algorithm

1. Define a recursive helper `winner(size, k)` returning the 0-indexed winner among `size` players:
    - If `size == 1`, return `0`.
    - Otherwise, return `(winner(size - 1, k) + k) % size`.
2. Return `winner(n, k) + 1`.

::tabs-start

```python
class Solution:
    def findTheWinner(self, n: int, k: int) -> int:
        def helper(size: int) -> int:
            if size == 1:
                return 0
            return (helper(size - 1) + k) % size

        return helper(n) + 1
```

```java
public class Solution {
    public int findTheWinner(int n, int k) {
        return helper(n, k) + 1;
    }

    private int helper(int size, int k) {
        if (size == 1) {
            return 0;
        }
        return (helper(size - 1, k) + k) % size;
    }
}
```

```cpp
class Solution {
public:
    int findTheWinner(int n, int k) {
        return helper(n, k) + 1;
    }

private:
    int helper(int size, int k) {
        if (size == 1) {
            return 0;
        }
        return (helper(size - 1, k) + k) % size;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n, k) {
        const helper = (size) => {
            if (size === 1) {
                return 0;
            }
            return (helper(size - 1) + k) % size;
        };

        return helper(n) + 1;
    }
}
```

```csharp
public class Solution {
    public int FindTheWinner(int n, int k) {
        return Helper(n, k) + 1;
    }

    private int Helper(int size, int k) {
        if (size == 1) {
            return 0;
        }
        return (Helper(size - 1, k) + k) % size;
    }
}
```

```go
func findTheWinner(n int, k int) int {
    var helper func(size int) int
    helper = func(size int) int {
        if size == 1 {
            return 0
        }
        return (helper(size-1) + k) % size
    }
    return helper(n) + 1
}
```

```kotlin
class Solution {
    fun findTheWinner(n: Int, k: Int): Int {
        fun helper(size: Int): Int {
            if (size == 1) return 0
            return (helper(size - 1) + k) % size
        }
        return helper(n) + 1
    }
}
```

```swift
class Solution {
    func findTheWinner(_ n: Int, _ k: Int) -> Int {
        func helper(_ size: Int) -> Int {
            if size == 1 {
                return 0
            }
            return (helper(size - 1) + k) % size
        }
        return helper(n) + 1
    }
}
```

```rust
impl Solution {
    pub fn find_the_winner(n: i32, k: i32) -> i32 {
        fn helper(size: i32, k: i32) -> i32 {
            if size == 1 {
                return 0;
            }
            (helper(size - 1, k) + k) % size
        }
        helper(n, k) + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n: number, k: number): number {
        const helper = (size: number): number => {
            if (size === 1) {
                return 0;
            }
            return (helper(size - 1) + k) % size;
        };

        return helper(n) + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of players. The recursion makes $n$ calls, using $O(n)$ call stack space.

---

## 3. Iterative (Josephus Problem)

### Intuition

Because $f(\text{size}, k)$ depends only on $f(\text{size} - 1, k)$, we can evaluate the Josephus recurrence bottom-up in a single loop. Starting from `winner = 0` for a circle of size $1$, we shift `winner` forward by $k$ modulo the growing circle size from `2` up to `n`. This removes the recursion stack entirely and achieves the optimal $O(n)$ time and $O(1)$ space complexity.

### Algorithm

1. Initialize `winner = 0` (the 0-indexed winner for a single-player circle).
2. For `size` from `2` to `n`:
    - Update `winner = (winner + k) % size`.
3. Return `winner + 1` to convert back to 1-based numbering.

::tabs-start

```python
class Solution:
    def findTheWinner(self, n: int, k: int) -> int:
        winner = 0
        for size in range(2, n + 1):
            winner = (winner + k) % size
        return winner + 1
```

```java
public class Solution {
    public int findTheWinner(int n, int k) {
        int winner = 0;
        for (int size = 2; size <= n; size++) {
            winner = (winner + k) % size;
        }
        return winner + 1;
    }
}
```

```cpp
class Solution {
public:
    int findTheWinner(int n, int k) {
        int winner = 0;
        for (int size = 2; size <= n; size++) {
            winner = (winner + k) % size;
        }
        return winner + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n, k) {
        let winner = 0;
        for (let size = 2; size <= n; size++) {
            winner = (winner + k) % size;
        }
        return winner + 1;
    }
}
```

```csharp
public class Solution {
    public int FindTheWinner(int n, int k) {
        int winner = 0;
        for (int size = 2; size <= n; size++) {
            winner = (winner + k) % size;
        }
        return winner + 1;
    }
}
```

```go
func findTheWinner(n int, k int) int {
    winner := 0
    for size := 2; size <= n; size++ {
        winner = (winner + k) % size
    }
    return winner + 1
}
```

```kotlin
class Solution {
    fun findTheWinner(n: Int, k: Int): Int {
        var winner = 0
        for (size in 2..n) {
            winner = (winner + k) % size
        }
        return winner + 1
    }
}
```

```swift
class Solution {
    func findTheWinner(_ n: Int, _ k: Int) -> Int {
        var winner = 0
        if n >= 2 {
            for size in 2...n {
                winner = (winner + k) % size
            }
        }
        return winner + 1
    }
}
```

```rust
impl Solution {
    pub fn find_the_winner(n: i32, k: i32) -> i32 {
        let mut winner = 0;
        for size in 2..=n {
            winner = (winner + k) % size;
        }
        winner + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {number}
     */
    findTheWinner(n: number, k: number): number {
        let winner = 0;
        for (let size = 2; size <= n; size++) {
            winner = (winner + k) % size;
        }
        return winner + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of players.

---

## Common Pitfalls

### Off-by-One Errors in Step Count and 1-Based Modulo

Because the starting player counts as $1$, moving to the $k$-th player during array simulation requires advancing by `k - 1`, not `k`. Conversely, in the Josephus recurrence, you must work with 0-based indices so `(winner + k) % size` wraps cleanly, and only add `1` once at the very end—applying modulo directly to 1-based player numbers fails whenever the remainder is `0`.

### Shifting the Index Twice After Removing an Element

When you delete the element at `idx` from a list, all subsequent elements shift left by one position, meaning `idx` already points to the next clockwise player. Incrementing `idx` after deletion skips a player and yields the wrong elimination order.

### Swift Closed Range Crash When $n = 1$

In Swift, writing `for size in 2...n` crashes at runtime with a range error when `n = 1` because the lower bound exceeds the upper bound. Guard the loop with `if n >= 2` (or iterate over `1...n` starting from `winner = 0`).
