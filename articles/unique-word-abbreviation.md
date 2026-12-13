## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps & Hash Sets** - Grouping dictionary words by a computed key for $O(1)$ average lookup
- **String Manipulation** - Extracting first and last characters and formatting string lengths

---

## 1. Hash Map of Sets

### Intuition

A query word is unique if no **other** word in the dictionary shares its abbreviation. That means either:
- No word in the dictionary has the same abbreviation, or
- The **only** distinct dictionary word with that abbreviation is the query word itself (duplicate copies of the same word in `dictionary` do not create a conflict).

By grouping dictionary words into a hash map from `abbreviation -> set of distinct words`, each `isUnique(word)` query reduces to checking whether the set for `abbr(word)` is absent or contains only `word`.

### Algorithm

1. Define a helper `abbr(word)` that returns `word` if `word.length <= 2`, and otherwise returns `firstChar + (length - 2) + lastChar`.
2. In the constructor, initialize a hash map `groups` mapping each abbreviation to a set of distinct words, and insert every `word` from `dictionary` into `groups[abbr(word)]`.
3. In `isUnique(word)`:
   - Compute `key = abbr(word)` and look up `group = groups.get(key)`.
   - Return `true` if `group` does not exist, or if `group.size == 1` and `word` is in `group`; otherwise return `false`.

::tabs-start

```python
class ValidWordAbbr:

    def __init__(self, dictionary: List[str]):
        self.groups = {}
        for word in dictionary:
            key = self._abbr(word)
            if key not in self.groups:
                self.groups[key] = set()
            self.groups[key].add(word)

    def _abbr(self, word: str) -> str:
        if len(word) <= 2:
            return word
        return f"{word[0]}{len(word) - 2}{word[-1]}"

    def isUnique(self, word: str) -> bool:
        group = self.groups.get(self._abbr(word))
        return group is None or (len(group) == 1 and word in group)
```

```java
class ValidWordAbbr {
    private Map<String, Set<String>> groups;

    public ValidWordAbbr(String[] dictionary) {
        groups = new HashMap<>();
        for (String word : dictionary) {
            groups.computeIfAbsent(abbr(word), k -> new HashSet<>()).add(word);
        }
    }

    private String abbr(String word) {
        int n = word.length();
        if (n <= 2) {
            return word;
        }
        return word.charAt(0) + String.valueOf(n - 2) + word.charAt(n - 1);
    }

    public boolean isUnique(String word) {
        Set<String> group = groups.get(abbr(word));
        return group == null || (group.size() == 1 && group.contains(word));
    }
}
```

```cpp
class ValidWordAbbr {
private:
    unordered_map<string, unordered_set<string>> groups;

    string abbr(const string& word) const {
        int n = word.size();
        if (n <= 2) {
            return word;
        }
        return word[0] + to_string(n - 2) + word[n - 1];
    }

public:
    ValidWordAbbr(vector<string>& dictionary) {
        for (const string& word : dictionary) {
            groups[abbr(word)].insert(word);
        }
    }

    bool isUnique(string word) {
        auto it = groups.find(abbr(word));
        return it == groups.end() || (it->second.size() == 1 && it->second.count(word));
    }
};
```

```javascript
class ValidWordAbbr {
    /**
     * @param {string[]} dictionary
     */
    constructor(dictionary) {
        this.groups = new Map();
        for (const word of dictionary) {
            const key = this.abbr(word);
            if (!this.groups.has(key)) {
                this.groups.set(key, new Set());
            }
            this.groups.get(key).add(word);
        }
    }

    /**
     * @param {string} word
     * @return {string}
     */
    abbr(word) {
        if (word.length <= 2) {
            return word;
        }
        return `${word[0]}${word.length - 2}${word[word.length - 1]}`;
    }

    /**
     * @param {string} word
     * @return {boolean}
     */
    isUnique(word) {
        const group = this.groups.get(this.abbr(word));
        return !group || (group.size === 1 && group.has(word));
    }
}
```

```csharp
public class ValidWordAbbr {
    private Dictionary<string, HashSet<string>> groups;

    public ValidWordAbbr(string[] dictionary) {
        groups = new Dictionary<string, HashSet<string>>();
        foreach (string word in dictionary) {
            string key = Abbr(word);
            if (!groups.ContainsKey(key)) {
                groups[key] = new HashSet<string>();
            }
            groups[key].Add(word);
        }
    }

    private string Abbr(string word) {
        if (word.Length <= 2) {
            return word;
        }
        return $"{word[0]}{word.Length - 2}{word[word.Length - 1]}";
    }

    public bool IsUnique(string word) {
        return !groups.TryGetValue(Abbr(word), out var group) ||
               (group.Count == 1 && group.Contains(word));
    }
}
```

