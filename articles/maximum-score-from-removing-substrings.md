## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making locally optimal choices (prioritizing the higher-value substring) to achieve a globally optimal score
- **Stacks** - Simulating adjacent character removals where previously separated characters become neighbors
- **Two Pointers** - Reusing a character buffer in place to avoid allocating separate stack structures

---

## 1. Greedy (Two-Pass Stack)

### Intuition

Any character other than `'a'` or `'b'` acts as a barrier that splits `s` into independent segments containing only `'a'` and `'b'`. Within each such segment, every valid removal consumes one `'a'` and one `'b'`, so the total number of pairs we can ever remove is fixed at $\min(\text{count}(a), \text{count}(b))$. Since every removal reduces both counts by `1`, we maximize the total score by greedily removing as many copies of the higher-scoring pair (`"ab"` if `x >= y`, otherwise `"ba"`) as possible first, and then removing all remaining copies of the lower-scoring pair in a second pass.

A stack naturally models adjacent removals: whenever the top of the stack and the current character form the target pair, we pop the stack and add the pair's score; otherwise, we push the current character.

### Algorithm

1. Determine the higher-scoring pair `(first, second)` with `high = max(x, y)` and the lower-scoring pair `(second, first)` with `low = min(x, y)`.
2. Define a helper that scans the current string using a stack:
    - If the stack is non-empty, its top equals the target's first character, and the current character equals the target's second character, pop the stack and add the pair's points to the score.
    - Otherwise, push the current character onto the stack.
3. Run the first pass to remove all occurrences of `(first, second)` for `high` points, collecting the remaining characters.
4. Run the second pass on the remaining characters to remove all occurrences of `(second, first)` for `low` points.
5. Return the accumulated score.

::tabs-start

```python
class Solution:
    def maximumGain(self, s: str, x: int, y: int) -> int:
        def remove_pair(text: str, a: str, b: str, points: int) -> tuple[str, int]:
            stack = []
            gain = 0
            for ch in text:
                if stack and stack[-1] == a and ch == b:
                    stack.pop()
                    gain += points
                else:
                    stack.append(ch)
            return "".join(stack), gain

        first, second = ("a", "b") if x >= y else ("b", "a")
        high, low = max(x, y), min(x, y)

        rem, gain1 = remove_pair(s, first, second, high)
        _, gain2 = remove_pair(rem, second, first, low)
        return gain1 + gain2
```

```java
public class Solution {
    public int maximumGain(String s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.max(x, y);
        int low = Math.min(x, y);

        int res = 0;
        String current = s;
        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            StringBuilder stack = new StringBuilder();
            for (int i = 0; i < current.length(); i++) {
                char ch = current.charAt(i);
                int len = stack.length();
                if (len > 0 && stack.charAt(len - 1) == a && ch == b) {
                    stack.setLength(len - 1);
                    res += points;
                } else {
                    stack.append(ch);
                }
            }
            current = stack.toString();
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = max(x, y);
        int low = min(x, y);

        int res = 0;
        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            string stack;
            for (char ch : s) {
                if (!stack.empty() && stack.back() == a && ch == b) {
                    stack.pop_back();
                    res += points;
                } else {
                    stack.push_back(ch);
                }
            }
            s = move(stack);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s, x, y) {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        let res = 0;
        let current = s;
        for (let pass = 0; pass < 2; pass++) {
            const a = pass === 0 ? first : second;
            const b = pass === 0 ? second : first;
            const points = pass === 0 ? high : low;

            const stack = [];
            for (const ch of current) {
                if (stack.length > 0 && stack[stack.length - 1] === a && ch === b) {
                    stack.pop();
                    res += points;
                } else {
                    stack.push(ch);
                }
            }
            current = stack.join('');
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.Max(x, y);
        int low = Math.Min(x, y);

        int res = 0;
        string current = s;
        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            var stack = new StringBuilder();
            foreach (char ch in current) {
                if (stack.Length > 0 && stack[stack.Length - 1] == a && ch == b) {
                    stack.Length--;
                    res += points;
                } else {
                    stack.Append(ch);
                }
            }
            current = stack.ToString();
        }
        return res;
    }
}
```

