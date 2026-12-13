## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting & Lexicographical Order** - Understanding that sorting strings places every prefix before any word that extends it.
- **Hash Sets** - Recording valid words in average $O(1)$ lookup time to validate extensions incrementally.
- **Tries (Prefix Trees)** - Storing strings character by character to verify all prefixes of a word in a single linear walk.

---

## 1. Sorting + Hash Set

### Intuition

A word has all of its nonempty prefixes in `words` if and only if its immediate prefix (the word without its last character) is either empty or itself has all of its nonempty prefixes in `words`. This gives us a natural bottom-up property.

If we sort `words` lexicographically, two helpful guarantees hold simultaneously:
1. Every prefix of a word appears **before** the word itself (for example, `"t"`, `"tr"`, `"tre"`, `"tree"`).
2. Among words of equal length, lexicographically smaller words appear first.

We maintain a hash set `valid` initially containing `""`. As we scan the sorted words, a word qualifies if and only if `word[:-1]` is already in `valid`. Whenever a word qualifies, we add it to `valid` and update our answer only when `word.length > answer.length`, which automatically preserves the lexicographically smallest word on ties.

### Algorithm

1. Sort `words` in lexicographical order.
2. Initialize a hash set `valid` containing the empty string `""`, and initialize `answer = ""`.
3. For each `word` in the sorted array:
   - Check whether the prefix formed by dropping the last character of `word` exists in `valid`.
   - If it does, insert `word` into `valid`. If `word.length > answer.length`, set `answer = word`.
4. Return `answer`.

::tabs-start

```python
class Solution:
    def longestWord(self, words: List[str]) -> str:
        valid = {""}
        answer = ""
        for word in sorted(words):
            if word[:-1] in valid:
                valid.add(word)
                if len(word) > len(answer):
                    answer = word
        return answer
```

```java
class Solution {
    public String longestWord(String[] words) {
        Arrays.sort(words);
        Set<String> valid = new HashSet<>();
        valid.add("");
        String answer = "";
        for (String word : words) {
            if (valid.contains(word.substring(0, word.length() - 1))) {
                valid.add(word);
                if (word.length() > answer.length()) {
                    answer = word;
                }
            }
        }
        return answer;
    }
}
```

```cpp
class Solution {
public:
    string longestWord(vector<string>& words) {
        sort(words.begin(), words.end());
        unordered_set<string> valid = {""};
        string answer = "";
        for (const string& word : words) {
            if (valid.count(word.substr(0, word.size() - 1))) {
                valid.insert(word);
                if (word.size() > answer.size()) {
                    answer = word;
                }
            }
        }
        return answer;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {string}
     */
    longestWord(words) {
        const valid = new Set(['']);
        let answer = '';
        for (const word of [...words].sort()) {
            if (valid.has(word.slice(0, -1))) {
                valid.add(word);
                if (word.length > answer.length) {
                    answer = word;
                }
            }
        }
        return answer;
    }
}
```

```csharp
public class Solution {
    public string LongestWord(string[] words) {
        Array.Sort(words, StringComparer.Ordinal);
        var valid = new HashSet<string> { "" };
        string answer = "";
        foreach (string word in words) {
            if (valid.Contains(word.Substring(0, word.Length - 1))) {
                valid.Add(word);
                if (word.Length > answer.Length) {
                    answer = word;
                }
            }
        }
        return answer;
    }
}
```

```go
func longestWord(words []string) string {
    sort.Strings(words)
    valid := map[string]bool{"": true}
    answer := ""
    for _, word := range words {
        if valid[word[:len(word)-1]] {
            valid[word] = true
            if len(word) > len(answer) {
                answer = word
            }
        }
    }
    return answer
}
```

```kotlin
class Solution {
    fun longestWord(words: Array<String>): String {
        val valid = hashSetOf("")
        var answer = ""
        for (word in words.sorted()) {
            if (word.dropLast(1) in valid) {
                valid.add(word)
                if (word.length > answer.length) {
                    answer = word
                }
            }
        }
        return answer
    }
}
```

