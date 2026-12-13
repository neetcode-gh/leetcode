## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Recursively trying candidate substring assignments and reverting state when a branch fails
- **Hash Maps & Hash Sets** - Enforcing a one-to-one (bijective) mapping between pattern characters and substrings
- **String Manipulation** - Extracting substrings and verifying prefix matches efficiently

---

## 1. Backtracking

### Intuition

Unlike Word Pattern I where words are separated by spaces, here `s` has no delimiters, so we do not know in advance where each mapped substring begins and ends. We can match `pattern` and `s` simultaneously from left to right using backtracking.

To guarantee a **bijection**, we maintain both a map `charToWord` (from pattern character to its assigned non-empty substring) and a set `usedWords` (all substrings currently assigned to some character). If the current pattern character is already mapped, `s` must immediately start with that exact word. Otherwise, we try every possible non-empty prefix starting at `sIdx` that is not already in `usedWords`, assign it, and recurse.

### Algorithm

1. Initialize an empty map `charToWord` and an empty set `usedWords`.
2. Define `backtrack(pIdx, sIdx)`:
    - If `pIdx == pattern.length` or `sIdx == s.length`, return `pIdx == pattern.length && sIdx == s.length`.
    - Let `ch = pattern[pIdx]`.
    - If `ch` is already in `charToWord`:
        - Let `word = charToWord[ch]`.
        - If `s` starting at `sIdx` does not begin with `word`, return `false`.
        - Return `backtrack(pIdx + 1, sIdx + word.length)`.
    - Otherwise, iterate `end` from `sIdx + 1` to `s.length`:
        - Let `candidate = s[sIdx : end]`.
        - If `candidate` is in `usedWords`, continue.
        - Set `charToWord[ch] = candidate` and add `candidate` to `usedWords`.
        - If `backtrack(pIdx + 1, end)` returns `true`, return `true`.
        - Remove `ch` from `charToWord` and `candidate` from `usedWords`.
    - Return `false`.
3. Return `backtrack(0, 0)`.

::tabs-start

```python
class Solution:
    def wordPatternMatch(self, pattern: str, s: str) -> bool:
        char_to_word = {}
        used_words = set()

        def backtrack(p_idx: int, s_idx: int) -> bool:
            if p_idx == len(pattern) or s_idx == len(s):
                return p_idx == len(pattern) and s_idx == len(s)

            ch = pattern[p_idx]
            if ch in char_to_word:
                word = char_to_word[ch]
                if not s.startswith(word, s_idx):
                    return False
                return backtrack(p_idx + 1, s_idx + len(word))

            for end in range(s_idx + 1, len(s) + 1):
                candidate = s[s_idx:end]
                if candidate in used_words:
                    continue
                char_to_word[ch] = candidate
                used_words.add(candidate)
                if backtrack(p_idx + 1, end):
                    return True
                del char_to_word[ch]
                used_words.remove(candidate)

            return False

        return backtrack(0, 0)
```

