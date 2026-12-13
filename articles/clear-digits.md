## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Testing whether characters are digits and building strings from mutable character buffers
- **Stack Data Structure** - Using LIFO push and pop operations to pair each digit with the closest remaining letter to its left
- **Two Pointers (Read/Write)** - Compacting a character array in place with a write index and a scanning read index

---

## 1. Brute Force

### Intuition

We can directly simulate the removal rule from left to right on a mutable copy of `s`. Because we delete every digit as soon as we encounter it, all characters before the current index `i` are guaranteed to be remaining letters, so the closest letter to the left of a digit at `i` is always at `i - 1`. Removing both `i - 1` and `i` shifts the rest of the string left by two positions, so decrementing `i` by `1` positions it at the next unread character.

### Algorithm

1. Copy `s` into a mutable character list or string builder `chars` and set `i = 0`.
2. While `i < len(chars)`:
   - If `chars[i]` is a digit, remove the two characters at indices `i - 1` and `i`, then decrement `i` by `1`.
   - Otherwise, increment `i` by `1`.
3. Convert `chars` back to a string and return it.

::tabs-start

```python
class Solution:
    def clearDigits(self, s: str) -> str:
        chars = list(s)
        i = 0
        while i < len(chars):
            if chars[i].isdigit():
                chars.pop(i)
                chars.pop(i - 1)
                i -= 1
            else:
                i += 1
        return "".join(chars)
```

```java
public class Solution {
    public String clearDigits(String s) {
        StringBuilder sb = new StringBuilder(s);
        int i = 0;
        while (i < sb.length()) {
            if (Character.isDigit(sb.charAt(i))) {
                sb.delete(i - 1, i + 1);
                i--;
            } else {
                i++;
            }
        }
        return sb.toString();
    }
}
```

```cpp
class Solution {
public:
    string clearDigits(string s) {
        int i = 0;
        while (i < s.size()) {
            if (isdigit(s[i])) {
                s.erase(i - 1, 2);
                i--;
            } else {
                i++;
            }
        }
        return s;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s) {
        const chars = s.split('');
        let i = 0;
        while (i < chars.length) {
            if (chars[i] >= '0' && chars[i] <= '9') {
                chars.splice(i - 1, 2);
                i--;
            } else {
                i++;
            }
        }
        return chars.join('');
    }
}
```

```csharp
public class Solution {
    public string ClearDigits(string s) {
        var sb = new StringBuilder(s);
        int i = 0;
        while (i < sb.Length) {
            if (char.IsDigit(sb[i])) {
                sb.Remove(i - 1, 2);
                i--;
            } else {
                i++;
            }
        }
        return sb.ToString();
    }
}
```

```go
func clearDigits(s string) string {
    chars := []byte(s)
    i := 0
    for i < len(chars) {
        if chars[i] >= '0' && chars[i] <= '9' {
            chars = append(chars[:i-1], chars[i+1:]...)
            i--
        } else {
            i++
        }
    }
    return string(chars)
}
```

```kotlin
class Solution {
    fun clearDigits(s: String): String {
        val sb = StringBuilder(s)
        var i = 0
        while (i < sb.length) {
            if (sb[i].isDigit()) {
                sb.delete(i - 1, i + 1)
                i--
            } else {
                i++
            }
        }
        return sb.toString()
    }
}
```

```swift
class Solution {
    func clearDigits(_ s: String) -> String {
        var chars = Array(s)
        var i = 0
        while i < chars.count {
            if chars[i].isNumber {
                chars.removeSubrange((i - 1)...i)
                i -= 1
            } else {
                i += 1
            }
        }
        return String(chars)
    }
}
```

