## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graph Representation & Traversal (BFS/DFS)** - Modeling synonym pairs as undirected edges so transitive synonyms form connected components
- **Hash Maps & Hash Sets** - Storing adjacency lists, word-to-ID mappings, and visited states for fast lookups
- **Backtracking** - Generating all valid sentences by picking one synonym choice for each word position
- **Disjoint Set Union (Union-Find)** - Merging transitive synonym pairs into equivalence classes and querying group roots efficiently
- **String Splitting, Joining & Sorting** - Tokenizing space-separated words and ordering resulting sentences lexicographically

---

## 1. Breadth First Search

### Intuition

Synonym equivalence is bidirectional and transitive, so the pairs in `synonyms` define an undirected graph over words. Starting from the original sentence `text`, we can treat each sentence as a state and transition to neighboring sentences by replacing any single word with one of its direct synonyms. Running Breadth First Search with a `visit` set discovers every reachable synonymous sentence without infinite loops, and sorting the visited set at the end gives the lexicographical order.

### Algorithm

1. Build an undirected adjacency map `adj` from `synonyms`, adding `t` to `adj[s]` and `s` to `adj[t]` for each pair `[s, t]`.
2. Initialize a set `visit` containing `text` and a queue `q` containing `text`.
3. While `q` is not empty:
   - Pop the front sentence `cur` and split it on spaces into `words`.
   - For each index `i` and word `word = words[i]`:
     - For each neighbor `nei` in `adj[word]`, temporarily set `words[i] = nei`, join `words` with spaces to form `next`, and if `next` is not in `visit`, add it to `visit` and push it to `q`.
     - Restore `words[i] = word`.
4. Convert `visit` into a list, sort it lexicographically, and return it.

::tabs-start

```python
class Solution:
    def generateSentences(self, synonyms: List[List[str]], text: str) -> List[str]:
        adj = defaultdict(list)
        for s, t in synonyms:
            adj[s].append(t)
            adj[t].append(s)

        visit = {text}
        q = deque([text])
        while q:
            cur = q.popleft()
            words = cur.split()
            for i, word in enumerate(words):
                for nei in adj[word]:
                    words[i] = nei
                    nxt = " ".join(words)
                    if nxt not in visit:
                        visit.add(nxt)
                        q.append(nxt)
                words[i] = word

        return sorted(visit)
```

```java
public class Solution {
    public List<String> generateSentences(List<List<String>> synonyms, String text) {
        Map<String, List<String>> adj = new HashMap<>();
        for (List<String> pair : synonyms) {
            adj.computeIfAbsent(pair.get(0), k -> new ArrayList<>()).add(pair.get(1));
            adj.computeIfAbsent(pair.get(1), k -> new ArrayList<>()).add(pair.get(0));
        }

        Set<String> visit = new HashSet<>();
        Queue<String> q = new LinkedList<>();
        visit.add(text);
        q.offer(text);
        while (!q.isEmpty()) {
            String cur = q.poll();
            String[] words = cur.split(" ");
            for (int i = 0; i < words.length; i++) {
                String word = words[i];
                for (String nei : adj.getOrDefault(word, new ArrayList<>())) {
                    words[i] = nei;
                    String next = String.join(" ", words);
                    if (visit.add(next)) {
                        q.offer(next);
                    }
                }
                words[i] = word;
            }
        }

        List<String> res = new ArrayList<>(visit);
        Collections.sort(res);
        return res;
    }
}
```

```cpp
class Solution {
    vector<string> split(const string& s) {
        vector<string> words;
        stringstream ss(s);
        string word;
        while (ss >> word) {
            words.push_back(word);
        }
        return words;
    }

    string join(const vector<string>& words) {
        string res = words[0];
        for (int i = 1; i < words.size(); i++) {
            res += " " + words[i];
        }
        return res;
    }

public:
    vector<string> generateSentences(vector<vector<string>>& synonyms, string text) {
        unordered_map<string, vector<string>> adj;
        for (auto& pair : synonyms) {
            adj[pair[0]].push_back(pair[1]);
            adj[pair[1]].push_back(pair[0]);
        }

        unordered_set<string> visit = {text};
        queue<string> q;
        q.push(text);
        while (!q.empty()) {
            string cur = q.front();
            q.pop();
            vector<string> words = split(cur);
            for (int i = 0; i < words.size(); i++) {
                string word = words[i];
                for (auto& nei : adj[word]) {
                    words[i] = nei;
                    string next = join(words);
                    if (!visit.count(next)) {
                        visit.insert(next);
                        q.push(next);
                    }
                }
                words[i] = word;
            }
        }

        vector<string> res(visit.begin(), visit.end());
        sort(res.begin(), res.end());
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms, text) {
        const adj = new Map();
        for (const [s, t] of synonyms) {
            if (!adj.has(s)) adj.set(s, []);
            if (!adj.has(t)) adj.set(t, []);
            adj.get(s).push(t);
            adj.get(t).push(s);
        }

        const visit = new Set([text]);
        const q = new Queue();
        q.push(text);
        while (!q.isEmpty()) {
            const cur = q.pop();
            const words = cur.split(' ');
            for (let i = 0; i < words.length; i++) {
                const word = words[i];
                for (const nei of adj.get(word) || []) {
                    words[i] = nei;
                    const next = words.join(' ');
                    if (!visit.has(next)) {
                        visit.add(next);
                        q.push(next);
                    }
                }
                words[i] = word;
            }
        }

        return [...visit].sort();
    }
}
```

