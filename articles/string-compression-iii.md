## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Reading characters by index and building a result string
- **Two Pointers** - Using a start pointer and a scanning pointer to measure a run of equal characters
- **String Builders** - Appending pieces efficiently instead of repeatedly concatenating immutable strings

---

## 1. Two Pointers (Inner Loop per Run)

### Intuition

The rule says to repeatedly take the longest prefix made of one character, capped at `9` copies. That is just a left-to-right scan: from a start index `i`, extend a second pointer `j` while the characters match and fewer than `9` have been taken. Then write the count followed by the character, and continue from `j`.

A run longer than `9` naturally splits into several chunks, because the inner loop stops at `9` and the next outer iteration starts a fresh chunk on the same character. For `"zzzzzzzzzzzz"` (twelve `z`s) we get `"9z"` and then `"3z"`.

### Algorithm

1. Create an empty builder `comp` and set `i = 0`.
2. While `i < n`:
    - Set `j = i`.
    - While `j < n`, `j - i < 9` and `word[j] == word[i]`, increment `j`.
    - Append `j - i` and then `word[i]` to `comp`.
    - Set `i = j`.
3. Return `comp` as a string.

::tabs-start

```python
class Solution:
    def compressedString(self, word: str) -> str:
        comp = []
        i = 0

        while i < len(word):
            j = i
            while j < len(word) and j - i < 9 and word[j] == word[i]:
                j += 1
            comp.append(str(j - i) + word[i])
            i = j

        return "".join(comp)
```

```java
public class Solution {
    public String compressedString(String word) {
        StringBuilder comp = new StringBuilder();
        int i = 0;

        while (i < word.length()) {
            int j = i;
            while (j < word.length() && j - i < 9 && word.charAt(j) == word.charAt(i)) {
                j++;
            }
            comp.append(j - i).append(word.charAt(i));
            i = j;
        }

        return comp.toString();
    }
}
```

```cpp
class Solution {
public:
    string compressedString(string word) {
        string comp;
        int i = 0;

        while (i < (int)word.size()) {
            int j = i;
            while (j < (int)word.size() && j - i < 9 && word[j] == word[i]) {
                j++;
            }
            comp += to_string(j - i);
            comp += word[i];
            i = j;
        }

        return comp;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {string}
     */
    compressedString(word) {
        const comp = [];
        let i = 0;

        while (i < word.length) {
            let j = i;
            while (j < word.length && j - i < 9 && word[j] === word[i]) {
                j++;
            }
            comp.push((j - i) + word[i]);
            i = j;
        }

        return comp.join('');
    }
}
```

```csharp
public class Solution {
    public string CompressedString(string word) {
        StringBuilder comp = new StringBuilder();
        int i = 0;

        while (i < word.Length) {
            int j = i;
            while (j < word.Length && j - i < 9 && word[j] == word[i]) {
                j++;
            }
            comp.Append(j - i).Append(word[i]);
            i = j;
        }

        return comp.ToString();
    }
}
```

```go
func compressedString(word string) string {
    var comp strings.Builder
    i := 0

    for i < len(word) {
        j := i
        for j < len(word) && j-i < 9 && word[j] == word[i] {
            j++
        }
        comp.WriteByte(byte('0' + (j - i)))
        comp.WriteByte(word[i])
        i = j
    }

    return comp.String()
}
```

```kotlin
class Solution {
    fun compressedString(word: String): String {
        val comp = StringBuilder()
        var i = 0

        while (i < word.length) {
            var j = i
            while (j < word.length && j - i < 9 && word[j] == word[i]) {
                j++
            }
            comp.append(j - i).append(word[i])
            i = j
        }

        return comp.toString()
    }
}
```

```swift
class Solution {
    func compressedString(_ word: String) -> String {
        let chars = Array(word)
        var comp = ""
        var i = 0

        while i < chars.count {
            var j = i
            while j < chars.count && j - i < 9 && chars[j] == chars[i] {
                j += 1
            }
            comp += String(j - i)
            comp.append(chars[i])
            i = j
        }

        return comp
    }
}
```

```rust
impl Solution {
    pub fn compressed_string(word: String) -> String {
        let chars = word.as_bytes();
        let mut comp = String::new();
        let mut i = 0;

        while i < chars.len() {
            let mut j = i;
            while j < chars.len() && j - i < 9 && chars[j] == chars[i] {
                j += 1;
            }
            comp.push_str(&(j - i).to_string());
            comp.push(chars[i] as char);
            i = j;
        }

        comp
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {string}
     */
    compressedString(word: string): string {
        const comp: string[] = [];
        let i = 0;

        while (i < word.length) {
            let j = i;
            while (j < word.length && j - i < 9 && word[j] === word[i]) {
                j++;
            }
            comp.push((j - i) + word[i]);
            i = j;
        }

        return comp.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `word`.

---

## 2. Single Pass with a Running Count

### Intuition

Instead of an inner loop, we can keep one counter for the chunk we are currently building. Walk through the string once and, for each character, decide whether it extends the current chunk. It does if it equals the previous character and the chunk has fewer than `9` characters. Otherwise the current chunk is finished: write it out and start a new chunk of length `1`.

When the scan ends, the last chunk has not been written yet, so we flush it after the loop.

### Algorithm

1. Create an empty builder `comp`. Set `count = 1`.
2. For each index `i` from `1` to `n - 1`:
    - If `word[i] == word[i - 1]` and `count < 9`, increment `count`.
    - Otherwise, append `count` and `word[i - 1]` to `comp`, then reset `count = 1`.
3. Append `count` and `word[n - 1]` to `comp` for the final chunk.
4. Return `comp` as a string.

::tabs-start

```python
class Solution:
    def compressedString(self, word: str) -> str:
        comp = []
        count = 1

        for i in range(1, len(word)):
            if word[i] == word[i - 1] and count < 9:
                count += 1
            else:
                comp.append(str(count) + word[i - 1])
                count = 1

        comp.append(str(count) + word[-1])
        return "".join(comp)
