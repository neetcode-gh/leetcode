## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Searching, replacing, or converting strings into mutable character arrays.
- **Stack (LIFO)** - Maintaining surviving characters and canceling adjacent matching pairs in a single linear pass.
- **Two Pointers (Read/Write Pointers)** - Simulating a stack in place by compacting unremoved characters at the front of a mutable buffer.

---

## 1. Brute Force

### Intuition

Deleting `"AB"` or `"CD"` joins the characters on either side, which can create new removable pairs (for example, `"ACDB"` becomes `"AB"` and then `""`). Because `"AB"` and `"CD"` share no characters and cannot overlap, the order of removals does not affect the final length. We can repeatedly remove occurrences of `"AB"` and `"CD"` until neither substring remains in `s`.

### Algorithm

1. Loop while `s` still contains `"AB"` or `"CD"`.
2. Remove occurrences of `"AB"` and `"CD"` from `s` (either replacing all occurrences in each pass or erasing one found occurrence at a time).
3. Once neither substring is present, return the remaining length of `s`.

::tabs-start

```python
class Solution:
    def minLength(self, s: str) -> int:
        while "AB" in s or "CD" in s:
            s = s.replace("AB", "").replace("CD", "")
        return len(s)
```

```java
public class Solution {
    public int minLength(String s) {
        while (s.contains("AB") || s.contains("CD")) {
            s = s.replace("AB", "").replace("CD", "");
        }
        return s.length();
    }
}
```

```cpp
class Solution {
public:
    int minLength(string s) {
        while (true) {
            size_t pos = s.find("AB");
            if (pos == string::npos) {
                pos = s.find("CD");
            }
            if (pos == string::npos) {
                break;
            }
            s.erase(pos, 2);
        }
        return s.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minLength(s) {
        while (s.includes('AB') || s.includes('CD')) {
            s = s.split('AB').join('').split('CD').join('');
        }
        return s.length;
    }
}
```

```csharp
public class Solution {
    public int MinLength(string s) {
        while (s.Contains("AB") || s.Contains("CD")) {
            s = s.Replace("AB", "").Replace("CD", "");
        }
        return s.Length;
    }
}
```

```go
func minLength(s string) int {
    for strings.Contains(s, "AB") || strings.Contains(s, "CD") {
        s = strings.ReplaceAll(s, "AB", "")
        s = strings.ReplaceAll(s, "CD", "")
    }
    return len(s)
}
```

```kotlin
class Solution {
    fun minLength(s: String): Int {
        var str = s
        while (str.contains("AB") || str.contains("CD")) {
            str = str.replace("AB", "").replace("CD", "")
        }
        return str.length
    }
}
```

```swift
class Solution {
    func minLength(_ s: String) -> Int {
        var str = s
        while str.contains("AB") || str.contains("CD") {
            str = str.replacingOccurrences(of: "AB", with: "")
            str = str.replacingOccurrences(of: "CD", with: "")
        }
        return str.count
    }
}
```

```rust
impl Solution {
    pub fn min_length(s: String) -> i32 {
        let mut s = s;
        while s.contains("AB") || s.contains("CD") {
            s = s.replace("AB", "").replace("CD", "");
        }
        s.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minLength(s: string): number {
        while (s.includes('AB') || s.includes('CD')) {
            s = s.split('AB').join('').split('CD').join('');
        }
        return s.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n)$

---

## 2. Stack

### Intuition

Repeatedly rescanning the entire string is unnecessary because a newly formed `"AB"` or `"CD"` can only appear at the boundary where a removal just occurred. A stack tracks the remaining prefix of characters seen so far: whenever the current character pairs with the top of the stack to form `"AB"` or `"CD"`, popping cancels both characters and immediately exposes the previous surviving character for the next step.

### Algorithm

1. Initialize an empty `stack` to hold characters that have not been removed.
2. Iterate through each character `c` in `s`:
    - If `stack` is non-empty and the top character followed by `c` forms `"AB"` or `"CD"`, pop the top character from `stack`.
    - Otherwise, push `c` onto `stack`.
3. Return the size of `stack`.

::tabs-start

```python
class Solution:
    def minLength(self, s: str) -> int:
        stack = []
        for c in s:
            if stack and (
                (stack[-1] == "A" and c == "B") or
                (stack[-1] == "C" and c == "D")
            ):
                stack.pop()
            else:
                stack.append(c)
        return len(stack)