```csharp
public class Solution {
    public IList<string> GenerateSentences(IList<IList<string>> synonyms, string text) {
        var adj = new Dictionary<string, List<string>>();
        foreach (var pair in synonyms) {
            if (!adj.ContainsKey(pair[0])) adj[pair[0]] = new List<string>();
            if (!adj.ContainsKey(pair[1])) adj[pair[1]] = new List<string>();
            adj[pair[0]].Add(pair[1]);
            adj[pair[1]].Add(pair[0]);
        }

        var visit = new HashSet<string> { text };
        var q = new Queue<string>();
        q.Enqueue(text);
        while (q.Count > 0) {
            string cur = q.Dequeue();
            string[] words = cur.Split(' ');
            for (int i = 0; i < words.Length; i++) {
                string word = words[i];
                if (!adj.ContainsKey(word)) continue;
                foreach (string nei in adj[word]) {
                    words[i] = nei;
                    string next = string.Join(" ", words);
                    if (visit.Add(next)) {
                        q.Enqueue(next);
                    }
                }
                words[i] = word;
            }
        }

        var res = new List<string>(visit);
        res.Sort(string.CompareOrdinal);
        return res;
    }
}
```

```go
func generateSentences(synonyms [][]string, text string) []string {
    adj := map[string][]string{}
    for _, pair := range synonyms {
        adj[pair[0]] = append(adj[pair[0]], pair[1])
        adj[pair[1]] = append(adj[pair[1]], pair[0])
    }

    visit := map[string]bool{text: true}
    q := []string{text}
    for len(q) > 0 {
        cur := q[0]
        q = q[1:]
        words := strings.Split(cur, " ")
        for i, word := range words {
            for _, nei := range adj[word] {
                words[i] = nei
                next := strings.Join(words, " ")
                if !visit[next] {
                    visit[next] = true
                    q = append(q, next)
                }
            }
            words[i] = word
        }
    }

    res := make([]string, 0, len(visit))
    for sentence := range visit {
        res = append(res, sentence)
    }
    sort.Strings(res)
    return res
}
```

```kotlin
class Solution {
    fun generateSentences(synonyms: List<List<String>>, text: String): List<String> {
        val adj = HashMap<String, MutableList<String>>()
        for (pair in synonyms) {
            adj.getOrPut(pair[0]) { mutableListOf() }.add(pair[1])
            adj.getOrPut(pair[1]) { mutableListOf() }.add(pair[0])
        }

        val visit = hashSetOf(text)
        val q = mutableListOf(text)
        var head = 0
        while (head < q.size) {
            val cur = q[head++]
            val words = cur.split(" ").toMutableList()
            for (i in words.indices) {
                val word = words[i]
                for (nei in adj[word] ?: mutableListOf()) {
                    words[i] = nei
                    val next = words.joinToString(" ")
                    if (visit.add(next)) {
                        q.add(next)
                    }
                }
                words[i] = word
            }
        }

        return visit.sorted()
    }
}
```

```swift
class Solution {
    func generateSentences(_ synonyms: [[String]], _ text: String) -> [String] {
        var adj = [String: [String]]()
        for pair in synonyms {
            adj[pair[0], default: []].append(pair[1])
            adj[pair[1], default: []].append(pair[0])
        }

        var visit: Set<String> = [text]
        var q = [text]
        var head = 0
        while head < q.count {
            let cur = q[head]
            head += 1
            var words = cur.split(separator: " ").map(String.init)
            for i in 0..<words.count {
                let word = words[i]
                for nei in adj[word, default: []] {
                    words[i] = nei
                    let next = words.joined(separator: " ")
                    if !visit.contains(next) {
                        visit.insert(next)
                        q.append(next)
                    }
                }
                words[i] = word
            }
        }

        return visit.sorted()
    }
}
```

```rust
use std::collections::{HashMap, HashSet, VecDeque};

impl Solution {
    pub fn generate_sentences(synonyms: Vec<Vec<String>>, text: String) -> Vec<String> {
        let mut adj: HashMap<String, Vec<String>> = HashMap::new();
        for pair in &synonyms {
            adj.entry(pair[0].clone()).or_default().push(pair[1].clone());
            adj.entry(pair[1].clone()).or_default().push(pair[0].clone());
        }

        let mut visit = HashSet::new();
        let mut q = VecDeque::new();
        visit.insert(text.clone());
        q.push_back(text);
        while let Some(cur) = q.pop_front() {
            let mut words: Vec<String> = cur.split(' ').map(String::from).collect();
            for i in 0..words.len() {
                let word = words[i].clone();
                if let Some(neis) = adj.get(&word) {
                    for nei in neis {
                        words[i] = nei.clone();
                        let next = words.join(" ");
                        if visit.insert(next.clone()) {
                            q.push_back(next);
                        }
                    }
                }
                words[i] = word;
            }
        }

        let mut res: Vec<String> = visit.into_iter().collect();
        res.sort();
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms: string[][], text: string): string[] {
        const adj = new Map<string, string[]>();
        for (const [s, t] of synonyms) {
            if (!adj.has(s)) adj.set(s, []);
            if (!adj.has(t)) adj.set(t, []);
            adj.get(s)!.push(t);
            adj.get(t)!.push(s);
        }

        const visit = new Set<string>([text]);
        const q = new Queue();
        q.push(text);
        while (!q.isEmpty()) {
            const cur = q.pop() as string;
            const words = cur.split(' ');
            for (let i = 0; i < words.length; i++) {
                const word = words[i];
                for (const nei of adj.get(word) || []) {
                    words[i] = nei;
                    const next = words.join(' ');
                    if (!visit.has(next)) {
                        visit.add(next);
                        q.push(next);
                    }
                }
                words[i] = word;
            }
        }

        return [...visit].sort();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k * L * (n * m + \log k))$
- Space complexity: $O(k * L)$

> Where $n$ is the number of words in $text$, $m$ is the number of synonym pairs, $k$ is the number of resulting sentences and $L$ is the length of a sentence.

---

## 2. Backtracking

### Intuition

Each word position in `text` can be replaced independently by any word in its synonym connected component. Instead of searching over full sentences and sorting at the end, we can first find the connected component of each word in `text` via DFS and sort each component lexicographically. Backtracking across word positions in order then generates every valid sentence directly in sorted lexicographical order.

### Algorithm

1. Build an undirected adjacency map `adj` from `synonyms`.
2. Split `text` into `words`. For each `word`:
   - Run a DFS over `adj` starting at `word` to collect all words in its connected component into `group`.
   - Sort `group` lexicographically and append it to `options`.
3. Define `backtrack(i)` using a working list `cur`:
   - Base case: when `i == len(words)`, join `cur` with spaces and append the sentence to `res`.
   - Recursive step: for each `word` in `options[i]`, append `word` to `cur`, recurse on `i + 1`, and pop `word` from `cur`.
4. Call `backtrack(0)` and return `res`.

::tabs-start

```python
class Solution:
    def generateSentences(self, synonyms: List[List[str]], text: str) -> List[str]:
        adj = defaultdict(list)
        for s, t in synonyms:
            adj[s].append(t)
            adj[t].append(s)

        def dfs(word, group):
            group.add(word)
            for nei in adj[word]:
                if nei not in group:
                    dfs(nei, group)

        words = text.split()
        options = []
        for word in words:
            group = set()
            dfs(word, group)
            options.append(sorted(group))

        res = []
        cur = []

        def backtrack(i):
            if i == len(words):
                res.append(" ".join(cur))
                return
            for word in options[i]:
                cur.append(word)
                backtrack(i + 1)
                cur.pop()

        backtrack(0)
        return res
