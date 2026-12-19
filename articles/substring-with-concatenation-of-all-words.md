## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how many times each word is needed and how many times it has been seen
- **Strings / Substrings** - Slicing fixed-length pieces out of a string by index
- **Sliding Window** - Growing and shrinking a window while keeping counts consistent

---

## 1. Brute Force

### Intuition

Every word has the same length `L`, and a concatenation uses all `m` words, so a match is always a substring of length `m * L`. That makes it easy to test each possible start index on its own: cut the substring into `m` pieces of length `L`, count how many times each piece appears, and compare against the counts of `words`.

We do not need to cut the whole substring before deciding. As soon as a piece is not a word at all, or appears more times than `words` contains it, this start index fails and we move on.

### Algorithm

1. Let `L = len(words[0])`, `m = len(words)` and build `need`, a count of each word in `words`.
2. For every start index `i` from `0` to `len(s) - m * L`:
    - Create an empty `seen` count map.
    - For `j` from `0` to `m - 1`, take the piece `s[i + j * L : i + (j + 1) * L]`.
    - If the piece is not in `need`, or `seen[piece] + 1 > need[piece]`, stop and reject `i`.
    - Otherwise increment `seen[piece]`.
    - If all `m` pieces were accepted, add `i` to the answer.
3. Return the answer.

::tabs-start

```python
class Solution:
    def findSubstring(self, s: str, words: List[str]) -> List[int]:
        word_len = len(words[0])
        m = len(words)
        need = Counter(words)
        res = []

        for i in range(len(s) - m * word_len + 1):
            seen = defaultdict(int)
            j = 0
            while j < m:
                piece = s[i + j * word_len : i + (j + 1) * word_len]
                if piece not in need or seen[piece] + 1 > need[piece]:
                    break
                seen[piece] += 1
                j += 1
            if j == m:
                res.append(i)

        return res
```

```java
public class Solution {
    public List<Integer> findSubstring(String s, String[] words) {
        int wordLen = words[0].length();
        int m = words.length;
        Map<String, Integer> need = new HashMap<>();
        for (String w : words) {
            need.merge(w, 1, Integer::sum);
        }

        List<Integer> res = new ArrayList<>();
        for (int i = 0; i + m * wordLen <= s.length(); i++) {
            Map<String, Integer> seen = new HashMap<>();
            int j = 0;
            while (j < m) {
                String piece = s.substring(i + j * wordLen, i + (j + 1) * wordLen);
                if (!need.containsKey(piece) || seen.getOrDefault(piece, 0) + 1 > need.get(piece)) {
                    break;
                }
                seen.merge(piece, 1, Integer::sum);
                j++;
            }
            if (j == m) {
                res.add(i);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        int wordLen = words[0].size();
        int m = words.size();
        unordered_map<string, int> need;
        for (const string& w : words) {
            need[w]++;
        }

        vector<int> res;
        for (int i = 0; i + m * wordLen <= (int)s.size(); i++) {
            unordered_map<string, int> seen;
            int j = 0;
            while (j < m) {
                string piece = s.substr(i + j * wordLen, wordLen);
                auto it = need.find(piece);
                if (it == need.end() || seen[piece] + 1 > it->second) {
                    break;
                }
                seen[piece]++;
                j++;
            }
            if (j == m) {
                res.push_back(i);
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
     * @param {string[]} words
     * @return {number[]}
     */
    findSubstring(s, words) {
        const wordLen = words[0].length;
        const m = words.length;
        const need = new Map();
        for (const w of words) {
            need.set(w, (need.get(w) || 0) + 1);
        }

        const res = [];
        for (let i = 0; i + m * wordLen <= s.length; i++) {
            const seen = new Map();
            let j = 0;
            while (j < m) {
                const piece = s.substring(i + j * wordLen, i + (j + 1) * wordLen);
                const seenCount = seen.get(piece) || 0;
                if (!need.has(piece) || seenCount + 1 > need.get(piece)) {
                    break;
                }
                seen.set(piece, seenCount + 1);
                j++;
            }
            if (j === m) {
                res.push(i);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> FindSubstring(string s, string[] words) {
        int wordLen = words[0].Length;
        int m = words.Length;
        var need = new Dictionary<string, int>();
        foreach (string w in words) {
            need[w] = need.GetValueOrDefault(w, 0) + 1;
        }

        var res = new List<int>();
        for (int i = 0; i + m * wordLen <= s.Length; i++) {
            var seen = new Dictionary<string, int>();
            int j = 0;
            while (j < m) {
                string piece = s.Substring(i + j * wordLen, wordLen);
                int seenCount = seen.GetValueOrDefault(piece, 0);
                if (!need.ContainsKey(piece) || seenCount + 1 > need[piece]) {
                    break;
                }
                seen[piece] = seenCount + 1;
                j++;
            }
            if (j == m) {
                res.Add(i);
            }
        }

        return res;
    }
}
```

