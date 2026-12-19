## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Breadth-First Search (BFS)** - Exploring an implicit graph level by level to find shortest distances
- **Hash Sets and Hash Maps** - Fast word lookups, removing used words, and storing a list of parents per word
- **Backtracking (DFS)** - Rebuilding every path from a parent map by choosing, recursing and undoing
- **Implicit Graphs** - Treating words as nodes and generating neighbors by changing one letter at a time

---

## 1. BFS Storing Whole Paths

### Intuition

Two words are neighbors when they differ in exactly one letter, so the words form a graph and we want **every** shortest path from `beginWord` to `endWord`. A level-by-level BFS finds the shortest length. To also get the paths, we let each BFS node be a complete path instead of a single word: the queue holds paths, and extending a path by one neighbor produces a new, longer path.

One rule keeps the levels honest: a word can appear on several paths in the same level (that is how we find all shortest paths), but once a level is finished, every word reached in it is removed from the available set. Any later visit would arrive on a longer path and so can never be part of a shortest one. The moment a level produces paths ending in `endWord`, we stop after that level and return them.

### Algorithm

1. Put the words in a set. If `endWord` is not in it, return an empty list. Remove `beginWord` from the set.
2. Start with `layer = [[beginWord]]` and an empty result.
3. While `layer` is not empty and no result has been found:
    - Create an empty `used` set and an empty `nextLayer`.
    - For each path in `layer`, take its last word and try every letter at every position.
    - If the new word is in the set, add it to `used`, add the extended path to `nextLayer`, and if it equals `endWord`, also add the extended path to the result.
    - Remove all words in `used` from the set, then set `layer = nextLayer`.
4. Return the result.

::tabs-start

```python
class Solution:
    def findLadders(self, beginWord: str, endWord: str, wordList: List[str]) -> List[List[str]]:
        words = set(wordList)
        if endWord not in words:
            return []
        words.discard(beginWord)

        res = []
        layer = [[beginWord]]
        while layer and not res:
            used = set()
            nextLayer = []
            for path in layer:
                word = path[-1]
                for i in range(len(word)):
                    for c in "abcdefghijklmnopqrstuvwxyz":
                        nei = word[:i] + c + word[i + 1:]
                        if nei in words:
                            used.add(nei)
                            newPath = path + [nei]
                            nextLayer.append(newPath)
                            if nei == endWord:
                                res.append(newPath)
            words -= used
            layer = nextLayer

        return res
```