```

```java
public class Solution {
    private Map<String, List<String>> adj = new HashMap<>();
    private List<List<String>> options = new ArrayList<>();
    private List<String> res = new ArrayList<>();

    public List<String> generateSentences(List<List<String>> synonyms, String text) {
        for (List<String> pair : synonyms) {
            adj.computeIfAbsent(pair.get(0), k -> new ArrayList<>()).add(pair.get(1));
            adj.computeIfAbsent(pair.get(1), k -> new ArrayList<>()).add(pair.get(0));
        }

        String[] words = text.split(" ");
        for (String word : words) {
            TreeSet<String> group = new TreeSet<>();
            dfs(word, group);
            options.add(new ArrayList<>(group));
        }

        backtrack(0, words.length, new ArrayList<>());
        return res;
    }

    private void dfs(String word, Set<String> group) {
        group.add(word);
        for (String nei : adj.getOrDefault(word, new ArrayList<>())) {
            if (!group.contains(nei)) {
                dfs(nei, group);
            }
        }
    }

    private void backtrack(int i, int n, List<String> cur) {
        if (i == n) {
            res.add(String.join(" ", cur));
            return;
        }
        for (String word : options.get(i)) {
            cur.add(word);
            backtrack(i + 1, n, cur);
            cur.remove(cur.size() - 1);
        }
    }
}
```

```cpp
class Solution {
    unordered_map<string, vector<string>> adj;
    vector<vector<string>> options;
    vector<string> res;

    void dfs(const string& word, set<string>& group) {
        group.insert(word);
        for (auto& nei : adj[word]) {
            if (!group.count(nei)) {
                dfs(nei, group);
            }
        }
    }

    void backtrack(int i, vector<string>& cur) {
        if (i == options.size()) {
            string sentence = cur[0];
            for (int j = 1; j < cur.size(); j++) {
                sentence += " " + cur[j];
            }
            res.push_back(sentence);
            return;
        }
        for (auto& word : options[i]) {
            cur.push_back(word);
            backtrack(i + 1, cur);
            cur.pop_back();
        }
    }

public:
    vector<string> generateSentences(vector<vector<string>>& synonyms, string text) {
        for (auto& pair : synonyms) {
            adj[pair[0]].push_back(pair[1]);
            adj[pair[1]].push_back(pair[0]);
        }

        stringstream ss(text);
        string word;
        while (ss >> word) {
            set<string> group;
            dfs(word, group);
            options.push_back(vector<string>(group.begin(), group.end()));
        }

        vector<string> cur;
        backtrack(0, cur);
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms, text) {
        const adj = new Map();
        for (const [s, t] of synonyms) {
            if (!adj.has(s)) adj.set(s, []);
            if (!adj.has(t)) adj.set(t, []);
            adj.get(s).push(t);
            adj.get(t).push(s);
        }

        const dfs = (word, group) => {
            group.add(word);
            for (const nei of adj.get(word) || []) {
                if (!group.has(nei)) {
                    dfs(nei, group);
                }
            }
        };

        const words = text.split(' ');
        const options = [];
        for (const word of words) {
            const group = new Set();
            dfs(word, group);
            options.push([...group].sort());
        }

        const res = [];
        const cur = [];
        const backtrack = (i) => {
            if (i === words.length) {
                res.push(cur.join(' '));
                return;
            }
            for (const word of options[i]) {
                cur.push(word);
                backtrack(i + 1);
                cur.pop();
            }
        };

        backtrack(0);
        return res;
    }
}
```

```csharp
public class Solution {
    private Dictionary<string, List<string>> adj = new Dictionary<string, List<string>>();
    private List<List<string>> options = new List<List<string>>();
    private List<string> res = new List<string>();

    public IList<string> GenerateSentences(IList<IList<string>> synonyms, string text) {
        foreach (var pair in synonyms) {
            if (!adj.ContainsKey(pair[0])) adj[pair[0]] = new List<string>();
            if (!adj.ContainsKey(pair[1])) adj[pair[1]] = new List<string>();
            adj[pair[0]].Add(pair[1]);
            adj[pair[1]].Add(pair[0]);
        }

        string[] words = text.Split(' ');
        foreach (string word in words) {
            var group = new SortedSet<string>(StringComparer.Ordinal);
            Dfs(word, group);
            options.Add(new List<string>(group));
        }

        Backtrack(0, words.Length, new List<string>());
        return res;
    }