```go
func maximumGain(s string, x int, y int) int {
    first, second := byte('a'), byte('b')
    high, low := x, y
    if x < y {
        first, second = second, first
        high, low = y, x
    }

    res := 0
    current := []byte(s)
    for pass := 0; pass < 2; pass++ {
        a, b, points := first, second, high
        if pass == 1 {
            a, b, points = second, first, low
        }

        stack := make([]byte, 0, len(current))
        for _, ch := range current {
            if len(stack) > 0 && stack[len(stack)-1] == a && ch == b {
                stack = stack[:len(stack)-1]
                res += points
            } else {
                stack = append(stack, ch)
            }
        }
        current = stack
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumGain(s: String, x: Int, y: Int): Int {
        val first = if (x >= y) 'a' else 'b'
        val second = if (x >= y) 'b' else 'a'
        val high = maxOf(x, y)
        val low = minOf(x, y)

        var res = 0
        var current = s
        for (pass in 0..1) {
            val a = if (pass == 0) first else second
            val b = if (pass == 0) second else first
            val points = if (pass == 0) high else low

            val stack = StringBuilder()
            for (ch in current) {
                if (stack.isNotEmpty() && stack[stack.length - 1] == a && ch == b) {
                    stack.setLength(stack.length - 1)
                    res += points
                } else {
                    stack.append(ch)
                }
            }
            current = stack.toString()
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumGain(_ s: String, _ x: Int, _ y: Int) -> Int {
        let first: UInt8 = x >= y ? 97 : 98
        let second: UInt8 = x >= y ? 98 : 97
        let high = max(x, y)
        let low = min(x, y)

        var res = 0
        var current = Array(s.utf8)
        for pass in 0..<2 {
            let a = pass == 0 ? first : second
            let b = pass == 0 ? second : first
            let points = pass == 0 ? high : low

            var stack = [UInt8]()
            stack.reserveCapacity(current.count)
            for ch in current {
                if let last = stack.last, last == a && ch == b {
                    stack.removeLast()
                    res += points
                } else {
                    stack.append(ch)
                }
            }
            current = stack
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gain(s: String, x: i32, y: i32) -> i32 {
        let (first, second, high, low) = if x >= y {
            (b'a', b'b', x, y)
        } else {
            (b'b', b'a', y, x)
        };

        let mut res = 0;
        let mut current = s.into_bytes();
        for pass in 0..2 {
            let (a, b, points) = if pass == 0 {
                (first, second, high)
            } else {
                (second, first, low)
            };

            let mut stack = Vec::with_capacity(current.len());
            for ch in current {
                if stack.last() == Some(&a) && ch == b {
                    stack.pop();
                    res += points;
                } else {
                    stack.push(ch);
                }
            }
            current = stack;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s: string, x: number, y: number): number {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        let res = 0;
        let current = s;
        for (let pass = 0; pass < 2; pass++) {
            const a = pass === 0 ? first : second;
            const b = pass === 0 ? second : first;
            const points = pass === 0 ? high : low;

            const stack: string[] = [];
            for (const ch of current) {
                if (stack.length > 0 && stack[stack.length - 1] === a && ch === b) {
                    stack.pop();
                    res += points;
                } else {
                    stack.push(ch);
                }
            }
            current = stack.join('');
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Greedy (Two Pointers)

### Intuition

We can eliminate the separate stack allocations by simulating the stack directly inside a single character buffer using two pointers: a `read` pointer that scans the active prefix and a `write` pointer that marks the top of the stack. Whenever the character at `write - 1` and the character at `read` form the target pair, we decrement `write` instead of popping a separate container. After the first pass finishes, the surviving characters sit in `[0, write)`, so the second pass simply scans that reduced prefix in place.

### Algorithm

1. Determine the higher-value pair `(first, second)` with `high = max(x, y)` and the lower-value pair `(second, first)` with `low = min(x, y)`.
2. Store the characters of `s` in a mutable buffer (or reuse `s` directly when strings are mutable) with initial active length `n = s.length`.
3. For each of the two passes:
    - Initialize `write = 0`.
    - For `read` from `0` to `n - 1`:
        - If `write > 0`, `buf[write - 1] == a`, and `buf[read] == b`, decrement `write` and add `points` to `res`.
        - Otherwise, copy `buf[read]` to `buf[write]` and increment `write`.
    - Update `n = write` for the next pass.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumGain(self, s: str, x: int, y: int) -> int:
        first, second = ("a", "b") if x >= y else ("b", "a")
        high, low = max(x, y), min(x, y)

        buf = list(s)
        n = len(buf)
        res = 0

        for a, b, points in ((first, second, high), (second, first, low)):
            write = 0
            for read in range(n):
                if write > 0 and buf[write - 1] == a and buf[read] == b:
                    write -= 1
                    res += points
                else:
                    buf[write] = buf[read]
                    write += 1
            n = write

        return res
```