```java
public class Solution {
    public List<List<String>> findLadders(String beginWord, String endWord, List<String> wordList) {
        Set<String> words = new HashSet<>(wordList);
        List<List<String>> res = new ArrayList<>();
        if (!words.contains(endWord)) {
            return res;
        }
        words.remove(beginWord);

        List<List<String>> layer = new ArrayList<>();
        layer.add(new ArrayList<>(Arrays.asList(beginWord)));

        while (!layer.isEmpty() && res.isEmpty()) {
            Set<String> used = new HashSet<>();
            List<List<String>> nextLayer = new ArrayList<>();
            for (List<String> path : layer) {
                String word = path.get(path.size() - 1);
                char[] chars = word.toCharArray();
                for (int i = 0; i < chars.length; i++) {
                    char orig = chars[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        chars[i] = c;
                        String nei = new String(chars);
                        if (words.contains(nei)) {
                            used.add(nei);
                            List<String> newPath = new ArrayList<>(path);
                            newPath.add(nei);
                            nextLayer.add(newPath);
                            if (nei.equals(endWord)) {
                                res.add(newPath);
                            }
                        }
                    }
                    chars[i] = orig;
                }
            }
            words.removeAll(used);
            layer = nextLayer;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());
        vector<vector<string>> res;
        if (!words.count(endWord)) {
            return res;
        }
        words.erase(beginWord);

        vector<vector<string>> layer = {{beginWord}};
        while (!layer.empty() && res.empty()) {
            unordered_set<string> used;
            vector<vector<string>> nextLayer;
            for (auto& path : layer) {
                string word = path.back();
                for (int i = 0; i < (int)word.size(); i++) {
                    char orig = word[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        word[i] = c;
                        if (words.count(word)) {
                            used.insert(word);
                            vector<string> newPath = path;
                            newPath.push_back(word);
                            nextLayer.push_back(newPath);
                            if (word == endWord) {
                                res.push_back(newPath);
                            }
                        }
                    }
                    word[i] = orig;
                }
            }
            for (auto& w : used) {
                words.erase(w);
            }
            layer = nextLayer;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} beginWord
     * @param {string} endWord
     * @param {string[]} wordList
     * @return {string[][]}
     */
    findLadders(beginWord, endWord, wordList) {
        const words = new Set(wordList);
        if (!words.has(endWord)) {
            return [];
        }
        words.delete(beginWord);

        const res = [];
        let layer = [[beginWord]];
        while (layer.length > 0 && res.length === 0) {
            const used = new Set();
            const nextLayer = [];
            for (const path of layer) {
                const word = path[path.length - 1];
                for (let i = 0; i < word.length; i++) {
                    for (let c = 97; c < 123; c++) {
                        const nei =
                            word.slice(0, i) + String.fromCharCode(c) + word.slice(i + 1);
                        if (words.has(nei)) {
                            used.add(nei);
                            const newPath = [...path, nei];
                            nextLayer.push(newPath);
                            if (nei === endWord) {
                                res.push(newPath);
                            }
                        }
                    }
                }
            }
            for (const w of used) {
                words.delete(w);
            }
            layer = nextLayer;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<string>> FindLadders(string beginWord, string endWord, IList<string> wordList) {
        HashSet<string> words = new HashSet<string>(wordList);
        List<IList<string>> res = new List<IList<string>>();
        if (!words.Contains(endWord)) {
            return res;
        }
        words.Remove(beginWord);

        List<List<string>> layer = new List<List<string>>();
        layer.Add(new List<string> { beginWord });

        while (layer.Count > 0 && res.Count == 0) {
            HashSet<string> used = new HashSet<string>();
            List<List<string>> nextLayer = new List<List<string>>();
            foreach (List<string> path in layer) {
                string word = path[path.Count - 1];
                char[] chars = word.ToCharArray();
                for (int i = 0; i < chars.Length; i++) {
                    char orig = chars[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        chars[i] = c;
                        string nei = new string(chars);
                        if (words.Contains(nei)) {
                            used.Add(nei);
                            List<string> newPath = new List<string>(path);
                            newPath.Add(nei);
                            nextLayer.Add(newPath);
                            if (nei == endWord) {
                                res.Add(newPath);
                            }
                        }
                    }
                    chars[i] = orig;
                }
            }
            words.ExceptWith(used);
            layer = nextLayer;
        }

        return res;
    }
}
```

```go
func findLadders(beginWord string, endWord string, wordList []string) [][]string {
    words := make(map[string]bool)
    for _, w := range wordList {
        words[w] = true
    }
    if !words[endWord] {
        return [][]string{}
    }
    delete(words, beginWord)

    res := [][]string{}
    layer := [][]string{{beginWord}}
    for len(layer) > 0 && len(res) == 0 {
        used := make(map[string]bool)
        nextLayer := [][]string{}
        for _, path := range layer {
            word := []byte(path[len(path)-1])
            for i := 0; i < len(word); i++ {
                orig := word[i]
                for c := byte('a'); c <= 'z'; c++ {
                    word[i] = c
                    nei := string(word)
                    if words[nei] {
                        used[nei] = true
                        newPath := make([]string, len(path), len(path)+1)
                        copy(newPath, path)
                        newPath = append(newPath, nei)
                        nextLayer = append(nextLayer, newPath)
                        if nei == endWord {
                            res = append(res, newPath)
                        }
                    }
                }
                word[i] = orig
            }
        }
        for w := range used {
            delete(words, w)
        }
        layer = nextLayer
    }

    return res
}
```