```rust
impl Solution {
    pub fn clear_digits(s: String) -> String {
        let mut chars = s.into_bytes();
        let mut i = 0;
        while i < chars.len() {
            if chars[i].is_ascii_digit() {
                chars.drain(i - 1..=i);
                i -= 1;
            } else {
                i += 1;
            }
        }
        String::from_utf8(chars).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s: string): string {
        const chars = s.split('');
        let i = 0;
        while (i < chars.length) {
            if (chars[i] >= '0' && chars[i] <= '9') {
                chars.splice(i - 1, 2);
                i--;
            } else {
                i++;
            }
        }
        return chars.join('');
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

Repeatedly deleting from the middle of an array shifts trailing elements and costs $O(n^2)$ time. Instead, notice that each digit always cancels the most recently seen non-deleted letter to its left—classic last-in, first-out (LIFO) behavior. Using a stack to hold surviving letters lets us push each letter and pop on each digit in $O(1)$ time per character.

### Algorithm

1. Initialize an empty `stack` (list or string builder).
2. Iterate through each character `c` in `s`:
   - If `c` is a digit, pop the top character from `stack`.
   - Otherwise, push `c` onto `stack`.
3. Join the remaining characters in `stack` into a string and return it.

::tabs-start

```python
class Solution:
    def clearDigits(self, s: str) -> str:
        stack = []
        for c in s:
            if c.isdigit():
                stack.pop()
            else:
                stack.append(c)
        return "".join(stack)
