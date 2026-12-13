## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stacks** - Matching opening and closing parentheses in last-in, first-out order
- **Parentheses Balancing** - Understanding when a parentheses string is valid and why order matters
- **Greedy Algorithms** - Tracking minimal counts in a single pass without building the full modified string

---

## 1. Stack

### Intuition

A pair `()` is already balanced and needs no insertions. If we remove every adjacent valid pair as we scan `s` from left to right using a stack, only unmatched parentheses will remain at the end. Every remaining `(` requires a matching `)` inserted after it, and every remaining `)` requires a matching `(` inserted before it, so the minimum number of insertions equals the final size of the stack.

### Algorithm

1. Initialize an empty stack.
2. Iterate through each character `c` in `s`:
   - If `c == ')'` and the stack is non-empty with `'('` on top, pop the `'('` to form a valid pair.
   - Otherwise, push `c` onto the stack.
3. Return the number of elements remaining in the stack.

::tabs-start

```python
class Solution:
    def minAddToMakeValid(self, s: str) -> int:
        stack = []

        for c in s:
            if c == ")" and stack and stack[-1] == "(":
                stack.pop()
            else:
                stack.append(c)

        return len(stack)
```

```java
public class Solution {
    public int minAddToMakeValid(String s) {
        Deque<Character> stack = new ArrayDeque<>();

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == ')' && !stack.isEmpty() && stack.peek() == '(') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }

        return stack.size();
    }
}
```

```cpp
class Solution {
public:
    int minAddToMakeValid(string s) {
        string stack;

        for (char c : s) {
            if (c == ')' && !stack.empty() && stack.back() == '(') {
                stack.pop_back();
            } else {
                stack.push_back(c);
            }
        }

        return stack.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minAddToMakeValid(s) {
        const stack = [];

        for (const c of s) {
            if (c === ')' && stack.length > 0 && stack[stack.length - 1] === '(') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }

        return stack.length;
    }
}
```

```csharp
public class Solution {
    public int MinAddToMakeValid(string s) {
        var stack = new Stack<char>();

        foreach (char c in s) {
            if (c == ')' && stack.Count > 0 && stack.Peek() == '(') {
                stack.Pop();
            } else {
                stack.Push(c);
            }
        }

        return stack.Count;
    }
}
```

```go
func minAddToMakeValid(s string) int {
    stack := []byte{}

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c == ')' && len(stack) > 0 && stack[len(stack)-1] == '(' {
            stack = stack[:len(stack)-1]
        } else {
            stack = append(stack, c)
        }
    }

    return len(stack)
}
```

```kotlin
class Solution {
    fun minAddToMakeValid(s: String): Int {
        val stack = mutableListOf<Char>()

        for (c in s) {
            if (c == ')' && stack.isNotEmpty() && stack.last() == '(') {
                stack.removeAt(stack.lastIndex)
            } else {
                stack.add(c)
            }
        }

        return stack.size
    }
}
```

```swift
class Solution {
    func minAddToMakeValid(_ s: String) -> Int {
        var stack = [Character]()

        for c in s {
            if c == ")" && stack.last == "(" {
                stack.removeLast()
            } else {
                stack.append(c)
            }
        }

        return stack.count
    }
}
```