```swift
class Solution {
    func longestWord(_ words: [String]) -> String {
        var valid: Set<String> = [""]
        var answer = ""
        for word in words.sorted() {
            if valid.contains(String(word.dropLast())) {
                valid.insert(word)
                if word.utf8.count > answer.utf8.count {
                    answer = word
                }
            }
        }
        return answer
    }
}
```

```rust
impl Solution {
    pub fn longest_word(mut words: Vec<String>) -> String {
        words.sort();
        let mut valid = std::collections::HashSet::new();
        valid.insert(String::new());
        let mut answer = String::new();
        for word in words {
            if valid.contains(&word[..word.len() - 1]) {
                if word.len() > answer.len() {
                    answer = word.clone();
                }
                valid.insert(word);
            }
        }
        answer
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {string}
     */
    longestWord(words: string[]): string {
        const valid = new Set<string>(['']);
        let answer = '';
        for (const word of [...words].sort()) {
            if (valid.has(word.slice(0, -1))) {
                valid.add(word);
                if (word.length > answer.length) {
                    answer = word;
                }
            }
        }
        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S \log n)$
- Space complexity: $O(S)$

> Where $n$ is the number of words in `words` and $S$ is the sum of lengths of all words. Sorting dominates the runtime, while hashing and slicing prefixes takes $O(S)$ total time.

---

## 2. Trie (Prefix Tree)

### Intuition

We can eliminate sorting completely and achieve linear time in the total input size $S$ by storing every word in a **Trie**. Each node represents a prefix and carries a boolean flag `isEnd` indicating whether that prefix appeared as a complete word in `words`.

After inserting all words into the Trie, a word has every nonempty prefix present in `words` if and only if every node along its root-to-leaf path has `isEnd == true`. We iterate through `words`, immediately skip any word that cannot improve upon `answer` (either shorter than `answer`, or equal in length and lexicographically $\ge \text{answer}$), and otherwise walk its characters in the Trie to verify that every prefix node is marked `isEnd`.

### Algorithm

1. Build a Trie and insert every `word` in `words`, setting `isEnd = true` at the terminal node of each word.
2. Initialize `answer = ""`.
3. For each `word` in `words`:
   - If `word.length < answer.length` or (`word.length == answer.length` and `word >= answer`), continue to the next word.
   - Walk `word` character by character starting from the Trie root, checking that every visited node has `isEnd == true`.
   - If all prefix nodes have `isEnd == true`, update `answer = word`.
4. Return `answer`.

::tabs-start

```python
class TrieNode:
    __slots__ = ("children", "is_end")

    def __init__(self):
        self.children = {}
        self.is_end = False


class Solution:
    def longestWord(self, words: List[str]) -> str:
        root = TrieNode()
        for word in words:
            cur = root
            for ch in word:
                if ch not in cur.children:
                    cur.children[ch] = TrieNode()
                cur = cur.children[ch]
            cur.is_end = True

        answer = ""
        for word in words:
            if len(word) < len(answer) or (len(word) == len(answer) and word >= answer):
                continue
            cur = root
            valid = True
            for ch in word:
                cur = cur.children[ch]
                if not cur.is_end:
                    valid = False
                    break
            if valid:
                answer = word
        return answer
```

```java
class Solution {
    private static class TrieNode {
        TrieNode[] children = new TrieNode[26];
        boolean isEnd = false;
    }