```go
type ValidWordAbbr struct {
    groups map[string]map[string]bool
}

func abbreviate(word string) string {
    if len(word) <= 2 {
        return word
    }
    return word[:1] + strconv.Itoa(len(word)-2) + word[len(word)-1:]
}

func Constructor(dictionary []string) ValidWordAbbr {
    groups := make(map[string]map[string]bool)
    for _, word := range dictionary {
        key := abbreviate(word)
        if groups[key] == nil {
            groups[key] = make(map[string]bool)
        }
        groups[key][word] = true
    }
    return ValidWordAbbr{groups: groups}
}

func (this *ValidWordAbbr) IsUnique(word string) bool {
    group, ok := this.groups[abbreviate(word)]
    return !ok || (len(group) == 1 && group[word])
}
```

```kotlin
class ValidWordAbbr(dictionary: Array<String>) {
    private val groups = HashMap<String, MutableSet<String>>()

    init {
        for (word in dictionary) {
            groups.computeIfAbsent(abbr(word)) { HashSet() }.add(word)
        }
    }

    private fun abbr(word: String): String {
        if (word.length <= 2) {
            return word
        }
        return "${word.first()}${word.length - 2}${word.last()}"
    }

    fun isUnique(word: String): Boolean {
        val group = groups[abbr(word)]
        return group == null || (group.size == 1 && word in group)
    }
}
```

```swift
class ValidWordAbbr {
    private var groups: [String: Set<String>] = [:]

    init(_ dictionary: [String]) {
        for word in dictionary {
            groups[abbr(word), default: []].insert(word)
        }
    }

    private func abbr(_ word: String) -> String {
        if word.count <= 2 {
            return word
        }
        return "\(word.first!)\(word.count - 2)\(word.last!)"
    }

    func isUnique(_ word: String) -> Bool {
        guard let group = groups[abbr(word)] else {
            return true
        }
        return group.count == 1 && group.contains(word)
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

struct ValidWordAbbr {
    groups: HashMap<String, HashSet<String>>,
}

impl ValidWordAbbr {
    fn abbr(word: &str) -> String {
        let bytes = word.as_bytes();
        if bytes.len() <= 2 {
            word.to_string()
        } else {
            format!(
                "{}{}{}",
                bytes[0] as char,
                bytes.len() - 2,
                bytes[bytes.len() - 1] as char
            )
        }
    }

    fn new(dictionary: Vec<String>) -> Self {
        let mut groups: HashMap<String, HashSet<String>> = HashMap::new();
        for word in dictionary {
            groups.entry(Self::abbr(&word)).or_default().insert(word);
        }
        Self { groups }
    }

    fn is_unique(&self, word: String) -> bool {
        match self.groups.get(&Self::abbr(&word)) {
            None => true,
            Some(group) => group.len() == 1 && group.contains(&word),
        }
    }
}
```

```typescript
class ValidWordAbbr {
    private groups: Map<string, Set<string>>;

    /**
     * @param {string[]} dictionary
     */
    constructor(dictionary: string[]) {
        this.groups = new Map();
        for (const word of dictionary) {
            const key = this.abbr(word);
            let group = this.groups.get(key);
            if (!group) {
                group = new Set();
                this.groups.set(key, group);
            }
            group.add(word);
        }
    }

    /**
     * @param {string} word
     * @return {string}
     */
    private abbr(word: string): string {
        if (word.length <= 2) {
            return word;
        }
        return `${word[0]}${word.length - 2}${word[word.length - 1]}`;
    }

    /**
     * @param {string} word
     * @return {boolean}
     */
    isUnique(word: string): boolean {
        const group = this.groups.get(this.abbr(word));
        return !group || (group.size === 1 && group.has(word));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot L)$ for the constructor, $O(L)$ for `isUnique`
- Space complexity: $O(n \cdot L)$

> Where $n$ is the number of words in `dictionary` and $L$ is the maximum length of a word ($L \le 20$).

---

## 2. Hash Map with Sentinel

### Intuition

Notice that once two **different** dictionary words share the same abbreviation, no query word can ever be unique for that abbreviation—we do not need to keep storing every colliding word in a set.

Instead, we can map each abbreviation to a single string: the first word seen with that abbreviation. If a different word later produces the same abbreviation, we overwrite the entry with an empty string `""` as a collision sentinel (since all valid words have length at least 1). This eliminates every inner hash set and reduces memory usage when many words collide.

### Algorithm

1. Define `abbr(word)` as before: `word` if `word.length <= 2`, otherwise `firstChar + (length - 2) + lastChar`.
2. In the constructor, initialize a map `abbrMap` from abbreviation to string:
   - For each `word` in `dictionary`, compute `key = abbr(word)`.
   - If `key` is not in `abbrMap`, store `abbrMap[key] = word`.
   - Otherwise, if `abbrMap[key] != word`, mark a collision by setting `abbrMap[key] = ""`.
3. In `isUnique(word)`:
   - Compute `key = abbr(word)`.
   - Return `true` if `key` is not in `abbrMap`, or if `abbrMap[key] == word`; otherwise return `false`.

::tabs-start

```python
class ValidWordAbbr:

    def __init__(self, dictionary: List[str]):
        self.abbr_map = {}
        for word in dictionary:
            key = self._abbr(word)
            if key not in self.abbr_map:
                self.abbr_map[key] = word
            elif self.abbr_map[key] != word:
                self.abbr_map[key] = ""

    def _abbr(self, word: str) -> str:
        if len(word) <= 2:
            return word
        return f"{word[0]}{len(word) - 2}{word[-1]}"

    def isUnique(self, word: str) -> bool:
        key = self._abbr(word)
        return key not in self.abbr_map or self.abbr_map[key] == word
