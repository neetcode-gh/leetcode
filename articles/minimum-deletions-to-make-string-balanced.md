## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stacks** - Pairing and removing adjacent violating patterns (`"ba"`) in a single scan
- **Prefix & Suffix Counting** - Evaluating every possible partition boundary in $O(1)$ time per index
- **Dynamic Programming** - Tracking the optimal answer for prefixes and reducing space to $O(1)$

---

## 1. Greedy (Stack)

### Intuition

A string is balanced if and only if it contains no `'b'` before an `'a'`. Whenever a `'b'` appears before an `'a'`, at least one of the two characters must be deleted to eliminate that inversion.

We can greedily match and cancel out `"ba"` pairs using a stack as we scan left to right. Every time we see an `'a'` while the top of the stack is `'b'`, we pop that `'b'` and count one deletion—representing deleting one character from this disjoint `"ba"` pair. Because every popped pair is disjoint, we can never get away with fewer deletions, and the remaining unmatched characters on the stack are guaranteed to be balanced.

### Algorithm

1. Initialize an empty `stack` and `deletions = 0`.
2. Iterate through each character `c` in `s`:
    - If `c == 'a'` and the stack is non-empty with `'b'` on top:
        - Pop the `'b'` from `stack` and increment `deletions`.
    - Otherwise, push `c` onto `stack`.
3. Return `deletions`.

::tabs-start

```python
class Solution:
    def minimumDeletions(self, s: str) -> int:
        stack = []
        deletions = 0

        for c in s:
            if c == 'a' and stack and stack[-1] == 'b':
                stack.pop()
                deletions += 1
            else:
                stack.append(c)

        return deletions
```

```java
public class Solution {
    public int minimumDeletions(String s) {
        Deque<Character> stack = new ArrayDeque<>();
        int deletions = 0;

        for (char c : s.toCharArray()) {
            if (c == 'a' && !stack.isEmpty() && stack.peekLast() == 'b') {
                stack.pollLast();
                deletions++;
            } else {
                stack.addLast(c);
            }
        }

        return deletions;
    }
}
```

```cpp
class Solution {
public:
    int minimumDeletions(string s) {
        vector<char> stack;
        int deletions = 0;

        for (char c : s) {
            if (c == 'a' && !stack.empty() && stack.back() == 'b') {
                stack.pop_back();
                deletions++;
            } else {
                stack.push_back(c);
            }
        }

        return deletions;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumDeletions(s) {
        const stack = [];
        let deletions = 0;

        for (const c of s) {
            if (c === 'a' && stack.length > 0 && stack[stack.length - 1] === 'b') {
                stack.pop();
                deletions++;
            } else {
                stack.push(c);
            }
        }

        return deletions;
    }
}
```

```csharp
public class Solution {
    public int MinimumDeletions(string s) {
        var stack = new Stack<char>();
        int deletions = 0;

        foreach (char c in s) {
            if (c == 'a' && stack.Count > 0 && stack.Peek() == 'b') {
                stack.Pop();
                deletions++;
            } else {
                stack.Push(c);
            }
        }

        return deletions;
    }
}
```

```go
func minimumDeletions(s string) int {
    var stack []byte
    deletions := 0

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c == 'a' && len(stack) > 0 && stack[len(stack)-1] == 'b' {
            stack = stack[:len(stack)-1]
            deletions++
        } else {
            stack = append(stack, c)
        }
    }

    return deletions
}
```

```kotlin
class Solution {
    fun minimumDeletions(s: String): Int {
        val stack = mutableListOf<Char>()
        var deletions = 0

        for (c in s) {
            if (c == 'a' && stack.isNotEmpty() && stack.last() == 'b') {
                stack.removeAt(stack.lastIndex)
                deletions++
            } else {
                stack.add(c)
            }
        }

        return deletions
    }
}
```

```swift
class Solution {
    func minimumDeletions(_ s: String) -> Int {
        var stack = [UInt8]()
        var deletions = 0

        for c in s.utf8 {
            if c == 97 && stack.last == 98 {
                stack.removeLast()
                deletions += 1
            } else {
                stack.append(c)
            }
        }

        return deletions
    }
}
```

