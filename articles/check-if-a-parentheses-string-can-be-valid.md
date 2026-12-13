## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Valid Parentheses & Balance Counting** - Checking prefix balance invariants for balanced bracket strings
- **Stacks** - Tracking unmatched opening indices for greedy matching
- **Greedy Algorithms** - Using flexible wildcard positions only when necessary or bounding feasible counts

---

## 1. Two Stacks

### Intuition

Any valid parentheses string must have even length, because every opening parenthesis needs a matching closing parenthesis.

As we scan from left to right, we track the indices of unmatched locked `'('` characters in `openStack` and the indices of unlocked (`'0'`) positions in `unlockedStack`. Whenever we see a locked `')'`, it must match an earlier position: we greedily prefer popping a locked `'('` from `openStack` first so that unlocked slots remain flexible for later. Only if `openStack` is empty do we consume an earlier unlocked index from `unlockedStack`; if both are empty, the string cannot be balanced.

After the scan, any remaining locked `'('` in `openStack` must be closed by an unlocked position appearing strictly to its right (`openIndex < unlockedIndex`). Matching from the top of both stacks pairs the rightmost remaining `'('` with the rightmost available unlocked slot. Once `openStack` is empty, the remaining unlocked positions are guaranteed to be even in count (since total length is even and all locked characters are paired) and can pair among themselves.

### Algorithm

1. If `s.length` is odd, return `false`.
2. Initialize two stacks of indices: `openStack` and `unlockedStack`.
3. For each index `i` from `0` to `n - 1`:
    - If `locked[i] == '0'`, push `i` onto `unlockedStack`.
    - Else if `s[i] == '('`, push `i` onto `openStack`.
    - Else (locked `')'`):
        - If `openStack` is non-empty, pop from `openStack`.
        - Else if `unlockedStack` is non-empty, pop from `unlockedStack`.
        - Else return `false`.
4. While both stacks are non-empty and the top of `openStack` is less than the top of `unlockedStack`, pop from both stacks.
5. Return `true` if `openStack` is empty, and `false` otherwise.

::tabs-start

```python
class Solution:
    def canBeValid(self, s: str, locked: str) -> bool:
        if len(s) % 2 != 0:
            return False

        open_stack = []
        unlocked_stack = []

        for i in range(len(s)):
            if locked[i] == '0':
                unlocked_stack.append(i)
            elif s[i] == '(':
                open_stack.append(i)
            else:
                if open_stack:
                    open_stack.pop()
                elif unlocked_stack:
                    unlocked_stack.pop()
                else:
                    return False

        while open_stack and unlocked_stack and open_stack[-1] < unlocked_stack[-1]:
            open_stack.pop()
            unlocked_stack.pop()

        return not open_stack
```

```java
public class Solution {
    public boolean canBeValid(String s, String locked) {
        int n = s.length();
        if (n % 2 != 0) {
            return false;
        }

        Deque<Integer> openStack = new ArrayDeque<>();
        Deque<Integer> unlockedStack = new ArrayDeque<>();

        for (int i = 0; i < n; i++) {
            if (locked.charAt(i) == '0') {
                unlockedStack.push(i);
            } else if (s.charAt(i) == '(') {
                openStack.push(i);
            } else {
                if (!openStack.isEmpty()) {
                    openStack.pop();
                } else if (!unlockedStack.isEmpty()) {
                    unlockedStack.pop();
                } else {
                    return false;
                }
            }
        }

        while (!openStack.isEmpty() && !unlockedStack.isEmpty() &&
               openStack.peek() < unlockedStack.peek()) {
            openStack.pop();
            unlockedStack.pop();
        }

        return openStack.isEmpty();
    }
}
```

