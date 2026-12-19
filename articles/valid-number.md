## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Parsing** - Walking through a string character by character and classifying each one
- **Edge Case Analysis** - Spotting inputs such as `"."`, `".e3"` and `"7e"` that look valid but are not
- **Finite State Machines** - Modeling a pattern as states and transitions, which is how the last approach is built

---

## 1. Split Into Mantissa and Exponent

### Intuition

The definition of a valid number has two parts: a mantissa, and an optional exponent that starts at an `'e'` or `'E'`. So we can mirror it directly. Find the first `'e'` or `'E'`. Everything before it (or the whole string if there is none) must be a valid mantissa, and everything after it must be a valid exponent.

Both parts share the same shape: an optional sign, followed by digits. The mantissa may also contain one dot, and the exponent may not. In either case there must be at least one digit. That one rule rejects `"."`, `"+."` and `".e3"`, while still accepting `"4."` and `".25"`.

A second `'e'` ends up inside the exponent part, where it is neither a digit nor allowed, so it is rejected automatically.

### Algorithm

1. Find the index `idx` of the first `'e'` or `'E'`, or `-1` if there is none.
2. Let the mantissa be `s[0..idx)` (or all of `s` if `idx == -1`) and check it with `valid(part, allowDot = true)`.
3. If `idx == -1`, return the result of the mantissa check.
4. Otherwise, check `s[idx + 1..]` with `valid(part, allowDot = false)`.
5. `valid(part, allowDot)`:
    - Skip one leading `'+'` or `'-'`.
    - For each remaining character, count digits. Allow a single `'.'` only when `allowDot` is true. Any other character returns `false`.
    - Return `true` only if at least one digit was seen.

::tabs-start

```python
class Solution:
    def isNumber(self, s: str) -> bool:
        idx = -1
        for i, c in enumerate(s):
            if c == 'e' or c == 'E':
                idx = i
                break

        if idx == -1:
            return self.valid(s, True)
        return self.valid(s[:idx], True) and self.valid(s[idx + 1:], False)

    def valid(self, part: str, allow_dot: bool) -> bool:
        i = 0
        if i < len(part) and (part[i] == '+' or part[i] == '-'):
            i += 1

        digits = 0
        dots = 0
        while i < len(part):
            c = part[i]
            if '0' <= c <= '9':
                digits += 1
            elif c == '.' and allow_dot and dots == 0:
                dots += 1
            else:
                return False
            i += 1

        return digits > 0
```

```java
public class Solution {
    public boolean isNumber(String s) {
        int idx = -1;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c == 'e' || c == 'E') {
                idx = i;
                break;
            }
        }

        if (idx == -1) {
            return valid(s, true);
        }
        return valid(s.substring(0, idx), true) && valid(s.substring(idx + 1), false);
    }

    private boolean valid(String part, boolean allowDot) {
        int i = 0;
        if (i < part.length() && (part.charAt(i) == '+' || part.charAt(i) == '-')) {
            i++;
        }

        int digits = 0;
        int dots = 0;
        for (; i < part.length(); i++) {
            char c = part.charAt(i);
            if (c >= '0' && c <= '9') {
                digits++;
            } else if (c == '.' && allowDot && dots == 0) {
                dots++;
            } else {
                return false;
            }
        }

        return digits > 0;
    }
}
```

```cpp
class Solution {
public:
    bool isNumber(string s) {
        int idx = -1;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == 'e' || s[i] == 'E') {
                idx = i;
                break;
            }
        }

        if (idx == -1) {
            return valid(s, true);
        }
        return valid(s.substr(0, idx), true) && valid(s.substr(idx + 1), false);
    }

private:
    bool valid(const string& part, bool allowDot) {
        int i = 0;
        if (i < (int)part.size() && (part[i] == '+' || part[i] == '-')) {
            i++;
        }

        int digits = 0;
        int dots = 0;
        for (; i < (int)part.size(); i++) {
            char c = part[i];
            if (c >= '0' && c <= '9') {
                digits++;
            } else if (c == '.' && allowDot && dots == 0) {
                dots++;
            } else {
                return false;
            }
        }

        return digits > 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s) {
        let idx = -1;
        for (let i = 0; i < s.length; i++) {
            if (s[i] === 'e' || s[i] === 'E') {
                idx = i;
                break;
            }
        }

        if (idx === -1) {
            return this.valid(s, true);
        }
        return this.valid(s.slice(0, idx), true) && this.valid(s.slice(idx + 1), false);
    }

    /**
     * @param {string} part
     * @param {boolean} allowDot
     * @return {boolean}
     */
    valid(part, allowDot) {
        let i = 0;
        if (i < part.length && (part[i] === '+' || part[i] === '-')) {
            i++;
        }

        let digits = 0;
        let dots = 0;
        for (; i < part.length; i++) {
            const c = part[i];
            if (c >= '0' && c <= '9') {
                digits++;
            } else if (c === '.' && allowDot && dots === 0) {
                dots++;
            } else {
                return false;
            }
        }

        return digits > 0;
    }
}
```