```rust
impl Solution {
    pub fn minimum_deletions(s: String) -> i32 {
        let mut stack: Vec<u8> = Vec::new();
        let mut deletions = 0;

        for c in s.bytes() {
            if c == b'a' && stack.last() == Some(&b'b') {
                stack.pop();
                deletions += 1;
            } else {
                stack.push(c);
            }
        }

        deletions
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumDeletions(s: string): number {
        const stack: string[] = [];
        let deletions = 0;

        for (const c of s) {
            if (c === 'a' && stack.length > 0 && stack[stack.length - 1] === 'b') {
                stack.pop();
                deletions++;
            } else {
                stack.push(c);
            }
        }

        return deletions;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `s`.

---

## 2. Prefix and Suffix Counting (Two Pass)

### Intuition

Every balanced string can be split at some boundary `k` (from `0` to `n`) such that all characters kept before `k` are `'a'` and all characters kept from `k` onward are `'b'`. For a chosen boundary `k`, we must delete every `'b'` in the left prefix `s[0..k - 1]` and every `'a'` in the right suffix `s[k..n - 1]`.

By counting the total number of `'a'`s first (`aRight`) and sweeping the split point from left to right while maintaining `bLeft`, we can evaluate every possible boundary in $O(1)$ space.

### Algorithm

1. Count the total number of `'a'` characters in `s` and store it in `aRight`.
2. Initialize `bLeft = 0` and `res = aRight` (the boundary before index `0`, where all `'a'`s are deleted).
3. For each character `c` in `s`:
    - If `c == 'a'`, decrement `aRight`.
    - Otherwise (`c == 'b'`), increment `bLeft`.
    - Update `res = min(res, bLeft + aRight)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minimumDeletions(self, s: str) -> int:
        a_right = s.count('a')
        b_left = 0
        res = a_right

        for c in s:
            if c == 'a':
                a_right -= 1
            else:
                b_left += 1
            res = min(res, b_left + a_right)

        return res
