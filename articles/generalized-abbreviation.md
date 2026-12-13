## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Making binary include/exclude decisions at each character and restoring mutable state on return
- **String Building** - Using mutable buffers (`StringBuilder`, lists, or byte slices) to avoid repeated string copying
- **Bit Manipulation** - Mapping each subset of abbreviated positions to an integer bitmask from $0$ to $2^n - 1$

---

## 1. Backtracking

### Intuition

For each character in `word`, we have two independent choices: abbreviate it or keep it as-is. Because adjacent abbreviated characters must be merged into a single number rather than written as separate digits, we do not write a number immediately when abbreviating a character.

Instead, we carry an integer `count` representing the length of the current consecutive run of abbreviated characters. Whenever we decide to keep a character—or reach the end of `word`—we flush `count` (if positive) into the builder before appending the character.

### Algorithm

1. Initialize an empty result list `res` and a mutable buffer `path`.
2. Define `dfs(i, count)`:
    - If `i == len(word)`: save `prevLen = len(path)`, append `count` if `count > 0`, add the joined string to `res`, restore `path` to `prevLen`, and return.
    - **Abbreviate `word[i]`**: call `dfs(i + 1, count + 1)`.
    - **Keep `word[i]`**: save `prevLen = len(path)`, append `count` if `count > 0`, append `word[i]`, call `dfs(i + 1, 0)`, and restore `path` to `prevLen`.
3. Call `dfs(0, 0)` and return `res`.

::tabs-start

```python
class Solution:
    def generateAbbreviations(self, word: str) -> List[str]:
        res = []
        path = []
        n = len(word)

        def dfs(i: int, count: int) -> None:
            prev_len = len(path)
            if i == n:
                if count > 0:
                    path.append(str(count))
                res.append("".join(path))
                del path[prev_len:]
                return

            # Choice 1: abbreviate word[i]
            dfs(i + 1, count + 1)

            # Choice 2: keep word[i]
            if count > 0:
                path.append(str(count))
            path.append(word[i])
            dfs(i + 1, 0)
            del path[prev_len:]

        dfs(0, 0)
        return res
```

```java
public class Solution {
    public List<String> generateAbbreviations(String word) {
        List<String> res = new ArrayList<>();
        StringBuilder path = new StringBuilder();
        dfs(word, 0, 0, path, res);
        return res;
    }

    private void dfs(String word, int i, int count, StringBuilder path, List<String> res) {
        int prevLen = path.length();
        if (i == word.length()) {
            if (count > 0) {
                path.append(count);
            }
            res.add(path.toString());
            path.setLength(prevLen);
            return;
        }

        // Choice 1: abbreviate word[i]
        dfs(word, i + 1, count + 1, path, res);

        // Choice 2: keep word[i]
        if (count > 0) {
            path.append(count);
        }
        path.append(word.charAt(i));
        dfs(word, i + 1, 0, path, res);
        path.setLength(prevLen);
    }
}
```

```cpp
class Solution {
public:
    vector<string> generateAbbreviations(string word) {
        vector<string> res;
        string path;
        dfs(word, 0, 0, path, res);
        return res;
    }

private:
    void dfs(const string& word, int i, int count, string& path, vector<string>& res) {
        size_t prevLen = path.size();
        if (i == (int)word.size()) {
            if (count > 0) {
                path += to_string(count);
            }
            res.push_back(path);
            path.resize(prevLen);
            return;
        }

        // Choice 1: abbreviate word[i]
        dfs(word, i + 1, count + 1, path, res);

        // Choice 2: keep word[i]
        if (count > 0) {
            path += to_string(count);
        }
        path.push_back(word[i]);
        dfs(word, i + 1, 0, path, res);
        path.resize(prevLen);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {string[]}
     */
    generateAbbreviations(word) {
        const res = [];
        const path = [];
        const n = word.length;

        const dfs = (i, count) => {
            const prevLen = path.length;
            if (i === n) {
                if (count > 0) path.push(String(count));
                res.push(path.join(''));
                path.length = prevLen;
                return;
            }

            // Choice 1: abbreviate word[i]
            dfs(i + 1, count + 1);

            // Choice 2: keep word[i]
            if (count > 0) path.push(String(count));
            path.push(word[i]);
            dfs(i + 1, 0);
            path.length = prevLen;
        };

        dfs(0, 0);
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> GenerateAbbreviations(string word) {
        var res = new List<string>();
        var path = new System.Text.StringBuilder();
        Dfs(word, 0, 0, path, res);
        return res;
    }

    private void Dfs(string word, int i, int count, System.Text.StringBuilder path, IList<string> res) {
        int prevLen = path.Length;
        if (i == word.Length) {
            if (count > 0) {
                path.Append(count);
            }
            res.Add(path.ToString());
            path.Length = prevLen;
            return;
        }

        // Choice 1: abbreviate word[i]
        Dfs(word, i + 1, count + 1, path, res);

        // Choice 2: keep word[i]
        if (count > 0) {
            path.Append(count);
        }
        path.Append(word[i]);
        Dfs(word, i + 1, 0, path, res);
        path.Length = prevLen;
    }
}
```

