## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stack Data Structure** - Matching each closing parenthesis with the most recent unmatched opening one
- **Strings** - Slicing substrings and building a result from pieces
- **Counters** - Replacing a stack of identical symbols with a single depth number

---

## 1. Stack

### Intuition

A primitive part starts when we see a `'('` while nothing is open, and it ends at the `')'` that closes the stack again. If we remember where each primitive part starts, then every time the stack becomes empty we know the whole part is `s[start..i]`, and we only need to keep what is between its first and last characters.

So we push on every `'('` and pop on every `')'`. When the stack is empty before a push, we record the start. When it becomes empty after a pop, we append `s[start + 1..i - 1]` to the answer.

### Algorithm

1. Create an empty `stack`, an empty `res`, and set `start = 0`.
2. For each index `i` and character `c` in `s`:
    - If `c` is `'('`:
        - If `stack` is empty, set `start = i`.
        - Push `c`.
    - Otherwise:
        - Pop from `stack`.
        - If `stack` is now empty, append the characters from `start + 1` up to (but not including) `i` to `res`.
3. Return `res` as a string.

::tabs-start

```python
class Solution:
    def removeOuterParentheses(self, s: str) -> str:
        res = []
        stack = []
        start = 0

        for i, c in enumerate(s):
            if c == "(":
                if not stack:
                    start = i
                stack.append(c)
            else:
                stack.pop()
                if not stack:
                    res.append(s[start + 1:i])

        return "".join(res)
```

```java
public class Solution {
    public String removeOuterParentheses(String s) {
        StringBuilder res = new StringBuilder();
        Deque<Character> stack = new ArrayDeque<>();
        int start = 0;

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == '(') {
                if (stack.isEmpty()) {
                    start = i;
                }
                stack.push(c);
            } else {
                stack.pop();
                if (stack.isEmpty()) {
                    res.append(s, start + 1, i);
                }
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string removeOuterParentheses(string s) {
        string res;
        stack<char> st;
        int start = 0;

        for (int i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c == '(') {
                if (st.empty()) {
                    start = i;
                }
                st.push(c);
            } else {
                st.pop();
                if (st.empty()) {
                    res += s.substr(start + 1, i - start - 1);
                }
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
     * @return {string}
     */
    removeOuterParentheses(s) {
        let res = '';
        const stack = [];
        let start = 0;

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            if (c === '(') {
                if (stack.length === 0) {
                    start = i;
                }
                stack.push(c);
            } else {
                stack.pop();
                if (stack.length === 0) {
                    res += s.substring(start + 1, i);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string RemoveOuterParentheses(string s) {
        StringBuilder res = new StringBuilder();
        Stack<char> stack = new Stack<char>();
        int start = 0;

        for (int i = 0; i < s.Length; i++) {
            char c = s[i];
            if (c == '(') {
                if (stack.Count == 0) {
                    start = i;
                }
                stack.Push(c);
            } else {
                stack.Pop();
                if (stack.Count == 0) {
                    res.Append(s, start + 1, i - start - 1);
                }
            }
        }

        return res.ToString();
    }
}
```

```go
func removeOuterParentheses(s string) string {
    res := []byte{}
    stack := []byte{}
    start := 0

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c == '(' {
            if len(stack) == 0 {
                start = i
            }
            stack = append(stack, c)
        } else {
            stack = stack[:len(stack)-1]
            if len(stack) == 0 {
                res = append(res, s[start+1:i]...)
            }
        }
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun removeOuterParentheses(s: String): String {
        val res = StringBuilder()
        val stack = ArrayDeque<Char>()
        var start = 0

        for (i in s.indices) {
            val c = s[i]
            if (c == '(') {
                if (stack.isEmpty()) {
                    start = i
                }
                stack.addLast(c)
            } else {
                stack.removeLast()
                if (stack.isEmpty()) {
                    res.append(s, start + 1, i)
                }
            }
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func removeOuterParentheses(_ s: String) -> String {
        let chars = Array(s.utf8)
        var res = [UInt8]()
        var stack = [UInt8]()
        var start = 0

        for i in 0..<chars.count {
            let c = chars[i]
            if c == 40 {
                if stack.isEmpty {
                    start = i
                }
                stack.append(c)
            } else {
                stack.removeLast()
                if stack.isEmpty {
                    res.append(contentsOf: chars[(start + 1)..<i])
                }
            }
        }

        return String(decoding: res, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn remove_outer_parentheses(s: String) -> String {
        let chars = s.as_bytes();
        let mut res: Vec<u8> = Vec::new();
        let mut stack: Vec<u8> = Vec::new();
        let mut start = 0;

        for (i, &c) in chars.iter().enumerate() {
            if c == b'(' {
                if stack.is_empty() {
                    start = i;
                }
                stack.push(c);
            } else {
                stack.pop();
                if stack.is_empty() {
                    res.extend_from_slice(&chars[start + 1..i]);
                }
            }
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    removeOuterParentheses(s: string): string {
        let res = '';
        const stack: string[] = [];
        let start = 0;

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            if (c === '(') {
                if (stack.length === 0) {
                    start = i;
                }
                stack.push(c);
            } else {
                stack.pop();
                if (stack.length === 0) {
                    res += s.substring(start + 1, i);
                }
            }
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

## 2. Depth Counter

### Intuition

The stack only ever holds identical `'('` characters, so its size is all that matters. We can replace it with a single integer `depth`.

A `'('` is an outer parenthesis exactly when it is read at depth `0` (it opens a new primitive part), and a `')'` is an outer parenthesis exactly when it brings the depth back to `0`. Every other parenthesis is kept. So we keep a `'('` if the depth before it is positive, and a `')'` if the depth after it is positive.

### Algorithm

1. Set `depth = 0` and create an empty `res`.
2. For each character `c` in `s`:
    - If `c` is `'('`:
        - If `depth > 0`, append `c` to `res`.
        - Increment `depth`.
    - Otherwise:
        - Decrement `depth`.
        - If `depth > 0`, append `c` to `res`.
3. Return `res` as a string.

::tabs-start

```python
class Solution:
    def removeOuterParentheses(self, s: str) -> str:
        res = []
        depth = 0

        for c in s:
            if c == "(":
                if depth > 0:
                    res.append(c)
                depth += 1
            else:
                depth -= 1
                if depth > 0:
                    res.append(c)

        return "".join(res)