```cpp
class Solution {
public:
    bool canBeValid(string s, string locked) {
        int n = s.size();
        if (n % 2 != 0) {
            return false;
        }

        stack<int> openStack;
        stack<int> unlockedStack;

        for (int i = 0; i < n; i++) {
            if (locked[i] == '0') {
                unlockedStack.push(i);
            } else if (s[i] == '(') {
                openStack.push(i);
            } else {
                if (!openStack.empty()) {
                    openStack.pop();
                } else if (!unlockedStack.empty()) {
                    unlockedStack.pop();
                } else {
                    return false;
                }
            }
        }

        while (!openStack.empty() && !unlockedStack.empty() &&
               openStack.top() < unlockedStack.top()) {
            openStack.pop();
            unlockedStack.pop();
        }

        return openStack.empty();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s, locked) {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        const openStack = [];
        const unlockedStack = [];

        for (let i = 0; i < n; i++) {
            if (locked[i] === '0') {
                unlockedStack.push(i);
            } else if (s[i] === '(') {
                openStack.push(i);
            } else {
                if (openStack.length > 0) {
                    openStack.pop();
                } else if (unlockedStack.length > 0) {
                    unlockedStack.pop();
                } else {
                    return false;
                }
            }
        }

        while (
            openStack.length > 0 &&
            unlockedStack.length > 0 &&
            openStack[openStack.length - 1] <
                unlockedStack[unlockedStack.length - 1]
        ) {
            openStack.pop();
            unlockedStack.pop();
        }

        return openStack.length === 0;
    }
}
```

```csharp
public class Solution {
    public bool CanBeValid(string s, string locked) {
        int n = s.Length;
        if (n % 2 != 0) {
            return false;
        }

        var openStack = new Stack<int>();
        var unlockedStack = new Stack<int>();

        for (int i = 0; i < n; i++) {
            if (locked[i] == '0') {
                unlockedStack.Push(i);
            } else if (s[i] == '(') {
                openStack.Push(i);
            } else {
                if (openStack.Count > 0) {
                    openStack.Pop();
                } else if (unlockedStack.Count > 0) {
                    unlockedStack.Pop();
                } else {
                    return false;
                }
            }
        }

        while (openStack.Count > 0 && unlockedStack.Count > 0 &&
               openStack.Peek() < unlockedStack.Peek()) {
            openStack.Pop();
            unlockedStack.Pop();
        }

        return openStack.Count == 0;
    }
}
```

```go
func canBeValid(s string, locked string) bool {
    n := len(s)
    if n%2 != 0 {
        return false
    }

    openStack := []int{}
    unlockedStack := []int{}

    for i := 0; i < n; i++ {
        if locked[i] == '0' {
            unlockedStack = append(unlockedStack, i)
        } else if s[i] == '(' {
            openStack = append(openStack, i)
        } else {
            if len(openStack) > 0 {
                openStack = openStack[:len(openStack)-1]
            } else if len(unlockedStack) > 0 {
                unlockedStack = unlockedStack[:len(unlockedStack)-1]
            } else {
                return false
            }
        }
    }

    for len(openStack) > 0 && len(unlockedStack) > 0 &&
        openStack[len(openStack)-1] < unlockedStack[len(unlockedStack)-1] {
        openStack = openStack[:len(openStack)-1]
        unlockedStack = unlockedStack[:len(unlockedStack)-1]
    }

    return len(openStack) == 0
}
```

```kotlin
class Solution {
    fun canBeValid(s: String, locked: String): Boolean {
        val n = s.length
        if (n % 2 != 0) {
            return false
        }

        val openStack = mutableListOf<Int>()
        val unlockedStack = mutableListOf<Int>()

        for (i in 0 until n) {
            if (locked[i] == '0') {
                unlockedStack.add(i)
            } else if (s[i] == '(') {
                openStack.add(i)
            } else {
                if (openStack.isNotEmpty()) {
                    openStack.removeAt(openStack.lastIndex)
                } else if (unlockedStack.isNotEmpty()) {
                    unlockedStack.removeAt(unlockedStack.lastIndex)
                } else {
                    return false
                }
            }
        }

        while (openStack.isNotEmpty() && unlockedStack.isNotEmpty() &&
            openStack.last() < unlockedStack.last()
        ) {
            openStack.removeAt(openStack.lastIndex)
            unlockedStack.removeAt(unlockedStack.lastIndex)
        }

        return openStack.isEmpty()
    }
}
```

