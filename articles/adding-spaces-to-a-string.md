## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Immutability & String Builders** - Avoiding repeated $O(n)$ string copies when assembling a large output string.
- **String Slicing** - Extracting contiguous substrings between split indices in linear total time.
- **Two Pointers** - Simultaneously scanning the input string `s` and the sorted `spaces` array in a single pass.

---

## 1. Brute Force

### Intuition

Every index in `spaces` refers to a character position in the original string `s`. If we insert spaces from left to right directly into the string, each insertion shifts all characters to its right, invalidating the remaining indices. Iterating through `spaces` in reverse order avoids this shift because inserting at a larger index never affects smaller indices. However, each insertion copies the string, making this approach too slow for large inputs.

### Algorithm

1. Copy `s` into `res`.
2. Iterate through the indices in `spaces` from right to left (largest to smallest).
3. For each index `i`, insert a single space `" "` at position `i` in `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def addSpaces(self, s: str, spaces: List[int]) -> str:
        res = s
        for i in reversed(spaces):
            res = res[:i] + " " + res[i:]
        return res
```

```java
public class Solution {
    public String addSpaces(String s, int[] spaces) {
        String res = s;
        for (int k = spaces.length - 1; k >= 0; k--) {
            int i = spaces[k];
            res = res.substring(0, i) + " " + res.substring(i);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    string addSpaces(string s, vector<int>& spaces) {
        string res = s;
        for (int k = spaces.size() - 1; k >= 0; k--) {
            res.insert(spaces[k], " ");
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s, spaces) {
        let res = s;
        for (let k = spaces.length - 1; k >= 0; k--) {
            const i = spaces[k];
            res = res.slice(0, i) + ' ' + res.slice(i);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public string AddSpaces(string s, int[] spaces) {
        string res = s;
        for (int k = spaces.Length - 1; k >= 0; k--) {
            res = res.Insert(spaces[k], " ");
        }
        return res;
    }
}
```

```go
func addSpaces(s string, spaces []int) string {
    res := s
    for k := len(spaces) - 1; k >= 0; k-- {
        i := spaces[k]
        res = res[:i] + " " + res[i:]
    }
    return res
}
```

```kotlin
class Solution {
    fun addSpaces(s: String, spaces: IntArray): String {
        var res = s
        for (k in spaces.indices.reversed()) {
            val i = spaces[k]
            res = res.substring(0, i) + " " + res.substring(i)
        }
        return res
    }
}
```

```swift
class Solution {
    func addSpaces(_ s: String, _ spaces: [Int]) -> String {
        var res = Array(s)
        for i in spaces.reversed() {
            res.insert(" ", at: i)
        }
        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn add_spaces(s: String, spaces: Vec<i32>) -> String {
        let mut res = s;
        for &i in spaces.iter().rev() {
            res.insert(i as usize, ' ');
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s: string, spaces: number[]): string {
        let res = s;
        for (let k = spaces.length - 1; k >= 0; k--) {
            const i = spaces[k];
            res = res.slice(0, i) + ' ' + res.slice(i);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * k)$
- Space complexity: $O(n + k)$ for the output string.

> Where $n$ is the length of the string $s$ and $k$ is the length of the array $spaces$.

---

## 2. Iteration

### Intuition

Instead of repeatedly mutating the string, we can split `s` into contiguous slices using the strictly increasing indices in `spaces` and build the result in a single forward pass. Each index `i` in `spaces` marks the end of the slice starting at the previous space index `prev` (initially `0`) and the point where a single space should be placed. Collecting these slices into a buffer or list and joining them with spaces touches every character only once.

### Algorithm

1. Initialize an output buffer (or list of slices) and set `prev = 0`.
2. For each index `i` in `spaces`:
   - Append the substring `s[prev:i]` followed by a space (or add `s[prev:i]` to a list of parts to be joined with `" "`).
   - Update `prev = i`.
3. After the loop, append the remaining trailing substring `s[prev:]`.
4. Return the assembled string.

::tabs-start

```python
class Solution:
    def addSpaces(self, s: str, spaces: List[int]) -> str:
        parts = []
        prev = 0
        for i in spaces:
            parts.append(s[prev:i])
            prev = i
        parts.append(s[prev:])
        return " ".join(parts)