```go
func findSubstring(s string, words []string) []int {
    wordLen := len(words[0])
    m := len(words)
    need := make(map[string]int)
    for _, w := range words {
        need[w]++
    }

    res := []int{}
    for i := 0; i+m*wordLen <= len(s); i++ {
        seen := make(map[string]int)
        j := 0
        for j < m {
            piece := s[i+j*wordLen : i+(j+1)*wordLen]
            if need[piece] == 0 || seen[piece]+1 > need[piece] {
                break
            }
            seen[piece]++
            j++
        }
        if j == m {
            res = append(res, i)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findSubstring(s: String, words: Array<String>): List<Int> {
        val wordLen = words[0].length
        val m = words.size
        val need = HashMap<String, Int>()
        for (w in words) {
            need[w] = need.getOrDefault(w, 0) + 1
        }

        val res = ArrayList<Int>()
        var i = 0
        while (i + m * wordLen <= s.length) {
            val seen = HashMap<String, Int>()
            var j = 0
            while (j < m) {
                val piece = s.substring(i + j * wordLen, i + (j + 1) * wordLen)
                val needed = need[piece] ?: 0
                if (needed == 0 || seen.getOrDefault(piece, 0) + 1 > needed) {
                    break
                }
                seen[piece] = seen.getOrDefault(piece, 0) + 1
                j++
            }
            if (j == m) {
                res.add(i)
            }
            i++
        }

        return res
    }
}
```

