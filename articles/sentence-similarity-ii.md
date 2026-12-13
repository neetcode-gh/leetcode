## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Undirected Graphs & Connected Components** - Modeling transitive equivalence relations as undirected edges where mutually reachable nodes belong to the same group
- **Depth-First Search (DFS) & Breadth-First Search (BFS)** - Traversing adjacency lists to test reachability or label connected components
- **Disjoint Set Union (Union-Find)** - Efficiently merging equivalence classes and querying connectivity with path compression and union by rank

---

## 1. Depth-First Search (DFS)

### Intuition

Because similarity is symmetric and transitive, we can model `similarPairs` as an undirected graph where each word is a vertex and each pair `[x, y]` adds an undirected edge between `x` and `y`. Two words `sentence1[i]` and `sentence2[i]` are similar if and only if they are identical (reflexivity) or belong to the same connected component in this graph.

The most direct way to check connectivity for each mismatching pair `(sentence1[i], sentence2[i])` is to run a DFS starting at `sentence1[i]` and verify whether `sentence2[i]` is reachable.

### Algorithm

1. If `sentence1.length != sentence2.length`, return `false`.
2. Build an undirected adjacency list `graph` from `similarPairs`.
3. For each index `i` from `0` to `sentence1.length - 1`:
   - If `sentence1[i] == sentence2[i]`, continue (every word is similar to itself).
   - If either `sentence1[i]` or `sentence2[i]` is absent from `graph`, return `false`.
   - Run DFS from `sentence1[i]` with a fresh `visited` set to search for `sentence2[i]`. If `sentence2[i]` is not reached, return `false`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def areSentencesSimilarTwo(self, sentence1: List[str], sentence2: List[str], similarPairs: List[List[str]]) -> bool:
        if len(sentence1) != len(sentence2):
            return False

        graph = defaultdict(list)
        for a, b in similarPairs:
            graph[a].append(b)
            graph[b].append(a)

        def dfs(start: str, target: str) -> bool:
            stack = [start]
            visited = {start}
            while stack:
                word = stack.pop()
                if word == target:
                    return True
                for nei in graph[word]:
                    if nei not in visited:
                        visited.add(nei)
                        stack.append(nei)
            return False

        for w1, w2 in zip(sentence1, sentence2):
            if w1 == w2:
                continue
            if w1 not in graph or w2 not in graph or not dfs(w1, w2):
                return False

        return True
```

```java
class Solution {
    public boolean areSentencesSimilarTwo(String[] sentence1, String[] sentence2, List<List<String>> similarPairs) {
        if (sentence1.length != sentence2.length) {
            return false;
        }

        Map<String, List<String>> graph = new HashMap<>();
        for (List<String> pair : similarPairs) {
            String a = pair.get(0), b = pair.get(1);
            graph.computeIfAbsent(a, k -> new ArrayList<>()).add(b);
            graph.computeIfAbsent(b, k -> new ArrayList<>()).add(a);
        }

        for (int i = 0; i < sentence1.length; i++) {
            String w1 = sentence1[i], w2 = sentence2[i];
            if (w1.equals(w2)) {
                continue;
            }
            if (!graph.containsKey(w1) || !graph.containsKey(w2) || !dfs(graph, w1, w2)) {
                return false;
            }
        }

        return true;
    }