```java
public class Solution {
    public boolean wordPatternMatch(String pattern, String s) {
        Map<Character, String> charToWord = new HashMap<>();
        Set<String> usedWords = new HashSet<>();
        return backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

    private boolean backtrack(
        int pIdx,
        int sIdx,
        String pattern,
        String s,
        Map<Character, String> charToWord,
        Set<String> usedWords
    ) {
        if (pIdx == pattern.length() || sIdx == s.length()) {
            return pIdx == pattern.length() && sIdx == s.length();
        }

        char ch = pattern.charAt(pIdx);
        if (charToWord.containsKey(ch)) {
            String word = charToWord.get(ch);
            if (!s.startsWith(word, sIdx)) {
                return false;
            }
            return backtrack(pIdx + 1, sIdx + word.length(), pattern, s, charToWord, usedWords);
        }

        for (int end = sIdx + 1; end <= s.length(); end++) {
            String candidate = s.substring(sIdx, end);
            if (usedWords.contains(candidate)) {
                continue;
            }
            charToWord.put(ch, candidate);
            usedWords.add(candidate);
            if (backtrack(pIdx + 1, end, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord.remove(ch);
            usedWords.remove(candidate);
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool wordPatternMatch(string pattern, string s) {
        unordered_map<char, string> charToWord;
        unordered_set<string> usedWords;
        return backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

private:
    bool backtrack(
        int pIdx,
        int sIdx,
        const string& pattern,
        const string& s,
        unordered_map<char, string>& charToWord,
        unordered_set<string>& usedWords
    ) {
        if (pIdx == static_cast<int>(pattern.size()) || sIdx == static_cast<int>(s.size())) {
            return pIdx == static_cast<int>(pattern.size()) && sIdx == static_cast<int>(s.size());
        }

        char ch = pattern[pIdx];
        auto it = charToWord.find(ch);
        if (it != charToWord.end()) {
            const string& word = it->second;
            if (sIdx + word.size() > s.size() || s.compare(sIdx, word.size(), word) != 0) {
                return false;
            }
            return backtrack(pIdx + 1, sIdx + word.size(), pattern, s, charToWord, usedWords);
        }

        for (int end = sIdx + 1; end <= static_cast<int>(s.size()); end++) {
            string candidate = s.substr(sIdx, end - sIdx);
            if (usedWords.count(candidate)) {
                continue;
            }
            charToWord[ch] = candidate;
            usedWords.insert(candidate);
            if (backtrack(pIdx + 1, end, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord.erase(ch);
            usedWords.erase(candidate);
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} pattern
     * @param {string} s
     * @return {boolean}
     */
    wordPatternMatch(pattern, s) {
        const charToWord = new Map();
        const usedWords = new Set();

        const backtrack = (pIdx, sIdx) => {
            if (pIdx === pattern.length || sIdx === s.length) {
                return pIdx === pattern.length && sIdx === s.length;
            }

            const ch = pattern[pIdx];
            if (charToWord.has(ch)) {
                const word = charToWord.get(ch);
                if (!s.startsWith(word, sIdx)) {
                    return false;
                }
                return backtrack(pIdx + 1, sIdx + word.length);
            }

            for (let end = sIdx + 1; end <= s.length; end++) {
                const candidate = s.slice(sIdx, end);
                if (usedWords.has(candidate)) {
                    continue;
                }
                charToWord.set(ch, candidate);
                usedWords.add(candidate);
                if (backtrack(pIdx + 1, end)) {
                    return true;
                }
                charToWord.delete(ch);
                usedWords.delete(candidate);
            }

            return false;
        };

        return backtrack(0, 0);
    }
}
```

```csharp
public class Solution {
    public bool WordPatternMatch(string pattern, string s) {
        var charToWord = new Dictionary<char, string>();
        var usedWords = new HashSet<string>();
        return Backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

    private bool Backtrack(
        int pIdx,
        int sIdx,
        string pattern,
        string s,
        Dictionary<char, string> charToWord,
        HashSet<string> usedWords
    ) {
        if (pIdx == pattern.Length || sIdx == s.Length) {
            return pIdx == pattern.Length && sIdx == s.Length;
        }

        char ch = pattern[pIdx];
        if (charToWord.ContainsKey(ch)) {
            string word = charToWord[ch];
            if (sIdx + word.Length > s.Length ||
                string.CompareOrdinal(s, sIdx, word, 0, word.Length) != 0) {
                return false;
            }
            return Backtrack(pIdx + 1, sIdx + word.Length, pattern, s, charToWord, usedWords);
        }

        for (int end = sIdx + 1; end <= s.Length; end++) {
            string candidate = s.Substring(sIdx, end - sIdx);
            if (usedWords.Contains(candidate)) {
                continue;
            }
            charToWord[ch] = candidate;
            usedWords.Add(candidate);
            if (Backtrack(pIdx + 1, end, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord.Remove(ch);
            usedWords.Remove(candidate);
        }

        return false;
    }
}
```

```go
func wordPatternMatch(pattern string, s string) bool {
    charToWord := make(map[byte]string)
    usedWords := make(map[string]bool)

    var backtrack func(pIdx, sIdx int) bool
    backtrack = func(pIdx, sIdx int) bool {
        if pIdx == len(pattern) || sIdx == len(s) {
            return pIdx == len(pattern) && sIdx == len(s)
        }

        ch := pattern[pIdx]
        if word, ok := charToWord[ch]; ok {
            if sIdx+len(word) > len(s) || s[sIdx:sIdx+len(word)] != word {
                return false
            }
            return backtrack(pIdx+1, sIdx+len(word))
        }

        for end := sIdx + 1; end <= len(s); end++ {
            candidate := s[sIdx:end]
            if usedWords[candidate] {
                continue
            }
            charToWord[ch] = candidate
            usedWords[candidate] = true
            if backtrack(pIdx+1, end) {
                return true
            }
            delete(charToWord, ch)
            delete(usedWords, candidate)
        }

        return false
    }

    return backtrack(0, 0)
}
```

