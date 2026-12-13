## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Depth-First Search (DFS)** - Traversing tree structures in preorder to visit prefixes before moving to sibling branches
- **Lexicographical Ordering** - Comparing decimal representations character by character from most significant digit to least significant digit
- **Base-10 Arithmetic** - Appending and removing digits using multiplication by $10$, integer division by $10$, and modulo $10$

---

## 1. Depth-First Search

### Intuition

Every positive integer from $1$ to $n$ can be viewed as a node in a 10-ary prefix tree (trie). The top level contains the digits $1$ through $9$ (since positive integers have no leading zeros), and each node `cur` has up to $10$ children: `cur * 10 + 0` through `cur * 10 + 9`, keeping only those that do not exceed $n$.

A preorder depth-first traversal of this tree visits every prefix before its extensions and explores digits $0$ through $9$ in ascending order, which produces the exact lexicographical ordering of $1$ through $n$ without ever converting numbers to strings.

### Algorithm

1. Initialize the result container `res` of size $n$.
2. Define a recursive helper `dfs(cur)`:
    - If `cur > n`, return immediately.
    - Append `cur` to `res`.
    - For `digit` from `0` to `9`:
        - Compute `next = cur * 10 + digit`.
        - If `next > n`, break out of the loop (all larger digits will also exceed $n$).
        - Recursively call `dfs(next)`.
3. Loop `i` from `1` to `9` and call `dfs(i)` to traverse each top-level subtree.
4. Return `res`.

::tabs-start

```python
class Solution:
    def lexicalOrder(self, n: int) -> List[int]:
        res = []

        def dfs(cur: int) -> None:
            if cur > n:
                return
            res.append(cur)
            for digit in range(10):
                nxt = cur * 10 + digit
                if nxt > n:
                    break
                dfs(nxt)

        for i in range(1, 10):
            dfs(i)
        return res
```

```java
public class Solution {
    public int[] lexicalOrder(int n) {
        int[] res = new int[n];
        int[] idx = new int[1];
        for (int i = 1; i <= 9; i++) {
            dfs(i, n, res, idx);
        }
        return res;
    }

    private void dfs(int cur, int n, int[] res, int[] idx) {
        if (cur > n) {
            return;
        }
        res[idx[0]++] = cur;
        for (int digit = 0; digit <= 9; digit++) {
            int next = cur * 10 + digit;
            if (next > n) {
                break;
            }
            dfs(next, n, res, idx);
        }
    }
}
```

```cpp
class Solution {
public:
    vector<int> lexicalOrder(int n) {
        vector<int> res;
        res.reserve(n);
        for (int i = 1; i <= 9; i++) {
            dfs(i, n, res);
        }
        return res;
    }

private:
    void dfs(int cur, int n, vector<int>& res) {
        if (cur > n) {
            return;
        }
        res.push_back(cur);
        for (int digit = 0; digit <= 9; digit++) {
            int next = cur * 10 + digit;
            if (next > n) {
                break;
            }
            dfs(next, n, res);
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    lexicalOrder(n) {
        const res = [];

        const dfs = (cur) => {
            if (cur > n) {
                return;
            }
            res.push(cur);
            for (let digit = 0; digit <= 9; digit++) {
                const next = cur * 10 + digit;
                if (next > n) {
                    break;
                }
                dfs(next);
            }
        };

        for (let i = 1; i <= 9; i++) {
            dfs(i);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LexicalOrder(int n) {
        int[] res = new int[n];
        int idx = 0;
        for (int i = 1; i <= 9; i++) {
            Dfs(i, n, res, ref idx);
        }
        return res;
    }

    private void Dfs(int cur, int n, int[] res, ref int idx) {
        if (cur > n) {
            return;
        }
        res[idx++] = cur;
        for (int digit = 0; digit <= 9; digit++) {
            int next = cur * 10 + digit;
            if (next > n) {
                break;
            }
            Dfs(next, n, res, ref idx);
        }
    }
}
```