    private boolean dfs(Map<String, List<String>> graph, String start, String target) {
        Deque<String> stack = new ArrayDeque<>();
        Set<String> visited = new HashSet<>();
        stack.push(start);
        visited.add(start);

        while (!stack.isEmpty()) {
            String word = stack.pop();
            if (word.equals(target)) {
                return true;
            }
            for (String nei : graph.get(word)) {
                if (visited.add(nei)) {
                    stack.push(nei);
                }
            }
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    bool areSentencesSimilarTwo(vector<string>& sentence1, vector<string>& sentence2, vector<vector<string>>& similarPairs) {
        if (sentence1.size() != sentence2.size()) {
            return false;
        }

        unordered_map<string, vector<string>> graph;
        for (const auto& pair : similarPairs) {
            graph[pair[0]].push_back(pair[1]);
            graph[pair[1]].push_back(pair[0]);
        }

        for (size_t i = 0; i < sentence1.size(); i++) {
            const string& w1 = sentence1[i];
            const string& w2 = sentence2[i];
            if (w1 == w2) {
                continue;
            }
            if (!graph.count(w1) || !graph.count(w2) || !dfs(graph, w1, w2)) {
                return false;
            }
        }

        return true;
    }

private:
    bool dfs(const unordered_map<string, vector<string>>& graph, const string& start, const string& target) {
        vector<string> stack = {start};
        unordered_set<string> visited = {start};

        while (!stack.empty()) {
            string word = stack.back();
            stack.pop_back();
            if (word == target) {
                return true;
            }
            for (const string& nei : graph.at(word)) {
                if (visited.insert(nei).second) {
                    stack.push_back(nei);
                }
            }
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(sentence1, sentence2, similarPairs) {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const graph = new Map();
        for (const [a, b] of similarPairs) {
            if (!graph.has(a)) graph.set(a, []);
            if (!graph.has(b)) graph.set(b, []);
            graph.get(a).push(b);
            graph.get(b).push(a);
        }

        const dfs = (start, target) => {
            const stack = [start];
            const visited = new Set([start]);
            while (stack.length > 0) {
                const word = stack.pop();
                if (word === target) {
                    return true;
                }
                for (const nei of graph.get(word)) {
                    if (!visited.has(nei)) {
                        visited.add(nei);
                        stack.push(nei);
                    }
                }
            }
            return false;
        };

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!graph.has(w1) || !graph.has(w2) || !dfs(w1, w2)) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilarTwo(string[] sentence1, string[] sentence2, List<List<string>> similarPairs) {
        if (sentence1.Length != sentence2.Length) {
            return false;
        }

        var graph = new Dictionary<string, List<string>>();
        foreach (var pair in similarPairs) {
            string a = pair[0], b = pair[1];
            if (!graph.ContainsKey(a)) graph[a] = new List<string>();
            if (!graph.ContainsKey(b)) graph[b] = new List<string>();
            graph[a].Add(b);
            graph[b].Add(a);
        }

        for (int i = 0; i < sentence1.Length; i++) {
            string w1 = sentence1[i], w2 = sentence2[i];
            if (w1 == w2) {
                continue;
            }
            if (!graph.ContainsKey(w1) || !graph.ContainsKey(w2) || !Dfs(graph, w1, w2)) {
                return false;
            }
        }

        return true;
    }

    private bool Dfs(Dictionary<string, List<string>> graph, string start, string target) {
        var stack = new Stack<string>();
        var visited = new HashSet<string>();
        stack.Push(start);
        visited.Add(start);

        while (stack.Count > 0) {
            string word = stack.Pop();
            if (word == target) {
                return true;
            }
            foreach (string nei in graph[word]) {
                if (visited.Add(nei)) {
                    stack.Push(nei);
                }
            }
        }

        return false;
    }
}
```

```go
func areSentencesSimilarTwo(sentence1 []string, sentence2 []string, similarPairs [][]string) bool {
    if len(sentence1) != len(sentence2) {
        return false
    }

    graph := make(map[string][]string)
    for _, pair := range similarPairs {
        a, b := pair[0], pair[1]
        graph[a] = append(graph[a], b)
        graph[b] = append(graph[b], a)
    }

    dfs := func(start, target string) bool {
        stack := []string{start}
        visited := map[string]bool{start: true}
        for len(stack) > 0 {
            word := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            if word == target {
                return true
            }
            for _, nei := range graph[word] {
                if !visited[nei] {
                    visited[nei] = true
                    stack = append(stack, nei)
                }
            }
        }
        return false
    }

    for i := range sentence1 {
        w1, w2 := sentence1[i], sentence2[i]
        if w1 == w2 {
            continue
        }
        if _, ok := graph[w1]; !ok {
            return false
        }
        if _, ok := graph[w2]; !ok {
            return false
        }
        if !dfs(w1, w2) {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun areSentencesSimilarTwo(
        sentence1: Array<String>,
        sentence2: Array<String>,
        similarPairs: List<List<String>>
    ): Boolean {
        if (sentence1.size != sentence2.size) {
            return false
        }

        val graph = HashMap<String, MutableList<String>>()
        for (pair in similarPairs) {
            val a = pair[0]
            val b = pair[1]
            graph.computeIfAbsent(a) { mutableListOf() }.add(b)
            graph.computeIfAbsent(b) { mutableListOf() }.add(a)
        }

        for (i in sentence1.indices) {
            val w1 = sentence1[i]
            val w2 = sentence2[i]
            if (w1 == w2) {
                continue
            }
            if (!graph.containsKey(w1) || !graph.containsKey(w2) || !dfs(graph, w1, w2)) {
                return false
            }
        }

        return true
    }

    private fun dfs(graph: Map<String, List<String>>, start: String, target: String): Boolean {
        val stack = ArrayDeque<String>()
        val visited = HashSet<String>()
        stack.addLast(start)
        visited.add(start)

        while (stack.isNotEmpty()) {
            val word = stack.removeLast()
            if (word == target) {
                return true
            }
            for (nei in graph[word].orEmpty()) {
                if (visited.add(nei)) {
                    stack.addLast(nei)
                }
            }
        }

        return false
    }
}
```

```swift
class Solution {
    func areSentencesSimilarTwo(
        _ sentence1: [String],
        _ sentence2: [String],
        _ similarPairs: [[String]]
    ) -> Bool {
        if sentence1.count != sentence2.count {
            return false
        }

        var graph = [String: [String]]()
        for pair in similarPairs {
            graph[pair[0], default: []].append(pair[1])
            graph[pair[1], default: []].append(pair[0])
        }

        func dfs(_ start: String, _ target: String) -> Bool {
            var stack = [start]
            var visited: Set<String> = [start]
            while let word = stack.popLast() {
                if word == target {
                    return true
                }
                for nei in graph[word, default: []] {
                    if visited.insert(nei).inserted {
                        stack.append(nei)
                    }
                }
            }
            return false
        }

        for i in 0..<sentence1.count {
            let w1 = sentence1[i]
            let w2 = sentence2[i]
            if w1 == w2 {
                continue
            }
            if graph[w1] == nil || graph[w2] == nil || !dfs(w1, w2) {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn are_sentences_similar_two(
        sentence1: Vec<String>,
        sentence2: Vec<String>,
        similar_pairs: Vec<Vec<String>>,
    ) -> bool {
        use std::collections::{HashMap, HashSet};

        if sentence1.len() != sentence2.len() {
            return false;
        }

        let mut graph: HashMap<&str, Vec<&str>> = HashMap::new();
        for pair in &similar_pairs {
            let (a, b) = (pair[0].as_str(), pair[1].as_str());
            graph.entry(a).or_default().push(b);
            graph.entry(b).or_default().push(a);
        }

        for (w1, w2) in sentence1.iter().zip(sentence2.iter()) {
            if w1 == w2 {
                continue;
            }
            let (s1, s2) = (w1.as_str(), w2.as_str());
            if !graph.contains_key(s1) || !graph.contains_key(s2) {
                return false;
            }
            let mut stack = vec![s1];
            let mut visited = HashSet::from([s1]);
            let mut found = false;
            while let Some(word) = stack.pop() {
                if word == s2 {
                    found = true;
                    break;
                }
                if let Some(neighbors) = graph.get(word) {
                    for &nei in neighbors {
                        if visited.insert(nei) {
                            stack.push(nei);
                        }
                    }
                }
            }
            if !found {
                return false;
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(
        sentence1: string[],
        sentence2: string[],
        similarPairs: string[][],
    ): boolean {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const graph = new Map<string, string[]>();
        for (const [a, b] of similarPairs) {
            if (!graph.has(a)) graph.set(a, []);
            if (!graph.has(b)) graph.set(b, []);
            graph.get(a)!.push(b);
            graph.get(b)!.push(a);
        }

        const dfs = (start: string, target: string): boolean => {
            const stack: string[] = [start];
            const visited = new Set<string>([start]);
            while (stack.length > 0) {
                const word = stack.pop()!;
                if (word === target) {
                    return true;
                }
                for (const nei of graph.get(word)!) {
                    if (!visited.has(nei)) {
                        visited.add(nei);
                        stack.push(nei);
                    }
                }
            }
            return false;
        };

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!graph.has(w1) || !graph.has(w2) || !dfs(w1, w2)) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \cdot P \cdot L)$
- Space complexity: $O(P \cdot L)$

> Where $N$ is the length of `sentence1`, $P$ is the number of pairs in `similarPairs`, and $L$ is the maximum word length. In the worst case, each of the $N$ word pairs triggers a full traversal of the graph containing up to $P$ edges.

---

## 2. Connected Components (BFS Labeling)

### Intuition

Running a fresh graph search for every index in the sentences repeats work whenever multiple pairs fall in the same similarity group. Instead, we can traverse the entire similarity graph once with BFS to assign an integer `componentId` to every word.

Once every word in `similarPairs` has a component label, testing whether `sentence1[i]` and `sentence2[i]` are similar reduces to a single hash map lookup comparing their component IDs.

### Algorithm

1. If `sentence1.length != sentence2.length`, return `false`.
2. Build the undirected adjacency list `graph` from `similarPairs`.
3. Create a hash map `comp` mapping each word to its integer component ID, and set `compId = 0`.
4. For every word in `graph`:
   - If the word is not yet in `comp`, run BFS from it and assign `compId` to every reachable word, then increment `compId`.
5. For each index `i`:
   - If `sentence1[i] == sentence2[i]`, continue.
   - If either word is missing from `comp` or `comp[sentence1[i]] != comp[sentence2[i]]`, return `false`.
6. Return `true`.

::tabs-start

```python
class Solution:
    def areSentencesSimilarTwo(self, sentence1: List[str], sentence2: List[str], similarPairs: List[List[str]]) -> bool:
        if len(sentence1) != len(sentence2):
            return False

        graph = defaultdict(list)
        for a, b in similarPairs:
            graph[a].append(b)
            graph[b].append(a)

        comp = {}
        comp_id = 0
        for start in graph:
            if start in comp:
                continue
            queue = deque([start])
            comp[start] = comp_id
            while queue:
                word = queue.popleft()
                for nei in graph[word]:
                    if nei not in comp:
                        comp[nei] = comp_id
                        queue.append(nei)
            comp_id += 1

        for w1, w2 in zip(sentence1, sentence2):
            if w1 == w2:
                continue
            if w1 not in comp or w2 not in comp or comp[w1] != comp[w2]:
                return False

        return True
```

```java
class Solution {
    public boolean areSentencesSimilarTwo(String[] sentence1, String[] sentence2, List<List<String>> similarPairs) {
        if (sentence1.length != sentence2.length) {
            return false;
        }

        Map<String, List<String>> graph = new HashMap<>();
        for (List<String> pair : similarPairs) {
            String a = pair.get(0), b = pair.get(1);
            graph.computeIfAbsent(a, k -> new ArrayList<>()).add(b);
            graph.computeIfAbsent(b, k -> new ArrayList<>()).add(a);
        }

        Map<String, Integer> comp = new HashMap<>();
        int compId = 0;
        Queue<String> queue = new ArrayDeque<>();

        for (String start : graph.keySet()) {
            if (comp.containsKey(start)) {
                continue;
            }
            comp.put(start, compId);
            queue.offer(start);
            while (!queue.isEmpty()) {
                String word = queue.poll();
                for (String nei : graph.get(word)) {
                    if (!comp.containsKey(nei)) {
                        comp.put(nei, compId);
                        queue.offer(nei);
                    }
                }
            }
            compId++;
        }

        for (int i = 0; i < sentence1.length; i++) {
            String w1 = sentence1[i], w2 = sentence2[i];
            if (w1.equals(w2)) {
                continue;
            }
            Integer id1 = comp.get(w1);
            Integer id2 = comp.get(w2);
            if (id1 == null || !id1.equals(id2)) {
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
    bool areSentencesSimilarTwo(vector<string>& sentence1, vector<string>& sentence2, vector<vector<string>>& similarPairs) {
        if (sentence1.size() != sentence2.size()) {
            return false;
        }

        unordered_map<string, vector<string>> graph;
        for (const auto& pair : similarPairs) {
            graph[pair[0]].push_back(pair[1]);
            graph[pair[1]].push_back(pair[0]);
        }

        unordered_map<string, int> comp;
        int compId = 0;
        queue<string> q;

        for (const auto& [start, _] : graph) {
            if (comp.count(start)) {
                continue;
            }
            comp[start] = compId;
            q.push(start);
            while (!q.empty()) {
                string word = q.front();
                q.pop();
                for (const string& nei : graph[word]) {
                    if (!comp.count(nei)) {
                        comp[nei] = compId;
                        q.push(nei);
                    }
                }
            }
            compId++;
        }

        for (size_t i = 0; i < sentence1.size(); i++) {
            const string& w1 = sentence1[i];
            const string& w2 = sentence2[i];
            if (w1 == w2) {
                continue;
            }
            auto it1 = comp.find(w1);
            auto it2 = comp.find(w2);
            if (it1 == comp.end() || it2 == comp.end() || it1->second != it2->second) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(sentence1, sentence2, similarPairs) {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const graph = new Map();
        for (const [a, b] of similarPairs) {
            if (!graph.has(a)) graph.set(a, []);
            if (!graph.has(b)) graph.set(b, []);
            graph.get(a).push(b);
            graph.get(b).push(a);
        }

        const comp = new Map();
        let compId = 0;

        for (const start of graph.keys()) {
            if (comp.has(start)) {
                continue;
            }
            comp.set(start, compId);
            const queue = [start];
            let head = 0;
            while (head < queue.length) {
                const word = queue[head++];
                for (const nei of graph.get(word)) {
                    if (!comp.has(nei)) {
                        comp.set(nei, compId);
                        queue.push(nei);
                    }
                }
            }
            compId++;
        }

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!comp.has(w1) || comp.get(w1) !== comp.get(w2)) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilarTwo(string[] sentence1, string[] sentence2, List<List<string>> similarPairs) {
        if (sentence1.Length != sentence2.Length) {
            return false;
        }

        var graph = new Dictionary<string, List<string>>();
        foreach (var pair in similarPairs) {
            string a = pair[0], b = pair[1];
            if (!graph.ContainsKey(a)) graph[a] = new List<string>();
            if (!graph.ContainsKey(b)) graph[b] = new List<string>();
            graph[a].Add(b);
            graph[b].Add(a);
        }

        var comp = new Dictionary<string, int>();
        int compId = 0;
        var queue = new Queue<string>();

        foreach (string start in graph.Keys) {
            if (comp.ContainsKey(start)) {
                continue;
            }
            comp[start] = compId;
            queue.Enqueue(start);
            while (queue.Count > 0) {
                string word = queue.Dequeue();
                foreach (string nei in graph[word]) {
                    if (!comp.ContainsKey(nei)) {
                        comp[nei] = compId;
                        queue.Enqueue(nei);
                    }
                }
            }
            compId++;
        }

        for (int i = 0; i < sentence1.Length; i++) {
            string w1 = sentence1[i], w2 = sentence2[i];
            if (w1 == w2) {
                continue;
            }
            if (!comp.TryGetValue(w1, out int id1) || !comp.TryGetValue(w2, out int id2) || id1 != id2) {
                return false;
            }
        }

        return true;
    }
}
```

```go
func areSentencesSimilarTwo(sentence1 []string, sentence2 []string, similarPairs [][]string) bool {
    if len(sentence1) != len(sentence2) {
        return false
    }

    graph := make(map[string][]string)
    for _, pair := range similarPairs {
        a, b := pair[0], pair[1]
        graph[a] = append(graph[a], b)
        graph[b] = append(graph[b], a)
    }

    comp := make(map[string]int)
    compId := 0

    for start := range graph {
        if _, seen := comp[start]; seen {
            continue
        }
        comp[start] = compId
        queue := []string{start}
        for head := 0; head < len(queue); head++ {
            word := queue[head]
            for _, nei := range graph[word] {
                if _, seen := comp[nei]; !seen {
                    comp[nei] = compId
                    queue = append(queue, nei)
                }
            }
        }
        compId++
    }

    for i := range sentence1 {
        w1, w2 := sentence1[i], sentence2[i]
        if w1 == w2 {
            continue
        }
        id1, ok1 := comp[w1]
        id2, ok2 := comp[w2]
        if !ok1 || !ok2 || id1 != id2 {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun areSentencesSimilarTwo(
        sentence1: Array<String>,
        sentence2: Array<String>,
        similarPairs: List<List<String>>
    ): Boolean {
        if (sentence1.size != sentence2.size) {
            return false
        }

        val graph = HashMap<String, MutableList<String>>()
        for (pair in similarPairs) {
            val a = pair[0]
            val b = pair[1]
            graph.computeIfAbsent(a) { mutableListOf() }.add(b)
            graph.computeIfAbsent(b) { mutableListOf() }.add(a)
        }

        val comp = HashMap<String, Int>()
        var compId = 0
        val queue = ArrayDeque<String>()

        for (start in graph.keys) {
            if (comp.containsKey(start)) {
                continue
            }
            comp[start] = compId
            queue.addLast(start)
            while (queue.isNotEmpty()) {
                val word = queue.removeFirst()
                for (nei in graph[word].orEmpty()) {
                    if (!comp.containsKey(nei)) {
                        comp[nei] = compId
                        queue.addLast(nei)
                    }
                }
            }
            compId++
        }

        for (i in sentence1.indices) {
            val w1 = sentence1[i]
            val w2 = sentence2[i]
            if (w1 == w2) {
                continue
            }
            val id1 = comp[w1]
            val id2 = comp[w2]
            if (id1 == null || id1 != id2) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func areSentencesSimilarTwo(
        _ sentence1: [String],
        _ sentence2: [String],
        _ similarPairs: [[String]]
    ) -> Bool {
        if sentence1.count != sentence2.count {
            return false
        }

        var graph = [String: [String]]()
        for pair in similarPairs {
            graph[pair[0], default: []].append(pair[1])
            graph[pair[1], default: []].append(pair[0])
        }

        var comp = [String: Int]()
        var compId = 0

        for start in graph.keys {
            if comp[start] != nil {
                continue
            }
            comp[start] = compId
            var queue = [start]
            var head = 0
            while head < queue.count {
                let word = queue[head]
                head += 1
                for nei in graph[word, default: []] {
                    if comp[nei] == nil {
                        comp[nei] = compId
                        queue.append(nei)
                    }
                }
            }
            compId += 1
        }

        for i in 0..<sentence1.count {
            let w1 = sentence1[i]
            let w2 = sentence2[i]
            if w1 == w2 {
                continue
            }
            guard let id1 = comp[w1], let id2 = comp[w2], id1 == id2 else {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn are_sentences_similar_two(
        sentence1: Vec<String>,
        sentence2: Vec<String>,
        similar_pairs: Vec<Vec<String>>,
    ) -> bool {
        use std::collections::{HashMap, VecDeque};

        if sentence1.len() != sentence2.len() {
            return false;
        }

        let mut graph: HashMap<&str, Vec<&str>> = HashMap::new();
        for pair in &similar_pairs {
            let (a, b) = (pair[0].as_str(), pair[1].as_str());
            graph.entry(a).or_default().push(b);
            graph.entry(b).or_default().push(a);
        }

        let mut comp: HashMap<&str, usize> = HashMap::new();
        let mut comp_id = 0;

        for &start in graph.keys() {
            if comp.contains_key(start) {
                continue;
            }
            comp.insert(start, comp_id);
            let mut queue = VecDeque::from([start]);
            while let Some(word) = queue.pop_front() {
                if let Some(neighbors) = graph.get(word) {
                    for &nei in neighbors {
                        if !comp.contains_key(nei) {
                            comp.insert(nei, comp_id);
                            queue.push_back(nei);
                        }
                    }
                }
            }
            comp_id += 1;
        }

        for (w1, w2) in sentence1.iter().zip(sentence2.iter()) {
            if w1 == w2 {
                continue;
            }
            match (comp.get(w1.as_str()), comp.get(w2.as_str())) {
                (Some(id1), Some(id2)) if id1 == id2 => continue,
                _ => return false,
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(
        sentence1: string[],
        sentence2: string[],
        similarPairs: string[][],
    ): boolean {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const graph = new Map<string, string[]>();
        for (const [a, b] of similarPairs) {
            if (!graph.has(a)) graph.set(a, []);
            if (!graph.has(b)) graph.set(b, []);
            graph.get(a)!.push(b);
            graph.get(b)!.push(a);
        }

        const comp = new Map<string, number>();
        let compId = 0;

        for (const start of graph.keys()) {
            if (comp.has(start)) {
                continue;
            }
            comp.set(start, compId);
            const queue: string[] = [start];
            let head = 0;
            while (head < queue.length) {
                const word = queue[head++];
                for (const nei of graph.get(word)!) {
                    if (!comp.has(nei)) {
                        comp.set(nei, compId);
                        queue.push(nei);
                    }
                }
            }
            compId++;
        }

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!comp.has(w1) || comp.get(w1) !== comp.get(w2)) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((N + P) \cdot L)$
- Space complexity: $O(P \cdot L)$

> Where $N$ is the length of `sentence1`, $P$ is the number of pairs in `similarPairs`, and $L$ is the maximum word length. Every node and edge in the graph is visited once during BFS labeling, and each sentence position is checked in $O(L)$ time.

---

## 3. Disjoint Set Union (Union-Find)

### Intuition

Disjoint Set Union (DSU) is purpose-built for maintaining equivalence classes without ever constructing an explicit adjacency list. Each distinct word starts as its own set, and processing each pair `[a, b]` merges the sets containing `a` and `b` using union by rank and path compression.

After processing all pairs, two different words `sentence1[i]` and `sentence2[i]` are similar if and only if both appear in the DSU and share the same representative root from `find`.

### Algorithm

1. If `sentence1.length != sentence2.length`, return `false`.
2. Initialize a Disjoint Set Union structure mapping words to integer IDs (or parent pointers) with `parent` and `rank`.
3. For each pair `[a, b]` in `similarPairs`, ensure both words are registered in the DSU and call `union(a, b)`.
4. For each index `i` from `0` to `sentence1.length - 1`:
   - If `sentence1[i] == sentence2[i]`, continue.
   - If either word was never seen in `similarPairs`, or `find(sentence1[i]) != find(sentence2[i])`, return `false`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def areSentencesSimilarTwo(self, sentence1: List[str], sentence2: List[str], similarPairs: List[List[str]]) -> bool:
        if len(sentence1) != len(sentence2):
            return False

        parent = {}
        rank = {}

        def add(x: str) -> None:
            if x not in parent:
                parent[x] = x
                rank[x] = 0

        def find(x: str) -> str:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        def union(x: str, y: str) -> None:
            rx, ry = find(x), find(y)
            if rx == ry:
                return
            if rank[rx] < rank[ry]:
                parent[rx] = ry
            elif rank[rx] > rank[ry]:
                parent[ry] = rx
            else:
                parent[ry] = rx
                rank[rx] += 1

        for a, b in similarPairs:
            add(a)
            add(b)
            union(a, b)

        for w1, w2 in zip(sentence1, sentence2):
            if w1 == w2:
                continue
            if w1 not in parent or w2 not in parent or find(w1) != find(w2):
                return False

        return True
```

```java
class Solution {
    public boolean areSentencesSimilarTwo(String[] sentence1, String[] sentence2, List<List<String>> similarPairs) {
        if (sentence1.length != sentence2.length) {
            return false;
        }

        Map<String, String> parent = new HashMap<>();
        Map<String, Integer> rank = new HashMap<>();

        for (List<String> pair : similarPairs) {
            String a = pair.get(0), b = pair.get(1);
            parent.putIfAbsent(a, a);
            parent.putIfAbsent(b, b);
            rank.putIfAbsent(a, 0);
            rank.putIfAbsent(b, 0);
            union(parent, rank, a, b);
        }

        for (int i = 0; i < sentence1.length; i++) {
            String w1 = sentence1[i], w2 = sentence2[i];
            if (w1.equals(w2)) {
                continue;
            }
            if (!parent.containsKey(w1) || !parent.containsKey(w2)
                    || !find(parent, w1).equals(find(parent, w2))) {
                return false;
            }
        }

        return true;
    }

    private String find(Map<String, String> parent, String x) {
        while (!parent.get(x).equals(x)) {
            parent.put(x, parent.get(parent.get(x)));
            x = parent.get(x);
        }
        return x;
    }

    private void union(Map<String, String> parent, Map<String, Integer> rank, String x, String y) {
        String rx = find(parent, x);
        String ry = find(parent, y);
        if (rx.equals(ry)) {
            return;
        }
        int r1 = rank.get(rx), r2 = rank.get(ry);
        if (r1 < r2) {
            parent.put(rx, ry);
        } else if (r1 > r2) {
            parent.put(ry, rx);
        } else {
            parent.put(ry, rx);
            rank.put(rx, r1 + 1);
        }
    }
}
```

```cpp
class Solution {
public:
    bool areSentencesSimilarTwo(vector<string>& sentence1, vector<string>& sentence2, vector<vector<string>>& similarPairs) {
        if (sentence1.size() != sentence2.size()) {
            return false;
        }

        unordered_map<string, int> wordId;
        vector<int> parent;
        vector<int> rank;

        auto getId = [&](const string& w) {
            auto it = wordId.find(w);
            if (it != wordId.end()) {
                return it->second;
            }
            int id = parent.size();
            wordId[w] = id;
            parent.push_back(id);
            rank.push_back(0);
            return id;
        };

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int x, int y) {
            int rx = find(x), ry = find(y);
            if (rx == ry) {
                return;
            }
            if (rank[rx] < rank[ry]) {
                parent[rx] = ry;
            } else if (rank[rx] > rank[ry]) {
                parent[ry] = rx;
            } else {
                parent[ry] = rx;
                rank[rx]++;
            }
        };

        for (const auto& pair : similarPairs) {
            unite(getId(pair[0]), getId(pair[1]));
        }

        for (size_t i = 0; i < sentence1.size(); i++) {
            if (sentence1[i] == sentence2[i]) {
                continue;
            }
            auto it1 = wordId.find(sentence1[i]);
            auto it2 = wordId.find(sentence2[i]);
            if (it1 == wordId.end() || it2 == wordId.end() || find(it1->second) != find(it2->second)) {
                return false;
            }
        }

        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(sentence1, sentence2, similarPairs) {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const parent = new Map();
        const rank = new Map();

        const add = (x) => {
            if (!parent.has(x)) {
                parent.set(x, x);
                rank.set(x, 0);
            }
        };

        const find = (x) => {
            while (parent.get(x) !== x) {
                parent.set(x, parent.get(parent.get(x)));
                x = parent.get(x);
            }
            return x;
        };

        const union = (x, y) => {
            const rx = find(x);
            const ry = find(y);
            if (rx === ry) {
                return;
            }
            if (rank.get(rx) < rank.get(ry)) {
                parent.set(rx, ry);
            } else if (rank.get(rx) > rank.get(ry)) {
                parent.set(ry, rx);
            } else {
                parent.set(ry, rx);
                rank.set(rx, rank.get(rx) + 1);
            }
        };

        for (const [a, b] of similarPairs) {
            add(a);
            add(b);
            union(a, b);
        }

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!parent.has(w1) || !parent.has(w2) || find(w1) !== find(w2)) {
                return false;
            }
        }

        return true;
    }
}
```

```csharp
public class Solution {
    public bool AreSentencesSimilarTwo(string[] sentence1, string[] sentence2, List<List<string>> similarPairs) {
        if (sentence1.Length != sentence2.Length) {
            return false;
        }

        var parent = new Dictionary<string, string>();
        var rank = new Dictionary<string, int>();

        foreach (var pair in similarPairs) {
            string a = pair[0], b = pair[1];
            if (!parent.ContainsKey(a)) {
                parent[a] = a;
                rank[a] = 0;
            }
            if (!parent.ContainsKey(b)) {
                parent[b] = b;
                rank[b] = 0;
            }
            Union(parent, rank, a, b);
        }

        for (int i = 0; i < sentence1.Length; i++) {
            string w1 = sentence1[i], w2 = sentence2[i];
            if (w1 == w2) {
                continue;
            }
            if (!parent.ContainsKey(w1) || !parent.ContainsKey(w2)
                    || Find(parent, w1) != Find(parent, w2)) {
                return false;
            }
        }

        return true;
    }

    private string Find(Dictionary<string, string> parent, string x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    private void Union(Dictionary<string, string> parent, Dictionary<string, int> rank, string x, string y) {
        string rx = Find(parent, x);
        string ry = Find(parent, y);
        if (rx == ry) {
            return;
        }
        if (rank[rx] < rank[ry]) {
            parent[rx] = ry;
        } else if (rank[rx] > rank[ry]) {
            parent[ry] = rx;
        } else {
            parent[ry] = rx;
            rank[rx]++;
        }
    }
}
```

```go
func areSentencesSimilarTwo(sentence1 []string, sentence2 []string, similarPairs [][]string) bool {
    if len(sentence1) != len(sentence2) {
        return false
    }

    parent := make(map[string]string)
    rank := make(map[string]int)

    add := func(x string) {
        if _, ok := parent[x]; !ok {
            parent[x] = x
            rank[x] = 0
        }
    }

    find := func(x string) string {
        for parent[x] != x {
            parent[x] = parent[parent[x]]
            x = parent[x]
        }
        return x
    }

    union := func(x, y string) {
        rx, ry := find(x), find(y)
        if rx == ry {
            return
        }
        if rank[rx] < rank[ry] {
            parent[rx] = ry
        } else if rank[rx] > rank[ry] {
            parent[ry] = rx
        } else {
            parent[ry] = rx
            rank[rx]++
        }
    }

    for _, pair := range similarPairs {
        add(pair[0])
        add(pair[1])
        union(pair[0], pair[1])
    }

    for i := range sentence1 {
        w1, w2 := sentence1[i], sentence2[i]
        if w1 == w2 {
            continue
        }
        if _, ok := parent[w1]; !ok {
            return false
        }
        if _, ok := parent[w2]; !ok {
            return false
        }
        if find(w1) != find(w2) {
            return false
        }
    }

    return true
}
```

```kotlin
class Solution {
    fun areSentencesSimilarTwo(
        sentence1: Array<String>,
        sentence2: Array<String>,
        similarPairs: List<List<String>>
    ): Boolean {
        if (sentence1.size != sentence2.size) {
            return false
        }

        val parent = HashMap<String, String>()
        val rank = HashMap<String, Int>()

        fun add(x: String) {
            if (!parent.containsKey(x)) {
                parent[x] = x
                rank[x] = 0
            }
        }

        fun find(x: String): String {
            var curr = x
            while (parent[curr] != curr) {
                val next = parent[curr]!!
                parent[curr] = parent[next]!!
                curr = parent[curr]!!
            }
            return curr
        }

        fun union(x: String, y: String) {
            val rx = find(x)
            val ry = find(y)
            if (rx == ry) {
                return
            }
            val r1 = rank[rx]!!
            val r2 = rank[ry]!!
            if (r1 < r2) {
                parent[rx] = ry
            } else if (r1 > r2) {
                parent[ry] = rx
            } else {
                parent[ry] = rx
                rank[rx] = r1 + 1
            }
        }

        for (pair in similarPairs) {
            add(pair[0])
            add(pair[1])
            union(pair[0], pair[1])
        }

        for (i in sentence1.indices) {
            val w1 = sentence1[i]
            val w2 = sentence2[i]
            if (w1 == w2) {
                continue
            }
            if (!parent.containsKey(w1) || !parent.containsKey(w2) || find(w1) != find(w2)) {
                return false
            }
        }

        return true
    }
}
```

```swift
class Solution {
    func areSentencesSimilarTwo(
        _ sentence1: [String],
        _ sentence2: [String],
        _ similarPairs: [[String]]
    ) -> Bool {
        if sentence1.count != sentence2.count {
            return false
        }

        var parent = [String: String]()
        var rank = [String: Int]()

        func add(_ x: String) {
            if parent[x] == nil {
                parent[x] = x
                rank[x] = 0
            }
        }

        func find(_ x: String) -> String {
            var curr = x
            while parent[curr] != curr {
                let next = parent[curr]!
                parent[curr] = parent[next]!
                curr = parent[curr]!
            }
            return curr
        }

        func union(_ x: String, _ y: String) {
            let rx = find(x)
            let ry = find(y)
            if rx == ry {
                return
            }
            let r1 = rank[rx]!
            let r2 = rank[ry]!
            if r1 < r2 {
                parent[rx] = ry
            } else if r1 > r2 {
                parent[ry] = rx
            } else {
                parent[ry] = rx
                rank[rx] = r1 + 1
            }
        }

        for pair in similarPairs {
            add(pair[0])
            add(pair[1])
            union(pair[0], pair[1])
        }

        for i in 0..<sentence1.count {
            let w1 = sentence1[i]
            let w2 = sentence2[i]
            if w1 == w2 {
                continue
            }
            if parent[w1] == nil || parent[w2] == nil || find(w1) != find(w2) {
                return false
            }
        }

        return true
    }
}
```

```rust
impl Solution {
    pub fn are_sentences_similar_two(
        sentence1: Vec<String>,
        sentence2: Vec<String>,
        similar_pairs: Vec<Vec<String>>,
    ) -> bool {
        use std::collections::HashMap;

        if sentence1.len() != sentence2.len() {
            return false;
        }

        let mut word_id: HashMap<&str, usize> = HashMap::new();
        let mut parent: Vec<usize> = Vec::new();
        let mut rank: Vec<usize> = Vec::new();

        fn find(parent: &mut [usize], mut x: usize) -> usize {
            while parent[x] != x {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            x
        }

        for pair in &similar_pairs {
            let a = pair[0].as_str();
            let b = pair[1].as_str();
            let id_a = *word_id.entry(a).or_insert_with(|| {
                let id = parent.len();
                parent.push(id);
                rank.push(0);
                id
            });
            let id_b = *word_id.entry(b).or_insert_with(|| {
                let id = parent.len();
                parent.push(id);
                rank.push(0);
                id
            });

            let rx = find(&mut parent, id_a);
            let ry = find(&mut parent, id_b);
            if rx != ry {
                if rank[rx] < rank[ry] {
                    parent[rx] = ry;
                } else if rank[rx] > rank[ry] {
                    parent[ry] = rx;
                } else {
                    parent[ry] = rx;
                    rank[rx] += 1;
                }
            }
        }

        for (w1, w2) in sentence1.iter().zip(sentence2.iter()) {
            if w1 == w2 {
                continue;
            }
            match (word_id.get(w1.as_str()), word_id.get(w2.as_str())) {
                (Some(&id1), Some(&id2)) => {
                    if find(&mut parent, id1) != find(&mut parent, id2) {
                        return false;
                    }
                }
                _ => return false,
            }
        }

        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence1
     * @param {string[]} sentence2
     * @param {string[][]} similarPairs
     * @return {boolean}
     */
    areSentencesSimilarTwo(
        sentence1: string[],
        sentence2: string[],
        similarPairs: string[][],
    ): boolean {
        if (sentence1.length !== sentence2.length) {
            return false;
        }

        const parent = new Map<string, string>();
        const rank = new Map<string, number>();

        const add = (x: string): void => {
            if (!parent.has(x)) {
                parent.set(x, x);
                rank.set(x, 0);
            }
        };

        const find = (x: string): string => {
            while (parent.get(x) !== x) {
                parent.set(x, parent.get(parent.get(x)!)!);
                x = parent.get(x)!;
            }
            return x;
        };

        const union = (x: string, y: string): void => {
            const rx = find(x);
            const ry = find(y);
            if (rx === ry) {
                return;
            }
            if (rank.get(rx)! < rank.get(ry)!) {
                parent.set(rx, ry);
            } else if (rank.get(rx)! > rank.get(ry)!) {
                parent.set(ry, rx);
            } else {
                parent.set(ry, rx);
                rank.set(rx, rank.get(rx)! + 1);
            }
        };

        for (const [a, b] of similarPairs) {
            add(a);
            add(b);
            union(a, b);
        }

        for (let i = 0; i < sentence1.length; i++) {
            const w1 = sentence1[i];
            const w2 = sentence2[i];
            if (w1 === w2) {
                continue;
            }
            if (!parent.has(w1) || !parent.has(w2) || find(w1) !== find(w2)) {
                return false;
            }
        }

        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((N + P) \cdot L \cdot \alpha(P))$
- Space complexity: $O(P \cdot L)$

> Where $N$ is the length of `sentence1`, $P$ is the number of pairs in `similarPairs`, $L$ is the maximum word length, and $\alpha$ is the inverse Ackermann function (effectively constant).

---

## Common Pitfalls

### Forgetting Reflexivity for Words Absent from `similarPairs`

A word is always similar to itself even if it never appears in `similarPairs` (or when `similarPairs` is empty). Always check `sentence1[i] == sentence2[i]` before looking up either word in the graph or Union-Find map, otherwise valid identical words will cause a false negative or key error.

### Using Reference Equality (`==`) on Strings in Java

In Java, calling `dsu.find(sentence1[i]) == dsu.find(sentence2[i])` compares object references rather than string contents. Always use `.equals()` when comparing string roots or sentence words in Java.

### Failing to Check Sentence Lengths Upfront

Two sentences with different lengths can never be similar, even if all overlapping prefixes match. Check `sentence1.length != sentence2.length` immediately before building any graph or Union-Find structure.