```csharp
public class Solution {
    public bool IsNumber(string s) {
        int idx = -1;
        for (int i = 0; i < s.Length; i++) {
            if (s[i] == 'e' || s[i] == 'E') {
                idx = i;
                break;
            }
        }

        if (idx == -1) {
            return Valid(s, true);
        }
        return Valid(s.Substring(0, idx), true) && Valid(s.Substring(idx + 1), false);
    }

    private bool Valid(string part, bool allowDot) {
        int i = 0;
        if (i < part.Length && (part[i] == '+' || part[i] == '-')) {
            i++;
        }

        int digits = 0;
        int dots = 0;
        for (; i < part.Length; i++) {
            char c = part[i];
            if (c >= '0' && c <= '9') {
                digits++;
            } else if (c == '.' && allowDot && dots == 0) {
                dots++;
            } else {
                return false;
            }
        }

        return digits > 0;
    }
}
```

```go
func isNumber(s string) bool {
    idx := -1
    for i := 0; i < len(s); i++ {
        if s[i] == 'e' || s[i] == 'E' {
            idx = i
            break
        }
    }

    if idx == -1 {
        return valid(s, true)
    }
    return valid(s[:idx], true) && valid(s[idx+1:], false)
}

func valid(part string, allowDot bool) bool {
    i := 0
    if i < len(part) && (part[i] == '+' || part[i] == '-') {
        i++
    }

    digits, dots := 0, 0
    for ; i < len(part); i++ {
        c := part[i]
        if c >= '0' && c <= '9' {
            digits++
        } else if c == '.' && allowDot && dots == 0 {
            dots++
        } else {
            return false
        }
    }

    return digits > 0
}
```

```kotlin
class Solution {
    fun isNumber(s: String): Boolean {
        var idx = -1
        for (i in s.indices) {
            if (s[i] == 'e' || s[i] == 'E') {
                idx = i
                break
            }
        }

        if (idx == -1) {
            return valid(s, true)
        }
        return valid(s.substring(0, idx), true) && valid(s.substring(idx + 1), false)
    }

    private fun valid(part: String, allowDot: Boolean): Boolean {
        var i = 0
        if (i < part.length && (part[i] == '+' || part[i] == '-')) {
            i++
        }

        var digits = 0
        var dots = 0
        while (i < part.length) {
            val c = part[i]
            if (c in '0'..'9') {
                digits++
            } else if (c == '.' && allowDot && dots == 0) {
                dots++
            } else {
                return false
            }
            i++
        }

        return digits > 0
    }
}
```

```swift
class Solution {
    func isNumber(_ s: String) -> Bool {
        let chars = Array(s)
        var idx = -1
        for i in 0..<chars.count {
            if chars[i] == "e" || chars[i] == "E" {
                idx = i
                break
            }
        }

        if idx == -1 {
            return valid(chars[...], true)
        }
        return valid(chars[..<idx], true) && valid(chars[(idx + 1)...], false)
    }

    private func valid(_ part: ArraySlice<Character>, _ allowDot: Bool) -> Bool {
        var i = part.startIndex
        if i < part.endIndex && (part[i] == "+" || part[i] == "-") {
            i += 1
        }

        var digits = 0
        var dots = 0
        while i < part.endIndex {
            let c = part[i]
            if c >= "0" && c <= "9" {
                digits += 1
            } else if c == "." && allowDot && dots == 0 {
                dots += 1
            } else {
                return false
            }
            i += 1
        }

        return digits > 0
    }
}
```