```go
func lexicalOrder(n int) []int {
    res := make([]int, 0, n)

    var dfs func(cur int)
    dfs = func(cur int) {
        if cur > n {
            return
        }
        res = append(res, cur)
        for digit := 0; digit <= 9; digit++ {
            next := cur*10 + digit
            if next > n {
                break
            }
            dfs(next)
        }
    }

    for i := 1; i <= 9; i++ {
        dfs(i)
    }
    return res
}
```

```kotlin
class Solution {
    fun lexicalOrder(n: Int): IntArray {
        val res = IntArray(n)
        var idx = 0

        fun dfs(cur: Int) {
            if (cur > n) return
            res[idx++] = cur
            for (digit in 0..9) {
                val next = cur * 10 + digit
                if (next > n) break
                dfs(next)
            }
        }

        for (i in 1..9) {
            dfs(i)
        }
        return res
    }
}
```

```swift
class Solution {
    func lexicalOrder(_ n: Int) -> [Int] {
        var res = [Int]()
        res.reserveCapacity(n)

        func dfs(_ cur: Int) {
            if cur > n {
                return
            }
            res.append(cur)
            for digit in 0...9 {
                let next = cur * 10 + digit
                if next > n {
                    break
                }
                dfs(next)
            }
        }

        for i in 1...9 {
            dfs(i)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn lexical_order(n: i32) -> Vec<i32> {
        fn dfs(cur: i32, n: i32, res: &mut Vec<i32>) {
            if cur > n {
                return;
            }
            res.push(cur);
            for digit in 0..=9 {
                let next = cur * 10 + digit;
                if next > n {
                    break;
                }
                dfs(next, n, res);
            }
        }

        let mut res = Vec::with_capacity(n as usize);
        for i in 1..=9 {
            dfs(i, n, &mut res);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    lexicalOrder(n: number): number[] {
        const res: number[] = [];

        const dfs = (cur: number): void => {
            if (cur > n) {
                return;
            }
            res.push(cur);
            for (let digit = 0; digit <= 9; digit++) {
                const next = cur * 10 + digit;
                if (next > n) {
                    break;
                }
                dfs(next);
            }
        };

        for (let i = 1; i <= 9; i++) {
            dfs(i);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(\log_{10} n)$ extra space for the recursion stack, and $O(n)$ space for the output array.

> Where $n$ is the given integer. Each number from $1$ to $n$ is visited once, and the recursion depth equals the number of digits in $n$.

---

## 2. Iterative Traversal

### Intuition

To eliminate the $O(\log_{10} n)$ recursion stack and achieve $O(1)$ extra space, we can simulate the exact same preorder walk over the 10-ary tree using a single integer `cur`.

From the current number `cur`, the next lexicographical number always follows one of two transitions:
- **Go deeper:** If `cur * 10 <= n`, append a `0` digit (`cur *= 10`) to move to its smallest child.
- **Move to the next sibling (backtracking if needed):** Otherwise, we cannot go deeper. While `cur` ends in `9` (no larger sibling at this level) or `cur + 1 > n` (the next sibling exceeds $n$), climb up to the parent by dividing by `10`. Once we find an ancestor with a valid next sibling, increment `cur` by `1`.

Because each multiplication by `10` is matched by at most one division by `10` over the entire traversal, the total work across all $n$ numbers remains $O(n)$.

### Algorithm

1. Initialize the result container `res` and set `cur = 1`.
2. Repeat $n$ times:
    - Record `cur` in `res`.
    - If `cur * 10 <= n`, set `cur *= 10`.
    - Otherwise:
        - While `cur % 10 == 9` or `cur + 1 > n`, set `cur //= 10`.
        - Increment `cur` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def lexicalOrder(self, n: int) -> List[int]:
        res = []
        cur = 1
        for _ in range(n):
            res.append(cur)
            if cur * 10 <= n:
                cur *= 10
            else:
                while cur % 10 == 9 or cur + 1 > n:
                    cur //= 10
                cur += 1
        return res