```

```java
public class Solution {
    public String compressedString(String word) {
        StringBuilder comp = new StringBuilder();
        int count = 1;

        for (int i = 1; i < word.length(); i++) {
            if (word.charAt(i) == word.charAt(i - 1) && count < 9) {
                count++;
            } else {
                comp.append(count).append(word.charAt(i - 1));
                count = 1;
            }
        }

        comp.append(count).append(word.charAt(word.length() - 1));
        return comp.toString();
    }
}
```

```cpp
class Solution {
public:
    string compressedString(string word) {
        string comp;
        int count = 1;

        for (int i = 1; i < (int)word.size(); i++) {
            if (word[i] == word[i - 1] && count < 9) {
                count++;
            } else {
                comp += to_string(count);
                comp += word[i - 1];
                count = 1;
            }
        }

        comp += to_string(count);
        comp += word.back();
        return comp;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {string}
     */
    compressedString(word) {
        const comp = [];
        let count = 1;

        for (let i = 1; i < word.length; i++) {
            if (word[i] === word[i - 1] && count < 9) {
                count++;
            } else {
                comp.push(count + word[i - 1]);
                count = 1;
            }
        }

        comp.push(count + word[word.length - 1]);
        return comp.join('');
    }
}
```

```csharp
public class Solution {
    public string CompressedString(string word) {
        StringBuilder comp = new StringBuilder();
        int count = 1;

        for (int i = 1; i < word.Length; i++) {
            if (word[i] == word[i - 1] && count < 9) {
                count++;
            } else {
                comp.Append(count).Append(word[i - 1]);
                count = 1;
            }
        }

        comp.Append(count).Append(word[word.Length - 1]);
        return comp.ToString();
    }
}
```

```go
func compressedString(word string) string {
    var comp strings.Builder
    count := 1

    for i := 1; i < len(word); i++ {
        if word[i] == word[i-1] && count < 9 {
            count++
        } else {
            comp.WriteByte(byte('0' + count))
            comp.WriteByte(word[i-1])
            count = 1
        }
    }

    comp.WriteByte(byte('0' + count))
    comp.WriteByte(word[len(word)-1])
    return comp.String()
}
```

```kotlin
class Solution {
    fun compressedString(word: String): String {
        val comp = StringBuilder()
        var count = 1

        for (i in 1 until word.length) {
            if (word[i] == word[i - 1] && count < 9) {
                count++
            } else {
                comp.append(count).append(word[i - 1])
                count = 1
            }
        }

        comp.append(count).append(word[word.length - 1])
        return comp.toString()
    }
}
```

```swift
class Solution {
    func compressedString(_ word: String) -> String {
        let chars = Array(word)
        var comp = ""
        var count = 1

        for i in 1..<chars.count {
            if chars[i] == chars[i - 1] && count < 9 {
                count += 1
            } else {
                comp += String(count)
                comp.append(chars[i - 1])
                count = 1
            }
        }

        comp += String(count)
        comp.append(chars[chars.count - 1])
        return comp
    }
}
```

```rust
impl Solution {
    pub fn compressed_string(word: String) -> String {
        let chars = word.as_bytes();
        let mut comp = String::new();
        let mut count = 1;

        for i in 1..chars.len() {
            if chars[i] == chars[i - 1] && count < 9 {
                count += 1;
            } else {
                comp.push_str(&count.to_string());
                comp.push(chars[i - 1] as char);
                count = 1;
            }
        }

        comp.push_str(&count.to_string());
        comp.push(chars[chars.len() - 1] as char);
        comp
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {string}
     */
    compressedString(word: string): string {
        const comp: string[] = [];
        let count = 1;

        for (let i = 1; i < word.length; i++) {
            if (word[i] === word[i - 1] && count < 9) {
                count++;
            } else {
                comp.push(count + word[i - 1]);
                count = 1;
            }
        }

        comp.push(count + word[word.length - 1]);
        return comp.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `word`.

---

## Common Pitfalls

### Letting a Chunk Grow Past Nine

The count is a single digit, so a run of ten or more must be split. In `"zzzzzzzzzzzz"` the answer is `"9z3z"`, not `"12z"`. Check the cap before extending the chunk, and start a new chunk on the same character when it is reached.

### Merging Separate Runs of the Same Letter

Equal letters only belong to the same chunk when they are adjacent. In `"aabaaa"` the two groups of `a` are separated by `b`, so the answer is `"2a1b3a"`, not `"5a1b"`. Do not use a frequency map for this problem.

### Forgetting the Final Chunk

In the single-pass version a chunk is only written when the next character breaks it. The last chunk has no next character, so it must be flushed after the loop.

### Building the Result with Repeated Concatenation

Appending to an immutable string in a loop copies the whole string every time and can become quadratic for inputs up to $2 \cdot 10^5$ characters. Use a builder or a list of pieces and join once at the end.