```

```java
public class Solution {
    public int minimumDeletions(String s) {
        int aRight = 0;
        for (char c : s.toCharArray()) {
            if (c == 'a') {
                aRight++;
            }
        }

        int bLeft = 0;
        int res = aRight;

        for (char c : s.toCharArray()) {
            if (c == 'a') {
                aRight--;
            } else {
                bLeft++;
            }
            res = Math.min(res, bLeft + aRight);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumDeletions(string s) {
        int aRight = 0;
        for (char c : s) {
            if (c == 'a') {
                aRight++;
            }
        }

        int bLeft = 0;
        int res = aRight;

        for (char c : s) {
            if (c == 'a') {
                aRight--;
            } else {
                bLeft++;
            }
            res = min(res, bLeft + aRight);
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
    minimumDeletions(s) {
        let aRight = 0;
        for (const c of s) {
            if (c === 'a') {
                aRight++;
            }
        }

        let bLeft = 0;
        let res = aRight;

        for (const c of s) {
            if (c === 'a') {
                aRight--;
            } else {
                bLeft++;
            }
            res = Math.min(res, bLeft + aRight);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumDeletions(string s) {
        int aRight = 0;
        foreach (char c in s) {
            if (c == 'a') {
                aRight++;
            }
        }

        int bLeft = 0;
        int res = aRight;

        foreach (char c in s) {
            if (c == 'a') {
                aRight--;
            } else {
                bLeft++;
            }
            res = Math.Min(res, bLeft + aRight);
        }

        return res;
    }
}
```

```go
func minimumDeletions(s string) int {
    aRight := 0
    for i := 0; i < len(s); i++ {
        if s[i] == 'a' {
            aRight++
        }
    }

    bLeft := 0
    res := aRight

    for i := 0; i < len(s); i++ {
        if s[i] == 'a' {
            aRight--
        } else {
            bLeft++
        }
        if bLeft+aRight < res {
            res = bLeft + aRight
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumDeletions(s: String): Int {
        var aRight = 0
        for (c in s) {
            if (c == 'a') {
                aRight++
            }
        }

        var bLeft = 0
        var res = aRight

        for (c in s) {
            if (c == 'a') {
                aRight--
            } else {
                bLeft++
            }
            res = minOf(res, bLeft + aRight)
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumDeletions(_ s: String) -> Int {
        var aRight = 0
        for c in s.utf8 {
            if c == 97 {
                aRight += 1
            }
        }

        var bLeft = 0
        var res = aRight

        for c in s.utf8 {
            if c == 97 {
                aRight -= 1
            } else {
                bLeft += 1
            }
            res = min(res, bLeft + aRight)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_deletions(s: String) -> i32 {
        let mut a_right = s.bytes().filter(|&c| c == b'a').count() as i32;
        let mut b_left = 0;
        let mut res = a_right;

        for c in s.bytes() {
            if c == b'a' {
                a_right -= 1;
            } else {
                b_left += 1;
            }
            res = res.min(b_left + a_right);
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
    minimumDeletions(s: string): number {
        let aRight = 0;
        for (const c of s) {
            if (c === 'a') {
                aRight++;
            }
        }

        let bLeft = 0;
        let res = aRight;

        for (const c of s) {
            if (c === 'a') {
                aRight--;
            } else {
                bLeft++;
            }
            res = Math.min(res, bLeft + aRight);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s`.

---

## 3. Dynamic Programming (Space-Optimized One Pass)

### Intuition

Let `deletions` be the minimum number of deletions required to balance the prefix processed so far, and let `bCount` be the number of `'b'`s seen in that prefix.

- When the next character is `'b'`, appending it to an already balanced prefix always keeps the prefix balanced, so `deletions` stays unchanged and `bCount` increases by `1`.
- When the next character is `'a'`, we have two choices: either delete this `'a'` (cost `deletions + 1`), or keep this `'a'` and delete every `'b'` seen before it (cost `bCount`). Taking the minimum gives the optimal answer in a single pass with $O(1)$ extra space.

### Algorithm

1. Initialize `deletions = 0` and `bCount = 0`.
2. Iterate through each character `c` in `s`:
    - If `c == 'b'`, increment `bCount`.
    - Otherwise (`c == 'a'`), set `deletions = min(deletions + 1, bCount)`.
3. Return `deletions`.

::tabs-start

```python
class Solution:
    def minimumDeletions(self, s: str) -> int:
        deletions = 0
        b_count = 0

        for c in s:
            if c == 'b':
                b_count += 1
            else:
                deletions = min(deletions + 1, b_count)

        return deletions
```

```java
public class Solution {
    public int minimumDeletions(String s) {
        int deletions = 0;
        int bCount = 0;

        for (char c : s.toCharArray()) {
            if (c == 'b') {
                bCount++;
            } else {
                deletions = Math.min(deletions + 1, bCount);
            }
        }

        return deletions;
    }
}
```

```cpp
class Solution {
public:
    int minimumDeletions(string s) {
        int deletions = 0;
        int bCount = 0;

        for (char c : s) {
            if (c == 'b') {
                bCount++;
            } else {
                deletions = min(deletions + 1, bCount);
            }
        }

        return deletions;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumDeletions(s) {
        let deletions = 0;
        let bCount = 0;

        for (const c of s) {
            if (c === 'b') {
                bCount++;
            } else {
                deletions = Math.min(deletions + 1, bCount);
            }
        }

        return deletions;
    }
}
```

```csharp
public class Solution {
    public int MinimumDeletions(string s) {
        int deletions = 0;
        int bCount = 0;

        foreach (char c in s) {
            if (c == 'b') {
                bCount++;
            } else {
                deletions = Math.Min(deletions + 1, bCount);
            }
        }

        return deletions;
    }
}
```

```go
func minimumDeletions(s string) int {
    deletions, bCount := 0, 0

    for i := 0; i < len(s); i++ {
        if s[i] == 'b' {
            bCount++
        } else {
            deletions++
            if bCount < deletions {
                deletions = bCount
            }
        }
    }

    return deletions
}
```

```kotlin
class Solution {
    fun minimumDeletions(s: String): Int {
        var deletions = 0
        var bCount = 0

        for (c in s) {
            if (c == 'b') {
                bCount++
            } else {
                deletions = minOf(deletions + 1, bCount)
            }
        }

        return deletions
    }
}
```

```swift
class Solution {
    func minimumDeletions(_ s: String) -> Int {
        var deletions = 0
        var bCount = 0

        for c in s.utf8 {
            if c == 98 {
                bCount += 1
            } else {
                deletions = min(deletions + 1, bCount)
            }
        }

        return deletions
    }
}
```

```rust
impl Solution {
    pub fn minimum_deletions(s: String) -> i32 {
        let mut deletions = 0;
        let mut b_count = 0;

        for c in s.bytes() {
            if c == b'b' {
                b_count += 1;
            } else {
                deletions = (deletions + 1).min(b_count);
            }
        }

        deletions
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumDeletions(s: string): number {
        let deletions = 0;
        let bCount = 0;

        for (const c of s) {
            if (c === 'b') {
                bCount++;
            } else {
                deletions = Math.min(deletions + 1, bCount);
            }
        }

        return deletions;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s`.

---

## Common Pitfalls

### Missing the All-`'a'` or All-`'b'` Split Boundaries

When using prefix and suffix counts, there are `n + 1` valid split boundaries, not `n` or `n - 1`. If you forget the boundary before index `0` (deleting all `'a'`s to leave only `'b'`s) or after index `n - 1` (deleting all `'b'`s to leave only `'a'`s), inputs like `"b"`, `"a"`, or `"bbaaaaabb"` can return the wrong minimum.

### Updating `bLeft` Before Evaluating a Character's Split Position

In the two-pass approach, if you increment `bLeft` before checking the split at `'b'` without carefully defining whether the split is before or after index `i`, you can double-count or miss the current character. Updating `aRight` or `bLeft` consistently as the boundary moves right past index `i` (after initializing `res = aRight` for boundary `0`) avoids off-by-one errors.