```

```java
public class Solution {
    public int[] lexicalOrder(int n) {
        int[] res = new int[n];
        int cur = 1;
        for (int i = 0; i < n; i++) {
            res[i] = cur;
            if (cur * 10 <= n) {
                cur *= 10;
            } else {
                while (cur % 10 == 9 || cur + 1 > n) {
                    cur /= 10;
                }
                cur++;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> lexicalOrder(int n) {
        vector<int> res;
        res.reserve(n);
        int cur = 1;
        for (int i = 0; i < n; i++) {
            res.push_back(cur);
            if (cur * 10 <= n) {
                cur *= 10;
            } else {
                while (cur % 10 == 9 || cur + 1 > n) {
                    cur /= 10;
                }
                cur++;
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
     * @return {number[]}
     */
    lexicalOrder(n) {
        const res = [];
        let cur = 1;
        for (let i = 0; i < n; i++) {
            res.push(cur);
            if (cur * 10 <= n) {
                cur *= 10;
            } else {
                while (cur % 10 === 9 || cur + 1 > n) {
                    cur = Math.floor(cur / 10);
                }
                cur++;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LexicalOrder(int n) {
        int[] res = new int[n];
        int cur = 1;
        for (int i = 0; i < n; i++) {
            res[i] = cur;
            if (cur * 10 <= n) {
                cur *= 10;
            } else {
                while (cur % 10 == 9 || cur + 1 > n) {
                    cur /= 10;
                }
                cur++;
            }
        }
        return res;
    }
}
```

```go
func lexicalOrder(n int) []int {
    res := make([]int, 0, n)
    cur := 1
    for i := 0; i < n; i++ {
        res = append(res, cur)
        if cur*10 <= n {
            cur *= 10
        } else {
            for cur%10 == 9 || cur+1 > n {
                cur /= 10
            }
            cur++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun lexicalOrder(n: Int): IntArray {
        val res = IntArray(n)
        var cur = 1
        for (i in 0 until n) {
            res[i] = cur
            if (cur * 10 <= n) {
                cur *= 10
            } else {
                while (cur % 10 == 9 || cur + 1 > n) {
                    cur /= 10
                }
                cur++
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func lexicalOrder(_ n: Int) -> [Int] {
        var res = [Int]()
        res.reserveCapacity(n)
        var cur = 1
        for _ in 0..<n {
            res.append(cur)
            if cur * 10 <= n {
                cur *= 10
            } else {
                while cur % 10 == 9 || cur + 1 > n {
                    cur /= 10
                }
                cur += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn lexical_order(n: i32) -> Vec<i32> {
        let mut res = Vec::with_capacity(n as usize);
        let mut cur = 1;
        for _ in 0..n {
            res.push(cur);
            if cur * 10 <= n {
                cur *= 10;
            } else {
                while cur % 10 == 9 || cur + 1 > n {
                    cur /= 10;
                }
                cur += 1;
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
     * @return {number[]}
     */
    lexicalOrder(n: number): number[] {
        const res: number[] = [];
        let cur = 1;
        for (let i = 0; i < n; i++) {
            res.push(cur);
            if (cur * 10 <= n) {
                cur *= 10;
            } else {
                while (cur % 10 === 9 || cur + 1 > n) {
                    cur = Math.floor(cur / 10);
                }
                cur++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space, and $O(n)$ space for the output array.

> Where $n$ is the given integer. Each node in the 10-ary tree is entered and exited at most once, so the `while` loop executes $O(n)$ times in total across the entire run.

---

## Common Pitfalls

### Using `if` Instead of `while` When Climbing Up

After visiting a number ending in multiple `9`s (such as `199` when `n = 200`), you must strip all trailing `9`s before incrementing: `199 -> 19 -> 1 -> 2`. Using a single `if` division instead of a `while` loop only climbs one level and produces an out-of-order value like `20`.

### Checking Only `cur % 10 == 9` Without `cur + 1 > n`

When `cur == n` (for example, `cur = 13` with `n = 13`), `cur` does not end in `9`, yet `cur + 1 = 14` exceeds `n`. You must also climb up when `cur + 1 > n` (and continue climbing if the parent ends in `9`, such as `n = 199` at `cur = 199` or `n = 19` at `cur = 19`).

### Starting DFS at `0` Instead of `1`

The root of the prefix tree only branches to digits `1` through `9` because positive integers never start with `0`. Calling `dfs(0)` causes infinite recursion since `0 * 10 + 0` stays `0`, whereas digits `0` through `9` are only valid for deeper levels.