```

```java
public class Solution {
    public String removeOuterParentheses(String s) {
        StringBuilder res = new StringBuilder();
        int depth = 0;

        for (char c : s.toCharArray()) {
            if (c == '(') {
                if (depth > 0) {
                    res.append(c);
                }
                depth++;
            } else {
                depth--;
                if (depth > 0) {
                    res.append(c);
                }
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string removeOuterParentheses(string s) {
        string res;
        int depth = 0;

        for (char c : s) {
            if (c == '(') {
                if (depth > 0) {
                    res += c;
                }
                depth++;
            } else {
                depth--;
                if (depth > 0) {
                    res += c;
                }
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
     * @return {string}
     */
    removeOuterParentheses(s) {
        let res = '';
        let depth = 0;

        for (const c of s) {
            if (c === '(') {
                if (depth > 0) {
                    res += c;
                }
                depth++;
            } else {
                depth--;
                if (depth > 0) {
                    res += c;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string RemoveOuterParentheses(string s) {
        StringBuilder res = new StringBuilder();
        int depth = 0;

        foreach (char c in s) {
            if (c == '(') {
                if (depth > 0) {
                    res.Append(c);
                }
                depth++;
            } else {
                depth--;
                if (depth > 0) {
                    res.Append(c);
                }
            }
        }

        return res.ToString();
    }
}
```

```go
func removeOuterParentheses(s string) string {
    res := []byte{}
    depth := 0

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c == '(' {
            if depth > 0 {
                res = append(res, c)
            }
            depth++
        } else {
            depth--
            if depth > 0 {
                res = append(res, c)
            }
        }
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun removeOuterParentheses(s: String): String {
        val res = StringBuilder()
        var depth = 0

        for (c in s) {
            if (c == '(') {
                if (depth > 0) {
                    res.append(c)
                }
                depth++
            } else {
                depth--
                if (depth > 0) {
                    res.append(c)
                }
            }
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func removeOuterParentheses(_ s: String) -> String {
        var res = ""
        var depth = 0

        for c in s {
            if c == "(" {
                if depth > 0 {
                    res.append(c)
                }
                depth += 1
            } else {
                depth -= 1
                if depth > 0 {
                    res.append(c)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn remove_outer_parentheses(s: String) -> String {
        let mut res = String::new();
        let mut depth = 0;

        for c in s.chars() {
            if c == '(' {
                if depth > 0 {
                    res.push(c);
                }
                depth += 1;
            } else {
                depth -= 1;
                if depth > 0 {
                    res.push(c);
                }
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
     * @return {string}
     */
    removeOuterParentheses(s: string): string {
        let res = '';
        let depth = 0;

        for (const c of s) {
            if (c === '(') {
                if (depth > 0) {
                    res += c;
                }
                depth++;
            } else {
                depth--;
                if (depth > 0) {
                    res += c;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for the output string, and $O(1)$ extra space besides it.

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Updating the Depth at the Wrong Time

For `'('` the check must happen before incrementing the depth, and for `')'` it must happen after decrementing. Mixing the order either keeps the outer `'('` or drops an inner `')'`. Checking `depth > 0` at the right moment is what separates the outer pair from the rest.

### Removing the First and Last Characters of the Whole String

Only the outermost pair of each primitive part is removed, not the first and last character of the entire input. For `"(()())(())"`, the parts are handled separately, which is why the result is `"()()()"` and not `"()())(()"`.

### Forgetting Empty Results

If every primitive part is just `"()"`, as in `"()()"`, nothing remains and the answer is the empty string. Make sure the code does not assume the output has at least one character.