```

```java
class ValidWordAbbr {
    private Map<String, String> abbrMap;

    public ValidWordAbbr(String[] dictionary) {
        abbrMap = new HashMap<>();
        for (String word : dictionary) {
            String key = abbr(word);
            if (!abbrMap.containsKey(key)) {
                abbrMap.put(key, word);
            } else if (!abbrMap.get(key).equals(word)) {
                abbrMap.put(key, "");
            }
        }
    }

    private String abbr(String word) {
        int n = word.length();
        if (n <= 2) {
            return word;
        }
        return word.charAt(0) + String.valueOf(n - 2) + word.charAt(n - 1);
    }

    public boolean isUnique(String word) {
        String stored = abbrMap.get(abbr(word));
        return stored == null || stored.equals(word);
    }
}
```

```cpp
class ValidWordAbbr {
private:
    unordered_map<string, string> abbrMap;

    string abbr(const string& word) const {
        int n = word.size();
        if (n <= 2) {
            return word;
        }
        return word[0] + to_string(n - 2) + word[n - 1];
    }

public:
    ValidWordAbbr(vector<string>& dictionary) {
        for (const string& word : dictionary) {
            string key = abbr(word);
            auto it = abbrMap.find(key);
            if (it == abbrMap.end()) {
                abbrMap[key] = word;
            } else if (it->second != word) {
                it->second = "";
            }
        }
    }

    bool isUnique(string word) {
        auto it = abbrMap.find(abbr(word));
        return it == abbrMap.end() || it->second == word;
    }
};
```

```javascript
class ValidWordAbbr {
    /**
     * @param {string[]} dictionary
     */
    constructor(dictionary) {
        this.abbrMap = new Map();
        for (const word of dictionary) {
            const key = this.abbr(word);
            if (!this.abbrMap.has(key)) {
                this.abbrMap.set(key, word);
            } else if (this.abbrMap.get(key) !== word) {
                this.abbrMap.set(key, '');
            }
        }
    }

    /**
     * @param {string} word
     * @return {string}
     */
    abbr(word) {
        if (word.length <= 2) {
            return word;
        }
        return `${word[0]}${word.length - 2}${word[word.length - 1]}`;
    }

    /**
     * @param {string} word
     * @return {boolean}
     */
    isUnique(word) {
        const key = this.abbr(word);
        return !this.abbrMap.has(key) || this.abbrMap.get(key) === word;
    }
}
```

```csharp
public class ValidWordAbbr {
    private Dictionary<string, string> abbrMap;

    public ValidWordAbbr(string[] dictionary) {
        abbrMap = new Dictionary<string, string>();
        foreach (string word in dictionary) {
            string key = Abbr(word);
            if (!abbrMap.TryGetValue(key, out string existing)) {
                abbrMap[key] = word;
            } else if (existing != word) {
                abbrMap[key] = "";
            }
        }
    }

    private string Abbr(string word) {
        if (word.Length <= 2) {
            return word;
        }
        return $"{word[0]}{word.Length - 2}{word[word.Length - 1]}";
    }

    public bool IsUnique(string word) {
        return !abbrMap.TryGetValue(Abbr(word), out string stored) || stored == word;
    }
}
```

```go
type ValidWordAbbr struct {
    abbrMap map[string]string
}

func abbreviate(word string) string {
    if len(word) <= 2 {
        return word
    }
    return word[:1] + strconv.Itoa(len(word)-2) + word[len(word)-1:]
}