```rust
impl Solution {
    pub fn min_add_to_make_valid(s: String) -> i32 {
        let mut stack: Vec<u8> = Vec::new();

        for c in s.bytes() {
            if c == b')' && stack.last() == Some(&b'(') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }

        stack.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minAddToMakeValid(s: string): number {
        const stack: string[] = [];

        for (const c of s) {
            if (c === ')' && stack.length > 0 && stack[stack.length - 1] === '(') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }

        return stack.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Greedy Balance Counter

### Intuition

Notice that the stack never needs to store the actual characters because there is only one type of parenthesis. Every unmatched `)` can never be closed by anything that appears later, so it immediately forces one `(` insertion. Meanwhile, we only need an integer `openCount` to track how many unmatched `(` are currently available to pair with upcoming `)` characters. At the end, every leftover `openCount` needs one `)` insertion, so the answer is `additions + openCount`.

### Algorithm

1. Initialize `openCount = 0` and `additions = 0`.
2. Iterate through each character `c` in `s`:
   - If `c == '('`, increment `openCount`.
   - Else if `openCount > 0`, decrement `openCount` to match an earlier `(`.
   - Else increment `additions` since this `)` has no matching `(`.
3. Return `additions + openCount`.

::tabs-start

```python
class Solution:
    def minAddToMakeValid(self, s: str) -> int:
        open_count = 0
        additions = 0

        for c in s:
            if c == "(":
                open_count += 1
            elif open_count > 0:
                open_count -= 1
            else:
                additions += 1

        return additions + open_count
```

```java
public class Solution {
    public int minAddToMakeValid(String s) {
        int openCount = 0;
        int additions = 0;

        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == '(') {
                openCount++;
            } else if (openCount > 0) {
                openCount--;
            } else {
                additions++;
            }
        }

        return additions + openCount;
    }
}
```

```cpp
class Solution {
public:
    int minAddToMakeValid(string s) {
        int openCount = 0;
        int additions = 0;

        for (char c : s) {
            if (c == '(') {
                openCount++;
            } else if (openCount > 0) {
                openCount--;
            } else {
                additions++;
            }
        }

        return additions + openCount;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minAddToMakeValid(s) {
        let openCount = 0;
        let additions = 0;

        for (const c of s) {
            if (c === '(') {
                openCount++;
            } else if (openCount > 0) {
                openCount--;
            } else {
                additions++;
            }
        }

        return additions + openCount;
    }
}
```

```csharp
public class Solution {
    public int MinAddToMakeValid(string s) {
        int openCount = 0;
        int additions = 0;

        foreach (char c in s) {
            if (c == '(') {
                openCount++;
            } else if (openCount > 0) {
                openCount--;
            } else {
                additions++;
            }
        }

        return additions + openCount;
    }
}
```

```go
func minAddToMakeValid(s string) int {
    openCount, additions := 0, 0

    for i := 0; i < len(s); i++ {
        if s[i] == '(' {
            openCount++
        } else if openCount > 0 {
            openCount--
        } else {
            additions++
        }
    }

    return additions + openCount
}
```

```kotlin
class Solution {
    fun minAddToMakeValid(s: String): Int {
        var openCount = 0
        var additions = 0

        for (c in s) {
            if (c == '(') {
                openCount++
            } else if (openCount > 0) {
                openCount--
            } else {
                additions++
            }
        }

        return additions + openCount
    }
}
```

```swift
class Solution {
    func minAddToMakeValid(_ s: String) -> Int {
        var openCount = 0
        var additions = 0

        for c in s {
            if c == "(" {
                openCount += 1
            } else if openCount > 0 {
                openCount -= 1
            } else {
                additions += 1
            }
        }

        return additions + openCount
    }
}
```

```rust
impl Solution {
    pub fn min_add_to_make_valid(s: String) -> i32 {
        let mut open_count = 0;
        let mut additions = 0;

        for c in s.bytes() {
            if c == b'(' {
                open_count += 1;
            } else if open_count > 0 {
                open_count -= 1;
            } else {
                additions += 1;
            }
        }

        additions + open_count
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minAddToMakeValid(s: string): number {
        let openCount = 0;
        let additions = 0;

        for (const c of s) {
            if (c === '(') {
                openCount++;
            } else if (openCount > 0) {
                openCount--;
            } else {
                additions++;
            }
        }

        return additions + openCount;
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

### Counting Only the Final Net Balance

A frequent mistake is computing `abs(count('(') - count(')'))`. For a string like `")("`, the counts of `(` and `)` are equal so the net difference is `0`, yet the closing parenthesis comes before the opening one and `2` insertions are required to produce `"()()"`.

### Letting `openCount` Drop Below Zero

If you decrement `openCount` unconditionally on `)` without resetting or counting unmatched closings separately, a later `(` can cancel out an earlier unmatched `)`. Always handle `openCount == 0` by incrementing `additions` instead of making `openCount` negative.