    private void Dfs(string word, SortedSet<string> group) {
        group.Add(word);
        if (!adj.ContainsKey(word)) return;
        foreach (string nei in adj[word]) {
            if (!group.Contains(nei)) {
                Dfs(nei, group);
            }
        }
    }

    private void Backtrack(int i, int n, List<string> cur) {
        if (i == n) {
            res.Add(string.Join(" ", cur));
            return;
        }
        foreach (string word in options[i]) {
            cur.Add(word);
            Backtrack(i + 1, n, cur);
            cur.RemoveAt(cur.Count - 1);
        }
    }
}
```

```go
func generateSentences(synonyms [][]string, text string) []string {
    adj := map[string][]string{}
    for _, pair := range synonyms {
        adj[pair[0]] = append(adj[pair[0]], pair[1])
        adj[pair[1]] = append(adj[pair[1]], pair[0])
    }

    var dfs func(word string, group map[string]bool)
    dfs = func(word string, group map[string]bool) {
        group[word] = true
        for _, nei := range adj[word] {
            if !group[nei] {
                dfs(nei, group)
            }
        }
    }

    words := strings.Split(text, " ")
    options := make([][]string, len(words))
    for i, word := range words {
        group := map[string]bool{}
        dfs(word, group)
        for w := range group {
            options[i] = append(options[i], w)
        }
        sort.Strings(options[i])
    }

    res := []string{}
    cur := []string{}
    var backtrack func(i int)
    backtrack = func(i int) {
        if i == len(words) {
            res = append(res, strings.Join(cur, " "))
            return
        }
        for _, word := range options[i] {
            cur = append(cur, word)
            backtrack(i + 1)
            cur = cur[:len(cur)-1]
        }
    }

    backtrack(0)
    return res
}
```

```kotlin
class Solution {
    private val adj = HashMap<String, MutableList<String>>()
    private val options = mutableListOf<List<String>>()
    private val res = mutableListOf<String>()

    fun generateSentences(synonyms: List<List<String>>, text: String): List<String> {
        for (pair in synonyms) {
            adj.getOrPut(pair[0]) { mutableListOf() }.add(pair[1])
            adj.getOrPut(pair[1]) { mutableListOf() }.add(pair[0])
        }

        val words = text.split(" ")
        for (word in words) {
            val group = HashSet<String>()
            dfs(word, group)
            options.add(group.sorted())
        }

        backtrack(0, words.size, mutableListOf())
        return res
    }

    private fun dfs(word: String, group: HashSet<String>) {
        group.add(word)
        for (nei in adj[word] ?: mutableListOf()) {
            if (nei !in group) {
                dfs(nei, group)
            }
        }
    }

    private fun backtrack(i: Int, n: Int, cur: MutableList<String>) {
        if (i == n) {
            res.add(cur.joinToString(" "))
            return
        }
        for (word in options[i]) {
            cur.add(word)
            backtrack(i + 1, n, cur)
            cur.removeAt(cur.size - 1)
        }
    }
}
```

```swift
class Solution {
    private var adj = [String: [String]]()
    private var options = [[String]]()
    private var res = [String]()

    func generateSentences(_ synonyms: [[String]], _ text: String) -> [String] {
        for pair in synonyms {
            adj[pair[0], default: []].append(pair[1])
            adj[pair[1], default: []].append(pair[0])
        }

        let words = text.split(separator: " ").map(String.init)
        for word in words {
            var group = Set<String>()
            dfs(word, &group)
            options.append(group.sorted())
        }

        var cur = [String]()
        backtrack(0, words.count, &cur)
        return res
    }

    private func dfs(_ word: String, _ group: inout Set<String>) {
        group.insert(word)
        for nei in adj[word, default: []] {
            if !group.contains(nei) {
                dfs(nei, &group)
            }
        }
    }

    private func backtrack(_ i: Int, _ n: Int, _ cur: inout [String]) {
        if i == n {
            res.append(cur.joined(separator: " "))
            return
        }
        for word in options[i] {
            cur.append(word)
            backtrack(i + 1, n, &cur)
            cur.removeLast()
        }
    }
}
```

```rust
use std::collections::{BTreeSet, HashMap};

impl Solution {
    pub fn generate_sentences(synonyms: Vec<Vec<String>>, text: String) -> Vec<String> {
        let mut adj: HashMap<String, Vec<String>> = HashMap::new();
        for pair in &synonyms {
            adj.entry(pair[0].clone()).or_default().push(pair[1].clone());
            adj.entry(pair[1].clone()).or_default().push(pair[0].clone());
        }

        let mut options: Vec<Vec<String>> = Vec::new();
        for word in text.split(' ') {
            let mut group = BTreeSet::new();
            Self::dfs(word, &adj, &mut group);
            options.push(group.into_iter().collect());
        }

        let mut res = Vec::new();
        let mut cur = Vec::new();
        Self::backtrack(0, &options, &mut cur, &mut res);
        res
    }

    fn dfs(word: &str, adj: &HashMap<String, Vec<String>>, group: &mut BTreeSet<String>) {
        group.insert(word.to_string());
        if let Some(neis) = adj.get(word) {
            for nei in neis {
                if !group.contains(nei) {
                    Self::dfs(nei, adj, group);
                }
            }
        }
    }