```

```java
public class Solution {
    public int minLength(String s) {
        Stack<Character> stack = new Stack<>();
        for (char c : s.toCharArray()) {
            if (!stack.isEmpty() &&
                ((stack.peek() == 'A' && c == 'B') ||
                 (stack.peek() == 'C' && c == 'D'))) {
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
    int minLength(string s) {
        stack<char> stack;
        for (char c : s) {
            if (!stack.empty() &&
                ((stack.top() == 'A' && c == 'B') ||
                 (stack.top() == 'C' && c == 'D'))) {
                stack.pop();
            } else {
                stack.push(c);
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
    minLength(s) {
        const stack = [];
        for (const c of s) {
            const top = stack[stack.length - 1];
            if ((top === 'A' && c === 'B') || (top === 'C' && c === 'D')) {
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
    public int MinLength(string s) {
        var stack = new Stack<char>();
        foreach (char c in s) {
            if (stack.Count > 0 &&
                ((stack.Peek() == 'A' && c == 'B') ||
                 (stack.Peek() == 'C' && c == 'D'))) {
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
func minLength(s string) int {
    stack := []byte{}
    for i := 0; i < len(s); i++ {
        c := s[i]
        n := len(stack)
        if n > 0 && ((stack[n-1] == 'A' && c == 'B') || (stack[n-1] == 'C' && c == 'D')) {
            stack = stack[:n-1]
        } else {
            stack = append(stack, c)
        }
    }
    return len(stack)
}
```

```kotlin
class Solution {
    fun minLength(s: String): Int {
        val stack = mutableListOf<Char>()
        for (c in s) {
            val top = stack.lastOrNull()
            if ((top == 'A' && c == 'B') || (top == 'C' && c == 'D')) {
                stack.removeAt(stack.size - 1)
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
    func minLength(_ s: String) -> Int {
        var stack = [Character]()
        for c in s {
            let top = stack.last
            if (top == "A" && c == "B") || (top == "C" && c == "D") {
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
    pub fn min_length(s: String) -> i32 {
        let mut stack: Vec<u8> = Vec::new();
        for c in s.bytes() {
            match stack.last() {
                Some(&b'A') if c == b'B' => {
                    stack.pop();
                }
                Some(&b'C') if c == b'D' => {
                    stack.pop();
                }
                _ => stack.push(c),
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
    minLength(s: string): number {
        const stack: string[] = [];
        for (const c of s) {
            const top = stack[stack.length - 1];
            if ((top === 'A' && c === 'B') || (top === 'C' && c === 'D')) {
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

---

## 3. Two Pointers

### Intuition

We can simulate the exact same stack behavior inside a character buffer using a read pointer `r` and a write pointer `w`. The prefix `chars[0..w - 1]` serves as the stack, with `w` representing its length. Writing `chars[r]` to `chars[w]` lets us check the last two characters `chars[w - 1]` and `chars[w]`, and decrementing `w` pops the matched pair in $O(1)$ time without allocating a separate stack (achieving $O(1)$ extra space when strings are mutable, as in C++).

### Algorithm

1. Convert `s` into a mutable character array `chars` (or mutate `s` in place in C++) and initialize the write pointer `w = 0`.
2. For each read index `r` from `0` to `len(chars) - 1`:
    - Write `chars[w] = chars[r]`.
    - If `w > 0` and `(chars[w - 1], chars[w])` is `('A', 'B')` or `('C', 'D')`, decrement `w` to remove both characters.
    - Otherwise, increment `w` to keep the newly written character.
3. Return `w`, the length of the reduced string.

::tabs-start

```python
class Solution:
    def minLength(self, s: str) -> int:
        chars = list(s)
        w = 0
        for r in range(len(chars)):
            chars[w] = chars[r]
            if w > 0 and (
                (chars[w - 1] == "A" and chars[w] == "B") or
                (chars[w - 1] == "C" and chars[w] == "D")
            ):
                w -= 1
            else:
                w += 1
        return w
```

```java
public class Solution {
    public int minLength(String s) {
        char[] chars = s.toCharArray();
        int w = 0;
        for (int r = 0; r < chars.length; r++) {
            chars[w] = chars[r];
            if (w > 0 &&
                ((chars[w - 1] == 'A' && chars[w] == 'B') ||
                 (chars[w - 1] == 'C' && chars[w] == 'D'))) {
                w--;
            } else {
                w++;
            }
        }
        return w;
    }
}
```

```cpp
class Solution {
public:
    int minLength(string s) {
        int w = 0;
        for (int r = 0; r < s.size(); r++) {
            s[w] = s[r];
            if (w > 0 &&
                ((s[w - 1] == 'A' && s[w] == 'B') ||
                 (s[w - 1] == 'C' && s[w] == 'D'))) {
                w--;
            } else {
                w++;
            }
        }
        return w;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minLength(s) {
        const chars = s.split('');
        let w = 0;
        for (let r = 0; r < chars.length; r++) {
            chars[w] = chars[r];
            if (
                w > 0 &&
                ((chars[w - 1] === 'A' && chars[w] === 'B') ||
                    (chars[w - 1] === 'C' && chars[w] === 'D'))
            ) {
                w--;
            } else {
                w++;
            }
        }
        return w;
    }
}
```

```csharp
public class Solution {
    public int MinLength(string s) {
        char[] chars = s.ToCharArray();
        int w = 0;
        for (int r = 0; r < chars.Length; r++) {
            chars[w] = chars[r];
            if (w > 0 &&
                ((chars[w - 1] == 'A' && chars[w] == 'B') ||
                 (chars[w - 1] == 'C' && chars[w] == 'D'))) {
                w--;
            } else {
                w++;
            }
        }
        return w;
    }
}
```

```go
func minLength(s string) int {
    chars := []byte(s)
    w := 0
    for r := 0; r < len(chars); r++ {
        chars[w] = chars[r]
        if w > 0 && ((chars[w-1] == 'A' && chars[w] == 'B') || (chars[w-1] == 'C' && chars[w] == 'D')) {
            w--
        } else {
            w++
        }
    }
    return w
}
```

```kotlin
class Solution {
    fun minLength(s: String): Int {
        val chars = s.toCharArray()
        var w = 0
        for (r in chars.indices) {
            chars[w] = chars[r]
            if (w > 0 &&
                ((chars[w - 1] == 'A' && chars[w] == 'B') ||
                 (chars[w - 1] == 'C' && chars[w] == 'D'))) {
                w--
            } else {
                w++
            }
        }
        return w
    }
}
```

```swift
class Solution {
    func minLength(_ s: String) -> Int {
        var chars = Array(s)
        var w = 0
        for r in 0..<chars.count {
            chars[w] = chars[r]
            if w > 0 &&
                ((chars[w - 1] == "A" && chars[w] == "B") ||
                 (chars[w - 1] == "C" && chars[w] == "D")) {
                w -= 1
            } else {
                w += 1
            }
        }
        return w
    }
}
```

```rust
impl Solution {
    pub fn min_length(s: String) -> i32 {
        let mut chars = s.into_bytes();
        let mut w = 0;
        for r in 0..chars.len() {
            chars[w] = chars[r];
            if w > 0
                && ((chars[w - 1] == b'A' && chars[w] == b'B')
                    || (chars[w - 1] == b'C' && chars[w] == b'D'))
            {
                w -= 1;
            } else {
                w += 1;
            }
        }
        w as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minLength(s: string): number {
        const chars = s.split('');
        let w = 0;
        for (let r = 0; r < chars.length; r++) {
            chars[w] = chars[r];
            if (
                w > 0 &&
                ((chars[w - 1] === 'A' && chars[w] === 'B') ||
                    (chars[w - 1] === 'C' && chars[w] === 'D'))
            ) {
                w--;
            } else {
                w++;
            }
        }
        return w;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the language.

---

## Common Pitfalls

### Performing Only a Single Pass of Replacements

Scanning `s` once to strip `"AB"` and `"CD"` misses cascading pairs formed after characters collapse together, such as `"ACDB"` or `"AABB"`. Either repeat replacements until the string stops changing, or use a stack/write pointer so newly adjacent characters are checked immediately.

### Removing Reversed Pairs (`"BA"` or `"DC"`)

Only `"AB"` and `"CD"` in that exact order may be deleted; `"BA"` and `"DC"` cannot be removed. Always verify that the previous surviving character (stack top or `chars[w - 1]`) is `'A'` when the current character is `'B'`, or `'C'` when the current character is `'D'`.

### Accessing the Stack Top or `chars[w - 1]` When Empty

Checking the previous character without guarding against an empty stack or `w == 0` causes an out-of-bounds error or exception on the first character or right after the prefix becomes empty. Always check `!stack.isEmpty()` or `w > 0` before inspecting the previous character.