```kotlin
class Solution {
    fun wordPatternMatch(pattern: String, s: String): Boolean {
        val charToWord = HashMap<Char, String>()
        val usedWords = HashSet<String>()

        fun backtrack(pIdx: Int, sIdx: Int): Boolean {
            if (pIdx == pattern.length || sIdx == s.length) {
                return pIdx == pattern.length && sIdx == s.length
            }

            val ch = pattern[pIdx]
            val existing = charToWord[ch]
            if (existing != null) {
                if (!s.startsWith(existing, sIdx)) {
                    return false
                }
                return backtrack(pIdx + 1, sIdx + existing.length)
            }

            for (end in (sIdx + 1)..s.length) {
                val candidate = s.substring(sIdx, end)
                if (candidate in usedWords) {
                    continue
                }
                charToWord[ch] = candidate
                usedWords.add(candidate)
                if (backtrack(pIdx + 1, end)) {
                    return true
                }
                charToWord.remove(ch)
                usedWords.remove(candidate)
            }

            return false
        }

        return backtrack(0, 0)
    }
}
```

```swift
class Solution {
    func wordPatternMatch(_ pattern: String, _ s: String) -> Bool {
        let pChars = Array(pattern)
        let sChars = Array(s)
        var charToWord = [Character: String]()
        var usedWords = Set<String>()

        func backtrack(_ pIdx: Int, _ sIdx: Int) -> Bool {
            if pIdx == pChars.count || sIdx == sChars.count {
                return pIdx == pChars.count && sIdx == sChars.count
            }

            let ch = pChars[pIdx]
            if let word = charToWord[ch] {
                let len = word.count
                if sIdx + len > sChars.count || String(sChars[sIdx..<(sIdx + len)]) != word {
                    return false
                }
                return backtrack(pIdx + 1, sIdx + len)
            }

            for end in (sIdx + 1)...sChars.count {
                let candidate = String(sChars[sIdx..<end])
                if usedWords.contains(candidate) {
                    continue
                }
                charToWord[ch] = candidate
                usedWords.insert(candidate)
                if backtrack(pIdx + 1, end) {
                    return true
                }
                charToWord.removeValue(forKey: ch)
                usedWords.remove(candidate)
            }

            return false
        }

        return backtrack(0, 0)
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn word_pattern_match(pattern: String, s: String) -> bool {
        let p = pattern.as_bytes();
        let mut char_to_word: HashMap<u8, &str> = HashMap::new();
        let mut used_words: HashSet<&str> = HashSet::new();
        Self::backtrack(0, 0, p, &s, &mut char_to_word, &mut used_words)
    }

    fn backtrack<'a>(
        p_idx: usize,
        s_idx: usize,
        p: &[u8],
        s: &'a str,
        char_to_word: &mut HashMap<u8, &'a str>,
        used_words: &mut HashSet<&'a str>,
    ) -> bool {
        if p_idx == p.len() || s_idx == s.len() {
            return p_idx == p.len() && s_idx == s.len();
        }

        let ch = p[p_idx];
        if let Some(&word) = char_to_word.get(&ch) {
            if !s[s_idx..].starts_with(word) {
                return false;
            }
            return Self::backtrack(p_idx + 1, s_idx + word.len(), p, s, char_to_word, used_words);
        }

        for end in (s_idx + 1)..=s.len() {
            let candidate = &s[s_idx..end];
            if used_words.contains(candidate) {
                continue;
            }
            char_to_word.insert(ch, candidate);
            used_words.insert(candidate);
            if Self::backtrack(p_idx + 1, end, p, s, char_to_word, used_words) {
                return true;
            }
            char_to_word.remove(&ch);
            used_words.remove(candidate);
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} pattern
     * @param {string} s
     * @return {boolean}
     */
    wordPatternMatch(pattern: string, s: string): boolean {
        const charToWord = new Map<string, string>();
        const usedWords = new Set<string>();

        const backtrack = (pIdx: number, sIdx: number): boolean => {
            if (pIdx === pattern.length || sIdx === s.length) {
                return pIdx === pattern.length && sIdx === s.length;
            }

            const ch = pattern[pIdx];
            if (charToWord.has(ch)) {
                const word = charToWord.get(ch)!;
                if (!s.startsWith(word, sIdx)) {
                    return false;
                }
                return backtrack(pIdx + 1, sIdx + word.length);
            }

            for (let end = sIdx + 1; end <= s.length; end++) {
                const candidate = s.slice(sIdx, end);
                if (usedWords.has(candidate)) {
                    continue;
                }
                charToWord.set(ch, candidate);
                usedWords.add(candidate);
                if (backtrack(pIdx + 1, end)) {
                    return true;
                }
                charToWord.delete(ch);
                usedWords.delete(candidate);
            }

            return false;
        };

        return backtrack(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(m + n)$

> Where $m$ is the length of `pattern` and $n$ is the length of `s`. Every recursive step advances `sIdx` by at least `1`, so at most $2^n$ partitions of `s` are explored, with up to $O(n)$ work for substring slicing and comparison. The recursion stack takes $O(m)$ space and the stored disjoint substrings take $O(n)$ space.

---

## 2. Backtracking with Length Pruning

### Intuition

When assigning a candidate substring of length `L` to an unmapped character `ch = pattern[pIdx]`, we do not need to try lengths all the way to the end of `s`. Look ahead at the remaining characters in `pattern[pIdx + 1 .. m - 1]`:

- Every occurrence of `ch` (including at `pIdx`, say `sameCount` total occurrences) will consume `L` characters.
- Every other already-mapped character `c` must consume `charToWord[c].length` characters.
- Every other unmapped character must consume at least `1` character (since mappings are non-empty).

If `minOther` is the minimum number of characters required by all remaining non-`ch` positions, then `sameCount * L + minOther <= s.length - sIdx`, giving an exact upper bound `maxLen = (s.length - sIdx - minOther) / sameCount`. Using a fixed 26-slot array for lowercase letters also removes hash-map overhead on character lookups.

### Algorithm

1. Allocate a 26-element string array `charToWord` initialized to empty strings, and an empty set `usedWords`.
2. Define `backtrack(pIdx, sIdx)`:
    - If `pIdx == pattern.length` or `sIdx == s.length`, return `pIdx == pattern.length && sIdx == s.length`.
    - Let `ch = pattern[pIdx]` and `idx = ch - 'a'`.
    - If `charToWord[idx]` is non-empty:
        - Let `word = charToWord[idx]`.
        - If `s` starting at `sIdx` does not begin with `word`, return `false`.
        - Return `backtrack(pIdx + 1, sIdx + word.length)`.
    - Compute `sameCount = 1` and `minOther = 0` by scanning `j` from `pIdx + 1` to `pattern.length - 1`:
        - If `pattern[j] == ch`, increment `sameCount`.
        - Else if `charToWord[pattern[j] - 'a']` is non-empty, add its length to `minOther`.
        - Else add `1` to `minOther`.
    - Compute `remaining = s.length - sIdx - minOther`. If `remaining < sameCount`, return `false`.
    - Set `maxLen = remaining / sameCount` (integer division).
    - For `length` from `1` to `maxLen`:
        - Let `candidate = s[sIdx : sIdx + length]`.
        - If `candidate` is in `usedWords`, continue.
        - Set `charToWord[idx] = candidate`, add `candidate` to `usedWords`, and recurse on `backtrack(pIdx + 1, sIdx + length)`.
        - If it returns `true`, return `true`.
        - Reset `charToWord[idx] = ""` and remove `candidate` from `usedWords`.
    - Return `false`.
3. Return `backtrack(0, 0)`.

::tabs-start

```python
class Solution:
    def wordPatternMatch(self, pattern: str, s: str) -> bool:
        char_to_word = [""] * 26
        used_words = set()

        def backtrack(p_idx: int, s_idx: int) -> bool:
            if p_idx == len(pattern) or s_idx == len(s):
                return p_idx == len(pattern) and s_idx == len(s)

            ch = pattern[p_idx]
            idx = ord(ch) - ord("a")
            if char_to_word[idx]:
                word = char_to_word[idx]
                if not s.startswith(word, s_idx):
                    return False
                return backtrack(p_idx + 1, s_idx + len(word))

            same_count = 1
            min_other = 0
            for j in range(p_idx + 1, len(pattern)):
                if pattern[j] == ch:
                    same_count += 1
                else:
                    mapped = char_to_word[ord(pattern[j]) - ord("a")]
                    min_other += len(mapped) if mapped else 1

            remaining = len(s) - s_idx - min_other
            if remaining < same_count:
                return False

            max_len = remaining // same_count
            for length in range(1, max_len + 1):
                candidate = s[s_idx : s_idx + length]
                if candidate in used_words:
                    continue
                char_to_word[idx] = candidate
                used_words.add(candidate)
                if backtrack(p_idx + 1, s_idx + length):
                    return True
                char_to_word[idx] = ""
                used_words.remove(candidate)

            return False

        return backtrack(0, 0)