func Constructor(dictionary []string) ValidWordAbbr {
    abbrMap := make(map[string]string)
    for _, word := range dictionary {
        key := abbreviate(word)
        if existing, ok := abbrMap[key]; !ok {
            abbrMap[key] = word
        } else if existing != word {
            abbrMap[key] = ""
        }
    }
    return ValidWordAbbr{abbrMap: abbrMap}
}

func (this *ValidWordAbbr) IsUnique(word string) bool {
    stored, ok := this.abbrMap[abbreviate(word)]
    return !ok || stored == word
}
```

```kotlin
class ValidWordAbbr(dictionary: Array<String>) {
    private val abbrMap = HashMap<String, String>()

    init {
        for (word in dictionary) {
            val key = abbr(word)
            val existing = abbrMap[key]
            if (existing == null) {
                abbrMap[key] = word
            } else if (existing != word) {
                abbrMap[key] = ""
            }
        }
    }

    private fun abbr(word: String): String {
        if (word.length <= 2) {
            return word
        }
        return "${word.first()}${word.length - 2}${word.last()}"
    }

    fun isUnique(word: String): Boolean {
        val stored = abbrMap[abbr(word)]
        return stored == null || stored == word
    }
}
```

```swift
class ValidWordAbbr {
    private var abbrMap: [String: String] = [:]

    init(_ dictionary: [String]) {
        for word in dictionary {
            let key = abbr(word)
            if let existing = abbrMap[key] {
                if existing != word {
                    abbrMap[key] = ""
                }
            } else {
                abbrMap[key] = word
            }
        }
    }

    private func abbr(_ word: String) -> String {
        if word.count <= 2 {
            return word
        }
        return "\(word.first!)\(word.count - 2)\(word.last!)"
    }

    func isUnique(_ word: String) -> Bool {
        guard let stored = abbrMap[abbr(word)] else {
            return true
        }
        return stored == word
    }
}
```

```rust
use std::collections::HashMap;

struct ValidWordAbbr {
    abbr_map: HashMap<String, String>,
}

impl ValidWordAbbr {
    fn abbr(word: &str) -> String {
        let bytes = word.as_bytes();
        if bytes.len() <= 2 {
            word.to_string()
        } else {
            format!(
                "{}{}{}",
                bytes[0] as char,
                bytes.len() - 2,
                bytes[bytes.len() - 1] as char
            )
        }
    }

    fn new(dictionary: Vec<String>) -> Self {
        let mut abbr_map: HashMap<String, String> = HashMap::new();
        for word in dictionary {
            let key = Self::abbr(&word);
            abbr_map
                .entry(key)
                .and_modify(|existing| {
                    if *existing != word {
                        existing.clear();
                    }
                })
                .or_insert(word);
        }
        Self { abbr_map }
    }

    fn is_unique(&self, word: String) -> bool {
        match self.abbr_map.get(&Self::abbr(&word)) {
            None => true,
            Some(stored) => *stored == word,
        }
    }
}
```

```typescript
class ValidWordAbbr {
    private abbrMap: Map<string, string>;

    /**
     * @param {string[]} dictionary
     */
    constructor(dictionary: string[]) {
        this.abbrMap = new Map();
        for (const word of dictionary) {
            const key = this.abbr(word);
            const existing = this.abbrMap.get(key);
            if (existing === undefined) {
                this.abbrMap.set(key, word);
            } else if (existing !== word) {
                this.abbrMap.set(key, '');
            }
        }
    }

    /**
     * @param {string} word
     * @return {string}
     */
    private abbr(word: string): string {
        if (word.length <= 2) {
            return word;
        }
        return `${word[0]}${word.length - 2}${word[word.length - 1]}`;
    }

    /**
     * @param {string} word
     * @return {boolean}
     */
    isUnique(word: string): boolean {
        const stored = this.abbrMap.get(this.abbr(word));
        return stored === undefined || stored === word;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot L)$ for the constructor, $O(L)$ for `isUnique`
- Space complexity: $O(m \cdot L)$

> Where $n$ is the number of words in `dictionary`, $m \le n$ is the number of distinct abbreviations, and $L$ is the maximum length of a word ($L \le 20$).

---

## Common Pitfalls

### Counting Duplicate Dictionary Entries as Collisions

The input `dictionary` can contain repeated copies of the same word (for example, `["cat", "cat"]`). Simply incrementing a frequency counter per abbreviation treats the second `"cat"` as a conflict and wrongly returns `false` for `isUnique("cat")`. Always deduplicate by the actual word before marking an abbreviation as ambiguous.

### Abbreviating Words of Length 2 as `a0b`

Words with 1 or 2 letters stay completely unchanged (`"it"` remains `"it"`, not `"i0t"`). Applying the `first + (len - 2) + last` formula unconditionally to 2-letter words produces invalid keys, though checking `len <= 2` cleanly avoids this bug.