```kotlin
class Solution {
    fun findLadders(beginWord: String, endWord: String, wordList: List<String>): List<List<String>> {
        val words = wordList.toMutableSet()
        if (endWord !in words) {
            return emptyList()
        }
        words.remove(beginWord)

        val res = mutableListOf<List<String>>()
        var layer = listOf(listOf(beginWord))
        while (layer.isNotEmpty() && res.isEmpty()) {
            val used = mutableSetOf<String>()
            val nextLayer = mutableListOf<List<String>>()
            for (path in layer) {
                val chars = path.last().toCharArray()
                for (i in chars.indices) {
                    val orig = chars[i]
                    for (c in 'a'..'z') {
                        chars[i] = c
                        val nei = String(chars)
                        if (nei in words) {
                            used.add(nei)
                            val newPath = path + nei
                            nextLayer.add(newPath)
                            if (nei == endWord) {
                                res.add(newPath)
                            }
                        }
                    }
                    chars[i] = orig
                }
            }
            words.removeAll(used)
            layer = nextLayer
        }

        return res
    }
}
```

```swift
class Solution {
    func findLadders(_ beginWord: String, _ endWord: String, _ wordList: [String]) -> [[String]] {
        var words = Set(wordList)
        if !words.contains(endWord) {
            return []
        }
        words.remove(beginWord)

        var res = [[String]]()
        var layer = [[beginWord]]
        let letters = Array("abcdefghijklmnopqrstuvwxyz")

        while !layer.isEmpty && res.isEmpty {
            var used = Set<String>()
            var nextLayer = [[String]]()
            for path in layer {
                var chars = Array(path[path.count - 1])
                for i in 0..<chars.count {
                    let orig = chars[i]
                    for c in letters {
                        chars[i] = c
                        let nei = String(chars)
                        if words.contains(nei) {
                            used.insert(nei)
                            let newPath = path + [nei]
                            nextLayer.append(newPath)
                            if nei == endWord {
                                res.append(newPath)
                            }
                        }
                    }
                    chars[i] = orig
                }
            }
            words.subtract(used)
            layer = nextLayer
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_ladders(begin_word: String, end_word: String, word_list: Vec<String>) -> Vec<Vec<String>> {
        let mut words: HashSet<String> = word_list.into_iter().collect();
        if !words.contains(&end_word) {
            return vec![];
        }
        words.remove(&begin_word);

        let mut res: Vec<Vec<String>> = Vec::new();
        let mut layer: Vec<Vec<String>> = vec![vec![begin_word]];

        while !layer.is_empty() && res.is_empty() {
            let mut used: HashSet<String> = HashSet::new();
            let mut next_layer: Vec<Vec<String>> = Vec::new();
            for path in &layer {
                let bytes = path[path.len() - 1].as_bytes().to_vec();
                for i in 0..bytes.len() {
                    for c in b'a'..=b'z' {
                        let mut candidate = bytes.clone();
                        candidate[i] = c;
                        let nei = String::from_utf8(candidate).unwrap();
                        if words.contains(&nei) {
                            used.insert(nei.clone());
                            let mut new_path = path.clone();
                            new_path.push(nei.clone());
                            if nei == end_word {
                                res.push(new_path.clone());
                            }
                            next_layer.push(new_path);
                        }
                    }
                }
            }
            for w in &used {
                words.remove(w);
            }
            layer = next_layer;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} beginWord
     * @param {string} endWord
     * @param {string[]} wordList
     * @return {string[][]}
     */
    findLadders(
        beginWord: string,
        endWord: string,
        wordList: string[],
    ): string[][] {
        const words = new Set<string>(wordList);
        if (!words.has(endWord)) {
            return [];
        }
        words.delete(beginWord);

        const res: string[][] = [];
        let layer: string[][] = [[beginWord]];
        while (layer.length > 0 && res.length === 0) {
            const used = new Set<string>();
            const nextLayer: string[][] = [];
            for (const path of layer) {
                const word = path[path.length - 1];
                for (let i = 0; i < word.length; i++) {
                    for (let c = 97; c < 123; c++) {
                        const nei =
                            word.slice(0, i) + String.fromCharCode(c) + word.slice(i + 1);
                        if (words.has(nei)) {
                            used.add(nei);
                            const newPath = [...path, nei];
                            nextLayer.push(newPath);
                            if (nei === endWord) {
                                res.push(newPath);
                            }
                        }
                    }
                }
            }
            for (const w of used) {
                words.delete(w);
            }
            layer = nextLayer;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m + P \cdot (m^2 + d))$
- Space complexity: $O(n \cdot m + P \cdot d)$

> Where $n$ is the number of words in `wordList`, $m$ is the length of each word, $d$ is the maximum number of words in any path explored, and $P$ is the number of partial paths created across all levels. Building the word set takes $O(n \cdot m)$ time and space. Each partial path tries $26 \cdot m$ candidate words, each costing $O(m)$ to build and hash. Copying a path of word references costs $O(d)$. In implementations that copy the strings too, replace the $d$ term in both bounds with $d \cdot m$. $P$ can grow quickly because paths that lead to dead ends are kept until their level ends.

---

## 2. BFS for Parents, Then Backtracking

### Intuition

Copying whole paths during the search wastes work on branches that never reach `endWord`. Instead, split the job in two.

First, run a BFS that only records, for each word, the list of **parents**: the words in the previous level that can step to it. A word reached from two different parents in the same level keeps both, which is exactly what represents multiple shortest routes. As before, the words of the current level are removed from the available set before the next level begins, so parent links only ever point exactly one level back. The BFS stops after the level that reaches `endWord`.

Second, walk backward from `endWord` through the parent lists with backtracking. Every walk that reaches `beginWord` is one shortest ladder. The parent lists can also hold words on branches that never reach `endWord`, but the walk starts at `endWord`, so it never visits them, and every parent it follows leads back to `beginWord`. Nothing is wasted. Walking backward builds each path reversed, so we reverse it before saving.

### Algorithm

1. Put the words in a set. If `endWord` is not in it, return an empty list.
2. Start with `layer = {beginWord}`, an empty `parents` map and `found = false`.
3. While `layer` is not empty and `found` is false:
    - Remove every word in `layer` from the set.
    - For each word in `layer`, try every letter at every position. If the new word `nei` is still in the set, add `word` to `parents[nei]`, add `nei` to `nextLayer`, and set `found = true` if `nei == endWord`.
    - Set `layer = nextLayer`.
4. If `found` is false, return an empty list.
5. Backtrack from `endWord`:
    - Keep a `path` that starts as `[endWord]`.
    - If the current word is `beginWord`, save a reversed copy of `path`.
    - Otherwise, for each parent of the current word, push it onto `path`, recurse, and pop it.
6. Return the saved ladders.

::tabs-start

```python
class Solution:
    def findLadders(self, beginWord: str, endWord: str, wordList: List[str]) -> List[List[str]]:
        words = set(wordList)
        if endWord not in words:
            return []

        parents = defaultdict(list)
        layer = {beginWord}
        found = False
        while layer and not found:
            words -= layer
            nextLayer = set()
            for word in layer:
                for i in range(len(word)):
                    for c in "abcdefghijklmnopqrstuvwxyz":
                        nei = word[:i] + c + word[i + 1:]
                        if nei in words:
                            if nei == endWord:
                                found = True
                            nextLayer.add(nei)
                            parents[nei].append(word)
            layer = nextLayer

        if not found:
            return []

        res = []
        path = [endWord]

        def backtrack(word):
            if word == beginWord:
                res.append(path[::-1])
                return
            for parent in parents[word]:
                path.append(parent)
                backtrack(parent)
                path.pop()

        backtrack(endWord)
        return res
