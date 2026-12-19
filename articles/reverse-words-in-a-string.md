## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Splitting a string into pieces, joining pieces back together and reading a string by index
- **Two Pointers** - Using one index to skip spaces and another to mark where a word begins and ends
- **Arrays** - Reversing the order of a list of words

---

## 1. Split, Reverse and Join

### Intuition

The extra spaces are the only thing that makes this problem tricky. If we split `s` on runs of spaces and throw away the empty pieces, what is left is exactly the list of words. Reversing that list and joining it with a single space gives the answer.

For `"a  b   c"` the words are `["a", "b", "c"]`, so the result is `"c b a"`. Leading and trailing spaces never produce a word, so they disappear on their own.

### Algorithm

1. Split `s` into words, ignoring any empty pieces caused by repeated, leading or trailing spaces.
2. Reverse the list of words.
3. Join the words with a single space and return the result.

::tabs-start

```python
class Solution:
    def reverseWords(self, s: str) -> str:
        words = s.split()
        words.reverse()
        return " ".join(words)
```

```java
public class Solution {
    public String reverseWords(String s) {
        String[] words = s.trim().split("\\s+");
        StringBuilder res = new StringBuilder();

        for (int i = words.length - 1; i >= 0; i--) {
            res.append(words[i]);
            if (i > 0) {
                res.append(' ');
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string reverseWords(string s) {
        vector<string> words;
        istringstream stream(s);
        string word;

        while (stream >> word) {
            words.push_back(word);
        }

        string res;
        for (int i = (int)words.size() - 1; i >= 0; i--) {
            res += words[i];
            if (i > 0) {
                res += ' ';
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
    reverseWords(s) {
        const words = s.split(' ').filter((word) => word.length > 0);
        words.reverse();
        return words.join(' ');
    }
}
```

```csharp
public class Solution {
    public string ReverseWords(string s) {
        string[] words = s.Split(' ', StringSplitOptions.RemoveEmptyEntries);
        Array.Reverse(words);
        return string.Join(" ", words);
    }
}
```

```go
func reverseWords(s string) string {
    words := strings.Fields(s)

    for i, j := 0, len(words)-1; i < j; i, j = i+1, j-1 {
        words[i], words[j] = words[j], words[i]
    }

    return strings.Join(words, " ")
}
```

```kotlin
class Solution {
    fun reverseWords(s: String): String {
        val words = s.split(" ").filter { it.isNotEmpty() }
        return words.reversed().joinToString(" ")
    }
}
```

```swift
class Solution {
    func reverseWords(_ s: String) -> String {
        let words = s.split(separator: " ")
        return words.reversed().joined(separator: " ")
    }
}
```

```rust
impl Solution {
    pub fn reverse_words(s: String) -> String {
        let mut words: Vec<&str> = s.split_whitespace().collect();
        words.reverse();
        words.join(" ")
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    reverseWords(s: string): string {
        const words = s.split(' ').filter((word) => word.length > 0);
        words.reverse();
        return words.join(' ');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Two Pointers from the End

### Intuition

We do not need to build the list of words first. If we walk through `s` from right to left, the words show up in exactly the order the answer needs them. At each step we skip the spaces, then find where the current word starts, and append that slice to the result.

Two indices handle this. `i` moves left past spaces until it lands on the last character of a word, which we remember as `end`. Then `i` keeps moving left until it hits a space or the front of the string, so the word is `s[i + 1 .. end]`. A separator is added before every word except the first, which keeps the spacing at exactly one space.

### Algorithm

1. Set `i = n - 1` and start with an empty result.
2. While `i >= 0`:
    - Move `i` left while `s[i]` is a space.
    - If `i < 0`, stop. There are no more words.
    - Set `end = i`, then move `i` left while `s[i]` is not a space.
    - If the result is not empty, add a single space to it.
    - Append `s[i + 1 .. end]` to the result.
3. Return the result.

::tabs-start

```python
class Solution:
    def reverseWords(self, s: str) -> str:
        res = []
        i = len(s) - 1

        while i >= 0:
            while i >= 0 and s[i] == ' ':
                i -= 1
            if i < 0:
                break

            end = i
            while i >= 0 and s[i] != ' ':
                i -= 1
            res.append(s[i + 1:end + 1])

        return " ".join(res)