```java
public class Solution {
    public int maximumGain(String s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.max(x, y);
        int low = Math.min(x, y);

        char[] buf = s.toCharArray();
        int n = buf.length;
        int res = 0;

        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            int write = 0;
            for (int read = 0; read < n; read++) {
                if (write > 0 && buf[write - 1] == a && buf[read] == b) {
                    write--;
                    res += points;
                } else {
                    buf[write++] = buf[read];
                }
            }
            n = write;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = max(x, y);
        int low = min(x, y);

        int n = s.size();
        int res = 0;

        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            int write = 0;
            for (int read = 0; read < n; read++) {
                if (write > 0 && s[write - 1] == a && s[read] == b) {
                    write--;
                    res += points;
                } else {
                    s[write++] = s[read];
                }
            }
            n = write;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s, x, y) {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        const buf = s.split('');
        let n = buf.length;
        let res = 0;

        for (let pass = 0; pass < 2; pass++) {
            const a = pass === 0 ? first : second;
            const b = pass === 0 ? second : first;
            const points = pass === 0 ? high : low;

            let write = 0;
            for (let read = 0; read < n; read++) {
                if (write > 0 && buf[write - 1] === a && buf[read] === b) {
                    write--;
                    res += points;
                } else {
                    buf[write++] = buf[read];
                }
            }
            n = write;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.Max(x, y);
        int low = Math.Min(x, y);

        char[] buf = s.ToCharArray();
        int n = buf.Length;
        int res = 0;

        for (int pass = 0; pass < 2; pass++) {
            char a = pass == 0 ? first : second;
            char b = pass == 0 ? second : first;
            int points = pass == 0 ? high : low;

            int write = 0;
            for (int read = 0; read < n; read++) {
                if (write > 0 && buf[write - 1] == a && buf[read] == b) {
                    write--;
                    res += points;
                } else {
                    buf[write++] = buf[read];
                }
            }
            n = write;
        }
        return res;
    }
}
```