```

```java
public class Solution {
    private Map<String, List<String>> parents;
    private List<List<String>> res;
    private List<String> path;
    private String beginWord;

    public List<List<String>> findLadders(String beginWord, String endWord, List<String> wordList) {
        Set<String> words = new HashSet<>(wordList);
        if (!words.contains(endWord)) {
            return new ArrayList<>();
        }

        parents = new HashMap<>();
        Set<String> layer = new HashSet<>();
        layer.add(beginWord);
        boolean found = false;

        while (!layer.isEmpty() && !found) {
            words.removeAll(layer);
            Set<String> nextLayer = new HashSet<>();
            for (String word : layer) {
                char[] chars = word.toCharArray();
                for (int i = 0; i < chars.length; i++) {
                    char orig = chars[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        chars[i] = c;
                        String nei = new String(chars);
                        if (words.contains(nei)) {
                            if (nei.equals(endWord)) {
                                found = true;
                            }
                            nextLayer.add(nei);
                            parents.computeIfAbsent(nei, k -> new ArrayList<>()).add(word);
                        }
                    }
                    chars[i] = orig;
                }
            }
            layer = nextLayer;
        }

        if (!found) {
            return new ArrayList<>();
        }

        this.beginWord = beginWord;
        res = new ArrayList<>();
        path = new ArrayList<>();
        path.add(endWord);
        backtrack(endWord);
        return res;
    }