```rust
impl Solution {
    pub fn is_number(s: String) -> bool {
        let b = s.as_bytes();
        let idx = b.iter().position(|&c| c == b'e' || c == b'E');

        match idx {
            None => Self::valid(b, true),
            Some(i) => Self::valid(&b[..i], true) && Self::valid(&b[i + 1..], false),
        }
    }

    fn valid(part: &[u8], allow_dot: bool) -> bool {
        let mut i = 0;
        if i < part.len() && (part[i] == b'+' || part[i] == b'-') {
            i += 1;
        }

        let mut digits = 0;
        let mut dots = 0;
        while i < part.len() {
            let c = part[i];
            if c.is_ascii_digit() {
                digits += 1;
            } else if c == b'.' && allow_dot && dots == 0 {
                dots += 1;
            } else {
                return false;
            }
            i += 1;
        }

        digits > 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s: string): boolean {
        let idx = -1;
        for (let i = 0; i < s.length; i++) {
            if (s[i] === 'e' || s[i] === 'E') {
                idx = i;
                break;
            }
        }

        if (idx === -1) {
            return this.valid(s, true);
        }
        return this.valid(s.slice(0, idx), true) && this.valid(s.slice(idx + 1), false);
    }

    /**
     * @param {string} part
     * @param {boolean} allowDot
     * @return {boolean}
     */
    valid(part: string, allowDot: boolean): boolean {
        let i = 0;
        if (i < part.length && (part[i] === '+' || part[i] === '-')) {
            i++;
        }

        let digits = 0;
        let dots = 0;
        for (; i < part.length; i++) {
            const c = part[i];
            if (c >= '0' && c <= '9') {
                digits++;
            } else if (c === '.' && allowDot && dots === 0) {
                dots++;
            } else {
                return false;
            }
        }

        return digits > 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Single Pass with Flags

### Intuition

We can validate the string in one scan by remembering only what we have seen so far. Three flags are enough: whether a digit has been seen in the current part, whether a dot has been seen, and whether the exponent has started.

Each character has a rule:

- A digit sets `seenDigit`.
- A sign is only allowed at the very start, or right after an `'e'` or `'E'`.
- An `'e'` or `'E'` is only allowed once, and only if a digit came before it. It starts the exponent, so we reset `seenDigit` because the exponent needs its own digit.
- A dot is only allowed once, and never inside the exponent.
- Anything else is invalid.

At the end the string is valid only if the last part had a digit, which rejects `"7e"`, `"."` and `"6e+"`.

### Algorithm

1. Initialize `seenDigit`, `seenDot` and `seenExp` to `false`.
2. For each index `i` and character `c`:
    - If `c` is a digit, set `seenDigit = true`.
    - If `c` is `'+'` or `'-'`, return `false` unless `i == 0` or the previous character is `'e'` or `'E'`.
    - If `c` is `'e'` or `'E'`, return `false` if `seenExp` or not `seenDigit`. Otherwise set `seenExp = true` and `seenDigit = false`.
    - If `c` is `'.'`, return `false` if `seenDot` or `seenExp`. Otherwise set `seenDot = true`.
    - For any other character, return `false`.
3. Return `seenDigit`.

::tabs-start

```python
class Solution:
    def isNumber(self, s: str) -> bool:
        seen_digit = seen_dot = seen_exp = False

        for i, c in enumerate(s):
            if '0' <= c <= '9':
                seen_digit = True
            elif c == '+' or c == '-':
                if i > 0 and s[i - 1] != 'e' and s[i - 1] != 'E':
                    return False
            elif c == 'e' or c == 'E':
                if seen_exp or not seen_digit:
                    return False
                seen_exp = True
                seen_digit = False
            elif c == '.':
                if seen_dot or seen_exp:
                    return False
                seen_dot = True
            else:
                return False

        return seen_digit