```swift
class Solution {
    func canBeValid(_ s: String, _ locked: String) -> Bool {
        let chars = Array(s.utf8)
        let locks = Array(locked.utf8)
        let n = chars.count
        if n % 2 != 0 {
            return false
        }

        let zero = UInt8(ascii: "0")
        let openParen = UInt8(ascii: "(")
        var openStack = [Int]()
        var unlockedStack = [Int]()

        for i in 0..<n {
            if locks[i] == zero {
                unlockedStack.append(i)
            } else if chars[i] == openParen {
                openStack.append(i)
            } else {
                if !openStack.isEmpty {
                    openStack.removeLast()
                } else if !unlockedStack.isEmpty {
                    unlockedStack.removeLast()
                } else {
                    return false
                }
            }
        }

        while let openIdx = openStack.last,
              let freeIdx = unlockedStack.last,
              openIdx < freeIdx {
            openStack.removeLast()
            unlockedStack.removeLast()
        }

        return openStack.isEmpty
    }
}
```

```rust
impl Solution {
    pub fn can_be_valid(s: String, locked: String) -> bool {
        let n = s.len();
        if n % 2 != 0 {
            return false;
        }

        let s_bytes = s.as_bytes();
        let l_bytes = locked.as_bytes();
        let mut open_stack: Vec<usize> = Vec::new();
        let mut unlocked_stack: Vec<usize> = Vec::new();

        for i in 0..n {
            if l_bytes[i] == b'0' {
                unlocked_stack.push(i);
            } else if s_bytes[i] == b'(' {
                open_stack.push(i);
            } else if !open_stack.is_empty() {
                open_stack.pop();
            } else if !unlocked_stack.is_empty() {
                unlocked_stack.pop();
            } else {
                return false;
            }
        }

        while let (Some(&open_idx), Some(&free_idx)) =
            (open_stack.last(), unlocked_stack.last())
        {
            if open_idx < free_idx {
                open_stack.pop();
                unlocked_stack.pop();
            } else {
                break;
            }
        }

        open_stack.is_empty()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s: string, locked: string): boolean {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        const openStack: number[] = [];
        const unlockedStack: number[] = [];

        for (let i = 0; i < n; i++) {
            if (locked[i] === '0') {
                unlockedStack.push(i);
            } else if (s[i] === '(') {
                openStack.push(i);
            } else {
                if (openStack.length > 0) {
                    openStack.pop();
                } else if (unlockedStack.length > 0) {
                    unlockedStack.pop();
                } else {
                    return false;
                }
            }
        }

        while (
            openStack.length > 0 &&
            unlockedStack.length > 0 &&
            openStack[openStack.length - 1] <
                unlockedStack[unlockedStack.length - 1]
        ) {
            openStack.pop();
            unlockedStack.pop();
        }

        return openStack.length === 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Two-Pass Greedy

### Intuition

We can eliminate the stacks and check validity in $O(1)$ space using two directional passes. For an even-length string to be balanceable, two conditions are both necessary and sufficient:

1. **No prefix has too many locked `')'`:** Scanning left to right, treat every unlocked position as `'('` to maximize available openings. If the balance ever drops below `0`, some prefix has more locked `')'` than locked `'('` and unlocked slots combined, so no assignment can work.
2. **No suffix has too many locked `'('`:** Symmetrically, scanning right to left, treat every unlocked position as `')'` to maximize available closings. If the balance ever drops below `0`, some suffix has more locked `'('` than locked `')'` and unlocked slots combined, so no assignment can work.

If both passes succeed and `n` is even, a valid balanced assignment is guaranteed to exist.

### Algorithm

1. If `s.length` is odd, return `false`.
2. Perform a left-to-right pass with `balance = 0`:
    - Increment `balance` if `locked[i] == '0'` or `s[i] == '('`; otherwise decrement `balance`.
    - If `balance < 0`, return `false`.
3. Perform a right-to-left pass with `balance = 0`:
    - Increment `balance` if `locked[i] == '0'` or `s[i] == ')'`; otherwise decrement `balance`.
    - If `balance < 0`, return `false`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def canBeValid(self, s: str, locked: str) -> bool:
        n = len(s)
        if n % 2 != 0:
            return False

        balance = 0
        for i in range(n):
            if locked[i] == '0' or s[i] == '(':
                balance += 1
            else:
                balance -= 1
            if balance < 0:
                return False

        balance = 0
        for i in range(n - 1, -1, -1):
            if locked[i] == '0' or s[i] == ')':
                balance += 1
            else:
                balance -= 1
            if balance < 0:
                return False

        return True
```

