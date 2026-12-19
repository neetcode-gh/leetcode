## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings and Substring Comparison** - Comparing a window of one string against another, character by character
- **Greedy Algorithms** - Choosing the smallest letter at every free position and changing as little as possible when forced
- **Constraint Consistency** - Detecting when overlapping requirements on the same position contradict each other

---

## 1. Greedy (Fix the T Windows, Then Repair the F Windows)

### Intuition

Every `'T'` at index `i` forces `word[i..i + m - 1]` to equal `str2`. Positions covered by no `'T'` are free, so the smallest choice for them is `'a'`. First we write every `'T'` window into the word. If two windows overlap and want different letters at the same position, no string can be generated and we return `""`. Otherwise we remember which positions are fixed.

Then we look at every `'F'` window. If it currently equals `str2`, we must change one of its letters. Changing a fixed letter breaks a `'T'` window, so we can only change a free letter, which currently holds `'a'`, and we raise it to `'b'` (the next smallest letter). To keep the word lexicographically smallest, we raise the **rightmost** free letter in the window, because a change further to the right affects the word less. If the window has no free letter, every letter is fixed, so no answer exists.

For `str1 = "TFTF"` and `str2 = "ab"`, the `'T'` windows write `"abab"` and leave the last position free as `'a'`. The `'F'` windows at `1` and `3` read `"ba"` and `"ba"`, neither of which equals `"ab"`, so the result is `"ababa"`.

### Algorithm

1. Create `word` of length `n + m - 1` filled with `'a'`, and `fixed` of the same length filled with `false`.
2. For each index `i` with `str1[i] == 'T'`:
    - For each `k` from `0` to `m - 1`, if `fixed[i + k]` is true and `word[i + k] != str2[k]`, return `""`.
    - Otherwise set `word[i + k] = str2[k]` and `fixed[i + k] = true`.
3. For each index `i` with `str1[i] == 'F'` whose window `word[i..i + m - 1]` equals `str2`:
    - Walk `k` from `i + m - 1` down to `i` until `fixed[k]` is false.
    - If no such `k` exists, return `""`.
    - Set `word[k] = 'b'`.
4. Return `word` joined into a string.

::tabs-start

```python
class Solution:
    def generateString(self, str1: str, str2: str) -> str:
        n, m = len(str1), len(str2)
        word = ["a"] * (n + m - 1)
        fixed = [False] * (n + m - 1)

        for i in range(n):
            if str1[i] != "T":
                continue
            for k in range(m):
                if fixed[i + k] and word[i + k] != str2[k]:
                    return ""
                word[i + k] = str2[k]
                fixed[i + k] = True

        for i in range(n):
            if str1[i] != "F" or "".join(word[i:i + m]) != str2:
                continue
            k = i + m - 1
            while k >= i and fixed[k]:
                k -= 1
            if k < i:
                return ""
            word[k] = "b"

        return "".join(word)
```