    public String longestWord(String[] words) {
        TrieNode root = new TrieNode();
        for (String word : words) {
            TrieNode cur = root;
            for (int i = 0; i < word.length(); i++) {
                int idx = word.charAt(i) - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
            }
            cur.isEnd = true;
        }

        String answer = "";
        for (String word : words) {
            if (word.length() < answer.length()
                    || (word.length() == answer.length() && word.compareTo(answer) >= 0)) {
                continue;
            }
            TrieNode cur = root;
            boolean valid = true;
            for (int i = 0; i < word.length(); i++) {
                cur = cur.children[word.charAt(i) - 'a'];
                if (!cur.isEnd) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                answer = word;
            }
        }
        return answer;
    }
}
```

```cpp
class Solution {
    struct TrieNode {
        int children[26]{};
        bool isEnd = false;
    };

public:
    string longestWord(vector<string>& words) {
        vector<TrieNode> nodes(1);
        for (const string& word : words) {
            int cur = 0;
            for (char ch : word) {
                int idx = ch - 'a';
                if (nodes[cur].children[idx] == 0) {
                    int next = nodes.size();
                    nodes[cur].children[idx] = next;
                    nodes.emplace_back();
                }
                cur = nodes[cur].children[idx];
            }
            nodes[cur].isEnd = true;
        }

        string answer = "";
        for (const string& word : words) {
            if (word.size() < answer.size()
                || (word.size() == answer.size() && word >= answer)) {
                continue;
            }
            int cur = 0;
            bool valid = true;
            for (char ch : word) {
                cur = nodes[cur].children[ch - 'a'];
                if (!nodes[cur].isEnd) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                answer = word;
            }
        }
        return answer;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = new Map();
        this.isEnd = false;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {string}
     */
    longestWord(words) {
        const root = new TrieNode();
        for (const word of words) {
            let cur = root;
            for (const ch of word) {
                if (!cur.children.has(ch)) {
                    cur.children.set(ch, new TrieNode());
                }
                cur = cur.children.get(ch);
            }
            cur.isEnd = true;
        }

        let answer = '';
        for (const word of words) {
            if (
                word.length < answer.length ||
                (word.length === answer.length && word >= answer)
            ) {
                continue;
            }
            let cur = root;
            let valid = true;
            for (const ch of word) {
                cur = cur.children.get(ch);
                if (!cur.isEnd) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                answer = word;
            }
        }
        return answer;
    }
}
```

```csharp
public class Solution {
    private class TrieNode {
        public TrieNode[] Children = new TrieNode[26];
        public bool IsEnd = false;
    }

    public string LongestWord(string[] words) {
        TrieNode root = new TrieNode();
        foreach (string word in words) {
            TrieNode cur = root;
            foreach (char ch in word) {
                int idx = ch - 'a';
                if (cur.Children[idx] == null) {
                    cur.Children[idx] = new TrieNode();
                }
                cur = cur.Children[idx];
            }
            cur.IsEnd = true;
        }

        string answer = "";
        foreach (string word in words) {
            if (word.Length < answer.Length ||
                (word.Length == answer.Length && string.CompareOrdinal(word, answer) >= 0)) {
                continue;
            }
            TrieNode cur = root;
            bool valid = true;
            foreach (char ch in word) {
                cur = cur.Children[ch - 'a'];
                if (!cur.IsEnd) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                answer = word;
            }
        }
        return answer;
    }
}
```

```go
type trieNode struct {
    children [26]*trieNode
    isEnd    bool
}

func longestWord(words []string) string {
    root := &trieNode{}
    for _, word := range words {
        cur := root
        for i := 0; i < len(word); i++ {
            idx := word[i] - 'a'
            if cur.children[idx] == nil {
                cur.children[idx] = &trieNode{}
            }
            cur = cur.children[idx]
        }
        cur.isEnd = true
    }

    answer := ""
    for _, word := range words {
        if len(word) < len(answer) || (len(word) == len(answer) && word >= answer) {
            continue
        }
        cur := root
        valid := true
        for i := 0; i < len(word); i++ {
            cur = cur.children[word[i]-'a']
            if !cur.isEnd {
                valid = false
                break
            }
        }
        if valid {
            answer = word
        }
    }
    return answer
}
```

```kotlin
class Solution {
    private class TrieNode {
        val children = arrayOfNulls<TrieNode>(26)
        var isEnd = false
    }

    fun longestWord(words: Array<String>): String {
        val root = TrieNode()
        for (word in words) {
            var cur = root
            for (ch in word) {
                val idx = ch - 'a'
                if (cur.children[idx] == null) {
                    cur.children[idx] = TrieNode()
                }
                cur = cur.children[idx]!!
            }
            cur.isEnd = true
        }

        var answer = ""
        for (word in words) {
            if (word.length < answer.length ||
                (word.length == answer.length && word >= answer)) {
                continue
            }
            var cur = root
            var valid = true
            for (ch in word) {
                cur = cur.children[ch - 'a']!!
                if (!cur.isEnd) {
                    valid = false
                    break
                }
            }
            if (valid) {
                answer = word
            }
        }
        return answer
    }
}
```

```swift
class Solution {
    private class TrieNode {
        var children = [TrieNode?](repeating: nil, count: 26)
        var isEnd = false
    }

