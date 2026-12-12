## 1. Brute Force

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