```java
class Solution {
    public String generateString(String str1, String str2) {
        int n = str1.length(), m = str2.length();
        char[] word = new char[n + m - 1];
        boolean[] fixed = new boolean[n + m - 1];
        Arrays.fill(word, 'a');

        for (int i = 0; i < n; i++) {
            if (str1.charAt(i) != 'T') {
                continue;
            }
            for (int k = 0; k < m; k++) {
                if (fixed[i + k] && word[i + k] != str2.charAt(k)) {
                    return "";
                }
                word[i + k] = str2.charAt(k);
                fixed[i + k] = true;
            }
        }

        for (int i = 0; i < n; i++) {
            if (str1.charAt(i) != 'F' || !matches(word, i, str2)) {
                continue;
            }
            int k = i + m - 1;
            while (k >= i && fixed[k]) {
                k--;
            }
            if (k < i) {
                return "";
            }
            word[k] = 'b';
        }

        return new String(word);
    }

    private boolean matches(char[] word, int start, String str2) {
        for (int k = 0; k < str2.length(); k++) {
            if (word[start + k] != str2.charAt(k)) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    string generateString(string str1, string str2) {
        int n = str1.size(), m = str2.size();
        string word(n + m - 1, 'a');
        vector<bool> fixed(n + m - 1, false);

        for (int i = 0; i < n; i++) {
            if (str1[i] != 'T') {
                continue;
            }
            for (int k = 0; k < m; k++) {
                if (fixed[i + k] && word[i + k] != str2[k]) {
                    return "";
                }
                word[i + k] = str2[k];
                fixed[i + k] = true;
            }
        }

        for (int i = 0; i < n; i++) {
            if (str1[i] != 'F' || word.compare(i, m, str2) != 0) {
                continue;
            }
            int k = i + m - 1;
            while (k >= i && fixed[k]) {
                k--;
            }
            if (k < i) {
                return "";
            }
            word[k] = 'b';
        }

        return word;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {string}
     */
    generateString(str1, str2) {
        const n = str1.length;
        const m = str2.length;
        const word = new Array(n + m - 1).fill('a');
        const fixed = new Array(n + m - 1).fill(false);

        for (let i = 0; i < n; i++) {
            if (str1[i] !== 'T') {
                continue;
            }
            for (let k = 0; k < m; k++) {
                if (fixed[i + k] && word[i + k] !== str2[k]) {
                    return '';
                }
                word[i + k] = str2[k];
                fixed[i + k] = true;
            }
        }

        const matches = start => {
            for (let k = 0; k < m; k++) {
                if (word[start + k] !== str2[k]) {
                    return false;
                }
            }
            return true;
        };

        for (let i = 0; i < n; i++) {
            if (str1[i] !== 'F' || !matches(i)) {
                continue;
            }
            let k = i + m - 1;
            while (k >= i && fixed[k]) {
                k--;
            }
            if (k < i) {
                return '';
            }
            word[k] = 'b';
        }

        return word.join('');
    }
}
```

```csharp
public class Solution {
    public string GenerateString(string str1, string str2) {
        int n = str1.Length, m = str2.Length;
        char[] word = new char[n + m - 1];
        bool[] isFixed = new bool[n + m - 1];
        Array.Fill(word, 'a');

        for (int i = 0; i < n; i++) {
            if (str1[i] != 'T') {
                continue;
            }
            for (int k = 0; k < m; k++) {
                if (isFixed[i + k] && word[i + k] != str2[k]) {
                    return "";
                }
                word[i + k] = str2[k];
                isFixed[i + k] = true;
            }
        }

        for (int i = 0; i < n; i++) {
            if (str1[i] != 'F' || !Matches(word, i, str2)) {
                continue;
            }
            int k = i + m - 1;
            while (k >= i && isFixed[k]) {
                k--;
            }
            if (k < i) {
                return "";
            }
            word[k] = 'b';
        }

        return new string(word);
    }

    private bool Matches(char[] word, int start, string str2) {
        for (int k = 0; k < str2.Length; k++) {
            if (word[start + k] != str2[k]) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func generateString(str1 string, str2 string) string {
    n, m := len(str1), len(str2)
    word := bytes.Repeat([]byte{'a'}, n+m-1)
    fixed := make([]bool, n+m-1)

    for i := 0; i < n; i++ {
        if str1[i] != 'T' {
            continue
        }
        for k := 0; k < m; k++ {
            if fixed[i+k] && word[i+k] != str2[k] {
                return ""
            }
            word[i+k] = str2[k]
            fixed[i+k] = true
        }
    }

    for i := 0; i < n; i++ {
        if str1[i] != 'F' || string(word[i:i+m]) != str2 {
            continue
        }
        k := i + m - 1
        for k >= i && fixed[k] {
            k--
        }
        if k < i {
            return ""
        }
        word[k] = 'b'
    }

    return string(word)
}
```

```kotlin
class Solution {
    fun generateString(str1: String, str2: String): String {
        val n = str1.length
        val m = str2.length
        val word = CharArray(n + m - 1) { 'a' }
        val fixed = BooleanArray(n + m - 1)

        for (i in 0 until n) {
            if (str1[i] != 'T') {
                continue
            }
            for (k in 0 until m) {
                if (fixed[i + k] && word[i + k] != str2[k]) {
                    return ""
                }
                word[i + k] = str2[k]
                fixed[i + k] = true
            }
        }

        for (i in 0 until n) {
            if (str1[i] != 'F' || (0 until m).any { word[i + it] != str2[it] }) {
                continue
            }
            var k = i + m - 1
            while (k >= i && fixed[k]) {
                k--
            }
            if (k < i) {
                return ""
            }
            word[k] = 'b'
        }

        return String(word)
    }
}
```