```java
public class Solution {
    public boolean canBeValid(String s, String locked) {
        int n = s.length();
        if (n % 2 != 0) {
            return false;
        }

        int balance = 0;
        for (int i = 0; i < n; i++) {
            if (locked.charAt(i) == '0' || s.charAt(i) == '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        balance = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (locked.charAt(i) == '0' || s.charAt(i) == ')') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canBeValid(string s, string locked) {
        int n = s.size();
        if (n % 2 != 0) {
            return false;
        }

        int balance = 0;
        for (int i = 0; i < n; i++) {
            if (locked[i] == '0' || s[i] == '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        balance = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (locked[i] == '0' || s[i] == ')') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s, locked) {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        let balance = 0;
        for (let i = 0; i < n; i++) {
            if (locked[i] === '0' || s[i] === '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        balance = 0;
        for (let i = n - 1; i >= 0; i--) {
            if (locked[i] === '0' || s[i] === ')') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanBeValid(string s, string locked) {
        int n = s.Length;
        if (n % 2 != 0) {
            return false;
        }

        int balance = 0;
        for (int i = 0; i < n; i++) {
            if (locked[i] == '0' || s[i] == '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        balance = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (locked[i] == '0' || s[i] == ')') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func canBeValid(s string, locked string) bool {
    n := len(s)
    if n%2 != 0 {
        return false
    }

    balance := 0
    for i := 0; i < n; i++ {
        if locked[i] == '0' || s[i] == '(' {
            balance++
        } else {
            balance--
        }
        if balance < 0 {
            return false
        }
    }

    balance = 0
    for i := n - 1; i >= 0; i-- {
        if locked[i] == '0' || s[i] == ')' {
            balance++
        } else {
            balance--
        }
        if balance < 0 {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun canBeValid(s: String, locked: String): Boolean {
        val n = s.length
        if (n % 2 != 0) {
            return false
        }

        var balance = 0
        for (i in 0 until n) {
            if (locked[i] == '0' || s[i] == '(') {
                balance++
            } else {
                balance--
            }
            if (balance < 0) {
                return false
            }
        }

        balance = 0
        for (i in n - 1 downTo 0) {
            if (locked[i] == '0' || s[i] == ')') {
                balance++
            } else {
                balance--
            }
            if (balance < 0) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func canBeValid(_ s: String, _ locked: String) -> Bool {
        let chars = Array(s.utf8)
        let locks = Array(locked.utf8)
        let n = chars.count
        if n % 2 != 0 {
            return false
        }

        let zero = UInt8(ascii: "0")
        let openParen = UInt8(ascii: "(")
        let closeParen = UInt8(ascii: ")")

        var balance = 0
        for i in 0..<n {
            if locks[i] == zero || chars[i] == openParen {
                balance += 1
            } else {
                balance -= 1
            }
            if balance < 0 {
                return false
            }
        }

        balance = 0
        for i in stride(from: n - 1, through: 0, by: -1) {
            if locks[i] == zero || chars[i] == closeParen {
                balance += 1
            } else {
                balance -= 1
            }
            if balance < 0 {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn can_be_valid(s: String, locked: String) -> bool {
        if s.len() % 2 != 0 {
            return false;
        }

        let mut balance = 0;
        for (c, fixed) in s.bytes().zip(locked.bytes()) {
            if fixed == b'0' || c == b'(' {
                balance += 1;
            } else {
                balance -= 1;
            }
            if balance < 0 {
                return false;
            }
        }

        balance = 0;
        for (c, fixed) in s.bytes().zip(locked.bytes()).rev() {
            if fixed == b'0' || c == b')' {
                balance += 1;
            } else {
                balance -= 1;
            }
            if balance < 0 {
                return false;
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s: string, locked: string): boolean {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        let balance = 0;
        for (let i = 0; i < n; i++) {
            if (locked[i] === '0' || s[i] === '(') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        balance = 0;
        for (let i = n - 1; i >= 0; i--) {
            if (locked[i] === '0' || s[i] === ')') {
                balance++;
            } else {
                balance--;
            }
            if (balance < 0) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`. (Note: in Swift, converting the string to a UTF-8 byte array uses $O(n)$ auxiliary space for fast random indexing.)

