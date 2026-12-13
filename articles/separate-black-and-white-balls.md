## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Two Pointers** - Tracking the next target position while scanning an array or string
- **Greedy Algorithms** - Minimizing adjacent swaps by moving elements directly to their final positions
- **64-bit Integers** - Preventing signed 32-bit integer overflow when accumulating quadratic counts

---

## 1. Two Pointers

### Intuition

In the final arrangement, all white balls (`'0'`) must sit at the front of the row in indices `0, 1, ..., whiteCount - 1`, and all black balls (`'1'`) must sit at the back. To avoid wasted moves, we never swap two balls of the same color, which means white balls preserve their relative order from left to right.

Therefore, the `k`-th white ball we encounter while scanning `s` from left to right must end up at index `left = k`. Moving it from its current index `right` to its destination `left` via adjacent swaps takes exactly `right - left` moves. Summing this distance over every `'0'` yields the minimum total swaps.

### Algorithm

1. Initialize `left = 0` (the next destination index for a `'0'`) and a 64-bit accumulator `res = 0`.
2. Iterate `right` from `0` to `n - 1`:
    - If `s[right] == '0'`:
        - Add `right - left` to `res`.
        - Increment `left`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minimumSteps(self, s: str) -> int:
        left = 0
        res = 0

        for right in range(len(s)):
            if s[right] == '0':
                res += right - left
                left += 1

        return res
```

```java
public class Solution {
    public long minimumSteps(String s) {
        int left = 0;
        long res = 0;

        for (int right = 0; right < s.length(); right++) {
            if (s.charAt(right) == '0') {
                res += right - left;
                left++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long minimumSteps(string s) {
        int left = 0;
        long long res = 0;

        for (int right = 0; right < (int)s.size(); right++) {
            if (s[right] == '0') {
                res += right - left;
                left++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumSteps(s) {
        let left = 0;
        let res = 0;

        for (let right = 0; right < s.length; right++) {
            if (s[right] === '0') {
                res += right - left;
                left++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MinimumSteps(string s) {
        int left = 0;
        long res = 0;

        for (int right = 0; right < s.Length; right++) {
            if (s[right] == '0') {
                res += right - left;
                left++;
            }
        }

        return res;
    }
}
```

```go
func minimumSteps(s string) int64 {
    left := 0
    var res int64

    for right := 0; right < len(s); right++ {
        if s[right] == '0' {
            res += int64(right - left)
            left++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumSteps(s: String): Long {
        var left = 0
        var res = 0L

        for (right in s.indices) {
            if (s[right] == '0') {
                res += (right - left).toLong()
                left++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumSteps(_ s: String) -> Int {
        var left = 0
        var res = 0
        var right = 0

        for b in s.utf8 {
            if b == 48 {
                res += right - left
                left += 1
            }
            right += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_steps(s: String) -> i64 {
        let mut left: i64 = 0;
        let mut res: i64 = 0;

        for (right, b) in s.bytes().enumerate() {
            if b == b'0' {
                res += right as i64 - left;
                left += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumSteps(s: string): number {
        let left = 0;
        let res = 0;

        for (let right = 0; right < s.length; right++) {
            if (s[right] === '0') {
                res += right - left;
                left++;
            }
        }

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

## 2. Greedy (Counting Black Balls)

### Intuition

Notice that at any index `right` in Approach 1, `left` equals the number of `'0'`s seen before `right`, so `right - left` is simply the number of `'1'`s that appear to the left of index `right`. Equivalently, every white ball (`'0'`) must swap past every black ball (`'1'`) currently standing to its left, and each adjacent swap removes at most one `('1', '0')` inversion.

We can therefore count inversions directly in a single pass without index arithmetic: maintain `blackCount`, the number of `'1'`s seen so far, and whenever we encounter a `'0'`, add `blackCount` to our total.

### Algorithm

1. Initialize 64-bit counters `blackCount = 0` and `res = 0`.
2. Iterate through each character `c` in `s`:
    - If `c == '1'`, increment `blackCount`.
    - Otherwise (`c == '0'`), add `blackCount` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minimumSteps(self, s: str) -> int:
        black_count = 0
        res = 0

        for c in s:
            if c == '1':
                black_count += 1
            else:
                res += black_count

        return res
```

```java
public class Solution {
    public long minimumSteps(String s) {
        long blackCount = 0;
        long res = 0;

        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == '1') {
                blackCount++;
            } else {
                res += blackCount;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long minimumSteps(string s) {
        long long blackCount = 0;
        long long res = 0;

        for (char c : s) {
            if (c == '1') {
                blackCount++;
            } else {
                res += blackCount;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumSteps(s) {
        let blackCount = 0;
        let res = 0;

        for (const c of s) {
            if (c === '1') {
                blackCount++;
            } else {
                res += blackCount;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long MinimumSteps(string s) {
        long blackCount = 0;
        long res = 0;

        foreach (char c in s) {
            if (c == '1') {
                blackCount++;
            } else {
                res += blackCount;
            }
        }

        return res;
    }
}
```

```go
func minimumSteps(s string) int64 {
    var blackCount, res int64

    for i := 0; i < len(s); i++ {
        if s[i] == '1' {
            blackCount++
        } else {
            res += blackCount
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumSteps(s: String): Long {
        var blackCount = 0L
        var res = 0L

        for (c in s) {
            if (c == '1') {
                blackCount++
            } else {
                res += blackCount
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumSteps(_ s: String) -> Int {
        var blackCount = 0
        var res = 0

        for b in s.utf8 {
            if b == 49 {
                blackCount += 1
            } else {
                res += blackCount
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_steps(s: String) -> i64 {
        let mut black_count: i64 = 0;
        let mut res: i64 = 0;

        for b in s.bytes() {
            if b == b'1' {
                black_count += 1;
            } else {
                res += black_count;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumSteps(s: string): number {
        let blackCount = 0;
        let res = 0;

        for (const c of s) {
            if (c === '1') {
                blackCount++;
            } else {
                res += blackCount;
            }
        }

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

### 32-bit Signed Integer Overflow

With $n$ up to $100{,}000$, a string of $50{,}000$ `'1'`s followed by $50{,}000$ `'0'`s requires $50{,}000 \times 50{,}000 = 2{,}500{,}000{,}000$ swaps, which exceeds the 32-bit signed integer limit ($2{,}147{,}483{,}647$). Always use a 64-bit integer type (`long`, `long long`, `int64`, `Long`, or `i64`) for the accumulator.

### Grouping Black Balls on the Left Instead of the Right

The problem requires all white balls (`'0'`) to be on the left and all black balls (`'1'`) to be on the right. Counting `'0'`s before `'1'`s instead of `'1'`s before `'0'`s computes the swaps needed for the opposite arrangement (`111...000`) and produces wrong answers on inputs like `"100"`.