```swift
class Solution {
    func generateString(_ str1: String, _ str2: String) -> String {
        let s1 = Array(str1.utf8)
        let s2 = Array(str2.utf8)
        let n = s1.count
        let m = s2.count
        var word = [UInt8](repeating: UInt8(ascii: "a"), count: n + m - 1)
        var fixed = [Bool](repeating: false, count: n + m - 1)

        for i in 0..<n where s1[i] == UInt8(ascii: "T") {
            for k in 0..<m {
                if fixed[i + k] && word[i + k] != s2[k] {
                    return ""
                }
                word[i + k] = s2[k]
                fixed[i + k] = true
            }
        }

        for i in 0..<n where s1[i] == UInt8(ascii: "F") {
            var matches = true
            for k in 0..<m where word[i + k] != s2[k] {
                matches = false
                break
            }
            if !matches {
                continue
            }
            var k = i + m - 1
            while k >= i && fixed[k] {
                k -= 1
            }
            if k < i {
                return ""
            }
            word[k] = UInt8(ascii: "b")
        }

        return String(decoding: word, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn generate_string(str1: String, str2: String) -> String {
        let s1 = str1.as_bytes();
        let s2 = str2.as_bytes();
        let (n, m) = (s1.len(), s2.len());
        let mut word = vec![b'a'; n + m - 1];
        let mut fixed = vec![false; n + m - 1];

        for i in 0..n {
            if s1[i] != b'T' {
                continue;
            }
            for k in 0..m {
                if fixed[i + k] && word[i + k] != s2[k] {
                    return String::new();
                }
                word[i + k] = s2[k];
                fixed[i + k] = true;
            }
        }

        for i in 0..n {
            if s1[i] != b'F' || &word[i..i + m] != s2 {
                continue;
            }
            let mut k = i + m - 1;
            while k > i && fixed[k] {
                k -= 1;
            }
            if fixed[k] {
                return String::new();
            }
            word[k] = b'b';
        }

        String::from_utf8(word).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} str1
     * @param {string} str2
     * @return {string}
     */
    generateString(str1: string, str2: string): string {
        const n = str1.length;
        const m = str2.length;
        const word: string[] = new Array(n + m - 1).fill('a');
        const fixed: boolean[] = new Array(n + m - 1).fill(false);

        for (let i = 0; i < n; i++) {
            if (str1[i] !== 'T') {
                continue;
            }
            for (let k = 0; k < m; k++) {
                if (fixed[i + k] && word[i + k] !== str2[k]) {
                    return '';
                }
                word[i + k] = str2[k];
                fixed[i + k] = true;
            }
        }

        const matches = (start: number): boolean => {
            for (let k = 0; k < m; k++) {
                if (word[start + k] !== str2[k]) {
                    return false;
                }
            }
            return true;
        };

        for (let i = 0; i < n; i++) {
            if (str1[i] !== 'F' || !matches(i)) {
                continue;
            }
            let k = i + m - 1;
            while (k >= i && fixed[k]) {
                k--;
            }
            if (k < i) {
                return '';
            }
            word[k] = 'b';
        }

        return word.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `str1` and $m$ is the length of `str2`.

---

## Common Pitfalls

### Ignoring Conflicts Between Overlapping T Windows

Two `'T'` windows that overlap must agree on every shared position. If the suffix of one window does not match the prefix of the next, no word can satisfy both, and the answer is `""`. Skipping this check, or letting the later window silently overwrite the earlier one, produces a word that breaks a `'T'` requirement.

### Changing the Wrong Letter in an F Window

When an `'F'` window equals `str2`, the letter you change must be a free one. Changing a fixed letter damages a `'T'` window. Among the free letters, change the rightmost one: raising an earlier letter makes the word lexicographically larger than necessary.

### Checking F Windows Before All T Windows Are Written

An `'F'` window can only be judged once every `'T'` window has been written, because a later `'T'` may overwrite letters inside it. Checking `'F'` windows in the same pass as the `'T'` windows can miss a match or repair a window that was never a problem.