---

## 3. Single-Pass Balance Range (Optimal)

### Intuition

We can combine both directional checks into a single left-to-right pass by maintaining the range `[low, high]` of possible open-parenthesis counts after each prefix:

- A locked `'('` increments both `low` and `high`.
- A locked `')'` decrements both `low` and `high`.
- An unlocked position can act as either `')'` or `'('`, so it decrements `low` and increments `high`.

If `high` ever becomes negative, even turning every unlocked character into `'('` cannot cover the locked `')'` characters so far, and we return `false`. Because a valid prefix balance can never be negative, we clamp `low` to at least `0`. At the end of the pass, `low == 0` holds if and only if no suffix contains more locked `'('` characters than can be closed by locked `')'` and unlocked positions.

### Algorithm

1. If `s.length` is odd, return `false`.
2. Initialize `low = 0` and `high = 0`.
3. For each character `s[i]` and lock flag `locked[i]`:
    - If `locked[i] == '0'`, decrement `low` and increment `high`.
    - Else if `s[i] == '('`, increment both `low` and `high`.
    - Else decrement both `low` and `high`.
    - If `high < 0`, return `false`.
    - Set `low = max(low, 0)`.
4. Return `low == 0`.

::tabs-start

```python
class Solution:
    def canBeValid(self, s: str, locked: str) -> bool:
        if len(s) % 2 != 0:
            return False

        low = 0
        high = 0
        for c, fixed in zip(s, locked):
            if fixed == '0':
                low -= 1
                high += 1
            elif c == '(':
                low += 1
                high += 1
            else:
                low -= 1
                high -= 1
            if high < 0:
                return False
            low = max(low, 0)

        return low == 0
```

```java
public class Solution {
    public boolean canBeValid(String s, String locked) {
        int n = s.length();
        if (n % 2 != 0) {
            return false;
        }

        int low = 0, high = 0;
        for (int i = 0; i < n; i++) {
            if (locked.charAt(i) == '0') {
                low--;
                high++;
            } else if (s.charAt(i) == '(') {
                low++;
                high++;
            } else {
                low--;
                high--;
            }
            if (high < 0) {
                return false;
            }
            low = Math.max(low, 0);
        }

        return low == 0;
    }
}
```

```cpp
class Solution {
public:
    bool canBeValid(string s, string locked) {
        int n = s.size();
        if (n % 2 != 0) {
            return false;
        }

        int low = 0, high = 0;
        for (int i = 0; i < n; i++) {
            if (locked[i] == '0') {
                low--;
                high++;
            } else if (s[i] == '(') {
                low++;
                high++;
            } else {
                low--;
                high--;
            }
            if (high < 0) {
                return false;
            }
            low = max(low, 0);
        }

        return low == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s, locked) {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        let low = 0;
        let high = 0;
        for (let i = 0; i < n; i++) {
            if (locked[i] === '0') {
                low--;
                high++;
            } else if (s[i] === '(') {
                low++;
                high++;
            } else {
                low--;
                high--;
            }
            if (high < 0) {
                return false;
            }
            low = Math.max(low, 0);
        }

        return low === 0;
    }
}
```