```

```java
public class Solution {
    public boolean isNumber(String s) {
        boolean seenDigit = false, seenDot = false, seenExp = false;

        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= '0' && c <= '9') {
                seenDigit = true;
            } else if (c == '+' || c == '-') {
                if (i > 0 && s.charAt(i - 1) != 'e' && s.charAt(i - 1) != 'E') {
                    return false;
                }
            } else if (c == 'e' || c == 'E') {
                if (seenExp || !seenDigit) {
                    return false;
                }
                seenExp = true;
                seenDigit = false;
            } else if (c == '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } else {
                return false;
            }
        }

        return seenDigit;
    }
}
```

```cpp
class Solution {
public:
    bool isNumber(string s) {
        bool seenDigit = false, seenDot = false, seenExp = false;

        for (int i = 0; i < (int)s.size(); i++) {
            char c = s[i];
            if (c >= '0' && c <= '9') {
                seenDigit = true;
            } else if (c == '+' || c == '-') {
                if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') {
                    return false;
                }
            } else if (c == 'e' || c == 'E') {
                if (seenExp || !seenDigit) {
                    return false;
                }
                seenExp = true;
                seenDigit = false;
            } else if (c == '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } else {
                return false;
            }
        }

        return seenDigit;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s) {
        let seenDigit = false, seenDot = false, seenExp = false;

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            if (c >= '0' && c <= '9') {
                seenDigit = true;
            } else if (c === '+' || c === '-') {
                if (i > 0 && s[i - 1] !== 'e' && s[i - 1] !== 'E') {
                    return false;
                }
            } else if (c === 'e' || c === 'E') {
                if (seenExp || !seenDigit) {
                    return false;
                }
                seenExp = true;
                seenDigit = false;
            } else if (c === '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } else {
                return false;
            }
        }

        return seenDigit;
    }
}
```

```csharp
public class Solution {
    public bool IsNumber(string s) {
        bool seenDigit = false, seenDot = false, seenExp = false;

        for (int i = 0; i < s.Length; i++) {
            char c = s[i];
            if (c >= '0' && c <= '9') {
                seenDigit = true;
            } else if (c == '+' || c == '-') {
                if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') {
                    return false;
                }
            } else if (c == 'e' || c == 'E') {
                if (seenExp || !seenDigit) {
                    return false;
                }
                seenExp = true;
                seenDigit = false;
            } else if (c == '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } else {
                return false;
            }
        }

        return seenDigit;
    }
}
```

```go
func isNumber(s string) bool {
    seenDigit, seenDot, seenExp := false, false, false

    for i := 0; i < len(s); i++ {
        c := s[i]
        if c >= '0' && c <= '9' {
            seenDigit = true
        } else if c == '+' || c == '-' {
            if i > 0 && s[i-1] != 'e' && s[i-1] != 'E' {
                return false
            }
        } else if c == 'e' || c == 'E' {
            if seenExp || !seenDigit {
                return false
            }
            seenExp = true
            seenDigit = false
        } else if c == '.' {
            if seenDot || seenExp {
                return false
            }
            seenDot = true
        } else {
            return false
        }
    }

    return seenDigit
}
```

```kotlin
class Solution {
    fun isNumber(s: String): Boolean {
        var seenDigit = false
        var seenDot = false
        var seenExp = false

        for (i in s.indices) {
            val c = s[i]
            if (c in '0'..'9') {
                seenDigit = true
            } else if (c == '+' || c == '-') {
                if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') {
                    return false
                }
            } else if (c == 'e' || c == 'E') {
                if (seenExp || !seenDigit) {
                    return false
                }
                seenExp = true
                seenDigit = false
            } else if (c == '.') {
                if (seenDot || seenExp) {
                    return false
                }
                seenDot = true
            } else {
                return false
            }
        }