```swift
class Solution {
    func findSubstring(_ s: String, _ words: [String]) -> [Int] {
        let chars = Array(s.utf8)
        let wordLen = words[0].utf8.count
        let m = words.count
        var need = [String: Int]()
        for w in words {
            need[w, default: 0] += 1
        }

        var res = [Int]()
        var i = 0
        while i + m * wordLen <= chars.count {
            var seen = [String: Int]()
            var j = 0
            while j < m {
                let start = i + j * wordLen
                let piece = String(decoding: chars[start..<start + wordLen], as: UTF8.self)
                guard let needed = need[piece], seen[piece, default: 0] + 1 <= needed else {
                    break
                }
                seen[piece, default: 0] += 1
                j += 1
            }
            if j == m {
                res.append(i)
            }
            i += 1
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_substring(s: String, words: Vec<String>) -> Vec<i32> {
        let word_len = words[0].len();
        let m = words.len();
        let mut need: HashMap<&str, usize> = HashMap::new();
        for w in &words {
            *need.entry(w.as_str()).or_insert(0) += 1;
        }

        let mut res = Vec::new();
        let mut i = 0;
        while i + m * word_len <= s.len() {
            let mut seen: HashMap<&str, usize> = HashMap::new();
            let mut j = 0;
            while j < m {
                let start = i + j * word_len;
                let piece = &s[start..start + word_len];
                let seen_count = *seen.get(piece).unwrap_or(&0);
                match need.get(piece) {
                    Some(&needed) if seen_count + 1 <= needed => {
                        seen.insert(piece, seen_count + 1);
                    }
                    _ => break,
                }
                j += 1;
            }
            if j == m {
                res.push(i as i32);
            }
            i += 1;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string[]} words
     * @return {number[]}
     */
    findSubstring(s: string, words: string[]): number[] {
        const wordLen = words[0].length;
        const m = words.length;
        const need = new Map<string, number>();
        for (const w of words) {
            need.set(w, (need.get(w) || 0) + 1);
        }

        const res: number[] = [];
        for (let i = 0; i + m * wordLen <= s.length; i++) {
            const seen = new Map<string, number>();
            let j = 0;
            while (j < m) {
                const piece = s.substring(i + j * wordLen, i + (j + 1) * wordLen);
                const seenCount = seen.get(piece) || 0;
                if (!need.has(piece) || seenCount + 1 > need.get(piece)!) {
                    break;
                }
                seen.set(piece, seenCount + 1);
                j++;
            }
            if (j === m) {
                res.push(i);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m \cdot L)$
- Space complexity: $O(m \cdot L)$

> Where $n$ is the length of `s`, $m$ is the number of words and $L$ is the length of each word.

---

## 2. Sliding Window Over Word-Aligned Offsets

### Intuition

The brute force re-slices and re-counts the same pieces for neighboring start indices. A concatenation always consists of pieces aligned to a grid of width `L`, so we can split the work by **offset**: for each `offset` in `0..L-1`, only look at the pieces that start at `offset`, `offset + L`, `offset + 2L`, and so on. Every possible start index belongs to exactly one offset, and within one offset we can slide a window one whole word at a time.

For one offset, keep `left` (start of the window), `seen` (counts of words inside the window) and `count` (number of words inside). When a new piece arrives:

- If it is not a word in `words`, no window can contain it, so clear everything and restart right after it.
- Otherwise add it. If it now appears more often than allowed, move `left` forward one word at a time until that word's count is back within its limit.
- If the window holds exactly `m` words, `left` is a valid start. Record it, then drop the leftmost word so the window can keep sliding.

Each piece is added once and removed at most once per offset, so every offset costs a linear number of piece operations.

### Algorithm

1. Compute `L`, `m` and `need` as before. Set `res = []`.
2. For each `offset` in `0..L-1`:
    - Set `left = offset`, `count = 0` and an empty `seen`.
    - For `right = offset, offset + L, ...` while `right + L <= len(s)`, let `word = s[right : right + L]`.
    - If `word` is not in `need`, clear `seen`, set `count = 0` and `left = right + L`, then continue.
    - Increment `seen[word]` and `count`.
    - While `seen[word] > need[word]`, remove the word at `left` (decrement its count and `count`) and advance `left` by `L`.
    - If `count == m`, append `left` to `res`, then remove the word at `left` and advance `left` by `L`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findSubstring(self, s: str, words: List[str]) -> List[int]:
        word_len = len(words[0])
        need = Counter(words)
        res = []
        for offset in range(word_len):
            left = offset
            seen = defaultdict(int)
            count = 0
            for right in range(offset, len(s) - word_len + 1, word_len):
                word = s[right : right + word_len]
                if word not in need:
                    seen.clear()
                    count = 0
                    left = right + word_len
                    continue
                seen[word] += 1
                count += 1
                while seen[word] > need[word]:
                    seen[s[left : left + word_len]] -= 1
                    count -= 1
                    left += word_len
                if count == len(words):
                    res.append(left)
                    seen[s[left : left + word_len]] -= 1
                    count -= 1
                    left += word_len
        return res
```

