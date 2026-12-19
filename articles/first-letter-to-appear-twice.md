## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets** - Remembering which values have already been seen while scanning
- **Strings** - Iterating over characters and converting a letter to an index with `c - 'a'`
- **Bit Manipulation** - Using the bits of an integer as a compact set of 26 flags

---

## 1. Hash Set

### Intuition

The letter we want is the one whose second occurrence comes earliest. So we scan the string from left to right and remember every letter we have seen. The first time we meet a letter that is already remembered, that is a second occurrence, and no earlier index could have produced one, so it is the answer.

In `"abccbaacz"`, the scan sees `a`, `b`, `c` and then `c` again at index `3`. The letter `c` is already in the set, so we return it before ever reaching the repeats of `b` and `a`.

### Algorithm

1. Create an empty set `seen`.
2. For each character `c` of `s`, from left to right:
    - If `c` is in `seen`, return `c`.
    - Otherwise, add `c` to `seen`.
3. The input guarantees a repeated letter, so the loop always returns. Return a placeholder after the loop to satisfy the compiler.

::tabs-start

```python
class Solution:
    def repeatedCharacter(self, s: str) -> str:
        seen = set()

        for c in s:
            if c in seen:
                return c
            seen.add(c)

        return ""
```

```java
public class Solution {
    public char repeatedCharacter(String s) {
        Set<Character> seen = new HashSet<>();

        for (char c : s.toCharArray()) {
            if (seen.contains(c)) {
                return c;
            }
            seen.add(c);
        }

        return ' ';
    }
}
```

```cpp
class Solution {
public:
    char repeatedCharacter(string s) {
        unordered_set<char> seen;

        for (char c : s) {
            if (seen.count(c)) {
                return c;
            }
            seen.insert(c);
        }

        return ' ';
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    repeatedCharacter(s) {
        const seen = new Set();

        for (const c of s) {
            if (seen.has(c)) {
                return c;
            }
            seen.add(c);
        }

        return "";
    }
}
```

```csharp
public class Solution {
    public char RepeatedCharacter(string s) {
        HashSet<char> seen = new HashSet<char>();

        foreach (char c in s) {
            if (seen.Contains(c)) {
                return c;
            }
            seen.Add(c);
        }

        return ' ';
    }
}
```

```go
func repeatedCharacter(s string) byte {
    seen := make(map[byte]bool)

    for i := 0; i < len(s); i++ {
        c := s[i]
        if seen[c] {
            return c
        }
        seen[c] = true
    }

    return 0
}
```

```kotlin
class Solution {
    fun repeatedCharacter(s: String): Char {
        val seen = HashSet<Char>()

        for (c in s) {
            if (c in seen) {
                return c
            }
            seen.add(c)
        }

        return ' '
    }
}
```

```swift
class Solution {
    func repeatedCharacter(_ s: String) -> Character {
        var seen = Set<Character>()

        for c in s {
            if seen.contains(c) {
                return c
            }
            seen.insert(c)
        }

        return " "
    }
}
```

```rust
impl Solution {
    pub fn repeated_character(s: String) -> char {
        let mut seen: HashSet<char> = HashSet::new();

        for c in s.chars() {
            if !seen.insert(c) {
                return c;
            }
        }

        ' '
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    repeatedCharacter(s: string): string {
        const seen = new Set<string>();

        for (const c of s) {
            if (seen.has(c)) {
                return c;
            }
            seen.add(c);
        }

        return "";
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`. The set holds at most 26 letters.

---

## 2. Bitmask

### Intuition

There are only 26 lowercase letters, so the set of seen letters fits in the bits of one integer. Bit `k` is `1` when the `k`-th letter has been seen. Checking membership is a bitwise AND, and adding a letter is a bitwise OR. This is the same scan as before, but it avoids hashing and any extra allocation.

### Algorithm

1. Set `mask = 0`.
2. For each character `c` of `s`, from left to right:
    - Compute `bit = 1 << (c - 'a')`.
    - If `mask & bit` is nonzero, return `c`.
    - Otherwise, set `mask = mask | bit`.
3. Return a placeholder after the loop, which is never reached for valid input.

::tabs-start

```python
class Solution:
    def repeatedCharacter(self, s: str) -> str:
        mask = 0

        for c in s:
            bit = 1 << (ord(c) - ord('a'))
            if mask & bit:
                return c
            mask |= bit

        return ""
```

```java
public class Solution {
    public char repeatedCharacter(String s) {
        int mask = 0;

        for (char c : s.toCharArray()) {
            int bit = 1 << (c - 'a');
            if ((mask & bit) != 0) {
                return c;
            }
            mask |= bit;
        }

        return ' ';
    }
}
```

```cpp
class Solution {
public:
    char repeatedCharacter(string s) {
        int mask = 0;

        for (char c : s) {
            int bit = 1 << (c - 'a');
            if (mask & bit) {
                return c;
            }
            mask |= bit;
        }

        return ' ';
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    repeatedCharacter(s) {
        let mask = 0;

        for (const c of s) {
            const bit = 1 << (c.charCodeAt(0) - 97);
            if (mask & bit) {
                return c;
            }
            mask |= bit;
        }

        return "";
    }
}
```

```csharp
public class Solution {
    public char RepeatedCharacter(string s) {
        int mask = 0;

        foreach (char c in s) {
            int bit = 1 << (c - 'a');
            if ((mask & bit) != 0) {
                return c;
            }
            mask |= bit;
        }

        return ' ';
    }
}
```

```go
func repeatedCharacter(s string) byte {
    mask := 0

    for i := 0; i < len(s); i++ {
        c := s[i]
        bit := 1 << (c - 'a')
        if mask&bit != 0 {
            return c
        }
        mask |= bit
    }

    return 0
}
```

```kotlin
class Solution {
    fun repeatedCharacter(s: String): Char {
        var mask = 0

        for (c in s) {
            val bit = 1 shl (c - 'a')
            if (mask and bit != 0) {
                return c
            }
            mask = mask or bit
        }

        return ' '
    }
}
```

```swift
class Solution {
    func repeatedCharacter(_ s: String) -> Character {
        var mask = 0
        let a = Character("a").asciiValue!

        for c in s {
            let bit = 1 << Int(c.asciiValue! - a)
            if mask & bit != 0 {
                return c
            }
            mask |= bit
        }

        return " "
    }
}
```

```rust
impl Solution {
    pub fn repeated_character(s: String) -> char {
        let mut mask: u32 = 0;

        for c in s.chars() {
            let bit = 1u32 << (c as u8 - b'a');
            if mask & bit != 0 {
                return c;
            }
            mask |= bit;
        }

        ' '
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    repeatedCharacter(s: string): string {
        let mask = 0;

        for (const c of s) {
            const bit = 1 << (c.charCodeAt(0) - 97);
            if (mask & bit) {
                return c;
            }
            mask |= bit;
        }

        return "";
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

### Returning the Letter With the Earliest First Occurrence

The answer is the letter whose second occurrence has the smallest index, not the letter that appears first. In `"abccbaacz"` the letter `a` starts first, but `c` repeats at index `3`, before `a` repeats at index `5`. Returning as soon as a repeat is detected during the scan gives the right letter.

### Checking After Inserting

If you add a letter to the set before testing whether it is already there, every letter looks like a repeat on its first visit. Test membership first, then insert. In Rust, `insert` returns `false` when the value was already present, which combines both steps.

### Wrong Type for the Return Value

The function returns a single letter, not a count or an index. In languages with a character type (Java, C++, C#, Kotlin, Swift and Rust) return that character, and in Go return it as a `byte`. In JavaScript and TypeScript it is a one-character string.