    private void backtrack(String word) {
        if (word.equals(beginWord)) {
            List<String> ladder = new ArrayList<>(path);
            Collections.reverse(ladder);
            res.add(ladder);
            return;
        }
        for (String parent : parents.get(word)) {
            path.add(parent);
            backtrack(parent);
            path.remove(path.size() - 1);
        }
    }
}
```

```cpp
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());
        if (!words.count(endWord)) {
            return {};
        }

        unordered_map<string, vector<string>> parents;
        unordered_set<string> layer = {beginWord};
        bool found = false;

        while (!layer.empty() && !found) {
            for (auto& w : layer) {
                words.erase(w);
            }
            unordered_set<string> nextLayer;
            for (auto& word : layer) {
                string cur = word;
                for (int i = 0; i < (int)cur.size(); i++) {
                    char orig = cur[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        cur[i] = c;
                        if (words.count(cur)) {
                            if (cur == endWord) {
                                found = true;
                            }
                            nextLayer.insert(cur);
                            parents[cur].push_back(word);
                        }
                    }
                    cur[i] = orig;
                }
            }
            layer = nextLayer;
        }

        if (!found) {
            return {};
        }

        vector<vector<string>> res;
        vector<string> path = {endWord};
        backtrack(endWord, beginWord, parents, path, res);
        return res;
    }