```

```java
public class Solution {
    public String reverseWords(String s) {
        StringBuilder res = new StringBuilder();
        int i = s.length() - 1;

        while (i >= 0) {
            while (i >= 0 && s.charAt(i) == ' ') {
                i--;
            }
            if (i < 0) {
                break;
            }

            int end = i;
            while (i >= 0 && s.charAt(i) != ' ') {
                i--;
            }
            if (res.length() > 0) {
                res.append(' ');
            }
            res.append(s, i + 1, end + 1);
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string reverseWords(string s) {
        string res;
        int i = (int)s.size() - 1;

        while (i >= 0) {
            while (i >= 0 && s[i] == ' ') {
                i--;
            }
            if (i < 0) {
                break;
            }

            int end = i;
            while (i >= 0 && s[i] != ' ') {
                i--;
            }
            if (!res.empty()) {
                res += ' ';
            }
            res += s.substr(i + 1, end - i);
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
    reverseWords(s) {
        const res = [];
        let i = s.length - 1;

        while (i >= 0) {
            while (i >= 0 && s[i] === ' ') {
                i--;
            }
            if (i < 0) {
                break;
            }

            const end = i;
            while (i >= 0 && s[i] !== ' ') {
                i--;
            }
            res.push(s.substring(i + 1, end + 1));
        }

        return res.join(' ');
    }
}
```

```csharp
public class Solution {
    public string ReverseWords(string s) {
        var res = new System.Text.StringBuilder();
        int i = s.Length - 1;

        while (i >= 0) {
            while (i >= 0 && s[i] == ' ') {
                i--;
            }
            if (i < 0) {
                break;
            }

            int end = i;
            while (i >= 0 && s[i] != ' ') {
                i--;
            }
            if (res.Length > 0) {
                res.Append(' ');
            }
            res.Append(s, i + 1, end - i);
        }

        return res.ToString();
    }
}
```

```go
func reverseWords(s string) string {
    res := []byte{}
    i := len(s) - 1

    for i >= 0 {
        for i >= 0 && s[i] == ' ' {
            i--
        }
        if i < 0 {
            break
        }

        end := i
        for i >= 0 && s[i] != ' ' {
            i--
        }
        if len(res) > 0 {
            res = append(res, ' ')
        }
        res = append(res, s[i+1:end+1]...)
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun reverseWords(s: String): String {
        val res = StringBuilder()
        var i = s.length - 1

        while (i >= 0) {
            while (i >= 0 && s[i] == ' ') {
                i--
            }
            if (i < 0) {
                break
            }

            val end = i
            while (i >= 0 && s[i] != ' ') {
                i--
            }
            if (res.isNotEmpty()) {
                res.append(' ')
            }
            res.append(s, i + 1, end + 1)
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func reverseWords(_ s: String) -> String {
        let chars = Array(s)
        var res = [Character]()
        var i = chars.count - 1

        while i >= 0 {
            while i >= 0 && chars[i] == " " {
                i -= 1
            }
            if i < 0 {
                break
            }

            let end = i
            while i >= 0 && chars[i] != " " {
                i -= 1
            }
            if !res.isEmpty {
                res.append(" ")
            }
            res.append(contentsOf: chars[(i + 1)...end])
        }

        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn reverse_words(s: String) -> String {
        let bytes = s.as_bytes();
        let mut res = String::new();
        let mut i = bytes.len() as i32 - 1;

        while i >= 0 {
            while i >= 0 && bytes[i as usize] == b' ' {
                i -= 1;
            }
            if i < 0 {
                break;
            }

            let end = i;
            while i >= 0 && bytes[i as usize] != b' ' {
                i -= 1;
            }
            if !res.is_empty() {
                res.push(' ');
            }
            res.push_str(&s[(i + 1) as usize..=end as usize]);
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
    reverseWords(s: string): string {
        const res: string[] = [];
        let i = s.length - 1;

        while (i >= 0) {
            while (i >= 0 && s[i] === ' ') {
                i--;
            }
            if (i < 0) {
                break;
            }

            const end = i;
            while (i >= 0 && s[i] !== ' ') {
                i--;
            }
            res.push(s.substring(i + 1, end + 1));
        }

        return res.join(' ');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Leaving Extra Spaces in the Result

Splitting on a single space with `split(" ")` produces empty strings wherever there are two spaces in a row, and at the start or end if `s` has leading or trailing spaces. Joining those pieces puts the extra spaces right back in. Filter out the empty pieces, or use a split that treats runs of whitespace as one separator.

### Adding a Separator Before the First Word or After the Last

When building the answer by hand, appending a space after every word leaves a trailing space, and appending one before every word leaves a leading space. Only add a space when the result already holds a word, or join the words at the end.

### Reversing the Characters Instead of the Words

Reversing the whole string flips the order of the words, but it also reverses the letters inside each word. The words must keep their own spelling, so reverse the list of words, or walk from the right and copy each word out in its original order.