```go
func generateAbbreviations(word string) []string {
    n := len(word)
    res := make([]string, 0, 1<<n)
    var path []byte

    var dfs func(i, count int)
    dfs = func(i, count int) {
        prevLen := len(path)
        if i == n {
            if count > 0 {
                path = append(path, fmt.Sprint(count)...)
            }
            res = append(res, string(path))
            path = path[:prevLen]
            return
        }

        // Choice 1: abbreviate word[i]
        dfs(i+1, count+1)

        // Choice 2: keep word[i]
        if count > 0 {
            path = append(path, fmt.Sprint(count)...)
        }
        path = append(path, word[i])
        dfs(i+1, 0)
        path = path[:prevLen]
    }

    dfs(0, 0)
    return res
}
```

```kotlin
class Solution {
    fun generateAbbreviations(word: String): List<String> {
        val res = mutableListOf<String>()
        val path = StringBuilder()

        fun dfs(i: Int, count: Int) {
            val prevLen = path.length
            if (i == word.length) {
                if (count > 0) path.append(count)
                res.add(path.toString())
                path.setLength(prevLen)
                return
            }

            // Choice 1: abbreviate word[i]
            dfs(i + 1, count + 1)

            // Choice 2: keep word[i]
            if (count > 0) path.append(count)
            path.append(word[i])
            dfs(i + 1, 0)
            path.setLength(prevLen)
        }

        dfs(0, 0)
        return res
    }
}
```