```

```java
public class Solution {
    public boolean wordPatternMatch(String pattern, String s) {
        String[] charToWord = new String[26];
        Arrays.fill(charToWord, "");
        Set<String> usedWords = new HashSet<>();
        return backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

    private boolean backtrack(
        int pIdx,
        int sIdx,
        String pattern,
        String s,
        String[] charToWord,
        Set<String> usedWords
    ) {
        if (pIdx == pattern.length() || sIdx == s.length()) {
            return pIdx == pattern.length() && sIdx == s.length();
        }

        char ch = pattern.charAt(pIdx);
        int idx = ch - 'a';
        if (!charToWord[idx].isEmpty()) {
            String word = charToWord[idx];
            if (!s.startsWith(word, sIdx)) {
                return false;
            }
            return backtrack(pIdx + 1, sIdx + word.length(), pattern, s, charToWord, usedWords);
        }

        int sameCount = 1;
        int minOther = 0;
        for (int j = pIdx + 1; j < pattern.length(); j++) {
            char nextCh = pattern.charAt(j);
            if (nextCh == ch) {
                sameCount++;
            } else {
                String mapped = charToWord[nextCh - 'a'];
                minOther += mapped.isEmpty() ? 1 : mapped.length();
            }
        }

        int remaining = s.length() - sIdx - minOther;
        if (remaining < sameCount) {
            return false;
        }

        int maxLen = remaining / sameCount;
        for (int len = 1; len <= maxLen; len++) {
            String candidate = s.substring(sIdx, sIdx + len);
            if (usedWords.contains(candidate)) {
                continue;
            }
            charToWord[idx] = candidate;
            usedWords.add(candidate);
            if (backtrack(pIdx + 1, sIdx + len, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord[idx] = "";
            usedWords.remove(candidate);
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool wordPatternMatch(string pattern, string s) {
        vector<string> charToWord(26, "");
        unordered_set<string> usedWords;
        return backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

private:
    bool backtrack(
        int pIdx,
        int sIdx,
        const string& pattern,
        const string& s,
        vector<string>& charToWord,
        unordered_set<string>& usedWords
    ) {
        int m = pattern.size();
        int n = s.size();
        if (pIdx == m || sIdx == n) {
            return pIdx == m && sIdx == n;
        }

        char ch = pattern[pIdx];
        int idx = ch - 'a';
        if (!charToWord[idx].empty()) {
            const string& word = charToWord[idx];
            if (sIdx + static_cast<int>(word.size()) > n ||
                s.compare(sIdx, word.size(), word) != 0) {
                return false;
            }
            return backtrack(pIdx + 1, sIdx + word.size(), pattern, s, charToWord, usedWords);
        }

        int sameCount = 1;
        int minOther = 0;
        for (int j = pIdx + 1; j < m; j++) {
            if (pattern[j] == ch) {
                sameCount++;
            } else {
                const string& mapped = charToWord[pattern[j] - 'a'];
                minOther += mapped.empty() ? 1 : static_cast<int>(mapped.size());
            }
        }

        int remaining = n - sIdx - minOther;
        if (remaining < sameCount) {
            return false;
        }

        int maxLen = remaining / sameCount;
        for (int len = 1; len <= maxLen; len++) {
            string candidate = s.substr(sIdx, len);
            if (usedWords.count(candidate)) {
                continue;
            }
            charToWord[idx] = candidate;
            usedWords.insert(candidate);
            if (backtrack(pIdx + 1, sIdx + len, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord[idx] = "";
            usedWords.erase(candidate);
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} pattern
     * @param {string} s
     * @return {boolean}
     */
    wordPatternMatch(pattern, s) {
        const charToWord = new Array(26).fill('');
        const usedWords = new Set();

        const backtrack = (pIdx, sIdx) => {
            if (pIdx === pattern.length || sIdx === s.length) {
                return pIdx === pattern.length && sIdx === s.length;
            }

            const ch = pattern[pIdx];
            const idx = ch.charCodeAt(0) - 97;
            if (charToWord[idx] !== '') {
                const word = charToWord[idx];
                if (!s.startsWith(word, sIdx)) {
                    return false;
                }
                return backtrack(pIdx + 1, sIdx + word.length);
            }

            let sameCount = 1;
            let minOther = 0;
            for (let j = pIdx + 1; j < pattern.length; j++) {
                if (pattern[j] === ch) {
                    sameCount++;
                } else {
                    const mapped = charToWord[pattern.charCodeAt(j) - 97];
                    minOther += mapped === '' ? 1 : mapped.length;
                }
            }

            const remaining = s.length - sIdx - minOther;
            if (remaining < sameCount) {
                return false;
            }

            const maxLen = Math.floor(remaining / sameCount);
            for (let len = 1; len <= maxLen; len++) {
                const candidate = s.slice(sIdx, sIdx + len);
                if (usedWords.has(candidate)) {
                    continue;
                }
                charToWord[idx] = candidate;
                usedWords.add(candidate);
                if (backtrack(pIdx + 1, sIdx + len)) {
                    return true;
                }
                charToWord[idx] = '';
                usedWords.delete(candidate);
            }

            return false;
        };

        return backtrack(0, 0);
    }
}
```

```csharp
public class Solution {
    public bool WordPatternMatch(string pattern, string s) {
        string[] charToWord = new string[26];
        for (int i = 0; i < 26; i++) {
            charToWord[i] = "";
        }
        var usedWords = new HashSet<string>();
        return Backtrack(0, 0, pattern, s, charToWord, usedWords);
    }

    private bool Backtrack(
        int pIdx,
        int sIdx,
        string pattern,
        string s,
        string[] charToWord,
        HashSet<string> usedWords
    ) {
        if (pIdx == pattern.Length || sIdx == s.Length) {
            return pIdx == pattern.Length && sIdx == s.Length;
        }

        char ch = pattern[pIdx];
        int idx = ch - 'a';
        if (charToWord[idx].Length > 0) {
            string word = charToWord[idx];
            if (sIdx + word.Length > s.Length ||
                string.CompareOrdinal(s, sIdx, word, 0, word.Length) != 0) {
                return false;
            }
            return Backtrack(pIdx + 1, sIdx + word.Length, pattern, s, charToWord, usedWords);
        }

        int sameCount = 1;
        int minOther = 0;
        for (int j = pIdx + 1; j < pattern.Length; j++) {
            if (pattern[j] == ch) {
                sameCount++;
            } else {
                string mapped = charToWord[pattern[j] - 'a'];
                minOther += mapped.Length == 0 ? 1 : mapped.Length;
            }
        }

        int remaining = s.Length - sIdx - minOther;
        if (remaining < sameCount) {
            return false;
        }

        int maxLen = remaining / sameCount;
        for (int len = 1; len <= maxLen; len++) {
            string candidate = s.Substring(sIdx, len);
            if (usedWords.Contains(candidate)) {
                continue;
            }
            charToWord[idx] = candidate;
            usedWords.Add(candidate);
            if (Backtrack(pIdx + 1, sIdx + len, pattern, s, charToWord, usedWords)) {
                return true;
            }
            charToWord[idx] = "";
            usedWords.Remove(candidate);
        }

        return false;
    }
}
```

```go
func wordPatternMatch(pattern string, s string) bool {
    var charToWord [26]string
    usedWords := make(map[string]bool)

    var backtrack func(pIdx, sIdx int) bool
    backtrack = func(pIdx, sIdx int) bool {
        if pIdx == len(pattern) || sIdx == len(s) {
            return pIdx == len(pattern) && sIdx == len(s)
        }

        ch := pattern[pIdx]
        idx := ch - 'a'
        if charToWord[idx] != "" {
            word := charToWord[idx]
            if sIdx+len(word) > len(s) || s[sIdx:sIdx+len(word)] != word {
                return false
            }
            return backtrack(pIdx+1, sIdx+len(word))
        }

        sameCount := 1
        minOther := 0
        for j := pIdx + 1; j < len(pattern); j++ {
            if pattern[j] == ch {
                sameCount++
            } else {
                mapped := charToWord[pattern[j]-'a']
                if mapped != "" {
                    minOther += len(mapped)
                } else {
                    minOther++
                }
            }
        }

        remaining := len(s) - sIdx - minOther
        if remaining < sameCount {
            return false
        }

        maxLen := remaining / sameCount
        for length := 1; length <= maxLen; length++ {
            candidate := s[sIdx : sIdx+length]
            if usedWords[candidate] {
                continue
            }
            charToWord[idx] = candidate
            usedWords[candidate] = true
            if backtrack(pIdx+1, sIdx+length) {
                return true
            }
            charToWord[idx] = ""
            delete(usedWords, candidate)
        }

        return false
    }

    return backtrack(0, 0)
}
```

```kotlin
class Solution {
    fun wordPatternMatch(pattern: String, s: String): Boolean {
        val charToWord = Array(26) { "" }
        val usedWords = HashSet<String>()

        fun backtrack(pIdx: Int, sIdx: Int): Boolean {
            if (pIdx == pattern.length || sIdx == s.length) {
                return pIdx == pattern.length && sIdx == s.length
            }

            val ch = pattern[pIdx]
            val idx = ch - 'a'
            if (charToWord[idx].isNotEmpty()) {
                val word = charToWord[idx]
                if (!s.startsWith(word, sIdx)) {
                    return false
                }
                return backtrack(pIdx + 1, sIdx + word.length)
            }

            var sameCount = 1
            var minOther = 0
            for (j in (pIdx + 1) until pattern.length) {
                if (pattern[j] == ch) {
                    sameCount++
                } else {
                    val mapped = charToWord[pattern[j] - 'a']
                    minOther += if (mapped.isEmpty()) 1 else mapped.length
                }
            }

            val remaining = s.length - sIdx - minOther
            if (remaining < sameCount) {
                return false
            }

            val maxLen = remaining / sameCount
            for (len in 1..maxLen) {
                val candidate = s.substring(sIdx, sIdx + len)
                if (candidate in usedWords) {
                    continue
                }
                charToWord[idx] = candidate
                usedWords.add(candidate)
                if (backtrack(pIdx + 1, sIdx + len)) {
                    return true
                }
                charToWord[idx] = ""
                usedWords.remove(candidate)
            }

            return false
        }

        return backtrack(0, 0)
    }
}
```

```swift
class Solution {
    func wordPatternMatch(_ pattern: String, _ s: String) -> Bool {
        let pCodes = pattern.unicodeScalars.map { Int($0.value) - 97 }
        let sChars = Array(s)
        var charToWord = [String](repeating: "", count: 26)
        var usedWords = Set<String>()

        func backtrack(_ pIdx: Int, _ sIdx: Int) -> Bool {
            if pIdx == pCodes.count || sIdx == sChars.count {
                return pIdx == pCodes.count && sIdx == sChars.count
            }

            let idx = pCodes[pIdx]
            if !charToWord[idx].isEmpty {
                let word = charToWord[idx]
                let len = word.count
                if sIdx + len > sChars.count || String(sChars[sIdx..<(sIdx + len)]) != word {
                    return false
                }
                return backtrack(pIdx + 1, sIdx + len)
            }

            var sameCount = 1
            var minOther = 0
            for j in (pIdx + 1)..<pCodes.count {
                if pCodes[j] == idx {
                    sameCount += 1
                } else {
                    let mapped = charToWord[pCodes[j]]
                    minOther += mapped.isEmpty ? 1 : mapped.count
                }
            }

            let remaining = sChars.count - sIdx - minOther
            if remaining < sameCount {
                return false
            }

            let maxLen = remaining / sameCount
            for len in 1...maxLen {
                let candidate = String(sChars[sIdx..<(sIdx + len)])
                if usedWords.contains(candidate) {
                    continue
                }
                charToWord[idx] = candidate
                usedWords.insert(candidate)
                if backtrack(pIdx + 1, sIdx + len) {
                    return true
                }
                charToWord[idx] = ""
                usedWords.remove(candidate)
            }

            return false
        }

        return backtrack(0, 0)
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn word_pattern_match(pattern: String, s: String) -> bool {
        let p = pattern.as_bytes();
        let mut char_to_word: [&str; 26] = [""; 26];
        let mut used_words: HashSet<&str> = HashSet::new();
        Self::backtrack(0, 0, p, &s, &mut char_to_word, &mut used_words)
    }

    fn backtrack<'a>(
        p_idx: usize,
        s_idx: usize,
        p: &[u8],
        s: &'a str,
        char_to_word: &mut [&'a str; 26],
        used_words: &mut HashSet<&'a str>,
    ) -> bool {
        if p_idx == p.len() || s_idx == s.len() {
            return p_idx == p.len() && s_idx == s.len();
        }

        let ch = p[p_idx];
        let idx = (ch - b'a') as usize;
        if !char_to_word[idx].is_empty() {
            let word = char_to_word[idx];
            if !s[s_idx..].starts_with(word) {
                return false;
            }
            return Self::backtrack(p_idx + 1, s_idx + word.len(), p, s, char_to_word, used_words);
        }

        let mut same_count = 1usize;
        let mut min_other = 0usize;
        for j in (p_idx + 1)..p.len() {
            if p[j] == ch {
                same_count += 1;
            } else {
                let mapped = char_to_word[(p[j] - b'a') as usize];
                min_other += if mapped.is_empty() { 1 } else { mapped.len() };
            }
        }

        if s.len() - s_idx < min_other + same_count {
            return false;
        }

        let max_len = (s.len() - s_idx - min_other) / same_count;
        for len in 1..=max_len {
            let candidate = &s[s_idx..s_idx + len];
            if used_words.contains(candidate) {
                continue;
            }
            char_to_word[idx] = candidate;
            used_words.insert(candidate);
            if Self::backtrack(p_idx + 1, s_idx + len, p, s, char_to_word, used_words) {
                return true;
            }
            char_to_word[idx] = "";
            used_words.remove(candidate);
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} pattern
     * @param {string} s
     * @return {boolean}
     */
    wordPatternMatch(pattern: string, s: string): boolean {
        const charToWord: string[] = new Array(26).fill('');
        const usedWords = new Set<string>();

        const backtrack = (pIdx: number, sIdx: number): boolean => {
            if (pIdx === pattern.length || sIdx === s.length) {
                return pIdx === pattern.length && sIdx === s.length;
            }

            const ch = pattern[pIdx];
            const idx = ch.charCodeAt(0) - 97;
            if (charToWord[idx] !== '') {
                const word = charToWord[idx];
                if (!s.startsWith(word, sIdx)) {
                    return false;
                }
                return backtrack(pIdx + 1, sIdx + word.length);
            }

            let sameCount = 1;
            let minOther = 0;
            for (let j = pIdx + 1; j < pattern.length; j++) {
                if (pattern[j] === ch) {
                    sameCount++;
                } else {
                    const mapped = charToWord[pattern.charCodeAt(j) - 97];
                    minOther += mapped === '' ? 1 : mapped.length;
                }
            }

            const remaining = s.length - sIdx - minOther;
            if (remaining < sameCount) {
                return false;
            }

            const maxLen = Math.floor(remaining / sameCount);
            for (let len = 1; len <= maxLen; len++) {
                const candidate = s.slice(sIdx, sIdx + len);
                if (usedWords.has(candidate)) {
                    continue;
                }
                charToWord[idx] = candidate;
                usedWords.add(candidate);
                if (backtrack(pIdx + 1, sIdx + len)) {
                    return true;
                }
                charToWord[idx] = '';
                usedWords.delete(candidate);
            }

            return false;
        };

        return backtrack(0, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(m + n)$

> Where $m$ is the length of `pattern` and $n$ is the length of `s`. Although the asymptotic upper bound remains $O(n \cdot 2^n)$, the length bound prunes invalid candidate prefixes immediately before recursing.

---

## Common Pitfalls

### Forgetting the Reverse Uniqueness Check (Bijection)

Mapping characters to substrings with only a single `charToWord` map allows two different pattern characters to map to the same substring (for example, `pattern = "ab"`, `s = "aa"` would falsely map both `'a'` and `'b'` to `"a"`). Always pair `charToWord` with a `usedWords` set to enforce a true bijection.

### Allowing Empty Substring Mappings

Every pattern character must map to a **non-empty** substring. Starting the candidate split loop at `end = sIdx` (length `0`) instead of `sIdx + 1` (length `1`) allows empty matches and can even cause infinite recursion or false positives when `pattern.length > s.length`.

### Not Checking Both Indices at the Base Case

Returning `true` as soon as `pIdx == pattern.length` ignores leftover unmatched characters in `s`, while returning `true` when `sIdx == s.length` ignores leftover characters in `pattern`. A match is valid only when both `pIdx == pattern.length` and `sIdx == s.length` simultaneously.