```go
func maximumGain(s string, x int, y int) int {
    first, second := byte('a'), byte('b')
    high, low := x, y
    if x < y {
        first, second = second, first
        high, low = y, x
    }

    buf := []byte(s)
    n := len(buf)
    res := 0

    for pass := 0; pass < 2; pass++ {
        a, b, points := first, second, high
        if pass == 1 {
            a, b, points = second, first, low
        }

        write := 0
        for read := 0; read < n; read++ {
            if write > 0 && buf[write-1] == a && buf[read] == b {
                write--
                res += points
            } else {
                buf[write] = buf[read]
                write++
            }
        }
        n = write
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumGain(s: String, x: Int, y: Int): Int {
        val first = if (x >= y) 'a' else 'b'
        val second = if (x >= y) 'b' else 'a'
        val high = maxOf(x, y)
        val low = minOf(x, y)

        val buf = s.toCharArray()
        var n = buf.size
        var res = 0

        for (pass in 0..1) {
            val a = if (pass == 0) first else second
            val b = if (pass == 0) second else first
            val points = if (pass == 0) high else low

            var write = 0
            for (read in 0 until n) {
                if (write > 0 && buf[write - 1] == a && buf[read] == b) {
                    write--
                    res += points
                } else {
                    buf[write++] = buf[read]
                }
            }
            n = write
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumGain(_ s: String, _ x: Int, _ y: Int) -> Int {
        let first: UInt8 = x >= y ? 97 : 98
        let second: UInt8 = x >= y ? 98 : 97
        let high = max(x, y)
        let low = min(x, y)

        var buf = Array(s.utf8)
        var n = buf.count
        var res = 0

        for pass in 0..<2 {
            let a = pass == 0 ? first : second
            let b = pass == 0 ? second : first
            let points = pass == 0 ? high : low

            var write = 0
            for read in 0..<n {
                if write > 0 && buf[write - 1] == a && buf[read] == b {
                    write -= 1
                    res += points
                } else {
                    buf[write] = buf[read]
                    write += 1
                }
            }
            n = write
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gain(s: String, x: i32, y: i32) -> i32 {
        let (first, second, high, low) = if x >= y {
            (b'a', b'b', x, y)
        } else {
            (b'b', b'a', y, x)
        };

        let mut buf = s.into_bytes();
        let mut n = buf.len();
        let mut res = 0;

        for pass in 0..2 {
            let (a, b, points) = if pass == 0 {
                (first, second, high)
            } else {
                (second, first, low)
            };

            let mut write = 0;
            for read in 0..n {
                if write > 0 && buf[write - 1] == a && buf[read] == b {
                    write -= 1;
                    res += points;
                } else {
                    buf[write] = buf[read];
                    write += 1;
                }
            }
            n = write;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s: string, x: number, y: number): number {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        const buf: string[] = s.split('');
        let n = buf.length;
        let res = 0;

        for (let pass = 0; pass < 2; pass++) {
            const a = pass === 0 ? first : second;
            const b = pass === 0 ? second : first;
            const points = pass === 0 ? high : low;

            let write = 0;
            for (let read = 0; read < n; read++) {
                if (write > 0 && buf[write - 1] === a && buf[read] === b) {
                    write--;
                    res += points;
                } else {
                    buf[write++] = buf[read];
                }
            }
            n = write;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ (or $O(1)$ extra space in languages with mutable strings such as C++ and Rust when reusing the input buffer)

> Where $n$ is the length of the string `s`.

---

## 3. Greedy (Counting)

### Intuition

Inside any contiguous segment of `'a'` and `'b'` characters, suppose `(first, second)` is the higher-scoring pair. Whenever we scan from left to right and immediately match every `second` with an earlier unmatched `first`, the surviving characters in that segment can only be some number of `second` characters followed by some number of `first` characters—if any `first` appeared before a `second`, they would have already been matched.

This means we do not need a stack or a second pass at all. We simply count unmatched `first` and `second` characters in the current segment: each time `second` meets an available `first`, we immediately earn `high` points, and when a barrier character (or the end of the string) closes the segment, the leftover characters pair up to form $\min(\text{firstCount}, \text{secondCount})$ lower-scoring `(second, first)` pairs.

### Algorithm

1. Set `(first, second)` to `('a', 'b')` with `high = x`, `low = y` if `x >= y`; otherwise set `(first, second)` to `('b', 'a')` with `high = y`, `low = x`.
2. Initialize `res = 0`, `firstCount = 0`, and `secondCount = 0`.
3. For each character `ch` in `s`:
    - If `ch == first`, increment `firstCount`.
    - Else if `ch == second`:
        - If `firstCount > 0`, decrement `firstCount` and add `high` to `res`.
        - Otherwise, increment `secondCount`.
    - Else (barrier character):
        - Add `min(firstCount, secondCount) * low` to `res`.
        - Reset `firstCount = 0` and `secondCount = 0`.
4. After the loop, flush the final segment by adding `min(firstCount, secondCount) * low` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumGain(self, s: str, x: int, y: int) -> int:
        if x >= y:
            first, second, high, low = "a", "b", x, y
        else:
            first, second, high, low = "b", "a", y, x

        res = 0
        first_count = 0
        second_count = 0

        for ch in s:
            if ch == first:
                first_count += 1
            elif ch == second:
                if first_count > 0:
                    first_count -= 1
                    res += high
                else:
                    second_count += 1
            else:
                res += min(first_count, second_count) * low
                first_count = 0
                second_count = 0

        res += min(first_count, second_count) * low
        return res
```