```

```java
public class Solution {
    public String clearDigits(String s) {
        StringBuilder stack = new StringBuilder();
        for (char c : s.toCharArray()) {
            if (Character.isDigit(c)) {
                stack.deleteCharAt(stack.length() - 1);
            } else {
                stack.append(c);
            }
        }
        return stack.toString();
    }
}
```

```cpp
class Solution {
public:
    string clearDigits(string s) {
        string stack;
        for (char c : s) {
            if (isdigit(c)) {
                stack.pop_back();
            } else {
                stack.push_back(c);
            }
        }
        return stack;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s) {
        const stack = [];
        for (const c of s) {
            if (c >= '0' && c <= '9') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }
        return stack.join('');
    }
}
```

```csharp
public class Solution {
    public string ClearDigits(string s) {
        var stack = new StringBuilder();
        foreach (char c in s) {
            if (char.IsDigit(c)) {
                stack.Length--;
            } else {
                stack.Append(c);
            }
        }
        return stack.ToString();
    }
}
```

```go
func clearDigits(s string) string {
    stack := []byte{}
    for i := 0; i < len(s); i++ {
        if s[i] >= '0' && s[i] <= '9' {
            stack = stack[:len(stack)-1]
        } else {
            stack = append(stack, s[i])
        }
    }
    return string(stack)
}
```

```kotlin
class Solution {
    fun clearDigits(s: String): String {
        val stack = StringBuilder()
        for (c in s) {
            if (c.isDigit()) {
                stack.deleteCharAt(stack.length - 1)
            } else {
                stack.append(c)
            }
        }
        return stack.toString()
    }
}
```

```swift
class Solution {
    func clearDigits(_ s: String) -> String {
        var stack = [Character]()
        for c in s {
            if c.isNumber {
                stack.removeLast()
            } else {
                stack.append(c)
            }
        }
        return String(stack)
    }
}
```

```rust
impl Solution {
    pub fn clear_digits(s: String) -> String {
        let mut stack = String::new();
        for c in s.chars() {
            if c.is_ascii_digit() {
                stack.pop();
            } else {
                stack.push(c);
            }
        }
        stack
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s: string): string {
        const stack: string[] = [];
        for (const c of s) {
            if (c >= '0' && c <= '9') {
                stack.pop();
            } else {
                stack.push(c);
            }
        }
        return stack.join('');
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

We can simulate the stack directly inside the character buffer without allocating a separate stack structure. A write pointer `w` tracks the top of the logical stack (the current valid length), while a read pointer `r` scans every character from left to right. Seeing a digit simply decrements `w` to discard the last written letter, and seeing a letter writes it at `chars[w]` and advances `w`.

### Algorithm

1. Convert `s` to a mutable character array `chars` (or mutate `s` in place in languages with mutable strings) and set `w = 0`.
2. Iterate `r` from `0` to `len(chars) - 1`:
   - If `chars[r]` is a digit, decrement `w`.
   - Otherwise, set `chars[w] = chars[r]` and increment `w`.
3. Return the prefix of `chars` of length `w` as a string.

::tabs-start

```python
class Solution:
    def clearDigits(self, s: str) -> str:
        chars = list(s)
        w = 0
        for r in range(len(chars)):
            if chars[r].isdigit():
                w -= 1
            else:
                chars[w] = chars[r]
                w += 1
        return "".join(chars[:w])
```

```java
public class Solution {
    public String clearDigits(String s) {
        char[] chars = s.toCharArray();
        int w = 0;
        for (int r = 0; r < chars.length; r++) {
            if (Character.isDigit(chars[r])) {
                w--;
            } else {
                chars[w++] = chars[r];
            }
        }
        return new String(chars, 0, w);
    }
}
```

```cpp
class Solution {
public:
    string clearDigits(string s) {
        int w = 0;
        for (int r = 0; r < s.size(); r++) {
            if (isdigit(s[r])) {
                w--;
            } else {
                s[w++] = s[r];
            }
        }
        s.resize(w);
        return s;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s) {
        const chars = s.split('');
        let w = 0;
        for (let r = 0; r < chars.length; r++) {
            if (chars[r] >= '0' && chars[r] <= '9') {
                w--;
            } else {
                chars[w++] = chars[r];
            }
        }
        return chars.slice(0, w).join('');
    }
}
```

```csharp
public class Solution {
    public string ClearDigits(string s) {
        char[] chars = s.ToCharArray();
        int w = 0;
        for (int r = 0; r < chars.Length; r++) {
            if (char.IsDigit(chars[r])) {
                w--;
            } else {
                chars[w++] = chars[r];
            }
        }
        return new string(chars, 0, w);
    }
}
```

```go
func clearDigits(s string) string {
    chars := []byte(s)
    w := 0
    for r := 0; r < len(chars); r++ {
        if chars[r] >= '0' && chars[r] <= '9' {
            w--
        } else {
            chars[w] = chars[r]
            w++
        }
    }
    return string(chars[:w])
}
```

```kotlin
class Solution {
    fun clearDigits(s: String): String {
        val chars = s.toCharArray()
        var w = 0
        for (r in chars.indices) {
            if (chars[r].isDigit()) {
                w--
            } else {
                chars[w++] = chars[r]
            }
        }
        return String(chars, 0, w)
    }
}
```

```swift
class Solution {
    func clearDigits(_ s: String) -> String {
        var chars = Array(s)
        var w = 0
        for r in 0..<chars.count {
            if chars[r].isNumber {
                w -= 1
            } else {
                chars[w] = chars[r]
                w += 1
            }
        }
        return String(chars[0..<w])
    }
}
```

```rust
impl Solution {
    pub fn clear_digits(s: String) -> String {
        let mut chars = s.into_bytes();
        let mut w = 0;
        for r in 0..chars.len() {
            if chars[r].is_ascii_digit() {
                w -= 1;
            } else {
                chars[w] = chars[r];
                w += 1;
            }
        }
        chars.truncate(w);
        String::from_utf8(chars).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    clearDigits(s: string): string {
        const chars = s.split('');
        let w = 0;
        for (let r = 0; r < chars.length; r++) {
            if (chars[r] >= '0' && chars[r] <= '9') {
                w--;
            } else {
                chars[w++] = chars[r];
            }
        }
        return chars.slice(0, w).join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the language.

---

## Common Pitfalls

### Adjusting the Index Wrong After In-Place Deletion

In the brute-force simulation, deleting indices `i - 1` and `i` shifts the character that was at `i + 1` down to `i - 1`. If you leave `i` unchanged or increment it instead of setting `i -= 1`, you skip over characters right after each digit.

### Repeated String Concatenation Inside the Loop

In languages with immutable strings, appending or slicing strings on every iteration copies the entire accumulated string and turns an $O(n)$ stack solution into $O(n^2)$. Collect characters in a list, `StringBuilder`, or byte slice and construct the final string once at the end.

### Forgetting to Truncate the Buffer in the Two-Pointer Solution

Decrementing `w` logically removes characters but leaves stale bytes at indices `>= w` in the array. Always slice or resize the buffer to `[0, w)` before returning the result.