```java
public class Solution {
    public List<Integer> findSubstring(String s, String[] words) {
        int wordLen = words[0].length();
        int m = words.length;
        Map<String, Integer> need = new HashMap<>();
        for (String w : words) {
            need.merge(w, 1, Integer::sum);
        }

        List<Integer> res = new ArrayList<>();
        for (int offset = 0; offset < wordLen; offset++) {
            int left = offset, count = 0;
            Map<String, Integer> seen = new HashMap<>();
            for (int right = offset; right + wordLen <= s.length(); right += wordLen) {
                String word = s.substring(right, right + wordLen);
                if (!need.containsKey(word)) {
                    seen.clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                seen.merge(word, 1, Integer::sum);
                count++;
                while (seen.get(word) > need.get(word)) {
                    seen.merge(s.substring(left, left + wordLen), -1, Integer::sum);
                    count--;
                    left += wordLen;
                }
                if (count == m) {
                    res.add(left);
                    seen.merge(s.substring(left, left + wordLen), -1, Integer::sum);
                    count--;
                    left += wordLen;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        int wordLen = words[0].size();
        int m = words.size();
        int n = s.size();
        unordered_map<string, int> need;
        for (const string& w : words) {
            need[w]++;
        }

        vector<int> res;
        for (int offset = 0; offset < wordLen; offset++) {
            int left = offset, count = 0;
            unordered_map<string, int> seen;
            for (int right = offset; right + wordLen <= n; right += wordLen) {
                string word = s.substr(right, wordLen);
                if (need.find(word) == need.end()) {
                    seen.clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                seen[word]++;
                count++;
                while (seen[word] > need[word]) {
                    seen[s.substr(left, wordLen)]--;
                    count--;
                    left += wordLen;
                }
                if (count == m) {
                    res.push_back(left);
                    seen[s.substr(left, wordLen)]--;
                    count--;
                    left += wordLen;
                }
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
     * @param {string[]} words
     * @return {number[]}
     */
    findSubstring(s, words) {
        const wordLen = words[0].length;
        const m = words.length;
        const need = new Map();
        for (const w of words) {
            need.set(w, (need.get(w) || 0) + 1);
        }

        const res = [];
        for (let offset = 0; offset < wordLen; offset++) {
            let left = offset, count = 0;
            let seen = new Map();
            for (let right = offset; right + wordLen <= s.length; right += wordLen) {
                const word = s.substring(right, right + wordLen);
                if (!need.has(word)) {
                    seen = new Map();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                seen.set(word, (seen.get(word) || 0) + 1);
                count++;
                while (seen.get(word) > need.get(word)) {
                    const old = s.substring(left, left + wordLen);
                    seen.set(old, seen.get(old) - 1);
                    count--;
                    left += wordLen;
                }
                if (count === m) {
                    res.push(left);
                    const old = s.substring(left, left + wordLen);
                    seen.set(old, seen.get(old) - 1);
                    count--;
                    left += wordLen;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> FindSubstring(string s, string[] words) {
        int wordLen = words[0].Length;
        int m = words.Length;
        var need = new Dictionary<string, int>();
        foreach (string w in words) {
            need[w] = need.GetValueOrDefault(w, 0) + 1;
        }

        var res = new List<int>();
        for (int offset = 0; offset < wordLen; offset++) {
            int left = offset, count = 0;
            var seen = new Dictionary<string, int>();
            for (int right = offset; right + wordLen <= s.Length; right += wordLen) {
                string word = s.Substring(right, wordLen);
                if (!need.ContainsKey(word)) {
                    seen.Clear();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                seen[word] = seen.GetValueOrDefault(word, 0) + 1;
                count++;
                while (seen[word] > need[word]) {
                    seen[s.Substring(left, wordLen)]--;
                    count--;
                    left += wordLen;
                }
                if (count == m) {
                    res.Add(left);
                    seen[s.Substring(left, wordLen)]--;
                    count--;
                    left += wordLen;
                }
            }
        }

        return res;
    }
}
```