private:
    void backtrack(const string& word, const string& beginWord,
                   unordered_map<string, vector<string>>& parents,
                   vector<string>& path, vector<vector<string>>& res) {
        if (word == beginWord) {
            res.push_back(vector<string>(path.rbegin(), path.rend()));
            return;
        }
        for (auto& parent : parents[word]) {
            path.push_back(parent);
            backtrack(parent, beginWord, parents, path, res);
            path.pop_back();
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} beginWord
     * @param {string} endWord
     * @param {string[]} wordList
     * @return {string[][]}
     */
    findLadders(beginWord, endWord, wordList) {
        const words = new Set(wordList);
        if (!words.has(endWord)) {
            return [];
        }

        const parents = new Map();
        let layer = new Set([beginWord]);
        let found = false;

        while (layer.size > 0 && !found) {
            for (const w of layer) {
                words.delete(w);
            }
            const nextLayer = new Set();
            for (const word of layer) {
                for (let i = 0; i < word.length; i++) {
                    for (let c = 97; c < 123; c++) {
                        const nei =
                            word.slice(0, i) + String.fromCharCode(c) + word.slice(i + 1);
                        if (words.has(nei)) {
                            if (nei === endWord) {
                                found = true;
                            }
                            nextLayer.add(nei);
                            if (!parents.has(nei)) {
                                parents.set(nei, []);
                            }
                            parents.get(nei).push(word);
                        }
                    }
                }
            }
            layer = nextLayer;
        }

        if (!found) {
            return [];
        }

        const res = [];
        const path = [endWord];

        const backtrack = (word) => {
            if (word === beginWord) {
                res.push([...path].reverse());
                return;
            }
            for (const parent of parents.get(word)) {
                path.push(parent);
                backtrack(parent);
                path.pop();
            }
        };

        backtrack(endWord);
        return res;
    }
}
```

```csharp
public class Solution {
    private Dictionary<string, List<string>> parents;
    private List<IList<string>> res;
    private List<string> path;
    private string beginWord;

    public IList<IList<string>> FindLadders(string beginWord, string endWord, IList<string> wordList) {
        HashSet<string> words = new HashSet<string>(wordList);
        if (!words.Contains(endWord)) {
            return new List<IList<string>>();
        }

        parents = new Dictionary<string, List<string>>();
        HashSet<string> layer = new HashSet<string> { beginWord };
        bool found = false;

        while (layer.Count > 0 && !found) {
            words.ExceptWith(layer);
            HashSet<string> nextLayer = new HashSet<string>();
            foreach (string word in layer) {
                char[] chars = word.ToCharArray();
                for (int i = 0; i < chars.Length; i++) {
                    char orig = chars[i];
                    for (char c = 'a'; c <= 'z'; c++) {
                        chars[i] = c;
                        string nei = new string(chars);
                        if (words.Contains(nei)) {
                            if (nei == endWord) {
                                found = true;
                            }
                            nextLayer.Add(nei);
                            if (!parents.ContainsKey(nei)) {
                                parents[nei] = new List<string>();
                            }
                            parents[nei].Add(word);
                        }
                    }
                    chars[i] = orig;
                }
            }
            layer = nextLayer;
        }

        if (!found) {
            return new List<IList<string>>();
        }

        this.beginWord = beginWord;
        res = new List<IList<string>>();
        path = new List<string> { endWord };
        Backtrack(endWord);
        return res;
    }