```swift
class Solution {
    func generateAbbreviations(_ word: String) -> [String] {
        let chars = Array(word)
        let n = chars.count
        var res: [String] = []
        var path: [String] = []

        func dfs(_ i: Int, _ count: Int) {
            let prevLen = path.count
            if i == n {
                if count > 0 {
                    path.append(String(count))
                }
                res.append(path.joined())
                while path.count > prevLen {
                    path.removeLast()
                }
                return
            }

            // Choice 1: abbreviate word[i]
            dfs(i + 1, count + 1)

            // Choice 2: keep word[i]
            if count > 0 {
                path.append(String(count))
            }
            path.append(String(chars[i]))
            dfs(i + 1, 0)
            while path.count > prevLen {
                path.removeLast()
            }
        }

        dfs(0, 0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn generate_abbreviations(word: String) -> Vec<String> {
        let bytes = word.as_bytes();
        let mut res = Vec::with_capacity(1 << bytes.len());
        let mut path = String::new();

        fn dfs(
            bytes: &[u8],
            i: usize,
            count: usize,
            path: &mut String,
            res: &mut Vec<String>,
        ) {
            let prev_len = path.len();
            if i == bytes.len() {
                if count > 0 {
                    path.push_str(&count.to_string());
                }
                res.push(path.clone());
                path.truncate(prev_len);
                return;
            }

            // Choice 1: abbreviate word[i]
            dfs(bytes, i + 1, count + 1, path, res);

            // Choice 2: keep word[i]
            if count > 0 {
                path.push_str(&count.to_string());
            }
            path.push(bytes[i] as char);
            dfs(bytes, i + 1, 0, path, res);
            path.truncate(prev_len);
        }

        dfs(bytes, 0, 0, &mut path, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {string[]}
     */
    generateAbbreviations(word: string): string[] {
        const res: string[] = [];
        const path: string[] = [];
        const n = word.length;

        const dfs = (i: number, count: number): void => {
            const prevLen = path.length;
            if (i === n) {
                if (count > 0) path.push(String(count));
                res.push(path.join(''));
                path.length = prevLen;
                return;
            }

            // Choice 1: abbreviate word[i]
            dfs(i + 1, count + 1);

            // Choice 2: keep word[i]
            if (count > 0) path.push(String(count));
            path.push(word[i]);
            dfs(i + 1, 0);
            path.length = prevLen;
        };

        dfs(0, 0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity:
    - $O(n)$ auxiliary space for the recursion stack and path buffer.
    - $O(n \cdot 2^n)$ total space including the output list.

> Where $n$ is the length of `word`.

---

## 2. Bit Manipulation

### Intuition

Every generalized abbreviation corresponds uniquely to a binary choice at each of the $n$ character positions: `1` means the character is abbreviated, and `0` means the character is kept. Because $n \le 15$, all $2^n$ subsets fit cleanly in an integer `mask` ranging from `0` to `(1 << n) - 1`.

Scanning the bits of `mask` from index `0` to `n - 1` naturally groups consecutive `1` bits into a single count, eliminating recursion completely.

### Algorithm

1. Initialize an empty list `res` and let `n = len(word)`.
2. Loop `mask` from `0` to `(1 << n) - 1`:
    - Create a string builder and set `count = 0`.
    - For `i` from `0` to `n - 1`:
        - If bit `i` of `mask` is `1`, increment `count`.
        - Otherwise, if `count > 0`, append `count` and reset `count = 0`; then append `word[i]`.
    - After the inner loop, if `count > 0`, append `count`.
    - Add the resulting string to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def generateAbbreviations(self, word: str) -> List[str]:
        n = len(word)
        res = []
        for mask in range(1 << n):
            parts = []
            count = 0
            for i in range(n):
                if mask & (1 << i):
                    count += 1
                else:
                    if count > 0:
                        parts.append(str(count))
                        count = 0
                    parts.append(word[i])
            if count > 0:
                parts.append(str(count))
            res.append("".join(parts))
        return res
```

```java
public class Solution {
    public List<String> generateAbbreviations(String word) {
        int n = word.length();
        List<String> res = new ArrayList<>(1 << n);
        for (int mask = 0; mask < (1 << n); mask++) {
            StringBuilder sb = new StringBuilder();
            int count = 0;
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) {
                    count++;
                } else {
                    if (count > 0) {
                        sb.append(count);
                        count = 0;
                    }
                    sb.append(word.charAt(i));
                }
            }
            if (count > 0) {
                sb.append(count);
            }
            res.add(sb.toString());
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> generateAbbreviations(string word) {
        int n = word.size();
        vector<string> res;
        res.reserve(1 << n);
        for (int mask = 0; mask < (1 << n); mask++) {
            string cur;
            int count = 0;
            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    count++;
                } else {
                    if (count > 0) {
                        cur += to_string(count);
                        count = 0;
                    }
                    cur.push_back(word[i]);
                }
            }
            if (count > 0) {
                cur += to_string(count);
            }
            res.push_back(move(cur));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {string[]}
     */
    generateAbbreviations(word) {
        const n = word.length;
        const res = [];
        for (let mask = 0; mask < 1 << n; mask++) {
            const parts = [];
            let count = 0;
            for (let i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    count++;
                } else {
                    if (count > 0) {
                        parts.push(String(count));
                        count = 0;
                    }
                    parts.push(word[i]);
                }
            }
            if (count > 0) parts.push(String(count));
            res.push(parts.join(''));
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> GenerateAbbreviations(string word) {
        int n = word.Length;
        var res = new List<string>(1 << n);
        for (int mask = 0; mask < (1 << n); mask++) {
            var sb = new System.Text.StringBuilder();
            int count = 0;
            for (int i = 0; i < n; i++) {
                if ((mask & (1 << i)) != 0) {
                    count++;
                } else {
                    if (count > 0) {
                        sb.Append(count);
                        count = 0;
                    }
                    sb.Append(word[i]);
                }
            }
            if (count > 0) {
                sb.Append(count);
            }
            res.Add(sb.ToString());
        }
        return res;
    }
}
```