    func longestWord(_ words: [String]) -> String {
        let root = TrieNode()
        for word in words {
            var cur = root
            for b in word.utf8 {
                let idx = Int(b - 97)
                if cur.children[idx] == nil {
                    cur.children[idx] = TrieNode()
                }
                cur = cur.children[idx]!
            }
            cur.isEnd = true
        }

        var answer = ""
        for word in words {
            let len = word.utf8.count
            let bestLen = answer.utf8.count
            if len < bestLen || (len == bestLen && word >= answer) {
                continue
            }
            var cur = root
            var valid = true
            for b in word.utf8 {
                cur = cur.children[Int(b - 97)]!
                if !cur.isEnd {
                    valid = false
                    break
                }
            }
            if valid {
                answer = word
            }
        }
        return answer
    }
}
```

```rust
struct TrieNode {
    children: [usize; 26],
    is_end: bool,
}

impl TrieNode {
    fn new() -> Self {
        TrieNode {
            children: [0; 26],
            is_end: false,
        }
    }
}

impl Solution {
    pub fn longest_word(words: Vec<String>) -> String {
        let mut nodes = vec![TrieNode::new()];
        for word in &words {
            let mut cur = 0;
            for &b in word.as_bytes() {
                let idx = (b - b'a') as usize;
                if nodes[cur].children[idx] == 0 {
                    let next = nodes.len();
                    nodes[cur].children[idx] = next;
                    nodes.push(TrieNode::new());
                }
                cur = nodes[cur].children[idx];
            }
            nodes[cur].is_end = true;
        }

        let mut answer = String::new();
        for word in &words {
            if word.len() < answer.len() || (word.len() == answer.len() && word >= &answer) {
                continue;
            }
            let mut cur = 0;
            let mut valid = true;
            for &b in word.as_bytes() {
                cur = nodes[cur].children[(b - b'a') as usize];
                if !nodes[cur].is_end {
                    valid = false;
                    break;
                }
            }
            if valid {
                answer = word.clone();
            }
        }
        answer
    }
}
```

```typescript
class TrieNode {
    children: Map<string, TrieNode>;
    isEnd: boolean;

    constructor() {
        this.children = new Map();
        this.isEnd = false;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {string}
     */
    longestWord(words: string[]): string {
        const root = new TrieNode();
        for (const word of words) {
            let cur = root;
            for (const ch of word) {
                if (!cur.children.has(ch)) {
                    cur.children.set(ch, new TrieNode());
                }
                cur = cur.children.get(ch)!;
            }
            cur.isEnd = true;
        }

        let answer = '';
        for (const word of words) {
            if (
                word.length < answer.length ||
                (word.length === answer.length && word >= answer)
            ) {
                continue;
            }
            let cur = root;
            let valid = true;
            for (const ch of word) {
                cur = cur.children.get(ch)!;
                if (!cur.isEnd) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                answer = word;
            }
        }
        return answer;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(S)$
- Space complexity: $O(S)$

> Where $S$ is the sum of lengths of all words in `words`. Every character is processed once during Trie insertion and at most once during prefix verification.

---

## Common Pitfalls

### Checking Only the Immediate Prefix Without Tracking Validity

Checking whether `word[:-1]` is present in the original `words` set is not enough — `"abc"` can have `"ab"` in `words` while `"a"` is missing (as in `["abc", "ab", "xyz"]`). You must verify that **every** nonempty prefix down to length `1` is present, either inductively via `valid` after sorting or by checking `isEnd` on every node along the Trie path.

### Breaking Ties with `>=` Instead of `>` After Sorting

When using the sorting approach, updating `answer` on `word.length >= answer.length` overwrites the lexicographically smallest word with a larger one of the same length (for example, replacing `"car"` with `"cat"`). Use a strict `>` comparison so the earliest lexicographical match of each length is preserved.