```java
public class Solution {
    public int maximumGain(String s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.max(x, y);
        int low = Math.min(x, y);

        int res = 0;
        int firstCount = 0;
        int secondCount = 0;

        for (int i = 0; i < s.length(); i++) {
            char ch = s.charAt(i);
            if (ch == first) {
                firstCount++;
            } else if (ch == second) {
                if (firstCount > 0) {
                    firstCount--;
                    res += high;
                } else {
                    secondCount++;
                }
            } else {
                res += Math.min(firstCount, secondCount) * low;
                firstCount = 0;
                secondCount = 0;
            }
        }

        res += Math.min(firstCount, secondCount) * low;
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = max(x, y);
        int low = min(x, y);

        int res = 0;
        int firstCount = 0;
        int secondCount = 0;

        for (char ch : s) {
            if (ch == first) {
                firstCount++;
            } else if (ch == second) {
                if (firstCount > 0) {
                    firstCount--;
                    res += high;
                } else {
                    secondCount++;
                }
            } else {
                res += min(firstCount, secondCount) * low;
                firstCount = 0;
                secondCount = 0;
            }
        }

        res += min(firstCount, secondCount) * low;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s, x, y) {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        let res = 0;
        let firstCount = 0;
        let secondCount = 0;

        for (const ch of s) {
            if (ch === first) {
                firstCount++;
            } else if (ch === second) {
                if (firstCount > 0) {
                    firstCount--;
                    res += high;
                } else {
                    secondCount++;
                }
            } else {
                res += Math.min(firstCount, secondCount) * low;
                firstCount = 0;
                secondCount = 0;
            }
        }

        res += Math.min(firstCount, secondCount) * low;
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGain(string s, int x, int y) {
        char first = x >= y ? 'a' : 'b';
        char second = x >= y ? 'b' : 'a';
        int high = Math.Max(x, y);
        int low = Math.Min(x, y);

        int res = 0;
        int firstCount = 0;
        int secondCount = 0;

        foreach (char ch in s) {
            if (ch == first) {
                firstCount++;
            } else if (ch == second) {
                if (firstCount > 0) {
                    firstCount--;
                    res += high;
                } else {
                    secondCount++;
                }
            } else {
                res += Math.Min(firstCount, secondCount) * low;
                firstCount = 0;
                secondCount = 0;
            }
        }

        res += Math.Min(firstCount, secondCount) * low;
        return res;
    }
}
```

```go
func maximumGain(s string, x int, y int) int {
    first, second := byte('a'), byte('b')
    high, low := x, y
    if x < y {
        first, second = second, first
        high, low = y, x
    }

    res := 0
    firstCount, secondCount := 0, 0

    for i := 0; i < len(s); i++ {
        ch := s[i]
        if ch == first {
            firstCount++
        } else if ch == second {
            if firstCount > 0 {
                firstCount--
                res += high
            } else {
                secondCount++
            }
        } else {
            pairs := firstCount
            if secondCount < pairs {
                pairs = secondCount
            }
            res += pairs * low
            firstCount = 0
            secondCount = 0
        }
    }

    pairs := firstCount
    if secondCount < pairs {
        pairs = secondCount
    }
    res += pairs * low
    return res
}
```