```go
func findSubstring(s string, words []string) []int {
    wordLen := len(words[0])
    m := len(words)
    need := make(map[string]int)
    for _, w := range words {
        need[w]++
    }

    res := []int{}
    for offset := 0; offset < wordLen; offset++ {
        left, count := offset, 0
        seen := make(map[string]int)
        for right := offset; right+wordLen <= len(s); right += wordLen {
            word := s[right : right+wordLen]
            if need[word] == 0 {
                seen = make(map[string]int)
                count = 0
                left = right + wordLen
                continue
            }
            seen[word]++
            count++
            for seen[word] > need[word] {
                seen[s[left:left+wordLen]]--
                count--
                left += wordLen
            }
            if count == m {
                res = append(res, left)
                seen[s[left:left+wordLen]]--
                count--
                left += wordLen
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findSubstring(s: String, words: Array<String>): List<Int> {
        val wordLen = words[0].length
        val m = words.size
        val need = HashMap<String, Int>()
        for (w in words) {
            need[w] = need.getOrDefault(w, 0) + 1
        }

        val res = ArrayList<Int>()
        for (offset in 0 until wordLen) {
            var left = offset
            var count = 0
            val seen = HashMap<String, Int>()
            var right = offset
            while (right + wordLen <= s.length) {
                val word = s.substring(right, right + wordLen)
                if (!need.containsKey(word)) {
                    seen.clear()
                    count = 0
                    left = right + wordLen
                    right += wordLen
                    continue
                }
                seen[word] = seen.getOrDefault(word, 0) + 1
                count++
                while (seen[word]!! > need[word]!!) {
                    val old = s.substring(left, left + wordLen)
                    seen[old] = seen[old]!! - 1
                    count--
                    left += wordLen
                }
                if (count == m) {
                    res.add(left)
                    val old = s.substring(left, left + wordLen)
                    seen[old] = seen[old]!! - 1
                    count--
                    left += wordLen
                }
                right += wordLen
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findSubstring(_ s: String, _ words: [String]) -> [Int] {
        let chars = Array(s.utf8)
        let wordLen = words[0].utf8.count
        let m = words.count
        var need = [String: Int]()
        for w in words {
            need[w, default: 0] += 1
        }

        func piece(_ start: Int) -> String {
            return String(decoding: chars[start..<start + wordLen], as: UTF8.self)
        }

        var res = [Int]()
        for offset in 0..<wordLen {
            var left = offset
            var count = 0
            var seen = [String: Int]()
            var right = offset
            while right + wordLen <= chars.count {
                let word = piece(right)
                guard let needed = need[word] else {
                    seen.removeAll()
                    count = 0
                    left = right + wordLen
                    right += wordLen
                    continue
                }
                seen[word, default: 0] += 1
                count += 1
                while seen[word, default: 0] > needed {
                    seen[piece(left), default: 0] -= 1
                    count -= 1
                    left += wordLen
                }
                if count == m {
                    res.append(left)
                    seen[piece(left), default: 0] -= 1
                    count -= 1
                    left += wordLen
                }
                right += wordLen
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_substring(s: String, words: Vec<String>) -> Vec<i32> {
        let word_len = words[0].len();
        let m = words.len();
        let mut need: HashMap<&str, i32> = HashMap::new();
        for w in &words {
            *need.entry(w.as_str()).or_insert(0) += 1;
        }

        let mut res = Vec::new();
        for offset in 0..word_len {
            let mut left = offset;
            let mut count = 0;
            let mut seen: HashMap<&str, i32> = HashMap::new();
            let mut right = offset;
            while right + word_len <= s.len() {
                let word = &s[right..right + word_len];
                let needed = match need.get(word) {
                    Some(&c) => c,
                    None => {
                        seen.clear();
                        count = 0;
                        left = right + word_len;
                        right += word_len;
                        continue;
                    }
                };
                *seen.entry(word).or_insert(0) += 1;
                count += 1;
                while seen[word] > needed {
                    *seen.get_mut(&s[left..left + word_len]).unwrap() -= 1;
                    count -= 1;
                    left += word_len;
                }
                if count == m {
                    res.push(left as i32);
                    *seen.get_mut(&s[left..left + word_len]).unwrap() -= 1;
                    count -= 1;
                    left += word_len;
                }
                right += word_len;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string[]} words
     * @return {number[]}
     */
    findSubstring(s: string, words: string[]): number[] {
        const wordLen = words[0].length;
        const m = words.length;
        const need = new Map<string, number>();
        for (const w of words) {
            need.set(w, (need.get(w) || 0) + 1);
        }

        const res: number[] = [];
        for (let offset = 0; offset < wordLen; offset++) {
            let left = offset, count = 0;
            let seen = new Map<string, number>();
            for (let right = offset; right + wordLen <= s.length; right += wordLen) {
                const word = s.substring(right, right + wordLen);
                if (!need.has(word)) {
                    seen = new Map<string, number>();
                    count = 0;
                    left = right + wordLen;
                    continue;
                }
                seen.set(word, (seen.get(word) || 0) + 1);
                count++;
                while (seen.get(word)! > need.get(word)!) {
                    const old = s.substring(left, left + wordLen);
                    seen.set(old, seen.get(old)! - 1);
                    count--;
                    left += wordLen;
                }
                if (count === m) {
                    res.push(left);
                    const old = s.substring(left, left + wordLen);
                    seen.set(old, seen.get(old)! - 1);
                    count--;
                    left += wordLen;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) \cdot L)$
- Space complexity: $O(m \cdot L)$

> Where $n$ is the length of `s`, $m$ is the number of words and $L$ is the length of each word. Counting the words costs $O(m \cdot L)$. Each of the $L$ offsets visits about $n / L$ pieces, and slicing and hashing a piece costs $O(L)$.

---

## Common Pitfalls

### Forgetting Duplicate Words

`words` may contain the same word several times (Example 2 uses `"one"` twice). Checking only that each piece is a member of the word set accepts windows that repeat one word and skip another. Count occurrences and compare each count against how many times the word appears in `words`.

### Only Scanning Start Indices Divisible by the Word Length

Matches can start at any index, not just multiples of `L`. In Example 3 the answers are `0`, `1` and `2` for words of length `2`. The sliding window must therefore be run once for each offset from `0` to `L - 1`.

### Not Resetting the Window on an Unknown Word

When a piece is not in `words`, no window containing it can match. Leaving the old counts and `left` pointer in place carries stale words into later windows and produces false matches. Clear the counts and restart the window right after the unknown piece.