```go
func generateAbbreviations(word string) []string {
    n := len(word)
    res := make([]string, 0, 1<<n)
    for mask := 0; mask < (1 << n); mask++ {
        var sb strings.Builder
        count := 0
        for i := 0; i < n; i++ {
            if mask&(1<<i) != 0 {
                count++
            } else {
                if count > 0 {
                    sb.WriteString(fmt.Sprint(count))
                    count = 0
                }
                sb.WriteByte(word[i])
            }
        }
        if count > 0 {
            sb.WriteString(fmt.Sprint(count))
        }
        res = append(res, sb.String())
    }
    return res
}
```

```kotlin
class Solution {
    fun generateAbbreviations(word: String): List<String> {
        val n = word.length
        val res = ArrayList<String>(1 shl n)
        for (mask in 0 until (1 shl n)) {
            val sb = StringBuilder()
            var count = 0
            for (i in 0 until n) {
                if (mask and (1 shl i) != 0) {
                    count++
                } else {
                    if (count > 0) {
                        sb.append(count)
                        count = 0
                    }
                    sb.append(word[i])
                }
            }
            if (count > 0) {
                sb.append(count)
            }
            res.add(sb.toString())
        }
        return res
    }
}
```

```swift
class Solution {
    func generateAbbreviations(_ word: String) -> [String] {
        let chars = Array(word)
        let n = chars.count
        var res: [String] = []
        res.reserveCapacity(1 << n)

        for mask in 0..<(1 << n) {
            var cur = ""
            var count = 0
            for i in 0..<n {
                if (mask & (1 << i)) != 0 {
                    count += 1
                } else {
                    if count > 0 {
                        cur.append(String(count))
                        count = 0
                    }
                    cur.append(chars[i])
                }
            }
            if count > 0 {
                cur.append(String(count))
            }
            res.append(cur)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn generate_abbreviations(word: String) -> Vec<String> {
        let bytes = word.as_bytes();
        let n = bytes.len();
        let mut res = Vec::with_capacity(1 << n);

        for mask in 0..(1usize << n) {
            let mut cur = String::new();
            let mut count = 0;
            for (i, &b) in bytes.iter().enumerate() {
                if mask & (1 << i) != 0 {
                    count += 1;
                } else {
                    if count > 0 {
                        cur.push_str(&count.to_string());
                        count = 0;
                    }
                    cur.push(b as char);
                }
            }
            if count > 0 {
                cur.push_str(&count.to_string());
            }
            res.push(cur);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {string[]}
     */
    generateAbbreviations(word: string): string[] {
        const n = word.length;
        const res: string[] = [];
        for (let mask = 0; mask < 1 << n; mask++) {
            const parts: string[] = [];
            let count = 0;
            for (let i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    count++;
                } else {
                    if (count > 0) {
                        parts.push(String(count));
                        count = 0;
                    }
                    parts.push(word[i]);
                }
            }
            if (count > 0) parts.push(String(count));
            res.push(parts.join(''));
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity:
    - $O(n)$ auxiliary space for the temporary string builder.
    - $O(n \cdot 2^n)$ total space including the output list.

> Where $n$ is the length of `word`.

---

## Common Pitfalls

### Producing Adjacent Numbers Instead of Merging Runs

Appending `"1"` immediately each time a character is abbreviated produces invalid strings like `"11d"` instead of `"2d"`. Always accumulate consecutive abbreviated characters in an integer `count` and emit `count` only right before keeping a character or at the end of `word`.

### Forgetting to Flush the Trailing Count

When a string ends with one or more abbreviated characters, the final `count` is still pending when the loop or recursion reaches `i == len(word)`. Forgetting to append `count` when `count > 0` at the end drops trailing abbreviations like `"4"` or `"w3"`.

### Only Popping One Character on Backtrack for Multi-Digit Counts

When `word.length >= 10`, an abbreviated count such as `10` or `15` adds two characters to a character buffer like `StringBuilder` or `std::string`. Save `prevLen` before appending and truncate back to `prevLen` rather than removing a single character.