```

```java
public class Solution {
    public String addSpaces(String s, int[] spaces) {
        StringBuilder res = new StringBuilder(s.length() + spaces.length);
        int prev = 0;
        for (int i : spaces) {
            res.append(s, prev, i).append(' ');
            prev = i;
        }
        res.append(s, prev, s.length());
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string addSpaces(string s, vector<int>& spaces) {
        string res;
        res.reserve(s.size() + spaces.size());
        int prev = 0;
        for (int i : spaces) {
            res.append(s, prev, i - prev);
            res += ' ';
            prev = i;
        }
        res.append(s, prev, string::npos);
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s, spaces) {
        const parts = [];
        let prev = 0;
        for (const i of spaces) {
            parts.push(s.slice(prev, i));
            prev = i;
        }
        parts.push(s.slice(prev));
        return parts.join(' ');
    }
}
```

```csharp
public class Solution {
    public string AddSpaces(string s, int[] spaces) {
        var res = new System.Text.StringBuilder(s.Length + spaces.Length);
        int prev = 0;
        foreach (int i in spaces) {
            res.Append(s, prev, i - prev).Append(' ');
            prev = i;
        }
        res.Append(s, prev, s.Length - prev);
        return res.ToString();
    }
}
```

```go
func addSpaces(s string, spaces []int) string {
    var res strings.Builder
    res.Grow(len(s) + len(spaces))
    prev := 0
    for _, i := range spaces {
        res.WriteString(s[prev:i])
        res.WriteByte(' ')
        prev = i
    }
    res.WriteString(s[prev:])
    return res.String()
}
```

```kotlin
class Solution {
    fun addSpaces(s: String, spaces: IntArray): String {
        val res = StringBuilder(s.length + spaces.size)
        var prev = 0
        for (i in spaces) {
            res.append(s, prev, i).append(' ')
            prev = i
        }
        res.append(s, prev, s.length)
        return res.toString()
    }
}
```

```swift
class Solution {
    func addSpaces(_ s: String, _ spaces: [Int]) -> String {
        let chars = Array(s)
        var res = [Character]()
        res.reserveCapacity(chars.count + spaces.count)
        var prev = 0
        for i in spaces {
            res.append(contentsOf: chars[prev..<i])
            res.append(" ")
            prev = i
        }
        res.append(contentsOf: chars[prev...])
        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn add_spaces(s: String, spaces: Vec<i32>) -> String {
        let mut res = String::with_capacity(s.len() + spaces.len());
        let mut prev = 0;
        for &i in &spaces {
            let i = i as usize;
            res.push_str(&s[prev..i]);
            res.push(' ');
            prev = i;
        }
        res.push_str(&s[prev..]);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s: string, spaces: number[]): string {
        const parts: string[] = [];
        let prev = 0;
        for (const i of spaces) {
            parts.push(s.slice(prev, i));
            prev = i;
        }
        parts.push(s.slice(prev));
        return parts.join(' ');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(n + k)$ for the output string.

> Where $n$ is the length of the string $s$ and $k$ is the length of the array $spaces$.

---

## 3. Two Pointers

### Intuition

Because both `s` and `spaces` are ordered by increasing index, we can walk through `s` character by character with pointer `i` while tracking the next insertion position `spaces[j]` with pointer `j`. Whenever `i` reaches `spaces[j]`, we emit a space into a mutable buffer and advance `j` before emitting `s[i]`. This handles leading spaces (`spaces[0] == 0`) naturally and builds the output in linear time.

### Algorithm

1. Initialize a mutable character buffer (or list) `res` and pointer `j = 0`.
2. Iterate `i` from `0` to `len(s) - 1`:
   - If `j < len(spaces)` and `spaces[j] == i`, append `" "` to `res` and increment `j`.
   - Append `s[i]` to `res`.
3. Convert `res` into a string and return it.

::tabs-start

```python
class Solution:
    def addSpaces(self, s: str, spaces: List[int]) -> str:
        res = []
        j = 0
        for i, ch in enumerate(s):
            if j < len(spaces) and spaces[j] == i:
                res.append(" ")
                j += 1
            res.append(ch)
        return "".join(res)
```

```java
public class Solution {
    public String addSpaces(String s, int[] spaces) {
        StringBuilder res = new StringBuilder(s.length() + spaces.length);
        int j = 0;
        for (int i = 0; i < s.length(); i++) {
            if (j < spaces.length && spaces[j] == i) {
                res.append(' ');
                j++;
            }
            res.append(s.charAt(i));
        }
        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string addSpaces(string s, vector<int>& spaces) {
        string res;
        res.reserve(s.size() + spaces.size());
        int j = 0;
        for (int i = 0; i < s.size(); i++) {
            if (j < spaces.size() && spaces[j] == i) {
                res += ' ';
                j++;
            }
            res += s[i];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s, spaces) {
        const res = [];
        let j = 0;
        for (let i = 0; i < s.length; i++) {
            if (j < spaces.length && spaces[j] === i) {
                res.push(' ');
                j++;
            }
            res.push(s[i]);
        }
        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string AddSpaces(string s, int[] spaces) {
        char[] res = new char[s.Length + spaces.Length];
        int j = 0, k = 0;
        for (int i = 0; i < s.Length; i++) {
            if (j < spaces.Length && spaces[j] == i) {
                res[k++] = ' ';
                j++;
            }
            res[k++] = s[i];
        }
        return new string(res);
    }
}
```

```go
func addSpaces(s string, spaces []int) string {
    res := make([]byte, 0, len(s)+len(spaces))
    j := 0
    for i := 0; i < len(s); i++ {
        if j < len(spaces) && spaces[j] == i {
            res = append(res, ' ')
            j++
        }
        res = append(res, s[i])
    }
    return string(res)
}
```

```kotlin
class Solution {
    fun addSpaces(s: String, spaces: IntArray): String {
        val res = StringBuilder(s.length + spaces.size)
        var j = 0
        for (i in s.indices) {
            if (j < spaces.size && spaces[j] == i) {
                res.append(' ')
                j++
            }
            res.append(s[i])
        }
        return res.toString()
    }
}
```

```swift
class Solution {
    func addSpaces(_ s: String, _ spaces: [Int]) -> String {
        var res = [Character]()
        res.reserveCapacity(s.count + spaces.count)
        var j = 0
        for (i, ch) in s.enumerated() {
            if j < spaces.count && spaces[j] == i {
                res.append(" ")
                j += 1
            }
            res.append(ch)
        }
        return String(res)
    }
}
```

```rust
impl Solution {
    pub fn add_spaces(s: String, spaces: Vec<i32>) -> String {
        let mut res = String::with_capacity(s.len() + spaces.len());
        let mut j = 0;
        for (i, ch) in s.chars().enumerate() {
            if j < spaces.len() && spaces[j] as usize == i {
                res.push(' ');
                j += 1;
            }
            res.push(ch);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number[]} spaces
     * @return {string}
     */
    addSpaces(s: string, spaces: number[]): string {
        const res: string[] = [];
        let j = 0;
        for (let i = 0; i < s.length; i++) {
            if (j < spaces.length && spaces[j] === i) {
                res.push(' ');
                j++;
            }
            res.push(s[i]);
        }
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(n + k)$ for the output string.

> Where $n$ is the length of the string $s$ and $k$ is the length of the array $spaces$.

---

## Common Pitfalls

### Inserting Spaces Left-to-Right Without Adjusting Indices

All indices in `spaces` are relative to the original string `s`. Inserting spaces directly from left to right shifts every later character rightward, causing subsequent spaces to land at the wrong positions unless you track the offset or iterate from right to left.

### Repeated String Concatenation in Immutable-String Languages

In languages where strings are immutable (such as Python, Java, JavaScript, Go, and C#), writing `res += ch` or slicing and concatenating inside a loop copies the entire accumulated string on every iteration. With $n$ up to $3 \times 10^5$, this degrades to $O(n^2)$ time and triggers Time Limit Exceeded; use a `StringBuilder`, pre-allocated byte/char array, or list join instead.

### Missing Bounds Checks or Mishandling a Leading Space

In the two-pointer approach, checking `spaces[j] == i` without first checking `j < len(spaces)` causes an out-of-bounds error once all spaces have been inserted. Also remember that `spaces[0]` can be `0`, which requires inserting a space before `s[0]` to produce a leading space.