```csharp
public class Solution {
    public bool CanBeValid(string s, string locked) {
        int n = s.Length;
        if (n % 2 != 0) {
            return false;
        }

        int low = 0, high = 0;
        for (int i = 0; i < n; i++) {
            if (locked[i] == '0') {
                low--;
                high++;
            } else if (s[i] == '(') {
                low++;
                high++;
            } else {
                low--;
                high--;
            }
            if (high < 0) {
                return false;
            }
            low = Math.Max(low, 0);
        }

        return low == 0;
    }
}
```

```go
func canBeValid(s string, locked string) bool {
    n := len(s)
    if n%2 != 0 {
        return false
    }

    low, high := 0, 0
    for i := 0; i < n; i++ {
        if locked[i] == '0' {
            low--
            high++
        } else if s[i] == '(' {
            low++
            high++
        } else {
            low--
            high--
        }
        if high < 0 {
            return false
        }
        if low < 0 {
            low = 0
        }
    }

    return low == 0
}
```

```kotlin
class Solution {
    fun canBeValid(s: String, locked: String): Boolean {
        val n = s.length
        if (n % 2 != 0) {
            return false
        }

        var low = 0
        var high = 0
        for (i in 0 until n) {
            if (locked[i] == '0') {
                low--
                high++
            } else if (s[i] == '(') {
                low++
                high++
            } else {
                low--
                high--
            }
            if (high < 0) {
                return false
            }
            low = maxOf(low, 0)
        }

        return low == 0
    }
}
```

```swift
class Solution {
    func canBeValid(_ s: String, _ locked: String) -> Bool {
        if s.utf8.count % 2 != 0 {
            return false
        }

        let zero = UInt8(ascii: "0")
        let openParen = UInt8(ascii: "(")
        var low = 0
        var high = 0

        for (c, fixed) in zip(s.utf8, locked.utf8) {
            if fixed == zero {
                low -= 1
                high += 1
            } else if c == openParen {
                low += 1
                high += 1
            } else {
                low -= 1
                high -= 1
            }
            if high < 0 {
                return false
            }
            low = max(low, 0)
        }

        return low == 0
    }
}
```

```rust
impl Solution {
    pub fn can_be_valid(s: String, locked: String) -> bool {
        if s.len() % 2 != 0 {
            return false;
        }

        let mut low = 0;
        let mut high = 0;
        for (c, fixed) in s.bytes().zip(locked.bytes()) {
            if fixed == b'0' {
                low -= 1;
                high += 1;
            } else if c == b'(' {
                low += 1;
                high += 1;
            } else {
                low -= 1;
                high -= 1;
            }
            if high < 0 {
                return false;
            }
            low = low.max(0);
        }

        low == 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string} locked
     * @return {boolean}
     */
    canBeValid(s: string, locked: string): boolean {
        const n = s.length;
        if (n % 2 !== 0) {
            return false;
        }

        let low = 0;
        let high = 0;
        for (let i = 0; i < n; i++) {
            if (locked[i] === '0') {
                low--;
                high++;
            } else if (s[i] === '(') {
                low++;
                high++;
            } else {
                low--;
                high--;
            }
            if (high < 0) {
                return false;
            }
            low = Math.max(low, 0);
        }

        return low === 0;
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

### Skipping the Odd-Length Check

Even if every prefix and suffix balance stays non-negative (for example, `s = "(()"` with `locked = "000"`), an odd-length string can never be balanced because characters cannot be inserted or deleted. Without checking `n % 2 != 0` up front, both the two-pass and balance-range approaches will falsely return `true`.

### Checking Only Left-to-Right Balance

A single left-to-right pass that treats every unlocked character as `'('` misses strings with uncloseable locked `'('` near the end, such as `s = "(("` with `locked = "11"`. You must also ensure no suffix has an excess of locked `'('` (via either a right-to-left pass or tracking the `low` bound).