```kotlin
class Solution {
    fun maximumGain(s: String, x: Int, y: Int): Int {
        val first = if (x >= y) 'a' else 'b'
        val second = if (x >= y) 'b' else 'a'
        val high = maxOf(x, y)
        val low = minOf(x, y)

        var res = 0
        var firstCount = 0
        var secondCount = 0

        for (ch in s) {
            if (ch == first) {
                firstCount++
            } else if (ch == second) {
                if (firstCount > 0) {
                    firstCount--
                    res += high
                } else {
                    secondCount++
                }
            } else {
                res += minOf(firstCount, secondCount) * low
                firstCount = 0
                secondCount = 0
            }
        }

        res += minOf(firstCount, secondCount) * low
        return res
    }
}
```

```swift
class Solution {
    func maximumGain(_ s: String, _ x: Int, _ y: Int) -> Int {
        let first: UInt8 = x >= y ? 97 : 98
        let second: UInt8 = x >= y ? 98 : 97
        let high = max(x, y)
        let low = min(x, y)

        var res = 0
        var firstCount = 0
        var secondCount = 0

        for ch in s.utf8 {
            if ch == first {
                firstCount += 1
            } else if ch == second {
                if firstCount > 0 {
                    firstCount -= 1
                    res += high
                } else {
                    secondCount += 1
                }
            } else {
                res += min(firstCount, secondCount) * low
                firstCount = 0
                secondCount = 0
            }
        }

        res += min(firstCount, secondCount) * low
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gain(s: String, x: i32, y: i32) -> i32 {
        let (first, second, high, low) = if x >= y {
            (b'a', b'b', x, y)
        } else {
            (b'b', b'a', y, x)
        };

        let mut res = 0;
        let mut first_count = 0;
        let mut second_count = 0;

        for ch in s.bytes() {
            if ch == first {
                first_count += 1;
            } else if ch == second {
                if first_count > 0 {
                    first_count -= 1;
                    res += high;
                } else {
                    second_count += 1;
                }
            } else {
                res += first_count.min(second_count) * low;
                first_count = 0;
                second_count = 0;
            }
        }

        res += first_count.min(second_count) * low;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} x
     * @param {number} y
     * @return {number}
     */
    maximumGain(s: string, x: number, y: number): number {
        const first = x >= y ? 'a' : 'b';
        const second = x >= y ? 'b' : 'a';
        const high = Math.max(x, y);
        const low = Math.min(x, y);

        let res = 0;
        let firstCount = 0;
        let secondCount = 0;

        for (const ch of s) {
            if (ch === first) {
                firstCount++;
            } else if (ch === second) {
                if (firstCount > 0) {
                    firstCount--;
                    res += high;
                } else {
                    secondCount++;
                }
            } else {
                res += Math.min(firstCount, secondCount) * low;
                firstCount = 0;
                secondCount = 0;
            }
        }

        res += Math.min(firstCount, secondCount) * low;
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Removing Both Pairs in a Single Left-to-Right Pass

Greedily removing whichever of `"ab"` or `"ba"` appears first during one pass can lose points. For example, in `"baba"` with `x = 2` and `y = 6`, immediately removing the middle `"ab"` yields `2 + 6 = 8`, whereas prioritizing `"ba"` first yields `6 + 6 = 12`. Always exhaust the higher-scoring pair before taking any lower-scoring pair.

### Forgetting to Flush the Final Segment in the Counting Approach

In the single-pass counting solution, leftover `(second, first)` pairs are tallied whenever a non-`'a'`/non-`'b'` barrier character is encountered. If the string ends with `'a'` or `'b'`, there is no trailing barrier character, so omitting the final `min(firstCount, secondCount) * low` addition after the loop will undercount the answer.

### Repeated String Slicing or In-Place Deletion

Using string replacement or removing substrings via slicing inside a loop leads to $O(n^2)$ time complexity and exceeds the time limit for $n = 10^5$. Use a stack, a write pointer, or simple counters to keep the runtime linear.