    private void Backtrack(string word) {
        if (word == beginWord) {
            List<string> ladder = new List<string>(path);
            ladder.Reverse();
            res.Add(ladder);
            return;
        }
        foreach (string parent in parents[word]) {
            path.Add(parent);
            Backtrack(parent);
            path.RemoveAt(path.Count - 1);
        }
    }
}
```

```go
func findLadders(beginWord string, endWord string, wordList []string) [][]string {
    words := make(map[string]bool)
    for _, w := range wordList {
        words[w] = true
    }
    if !words[endWord] {
        return [][]string{}
    }

    parents := make(map[string][]string)
    layer := map[string]bool{beginWord: true}
    found := false

    for len(layer) > 0 && !found {
        for w := range layer {
            delete(words, w)
        }
        nextLayer := make(map[string]bool)
        for word := range layer {
            chars := []byte(word)
            for i := 0; i < len(chars); i++ {
                orig := chars[i]
                for c := byte('a'); c <= 'z'; c++ {
                    chars[i] = c
                    nei := string(chars)
                    if words[nei] {
                        if nei == endWord {
                            found = true
                        }
                        nextLayer[nei] = true
                        parents[nei] = append(parents[nei], word)
                    }
                }
                chars[i] = orig
            }
        }
        layer = nextLayer
    }

    if !found {
        return [][]string{}
    }

    res := [][]string{}
    path := []string{endWord}

    var backtrack func(word string)
    backtrack = func(word string) {
        if word == beginWord {
            ladder := make([]string, len(path))
            for i, w := range path {
                ladder[len(path)-1-i] = w
            }
            res = append(res, ladder)
            return
        }
        for _, parent := range parents[word] {
            path = append(path, parent)
            backtrack(parent)
            path = path[:len(path)-1]
        }
    }

    backtrack(endWord)
    return res
}
```

```kotlin
class Solution {
    fun findLadders(beginWord: String, endWord: String, wordList: List<String>): List<List<String>> {
        val words = wordList.toMutableSet()
        if (endWord !in words) {
            return emptyList()
        }

        val parents = HashMap<String, MutableList<String>>()
        var layer = setOf(beginWord)
        var found = false

        while (layer.isNotEmpty() && !found) {
            words.removeAll(layer)
            val nextLayer = HashSet<String>()
            for (word in layer) {
                val chars = word.toCharArray()
                for (i in chars.indices) {
                    val orig = chars[i]
                    for (c in 'a'..'z') {
                        chars[i] = c
                        val nei = String(chars)
                        if (nei in words) {
                            if (nei == endWord) {
                                found = true
                            }
                            nextLayer.add(nei)
                            parents.getOrPut(nei) { mutableListOf() }.add(word)
                        }
                    }
                    chars[i] = orig
                }
            }
            layer = nextLayer
        }

        if (!found) {
            return emptyList()
        }

        val res = mutableListOf<List<String>>()
        val path = mutableListOf(endWord)

        fun backtrack(word: String) {
            if (word == beginWord) {
                res.add(path.reversed())
                return
            }
            for (parent in parents[word]!!) {
                path.add(parent)
                backtrack(parent)
                path.removeAt(path.size - 1)
            }
        }

        backtrack(endWord)
        return res
    }
}
```

```swift
class Solution {
    func findLadders(_ beginWord: String, _ endWord: String, _ wordList: [String]) -> [[String]] {
        var words = Set(wordList)
        if !words.contains(endWord) {
            return []
        }

        var parents = [String: [String]]()
        var layer: Set<String> = [beginWord]
        var found = false
        let letters = Array("abcdefghijklmnopqrstuvwxyz")

        while !layer.isEmpty && !found {
            words.subtract(layer)
            var nextLayer = Set<String>()
            for word in layer {
                var chars = Array(word)
                for i in 0..<chars.count {
                    let orig = chars[i]
                    for c in letters {
                        chars[i] = c
                        let nei = String(chars)
                        if words.contains(nei) {
                            if nei == endWord {
                                found = true
                            }
                            nextLayer.insert(nei)
                            parents[nei, default: []].append(word)
                        }
                    }
                    chars[i] = orig
                }
            }
            layer = nextLayer
        }

        if !found {
            return []
        }

        var res = [[String]]()
        var path = [endWord]

        func backtrack(_ word: String) {
            if word == beginWord {
                res.append(path.reversed())
                return
            }
            for parent in parents[word] ?? [] {
                path.append(parent)
                backtrack(parent)
                path.removeLast()
            }
        }

        backtrack(endWord)
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_ladders(begin_word: String, end_word: String, word_list: Vec<String>) -> Vec<Vec<String>> {
        let mut words: HashSet<String> = word_list.into_iter().collect();
        if !words.contains(&end_word) {
            return vec![];
        }

        let mut parents: HashMap<String, Vec<String>> = HashMap::new();
        let mut layer: HashSet<String> = HashSet::new();
        layer.insert(begin_word.clone());
        let mut found = false;

        while !layer.is_empty() && !found {
            for w in &layer {
                words.remove(w);
            }
            let mut next_layer: HashSet<String> = HashSet::new();
            for word in &layer {
                let bytes = word.as_bytes();
                for i in 0..bytes.len() {
                    for c in b'a'..=b'z' {
                        let mut candidate = bytes.to_vec();
                        candidate[i] = c;
                        let nei = String::from_utf8(candidate).unwrap();
                        if words.contains(&nei) {
                            if nei == end_word {
                                found = true;
                            }
                            parents.entry(nei.clone()).or_default().push(word.clone());
                            next_layer.insert(nei);
                        }
                    }
                }
            }
            layer = next_layer;
        }

        if !found {
            return vec![];
        }

        let mut res: Vec<Vec<String>> = Vec::new();
        let mut path = vec![end_word.clone()];
        Self::backtrack(&end_word, &begin_word, &parents, &mut path, &mut res);
        res
    }

    fn backtrack(
        word: &str,
        begin_word: &str,
        parents: &HashMap<String, Vec<String>>,
        path: &mut Vec<String>,
        res: &mut Vec<Vec<String>>,
    ) {
        if word == begin_word {
            let mut ladder = path.clone();
            ladder.reverse();
            res.push(ladder);
            return;
        }
        if let Some(list) = parents.get(word) {
            for parent in list {
                path.push(parent.clone());
                Self::backtrack(parent, begin_word, parents, path, res);
                path.pop();
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} beginWord
     * @param {string} endWord
     * @param {string[]} wordList
     * @return {string[][]}
     */
    findLadders(
        beginWord: string,
        endWord: string,
        wordList: string[],
    ): string[][] {
        const words = new Set<string>(wordList);
        if (!words.has(endWord)) {
            return [];
        }

        const parents = new Map<string, string[]>();
        let layer = new Set<string>([beginWord]);
        let found = false;

        while (layer.size > 0 && !found) {
            for (const w of layer) {
                words.delete(w);
            }
            const nextLayer = new Set<string>();
            for (const word of layer) {
                for (let i = 0; i < word.length; i++) {
                    for (let c = 97; c < 123; c++) {
                        const nei =
                            word.slice(0, i) + String.fromCharCode(c) + word.slice(i + 1);
                        if (words.has(nei)) {
                            if (nei === endWord) {
                                found = true;
                            }
                            nextLayer.add(nei);
                            if (!parents.has(nei)) {
                                parents.set(nei, []);
                            }
                            parents.get(nei)!.push(word);
                        }
                    }
                }
            }
            layer = nextLayer;
        }

        if (!found) {
            return [];
        }

        const res: string[][] = [];
        const path: string[] = [endWord];

        const backtrack = (word: string): void => {
            if (word === beginWord) {
                res.push([...path].reverse());
                return;
            }
            for (const parent of parents.get(word)!) {
                path.push(parent);
                backtrack(parent);
                path.pop();
            }
        };

        backtrack(endWord);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m^2 + W)$
- Space complexity: $O(n \cdot m + W)$

> Where $n$ is the number of words in `wordList`, $m$ is the length of each word, and $W$ is the total number of words across all returned ladders. The BFS visits each word once and tries $26 \cdot m$ candidates, each costing $O(m)$ to build and hash. The parent lists hold $O(n \cdot m)$ edges in total, since each word has at most $25 \cdot m$ neighbors, and the backtracking only walks paths that reach `beginWord`, so its cost is proportional to the output.

---

## Common Pitfalls

### Removing Words as Soon as They Are Discovered

If a word is deleted from the set the moment it is first reached, a second word in the same level that can also reach it will not find it, and a valid shortest ladder is lost. Remove words only after the whole level has been processed.

### Continuing Past the Level That Reaches the End Word

Finding `endWord` does not mean the search can stop in the middle of a level, since other words in that level may also lead to it. Finish the current level and then stop. Searching deeper would only add longer, non-shortest ladders.

### Forgetting to Reverse the Backtracked Path

Backtracking from `endWord` collects words in reverse order, from the end back to `beginWord`. Each saved path must be reversed (or built from the front) before it is added to the result. Also remember to copy the path when saving it, because the same list is modified by the remaining recursion.