    fn backtrack(i: usize, options: &Vec<Vec<String>>, cur: &mut Vec<String>, res: &mut Vec<String>) {
        if i == options.len() {
            res.push(cur.join(" "));
            return;
        }
        for word in &options[i] {
            cur.push(word.clone());
            Self::backtrack(i + 1, options, cur, res);
            cur.pop();
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms: string[][], text: string): string[] {
        const adj = new Map<string, string[]>();
        for (const [s, t] of synonyms) {
            if (!adj.has(s)) adj.set(s, []);
            if (!adj.has(t)) adj.set(t, []);
            adj.get(s)!.push(t);
            adj.get(t)!.push(s);
        }

        const dfs = (word: string, group: Set<string>): void => {
            group.add(word);
            for (const nei of adj.get(word) || []) {
                if (!group.has(nei)) {
                    dfs(nei, group);
                }
            }
        };

        const words = text.split(' ');
        const options: string[][] = [];
        for (const word of words) {
            const group = new Set<string>();
            dfs(word, group);
            options.push([...group].sort());
        }

        const res: string[] = [];
        const cur: string[] = [];
        const backtrack = (i: number): void => {
            if (i === words.length) {
                res.push(cur.join(' '));
                return;
            }
            for (const word of options[i]) {
                cur.push(word);
                backtrack(i + 1);
                cur.pop();
            }
        };

        backtrack(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m \log m + k * L)$
- Space complexity: $O(n * m + k * L)$

> Where $n$ is the number of words in $text$, $m$ is the number of synonym pairs, $k$ is the number of resulting sentences and $L$ is the length of a sentence.

---

## 3. Disjoint Set Union

### Intuition

Finding synonym groups is a classic connected-components problem, and repeated DFS traversals recompute the same component whenever multiple words in `text` belong to it. Using a Disjoint Set Union (Union-Find) data structure lets us merge all synonym pairs once, collect and sort each equivalence class once, and then look up each word's sorted synonym list in nearly $O(1)$ time before backtracking to build the final sentences.

### Algorithm

1. Assign every distinct word appearing in `synonyms` a unique integer ID in a map `ids`.
2. Initialize a `DSU` of size `len(ids)` and call `union(ids[s], ids[t])` for every pair `[s, t]` in `synonyms`.
3. Group all words in `ids` by their root `dsu.find(id)` into a map `groups`, and sort every group lexicographically.
4. Split `text` into `words`. For each `word`, append `groups[dsu.find(ids[word])]` to `options` if `word` is in `ids`; otherwise append `[word]`.
5. Run `backtrack(0)` over `options` to build and collect all space-joined sentences into `res`, and return `res`.

::tabs-start

```python
class DSU:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [1] * n

    def find(self, node):
        cur = node
        while cur != self.parent[cur]:
            self.parent[cur] = self.parent[self.parent[cur]]
            cur = self.parent[cur]
        return cur

    def union(self, u, v):
        pu = self.find(u)
        pv = self.find(v)
        if pu == pv:
            return False
        if self.rank[pv] > self.rank[pu]:
            pu, pv = pv, pu
        self.parent[pv] = pu
        self.rank[pu] += self.rank[pv]
        return True

class Solution:
    def generateSentences(self, synonyms: List[List[str]], text: str) -> List[str]:
        ids = {}
        for pair in synonyms:
            for word in pair:
                if word not in ids:
                    ids[word] = len(ids)

        dsu = DSU(len(ids))
        for s, t in synonyms:
            dsu.union(ids[s], ids[t])

        groups = defaultdict(list)
        for word, i in ids.items():
            groups[dsu.find(i)].append(word)
        for root in groups:
            groups[root].sort()

        words = text.split()
        options = []
        for word in words:
            if word in ids:
                options.append(groups[dsu.find(ids[word])])
            else:
                options.append([word])

        res = []
        cur = []

        def backtrack(i):
            if i == len(words):
                res.append(" ".join(cur))
                return
            for word in options[i]:
                cur.append(word)
                backtrack(i + 1)
                cur.pop()

        backtrack(0)
        return res
```

```java
class DSU {
    int[] parent;
    int[] rank;

    public DSU(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    public int find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    public boolean union(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            int temp = pu;
            pu = pv;
            pv = temp;
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
}

public class Solution {
    private List<List<String>> options = new ArrayList<>();
    private List<String> res = new ArrayList<>();

    public List<String> generateSentences(List<List<String>> synonyms, String text) {
        Map<String, Integer> ids = new HashMap<>();
        for (List<String> pair : synonyms) {
            for (String word : pair) {
                ids.putIfAbsent(word, ids.size());
            }
        }

        DSU dsu = new DSU(ids.size());
        for (List<String> pair : synonyms) {
            dsu.union(ids.get(pair.get(0)), ids.get(pair.get(1)));
        }

        Map<Integer, List<String>> groups = new HashMap<>();
        for (Map.Entry<String, Integer> entry : ids.entrySet()) {
            int root = dsu.find(entry.getValue());
            groups.computeIfAbsent(root, k -> new ArrayList<>()).add(entry.getKey());
        }
        for (List<String> group : groups.values()) {
            Collections.sort(group);
        }

        String[] words = text.split(" ");
        for (String word : words) {
            if (ids.containsKey(word)) {
                options.add(groups.get(dsu.find(ids.get(word))));
            } else {
                options.add(List.of(word));
            }
        }

        backtrack(0, words.length, new ArrayList<>());
        return res;
    }

    private void backtrack(int i, int n, List<String> cur) {
        if (i == n) {
            res.add(String.join(" ", cur));
            return;
        }
        for (String word : options.get(i)) {
            cur.add(word);
            backtrack(i + 1, n, cur);
            cur.remove(cur.size() - 1);
        }
    }
}
```

```cpp
class DSU {
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    bool unionSets(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            swap(pu, pv);
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
};

class Solution {
    vector<vector<string>> options;
    vector<string> res;

    void backtrack(int i, vector<string>& cur) {
        if (i == options.size()) {
            string sentence = cur[0];
            for (int j = 1; j < cur.size(); j++) {
                sentence += " " + cur[j];
            }
            res.push_back(sentence);
            return;
        }
        for (auto& word : options[i]) {
            cur.push_back(word);
            backtrack(i + 1, cur);
            cur.pop_back();
        }
    }

public:
    vector<string> generateSentences(vector<vector<string>>& synonyms, string text) {
        unordered_map<string, int> ids;
        for (auto& pair : synonyms) {
            for (auto& word : pair) {
                if (!ids.count(word)) {
                    int id = ids.size();
                    ids[word] = id;
                }
            }
        }

        DSU dsu(ids.size());
        for (auto& pair : synonyms) {
            dsu.unionSets(ids[pair[0]], ids[pair[1]]);
        }

        unordered_map<int, vector<string>> groups;
        for (auto& [word, id] : ids) {
            groups[dsu.find(id)].push_back(word);
        }
        for (auto& [root, group] : groups) {
            sort(group.begin(), group.end());
        }

        stringstream ss(text);
        string word;
        while (ss >> word) {
            if (ids.count(word)) {
                options.push_back(groups[dsu.find(ids[word])]);
            } else {
                options.push_back({word});
            }
        }

        vector<string> cur;
        backtrack(0, cur);
        return res;
    }
};
```

```javascript
class DSU {
    /**
     * @param {number} n
     */
    constructor(n) {
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.rank = Array(n).fill(1);
    }

    /**
     * @param {number} node
     * @return {number}
     */
    find(node) {
        let cur = node;
        while (cur !== this.parent[cur]) {
            this.parent[cur] = this.parent[this.parent[cur]];
            cur = this.parent[cur];
        }
        return cur;
    }

    /**
     * @param {number} u
     * @param {number} v
     * @return {boolean}
     */
    union(u, v) {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) {
            return false;
        }
        if (this.rank[pv] > this.rank[pu]) {
            [pu, pv] = [pv, pu];
        }
        this.parent[pv] = pu;
        this.rank[pu] += this.rank[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms, text) {
        const ids = new Map();
        for (const pair of synonyms) {
            for (const word of pair) {
                if (!ids.has(word)) {
                    ids.set(word, ids.size);
                }
            }
        }

        const dsu = new DSU(ids.size);
        for (const [s, t] of synonyms) {
            dsu.union(ids.get(s), ids.get(t));
        }

        const groups = new Map();
        for (const [word, id] of ids) {
            const root = dsu.find(id);
            if (!groups.has(root)) groups.set(root, []);
            groups.get(root).push(word);
        }
        for (const group of groups.values()) {
            group.sort();
        }

        const words = text.split(' ');
        const options = words.map((word) =>
            ids.has(word) ? groups.get(dsu.find(ids.get(word))) : [word],
        );

        const res = [];
        const cur = [];
        const backtrack = (i) => {
            if (i === words.length) {
                res.push(cur.join(' '));
                return;
            }
            for (const word of options[i]) {
                cur.push(word);
                backtrack(i + 1);
                cur.pop();
            }
        };

        backtrack(0);
        return res;
    }
}
```

```csharp
public class DSU {
    private int[] parent;
    private int[] rank;

    public DSU(int n) {
        parent = new int[n];
        rank = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
        }
    }

    public int Find(int node) {
        int cur = node;
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]];
            cur = parent[cur];
        }
        return cur;
    }

    public bool Union(int u, int v) {
        int pu = Find(u);
        int pv = Find(v);
        if (pu == pv) {
            return false;
        }
        if (rank[pv] > rank[pu]) {
            int temp = pu;
            pu = pv;
            pv = temp;
        }
        parent[pv] = pu;
        rank[pu] += rank[pv];
        return true;
    }
}

public class Solution {
    private List<List<string>> options = new List<List<string>>();
    private List<string> res = new List<string>();

    public IList<string> GenerateSentences(IList<IList<string>> synonyms, string text) {
        var ids = new Dictionary<string, int>();
        foreach (var pair in synonyms) {
            foreach (string word in pair) {
                if (!ids.ContainsKey(word)) {
                    ids[word] = ids.Count;
                }
            }
        }

        var dsu = new DSU(ids.Count);
        foreach (var pair in synonyms) {
            dsu.Union(ids[pair[0]], ids[pair[1]]);
        }

        var groups = new Dictionary<int, List<string>>();
        foreach (var entry in ids) {
            int root = dsu.Find(entry.Value);
            if (!groups.ContainsKey(root)) groups[root] = new List<string>();
            groups[root].Add(entry.Key);
        }
        foreach (var group in groups.Values) {
            group.Sort(string.CompareOrdinal);
        }

        string[] words = text.Split(' ');
        foreach (string word in words) {
            if (ids.ContainsKey(word)) {
                options.Add(groups[dsu.Find(ids[word])]);
            } else {
                options.Add(new List<string> { word });
            }
        }

        Backtrack(0, words.Length, new List<string>());
        return res;
    }

    private void Backtrack(int i, int n, List<string> cur) {
        if (i == n) {
            res.Add(string.Join(" ", cur));
            return;
        }
        foreach (string word in options[i]) {
            cur.Add(word);
            Backtrack(i + 1, n, cur);
            cur.RemoveAt(cur.Count - 1);
        }
    }
}
```

```go
type DSU struct {
    parent []int
    rank   []int
}

func NewDSU(n int) *DSU {
    dsu := &DSU{
        parent: make([]int, n),
        rank:   make([]int, n),
    }
    for i := 0; i < n; i++ {
        dsu.parent[i] = i
        dsu.rank[i] = 1
    }
    return dsu
}

func (dsu *DSU) Find(node int) int {
    cur := node
    for cur != dsu.parent[cur] {
        dsu.parent[cur] = dsu.parent[dsu.parent[cur]]
        cur = dsu.parent[cur]
    }
    return cur
}

func (dsu *DSU) Union(u, v int) bool {
    pu := dsu.Find(u)
    pv := dsu.Find(v)
    if pu == pv {
        return false
    }
    if dsu.rank[pv] > dsu.rank[pu] {
        pu, pv = pv, pu
    }
    dsu.parent[pv] = pu
    dsu.rank[pu] += dsu.rank[pv]
    return true
}

func generateSentences(synonyms [][]string, text string) []string {
    ids := map[string]int{}
    for _, pair := range synonyms {
        for _, word := range pair {
            if _, ok := ids[word]; !ok {
                ids[word] = len(ids)
            }
        }
    }

    dsu := NewDSU(len(ids))
    for _, pair := range synonyms {
        dsu.Union(ids[pair[0]], ids[pair[1]])
    }

    groups := map[int][]string{}
    for word, id := range ids {
        root := dsu.Find(id)
        groups[root] = append(groups[root], word)
    }
    for _, group := range groups {
        sort.Strings(group)
    }

    words := strings.Split(text, " ")
    options := make([][]string, len(words))
    for i, word := range words {
        if id, ok := ids[word]; ok {
            options[i] = groups[dsu.Find(id)]
        } else {
            options[i] = []string{word}
        }
    }

    res := []string{}
    cur := []string{}
    var backtrack func(i int)
    backtrack = func(i int) {
        if i == len(words) {
            res = append(res, strings.Join(cur, " "))
            return
        }
        for _, word := range options[i] {
            cur = append(cur, word)
            backtrack(i + 1)
            cur = cur[:len(cur)-1]
        }
    }

    backtrack(0)
    return res
}
```

```kotlin
class DSU(n: Int) {
    val parent = IntArray(n) { it }
    val rank = IntArray(n) { 1 }

    fun find(node: Int): Int {
        var cur = node
        while (cur != parent[cur]) {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    fun union(u: Int, v: Int): Boolean {
        val pu = find(u)
        val pv = find(v)
        if (pu == pv) {
            return false
        }
        if (rank[pv] > rank[pu]) {
            parent[pu] = pv
            rank[pv] += rank[pu]
        } else {
            parent[pv] = pu
            rank[pu] += rank[pv]
        }
        return true
    }
}

class Solution {
    private val options = mutableListOf<List<String>>()
    private val res = mutableListOf<String>()

    fun generateSentences(synonyms: List<List<String>>, text: String): List<String> {
        val ids = HashMap<String, Int>()
        for (pair in synonyms) {
            for (word in pair) {
                if (word !in ids) {
                    ids[word] = ids.size
                }
            }
        }

        val dsu = DSU(ids.size)
        for (pair in synonyms) {
            dsu.union(ids[pair[0]]!!, ids[pair[1]]!!)
        }

        val groups = HashMap<Int, MutableList<String>>()
        for ((word, id) in ids) {
            groups.getOrPut(dsu.find(id)) { mutableListOf() }.add(word)
        }
        for (group in groups.values) {
            group.sort()
        }

        val words = text.split(" ")
        for (word in words) {
            val id = ids[word]
            if (id != null) {
                options.add(groups[dsu.find(id)]!!)
            } else {
                options.add(listOf(word))
            }
        }

        backtrack(0, words.size, mutableListOf())
        return res
    }

    private fun backtrack(i: Int, n: Int, cur: MutableList<String>) {
        if (i == n) {
            res.add(cur.joinToString(" "))
            return
        }
        for (word in options[i]) {
            cur.add(word)
            backtrack(i + 1, n, cur)
            cur.removeAt(cur.size - 1)
        }
    }
}
```

```swift
class DSU {
    var parent: [Int]
    var rank: [Int]

    init(_ n: Int) {
        parent = Array(0..<n)
        rank = Array(repeating: 1, count: n)
    }

    func find(_ node: Int) -> Int {
        var cur = node
        while cur != parent[cur] {
            parent[cur] = parent[parent[cur]]
            cur = parent[cur]
        }
        return cur
    }

    @discardableResult
    func union(_ u: Int, _ v: Int) -> Bool {
        var pu = find(u)
        var pv = find(v)
        if pu == pv {
            return false
        }
        if rank[pv] > rank[pu] {
            swap(&pu, &pv)
        }
        parent[pv] = pu
        rank[pu] += rank[pv]
        return true
    }
}

class Solution {
    private var options = [[String]]()
    private var res = [String]()

    func generateSentences(_ synonyms: [[String]], _ text: String) -> [String] {
        var ids = [String: Int]()
        for pair in synonyms {
            for word in pair {
                if ids[word] == nil {
                    ids[word] = ids.count
                }
            }
        }

        let dsu = DSU(ids.count)
        for pair in synonyms {
            dsu.union(ids[pair[0]]!, ids[pair[1]]!)
        }

        var groups = [Int: [String]]()
        for (word, id) in ids {
            groups[dsu.find(id), default: []].append(word)
        }
        for root in groups.keys {
            groups[root]!.sort()
        }

        let words = text.split(separator: " ").map(String.init)
        for word in words {
            if let id = ids[word] {
                options.append(groups[dsu.find(id)]!)
            } else {
                options.append([word])
            }
        }

        var cur = [String]()
        backtrack(0, words.count, &cur)
        return res
    }

    private func backtrack(_ i: Int, _ n: Int, _ cur: inout [String]) {
        if i == n {
            res.append(cur.joined(separator: " "))
            return
        }
        for word in options[i] {
            cur.append(word)
            backtrack(i + 1, n, &cur)
            cur.removeLast()
        }
    }
}
```

```rust
use std::collections::HashMap;

struct DSU {
    parent: Vec<usize>,
    rank: Vec<usize>,
}

impl DSU {
    fn new(n: usize) -> Self {
        DSU {
            parent: (0..n).collect(),
            rank: vec![1; n],
        }
    }

    fn find(&mut self, node: usize) -> usize {
        let mut cur = node;
        while cur != self.parent[cur] {
            self.parent[cur] = self.parent[self.parent[cur]];
            cur = self.parent[cur];
        }
        cur
    }

    fn union(&mut self, u: usize, v: usize) -> bool {
        let mut pu = self.find(u);
        let mut pv = self.find(v);
        if pu == pv {
            return false;
        }
        if self.rank[pv] > self.rank[pu] {
            std::mem::swap(&mut pu, &mut pv);
        }
        self.parent[pv] = pu;
        self.rank[pu] += self.rank[pv];
        true
    }
}

impl Solution {
    pub fn generate_sentences(synonyms: Vec<Vec<String>>, text: String) -> Vec<String> {
        let mut ids: HashMap<String, usize> = HashMap::new();
        for pair in &synonyms {
            for word in pair {
                if !ids.contains_key(word) {
                    let id = ids.len();
                    ids.insert(word.clone(), id);
                }
            }
        }

        let mut dsu = DSU::new(ids.len());
        for pair in &synonyms {
            dsu.union(ids[&pair[0]], ids[&pair[1]]);
        }

        let mut groups: HashMap<usize, Vec<String>> = HashMap::new();
        for (word, &id) in &ids {
            groups.entry(dsu.find(id)).or_default().push(word.clone());
        }
        for group in groups.values_mut() {
            group.sort();
        }

        let mut options: Vec<Vec<String>> = Vec::new();
        for word in text.split(' ') {
            match ids.get(word) {
                Some(&id) => options.push(groups[&dsu.find(id)].clone()),
                None => options.push(vec![word.to_string()]),
            }
        }

        let mut res = Vec::new();
        let mut cur = Vec::new();
        Self::backtrack(0, &options, &mut cur, &mut res);
        res
    }

    fn backtrack(i: usize, options: &Vec<Vec<String>>, cur: &mut Vec<String>, res: &mut Vec<String>) {
        if i == options.len() {
            res.push(cur.join(" "));
            return;
        }
        for word in &options[i] {
            cur.push(word.clone());
            Self::backtrack(i + 1, options, cur, res);
            cur.pop();
        }
    }
}
```

```typescript
class DSU {
    parent: number[];
    rank: number[];

    /**
     * @param {number} n
     */
    constructor(n: number) {
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.rank = Array(n).fill(1);
    }

    /**
     * @param {number} node
     * @return {number}
     */
    find(node: number): number {
        let cur = node;
        while (cur !== this.parent[cur]) {
            this.parent[cur] = this.parent[this.parent[cur]];
            cur = this.parent[cur];
        }
        return cur;
    }

    /**
     * @param {number} u
     * @param {number} v
     * @return {boolean}
     */
    union(u: number, v: number): boolean {
        let pu = this.find(u);
        let pv = this.find(v);
        if (pu === pv) {
            return false;
        }
        if (this.rank[pv] > this.rank[pu]) {
            [pu, pv] = [pv, pu];
        }
        this.parent[pv] = pu;
        this.rank[pu] += this.rank[pv];
        return true;
    }
}

class Solution {
    /**
     * @param {string[][]} synonyms
     * @param {string} text
     * @return {string[]}
     */
    generateSentences(synonyms: string[][], text: string): string[] {
        const ids = new Map<string, number>();
        for (const pair of synonyms) {
            for (const word of pair) {
                if (!ids.has(word)) {
                    ids.set(word, ids.size);
                }
            }
        }

        const dsu = new DSU(ids.size);
        for (const [s, t] of synonyms) {
            dsu.union(ids.get(s)!, ids.get(t)!);
        }

        const groups = new Map<number, string[]>();
        for (const [word, id] of ids) {
            const root = dsu.find(id);
            if (!groups.has(root)) groups.set(root, []);
            groups.get(root)!.push(word);
        }
        for (const group of groups.values()) {
            group.sort();
        }

        const words = text.split(' ');
        const options: string[][] = words.map((word) =>
            ids.has(word) ? groups.get(dsu.find(ids.get(word)!))! : [word],
        );

        const res: string[] = [];
        const cur: string[] = [];
        const backtrack = (i: number): void => {
            if (i === words.length) {
                res.push(cur.join(' '));
                return;
            }
            for (const word of options[i]) {
                cur.push(word);
                backtrack(i + 1);
                cur.pop();
            }
        };

        backtrack(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + k * L)$
- Space complexity: $O(m + k * L)$

> Where $m$ is the number of synonym pairs, $k$ is the number of resulting sentences and $L$ is the length of a sentence.

---

## Common Pitfalls

### Ignoring Transitive Synonyms

A synonym relationship is transitive: if `["happy", "joy"]` and `["joy", "cheerful"]` are given, `"happy"` can also be replaced by `"cheerful"`. Looking up only immediate neighbors in a map without computing full connected components (via BFS, DFS, or DSU) misses multi-hop substitutions.

### Mishandling Words Not Present in `synonyms`

Many words in `text` never appear in `synonyms`, and `synonyms` itself can even be empty. When building the candidate list for each word position, ensure any word absent from `synonyms` maps to `[word]` instead of dropping it or throwing a missing-key exception.

### Culture-Sensitive Sorting Instead of Lexicographical Order

Input words can mix uppercase and lowercase letters (such as `"QrbCl"` and `"a"`), where lexicographical (ASCII/ordinal) order places all uppercase letters before lowercase letters. In languages whose default string sort is culture-sensitive (like C#), explicitly use ordinal comparison (`StringComparer.Ordinal` / `string.CompareOrdinal`). Note also that pre-sorting every word's synonym group guarantees the backtracked sentences are emitted in lexicographical order because `' '` (ASCII $32$) precedes every letter.