        return seenDigit
    }
}
```

```swift
class Solution {
    func isNumber(_ s: String) -> Bool {
        let chars = Array(s)
        var seenDigit = false
        var seenDot = false
        var seenExp = false

        for i in 0..<chars.count {
            let c = chars[i]
            if c >= "0" && c <= "9" {
                seenDigit = true
            } else if c == "+" || c == "-" {
                if i > 0 && chars[i - 1] != "e" && chars[i - 1] != "E" {
                    return false
                }
            } else if c == "e" || c == "E" {
                if seenExp || !seenDigit {
                    return false
                }
                seenExp = true
                seenDigit = false
            } else if c == "." {
                if seenDot || seenExp {
                    return false
                }
                seenDot = true
            } else {
                return false
            }
        }

        return seenDigit
    }
}
```

```rust
impl Solution {
    pub fn is_number(s: String) -> bool {
        let b = s.as_bytes();
        let mut seen_digit = false;
        let mut seen_dot = false;
        let mut seen_exp = false;

        for i in 0..b.len() {
            let c = b[i];
            if c.is_ascii_digit() {
                seen_digit = true;
            } else if c == b'+' || c == b'-' {
                if i > 0 && b[i - 1] != b'e' && b[i - 1] != b'E' {
                    return false;
                }
            } else if c == b'e' || c == b'E' {
                if seen_exp || !seen_digit {
                    return false;
                }
                seen_exp = true;
                seen_digit = false;
            } else if c == b'.' {
                if seen_dot || seen_exp {
                    return false;
                }
                seen_dot = true;
            } else {
                return false;
            }
        }

        seen_digit
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s: string): boolean {
        let seenDigit = false, seenDot = false, seenExp = false;

        for (let i = 0; i < s.length; i++) {
            const c = s[i];
            if (c >= '0' && c <= '9') {
                seenDigit = true;
            } else if (c === '+' || c === '-') {
                if (i > 0 && s[i - 1] !== 'e' && s[i - 1] !== 'E') {
                    return false;
                }
            } else if (c === 'e' || c === 'E') {
                if (seenExp || !seenDigit) {
                    return false;
                }
                seenExp = true;
                seenDigit = false;
            } else if (c === '.') {
                if (seenDot || seenExp) {
                    return false;
                }
                seenDot = true;
            } else {
                return false;
            }
        }

        return seenDigit;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## 3. Finite State Machine

### Intuition

A valid number follows a fixed pattern, so we can describe it as a state machine and let a transition table decide every step. Each character belongs to one of four classes: digit, sign, dot or exponent letter. From each state, only some classes are allowed.

The states are:

- `0`: start
- `1`: sign before the mantissa
- `2`: digits before any dot (accepting)
- `3`: dot after digits, as in `"4."` (accepting)
- `4`: dot with no digits before it, which still needs a digit
- `5`: digits after the dot (accepting)
- `6`: the `'e'` or `'E'`
- `7`: sign after the exponent letter
- `8`: digits of the exponent (accepting)

If a character has no transition, or is not in any class, the string is invalid. After the last character, the string is valid only if we end in an accepting state.

### Algorithm

1. Build a table `trans[state][class]` with `-1` for forbidden moves. The classes are `0` digit, `1` sign, `2` dot and `3` exponent letter.
2. Start in state `0`.
3. For each character, find its class. If it has none, return `false`.
4. Move to `trans[state][class]`. If it is `-1`, return `false`.
5. After the last character, return `true` if the state is `2`, `3`, `5` or `8`.

::tabs-start

```python
class Solution:
    def isNumber(self, s: str) -> bool:
        trans = [
            [2, 1, 4, -1],
            [2, -1, 4, -1],
            [2, -1, 3, 6],
            [5, -1, -1, 6],
            [5, -1, -1, -1],
            [5, -1, -1, 6],
            [8, 7, -1, -1],
            [8, -1, -1, -1],
            [8, -1, -1, -1],
        ]
        state = 0

        for c in s:
            if '0' <= c <= '9':
                cls = 0
            elif c == '+' or c == '-':
                cls = 1
            elif c == '.':
                cls = 2
            elif c == 'e' or c == 'E':
                cls = 3
            else:
                return False

            state = trans[state][cls]
            if state == -1:
                return False

        return state in (2, 3, 5, 8)
```

```java
public class Solution {
    public boolean isNumber(String s) {
        int[][] trans = {
            {2, 1, 4, -1},
            {2, -1, 4, -1},
            {2, -1, 3, 6},
            {5, -1, -1, 6},
            {5, -1, -1, -1},
            {5, -1, -1, 6},
            {8, 7, -1, -1},
            {8, -1, -1, -1},
            {8, -1, -1, -1}
        };
        int state = 0;

        for (char c : s.toCharArray()) {
            int cls;
            if (c >= '0' && c <= '9') {
                cls = 0;
            } else if (c == '+' || c == '-') {
                cls = 1;
            } else if (c == '.') {
                cls = 2;
            } else if (c == 'e' || c == 'E') {
                cls = 3;
            } else {
                return false;
            }

            state = trans[state][cls];
            if (state == -1) {
                return false;
            }
        }

        return state == 2 || state == 3 || state == 5 || state == 8;
    }
}
```

```cpp
class Solution {
public:
    bool isNumber(string s) {
        int trans[9][4] = {
            {2, 1, 4, -1},
            {2, -1, 4, -1},
            {2, -1, 3, 6},
            {5, -1, -1, 6},
            {5, -1, -1, -1},
            {5, -1, -1, 6},
            {8, 7, -1, -1},
            {8, -1, -1, -1},
            {8, -1, -1, -1}
        };
        int state = 0;

        for (char c : s) {
            int cls;
            if (c >= '0' && c <= '9') {
                cls = 0;
            } else if (c == '+' || c == '-') {
                cls = 1;
            } else if (c == '.') {
                cls = 2;
            } else if (c == 'e' || c == 'E') {
                cls = 3;
            } else {
                return false;
            }

            state = trans[state][cls];
            if (state == -1) {
                return false;
            }
        }

        return state == 2 || state == 3 || state == 5 || state == 8;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s) {
        const trans = [
            [2, 1, 4, -1],
            [2, -1, 4, -1],
            [2, -1, 3, 6],
            [5, -1, -1, 6],
            [5, -1, -1, -1],
            [5, -1, -1, 6],
            [8, 7, -1, -1],
            [8, -1, -1, -1],
            [8, -1, -1, -1],
        ];
        let state = 0;

        for (const c of s) {
            let cls;
            if (c >= '0' && c <= '9') {
                cls = 0;
            } else if (c === '+' || c === '-') {
                cls = 1;
            } else if (c === '.') {
                cls = 2;
            } else if (c === 'e' || c === 'E') {
                cls = 3;
            } else {
                return false;
            }

            state = trans[state][cls];
            if (state === -1) {
                return false;
            }
        }

        return state === 2 || state === 3 || state === 5 || state === 8;
    }
}
```

```csharp
public class Solution {
    public bool IsNumber(string s) {
        int[][] trans = new int[][] {
            new int[] {2, 1, 4, -1},
            new int[] {2, -1, 4, -1},
            new int[] {2, -1, 3, 6},
            new int[] {5, -1, -1, 6},
            new int[] {5, -1, -1, -1},
            new int[] {5, -1, -1, 6},
            new int[] {8, 7, -1, -1},
            new int[] {8, -1, -1, -1},
            new int[] {8, -1, -1, -1}
        };
        int state = 0;

        foreach (char c in s) {
            int cls;
            if (c >= '0' && c <= '9') {
                cls = 0;
            } else if (c == '+' || c == '-') {
                cls = 1;
            } else if (c == '.') {
                cls = 2;
            } else if (c == 'e' || c == 'E') {
                cls = 3;
            } else {
                return false;
            }

            state = trans[state][cls];
            if (state == -1) {
                return false;
            }
        }

        return state == 2 || state == 3 || state == 5 || state == 8;
    }
}
```

```go
func isNumber(s string) bool {
    trans := [9][4]int{
        {2, 1, 4, -1},
        {2, -1, 4, -1},
        {2, -1, 3, 6},
        {5, -1, -1, 6},
        {5, -1, -1, -1},
        {5, -1, -1, 6},
        {8, 7, -1, -1},
        {8, -1, -1, -1},
        {8, -1, -1, -1},
    }
    state := 0

    for i := 0; i < len(s); i++ {
        c := s[i]
        var cls int
        if c >= '0' && c <= '9' {
            cls = 0
        } else if c == '+' || c == '-' {
            cls = 1
        } else if c == '.' {
            cls = 2
        } else if c == 'e' || c == 'E' {
            cls = 3
        } else {
            return false
        }

        state = trans[state][cls]
        if state == -1 {
            return false
        }
    }

    return state == 2 || state == 3 || state == 5 || state == 8
}
```

```kotlin
class Solution {
    fun isNumber(s: String): Boolean {
        val trans = arrayOf(
            intArrayOf(2, 1, 4, -1),
            intArrayOf(2, -1, 4, -1),
            intArrayOf(2, -1, 3, 6),
            intArrayOf(5, -1, -1, 6),
            intArrayOf(5, -1, -1, -1),
            intArrayOf(5, -1, -1, 6),
            intArrayOf(8, 7, -1, -1),
            intArrayOf(8, -1, -1, -1),
            intArrayOf(8, -1, -1, -1)
        )
        var state = 0

        for (c in s) {
            val cls = when {
                c in '0'..'9' -> 0
                c == '+' || c == '-' -> 1
                c == '.' -> 2
                c == 'e' || c == 'E' -> 3
                else -> return false
            }

            state = trans[state][cls]
            if (state == -1) {
                return false
            }
        }

        return state == 2 || state == 3 || state == 5 || state == 8
    }
}
```

```swift
class Solution {
    func isNumber(_ s: String) -> Bool {
        let trans: [[Int]] = [
            [2, 1, 4, -1],
            [2, -1, 4, -1],
            [2, -1, 3, 6],
            [5, -1, -1, 6],
            [5, -1, -1, -1],
            [5, -1, -1, 6],
            [8, 7, -1, -1],
            [8, -1, -1, -1],
            [8, -1, -1, -1]
        ]
        var state = 0

        for c in s {
            let cls: Int
            if c >= "0" && c <= "9" {
                cls = 0
            } else if c == "+" || c == "-" {
                cls = 1
            } else if c == "." {
                cls = 2
            } else if c == "e" || c == "E" {
                cls = 3
            } else {
                return false
            }

            state = trans[state][cls]
            if state == -1 {
                return false
            }
        }

        return state == 2 || state == 3 || state == 5 || state == 8
    }
}
```

```rust
impl Solution {
    pub fn is_number(s: String) -> bool {
        let trans: [[i32; 4]; 9] = [
            [2, 1, 4, -1],
            [2, -1, 4, -1],
            [2, -1, 3, 6],
            [5, -1, -1, 6],
            [5, -1, -1, -1],
            [5, -1, -1, 6],
            [8, 7, -1, -1],
            [8, -1, -1, -1],
            [8, -1, -1, -1],
        ];
        let mut state: i32 = 0;

        for c in s.bytes() {
            let cls = match c {
                b'0'..=b'9' => 0,
                b'+' | b'-' => 1,
                b'.' => 2,
                b'e' | b'E' => 3,
                _ => return false,
            };

            state = trans[state as usize][cls];
            if state == -1 {
                return false;
            }
        }

        matches!(state, 2 | 3 | 5 | 8)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {boolean}
     */
    isNumber(s: string): boolean {
        const trans: number[][] = [
            [2, 1, 4, -1],
            [2, -1, 4, -1],
            [2, -1, 3, 6],
            [5, -1, -1, 6],
            [5, -1, -1, -1],
            [5, -1, -1, 6],
            [8, 7, -1, -1],
            [8, -1, -1, -1],
            [8, -1, -1, -1],
        ];
        let state = 0;

        for (const c of s) {
            let cls: number;
            if (c >= '0' && c <= '9') {
                cls = 0;
            } else if (c === '+' || c === '-') {
                cls = 1;
            } else if (c === '.') {
                cls = 2;
            } else if (c === 'e' || c === 'E') {
                cls = 3;
            } else {
                return false;
            }

            state = trans[state][cls];
            if (state === -1) {
                return false;
            }
        }

        return state === 2 || state === 3 || state === 5 || state === 8;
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

### Requiring Digits on Both Sides of the Dot

Both `"4."` and `".25"` are valid, so a digit is needed on at least one side of the dot, not both. At the same time a lone `"."` is not valid. Track whether any digit has been seen in the mantissa instead of checking the characters next to the dot.

### Allowing a Sign in the Wrong Place

A sign is allowed only at the very start or directly after `'e'` or `'E'`. Strings such as `"1+2"`, `"++4"` and `"1e+-3"` are invalid. A sign alone, like `"+"` or `"1e+"`, is also invalid because no digits follow it.

### Forgetting That the Exponent Needs Its Own Digit

The digits before the `'e'` do not count for the exponent. `"7e"` and `"2e+"` fail because nothing follows the exponent letter. When using flags, reset the digit flag when the exponent starts.

### Accepting a Dot in the Exponent

The exponent must be an integer, so `"1e2.5"` is invalid even though `"1.5e2"` is fine. Reject dots once the exponent has started.
