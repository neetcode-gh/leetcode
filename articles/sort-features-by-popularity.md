## 1. Brute Force

::tabs-start

```python
class Solution:
    def sortFeatures(self, features: List[str], responses: List[str]) -> List[str]:
        n = len(features)
        words = [r.split() for r in responses]
        count = [0] * n
        for i in range(n):
            for ws in words:
                if features[i] in ws:
                    count[i] += 1

        order = sorted(range(n), key=lambda i: (-count[i], i))
        return [features[i] for i in order]
```

```java
public class Solution {
    public String[] sortFeatures(String[] features, String[] responses) {
        int n = features.length;
        String[][] words = new String[responses.length][];
        for (int j = 0; j < responses.length; j++) {
            words[j] = responses[j].split(" ");
        }

        int[] count = new int[n];
        for (int i = 0; i < n; i++) {
            for (String[] ws : words) {
                for (String w : ws) {
                    if (w.equals(features[i])) {
                        count[i]++;
                        break;
                    }
                }
            }
        }

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> count[a] != count[b] ? count[b] - count[a] : a - b);

        String[] res = new String[n];
        for (int i = 0; i < n; i++) {
            res[i] = features[order[i]];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> sortFeatures(vector<string>& features, vector<string>& responses) {
        int n = features.size();
        vector<vector<string>> words;
        for (string& r : responses) {
            vector<string> ws;
            istringstream ss(r);
            string w;
            while (ss >> w) {
                ws.push_back(w);
            }
            words.push_back(ws);
        }

        vector<int> count(n, 0);
        for (int i = 0; i < n; i++) {
            for (auto& ws : words) {
                if (find(ws.begin(), ws.end(), features[i]) != ws.end()) {
                    count[i]++;
                }
            }
        }

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return count[a] != count[b] ? count[a] > count[b] : a < b;
        });

        vector<string> res;
        for (int i : order) {
            res.push_back(features[i]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features, responses) {
        const n = features.length;
        const words = responses.map((r) => r.split(' '));
        const count = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            for (const ws of words) {
                if (ws.includes(features[i])) {
                    count[i]++;
                }
            }
        }

        const order = [...Array(n).keys()];
        order.sort((a, b) => (count[a] !== count[b] ? count[b] - count[a] : a - b));
        return order.map((i) => features[i]);
    }
}
```

```csharp
public class Solution {
    public string[] SortFeatures(string[] features, string[] responses) {
        int n = features.Length;
        string[][] words = new string[responses.Length][];
        for (int j = 0; j < responses.Length; j++) {
            words[j] = responses[j].Split(' ');
        }

        int[] count = new int[n];
        for (int i = 0; i < n; i++) {
            foreach (string[] ws in words) {
                foreach (string w in ws) {
                    if (w == features[i]) {
                        count[i]++;
                        break;
                    }
                }
            }
        }

        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => count[a] != count[b] ? count[b] - count[a] : a - b);

        string[] res = new string[n];
        for (int i = 0; i < n; i++) {
            res[i] = features[order[i]];
        }
        return res;
    }
}
```

```go
func sortFeatures(features []string, responses []string) []string {
    n := len(features)
    words := make([][]string, len(responses))
    for j, r := range responses {
        words[j] = strings.Fields(r)
    }

    count := make([]int, n)
    for i := 0; i < n; i++ {
        for _, ws := range words {
            for _, w := range ws {
                if w == features[i] {
                    count[i]++
                    break
                }
            }
        }
    }

    order := make([]int, n)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool {
        x, y := order[a], order[b]
        if count[x] != count[y] {
            return count[x] > count[y]
        }
        return x < y
    })

    res := make([]string, n)
    for i, idx := range order {
        res[i] = features[idx]
    }
    return res
}
```

```kotlin
class Solution {
    fun sortFeatures(features: Array<String>, responses: Array<String>): Array<String> {
        val n = features.size
        val words = responses.map { it.split(" ") }
        val count = IntArray(n)
        for (i in 0 until n) {
            for (ws in words) {
                if (features[i] in ws) {
                    count[i]++
                }
            }
        }

        val order = (0 until n).sortedWith(compareBy({ -count[it] }, { it }))
        return order.map { features[it] }.toTypedArray()
    }
}
```

```swift
class Solution {
    func sortFeatures(_ features: [String], _ responses: [String]) -> [String] {
        let n = features.count
        let words = responses.map { $0.split(separator: " ").map(String.init) }
        var count = [Int](repeating: 0, count: n)
        for i in 0..<n {
            for ws in words {
                if ws.contains(features[i]) {
                    count[i] += 1
                }
            }
        }

        let order = (0..<n).sorted {
            count[$0] != count[$1] ? count[$0] > count[$1] : $0 < $1
        }
        return order.map { features[$0] }
    }
}
```

```rust
impl Solution {
    pub fn sort_features(features: Vec<String>, responses: Vec<String>) -> Vec<String> {
        let n = features.len();
        let words: Vec<Vec<&str>> = responses
            .iter()
            .map(|r| r.split(' ').collect())
            .collect();

        let mut count = vec![0; n];
        for i in 0..n {
            for ws in &words {
                if ws.contains(&features[i].as_str()) {
                    count[i] += 1;
                }
            }
        }

        let mut order: Vec<usize> = (0..n).collect();
        order.sort_by(|&a, &b| count[b].cmp(&count[a]).then(a.cmp(&b)));
        order.into_iter().map(|i| features[i].clone()).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features: string[], responses: string[]): string[] {
        const n = features.length;
        const words = responses.map((r) => r.split(' '));
        const count: number[] = new Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            for (const ws of words) {
                if (ws.includes(features[i])) {
                    count[i]++;
                }
            }
        }

        const order = [...Array(n).keys()];
        order.sort((a, b) => (count[a] !== count[b] ? count[b] - count[a] : a - b));
        return order.map((i) => features[i]);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(f * r * w + f \log f)$
- Space complexity: $O(f + r * w)$

> Where $f$ is the number of features, $r$ is the number of responses, and $w$ is the maximum number of words in a response.

---

## 2. Sorting

::tabs-start

```python
class Solution:
    def sortFeatures(self, features: List[str], responses: List[str]) -> List[str]:
        n = len(features)
        index = {f: i for i, f in enumerate(features)}
        count = [0] * n
        for r in responses:
            for w in set(r.split()):
                if w in index:
                    count[index[w]] += 1

        order = sorted(range(n), key=lambda i: (-count[i], i))
        return [features[i] for i in order]
```

```java
public class Solution {
    public String[] sortFeatures(String[] features, String[] responses) {
        int n = features.length;
        Map<String, Integer> index = new HashMap<>();
        for (int i = 0; i < n; i++) {
            index.put(features[i], i);
        }

        int[] count = new int[n];
        for (String r : responses) {
            Set<String> seen = new HashSet<>(Arrays.asList(r.split(" ")));
            for (String w : seen) {
                Integer i = index.get(w);
                if (i != null) {
                    count[i]++;
                }
            }
        }

        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> count[a] != count[b] ? count[b] - count[a] : a - b);

        String[] res = new String[n];
        for (int i = 0; i < n; i++) {
            res[i] = features[order[i]];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> sortFeatures(vector<string>& features, vector<string>& responses) {
        int n = features.size();
        unordered_map<string, int> index;
        for (int i = 0; i < n; i++) {
            index[features[i]] = i;
        }

        vector<int> count(n, 0);
        for (string& r : responses) {
            unordered_set<string> seen;
            istringstream ss(r);
            string w;
            while (ss >> w) {
                seen.insert(w);
            }
            for (const string& word : seen) {
                auto it = index.find(word);
                if (it != index.end()) {
                    count[it->second]++;
                }
            }
        }

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return count[a] != count[b] ? count[a] > count[b] : a < b;
        });

        vector<string> res;
        for (int i : order) {
            res.push_back(features[i]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features, responses) {
        const n = features.length;
        const index = new Map();
        features.forEach((f, i) => index.set(f, i));

        const count = new Array(n).fill(0);
        for (const r of responses) {
            for (const w of new Set(r.split(' '))) {
                if (index.has(w)) {
                    count[index.get(w)]++;
                }
            }
        }

        const order = [...Array(n).keys()];
        order.sort((a, b) => (count[a] !== count[b] ? count[b] - count[a] : a - b));
        return order.map((i) => features[i]);
    }
}
```

```csharp
public class Solution {
    public string[] SortFeatures(string[] features, string[] responses) {
        int n = features.Length;
        var index = new Dictionary<string, int>();
        for (int i = 0; i < n; i++) {
            index[features[i]] = i;
        }

        int[] count = new int[n];
        foreach (string r in responses) {
            var seen = new HashSet<string>(r.Split(' '));
            foreach (string w in seen) {
                if (index.TryGetValue(w, out int i)) {
                    count[i]++;
                }
            }
        }

        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => count[a] != count[b] ? count[b] - count[a] : a - b);

        string[] res = new string[n];
        for (int i = 0; i < n; i++) {
            res[i] = features[order[i]];
        }
        return res;
    }
}
```

```go
func sortFeatures(features []string, responses []string) []string {
    n := len(features)
    index := map[string]int{}
    for i, f := range features {
        index[f] = i
    }

    count := make([]int, n)
    for _, r := range responses {
        seen := map[string]bool{}
        for _, w := range strings.Fields(r) {
            if seen[w] {
                continue
            }
            seen[w] = true
            if i, ok := index[w]; ok {
                count[i]++
            }
        }
    }

    order := make([]int, n)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool {
        x, y := order[a], order[b]
        if count[x] != count[y] {
            return count[x] > count[y]
        }
        return x < y
    })

    res := make([]string, n)
    for i, idx := range order {
        res[i] = features[idx]
    }
    return res
}
```

```kotlin
class Solution {
    fun sortFeatures(features: Array<String>, responses: Array<String>): Array<String> {
        val n = features.size
        val index = HashMap<String, Int>()
        for (i in 0 until n) {
            index[features[i]] = i
        }

        val count = IntArray(n)
        for (r in responses) {
            for (w in r.split(" ").toHashSet()) {
                val i = index[w]
                if (i != null) {
                    count[i]++
                }
            }
        }

        val order = (0 until n).sortedWith(compareBy({ -count[it] }, { it }))
        return order.map { features[it] }.toTypedArray()
    }
}
```

```swift
class Solution {
    func sortFeatures(_ features: [String], _ responses: [String]) -> [String] {
        let n = features.count
        var index = [String: Int]()
        for i in 0..<n {
            index[features[i]] = i
        }

        var count = [Int](repeating: 0, count: n)
        for r in responses {
            let seen = Set(r.split(separator: " ").map(String.init))
            for w in seen {
                if let i = index[w] {
                    count[i] += 1
                }
            }
        }

        let order = (0..<n).sorted {
            count[$0] != count[$1] ? count[$0] > count[$1] : $0 < $1
        }
        return order.map { features[$0] }
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn sort_features(features: Vec<String>, responses: Vec<String>) -> Vec<String> {
        let n = features.len();
        let mut index: HashMap<&str, usize> = HashMap::new();
        for (i, f) in features.iter().enumerate() {
            index.insert(f.as_str(), i);
        }

        let mut count = vec![0; n];
        for r in &responses {
            let seen: HashSet<&str> = r.split(' ').collect();
            for w in seen {
                if let Some(&i) = index.get(w) {
                    count[i] += 1;
                }
            }
        }

        let mut order: Vec<usize> = (0..n).collect();
        order.sort_by(|&a, &b| count[b].cmp(&count[a]).then(a.cmp(&b)));
        order.into_iter().map(|i| features[i].clone()).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features: string[], responses: string[]): string[] {
        const n = features.length;
        const index = new Map<string, number>();
        features.forEach((f, i) => index.set(f, i));

        const count: number[] = new Array(n).fill(0);
        for (const r of responses) {
            for (const w of new Set(r.split(' '))) {
                if (index.has(w)) {
                    count[index.get(w) as number]++;
                }
            }
        }

        const order = [...Array(n).keys()];
        order.sort((a, b) => (count[a] !== count[b] ? count[b] - count[a] : a - b));
        return order.map((i) => features[i]);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(f \log f + r * L)$
- Space complexity: $O(f + L)$

> Where $f$ is the number of features, $r$ is the number of responses, and $L$ is the maximum length of a response.

---

## 3. Bucket Sort

::tabs-start

```python
class Solution:
    def sortFeatures(self, features: List[str], responses: List[str]) -> List[str]:
        n = len(features)
        index = {f: i for i, f in enumerate(features)}
        count = [0] * n
        for r in responses:
            for w in set(r.split()):
                if w in index:
                    count[index[w]] += 1

        buckets = [[] for _ in range(len(responses) + 1)]
        for i in range(n):
            buckets[count[i]].append(features[i])

        res = []
        for c in range(len(responses), -1, -1):
            res.extend(buckets[c])
        return res
```

```java
public class Solution {
    public String[] sortFeatures(String[] features, String[] responses) {
        int n = features.length;
        Map<String, Integer> index = new HashMap<>();
        for (int i = 0; i < n; i++) {
            index.put(features[i], i);
        }

        int[] count = new int[n];
        for (String r : responses) {
            Set<String> seen = new HashSet<>(Arrays.asList(r.split(" ")));
            for (String w : seen) {
                Integer i = index.get(w);
                if (i != null) {
                    count[i]++;
                }
            }
        }

        List<List<String>> buckets = new ArrayList<>();
        for (int c = 0; c <= responses.length; c++) {
            buckets.add(new ArrayList<>());
        }
        for (int i = 0; i < n; i++) {
            buckets.get(count[i]).add(features[i]);
        }

        String[] res = new String[n];
        int k = 0;
        for (int c = responses.length; c >= 0; c--) {
            for (String f : buckets.get(c)) {
                res[k++] = f;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> sortFeatures(vector<string>& features, vector<string>& responses) {
        int n = features.size();
        unordered_map<string, int> index;
        for (int i = 0; i < n; i++) {
            index[features[i]] = i;
        }

        vector<int> count(n, 0);
        for (string& r : responses) {
            unordered_set<string> seen;
            istringstream ss(r);
            string w;
            while (ss >> w) {
                seen.insert(w);
            }
            for (const string& word : seen) {
                auto it = index.find(word);
                if (it != index.end()) {
                    count[it->second]++;
                }
            }
        }

        vector<vector<string>> buckets(responses.size() + 1);
        for (int i = 0; i < n; i++) {
            buckets[count[i]].push_back(features[i]);
        }

        vector<string> res;
        for (int c = responses.size(); c >= 0; c--) {
            for (string& f : buckets[c]) {
                res.push_back(f);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features, responses) {
        const n = features.length;
        const index = new Map();
        features.forEach((f, i) => index.set(f, i));

        const count = new Array(n).fill(0);
        for (const r of responses) {
            for (const w of new Set(r.split(' '))) {
                if (index.has(w)) {
                    count[index.get(w)]++;
                }
            }
        }

        const buckets = Array.from({ length: responses.length + 1 }, () => []);
        for (let i = 0; i < n; i++) {
            buckets[count[i]].push(features[i]);
        }

        const res = [];
        for (let c = responses.length; c >= 0; c--) {
            res.push(...buckets[c]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public string[] SortFeatures(string[] features, string[] responses) {
        int n = features.Length;
        var index = new Dictionary<string, int>();
        for (int i = 0; i < n; i++) {
            index[features[i]] = i;
        }

        int[] count = new int[n];
        foreach (string r in responses) {
            var seen = new HashSet<string>(r.Split(' '));
            foreach (string w in seen) {
                if (index.TryGetValue(w, out int i)) {
                    count[i]++;
                }
            }
        }

        var buckets = new List<string>[responses.Length + 1];
        for (int c = 0; c <= responses.Length; c++) {
            buckets[c] = new List<string>();
        }
        for (int i = 0; i < n; i++) {
            buckets[count[i]].Add(features[i]);
        }

        var res = new List<string>();
        for (int c = responses.Length; c >= 0; c--) {
            res.AddRange(buckets[c]);
        }
        return res.ToArray();
    }
}
```

```go
func sortFeatures(features []string, responses []string) []string {
    n := len(features)
    index := map[string]int{}
    for i, f := range features {
        index[f] = i
    }

    count := make([]int, n)
    for _, r := range responses {
        seen := map[string]bool{}
        for _, w := range strings.Fields(r) {
            if seen[w] {
                continue
            }
            seen[w] = true
            if i, ok := index[w]; ok {
                count[i]++
            }
        }
    }

    buckets := make([][]string, len(responses)+1)
    for i := 0; i < n; i++ {
        buckets[count[i]] = append(buckets[count[i]], features[i])
    }

    res := make([]string, 0, n)
    for c := len(responses); c >= 0; c-- {
        res = append(res, buckets[c]...)
    }
    return res
}
```

```kotlin
class Solution {
    fun sortFeatures(features: Array<String>, responses: Array<String>): Array<String> {
        val n = features.size
        val index = HashMap<String, Int>()
        for (i in 0 until n) {
            index[features[i]] = i
        }

        val count = IntArray(n)
        for (r in responses) {
            for (w in r.split(" ").toHashSet()) {
                val i = index[w]
                if (i != null) {
                    count[i]++
                }
            }
        }

        val buckets = List(responses.size + 1) { mutableListOf<String>() }
        for (i in 0 until n) {
            buckets[count[i]].add(features[i])
        }

        val res = mutableListOf<String>()
        for (c in responses.size downTo 0) {
            res.addAll(buckets[c])
        }
        return res.toTypedArray()
    }
}
```

```swift
class Solution {
    func sortFeatures(_ features: [String], _ responses: [String]) -> [String] {
        let n = features.count
        var index = [String: Int]()
        for i in 0..<n {
            index[features[i]] = i
        }

        var count = [Int](repeating: 0, count: n)
        for r in responses {
            let seen = Set(r.split(separator: " ").map(String.init))
            for w in seen {
                if let i = index[w] {
                    count[i] += 1
                }
            }
        }

        var buckets = [[String]](repeating: [], count: responses.count + 1)
        for i in 0..<n {
            buckets[count[i]].append(features[i])
        }

        var res = [String]()
        for c in stride(from: responses.count, through: 0, by: -1) {
            res.append(contentsOf: buckets[c])
        }
        return res
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn sort_features(features: Vec<String>, responses: Vec<String>) -> Vec<String> {
        let n = features.len();
        let mut index: HashMap<&str, usize> = HashMap::new();
        for (i, f) in features.iter().enumerate() {
            index.insert(f.as_str(), i);
        }

        let mut count = vec![0; n];
        for r in &responses {
            let seen: HashSet<&str> = r.split(' ').collect();
            for w in seen {
                if let Some(&i) = index.get(w) {
                    count[i] += 1;
                }
            }
        }

        let mut buckets: Vec<Vec<String>> = vec![Vec::new(); responses.len() + 1];
        for i in 0..n {
            buckets[count[i]].push(features[i].clone());
        }

        let mut res = Vec::with_capacity(n);
        for c in (0..=responses.len()).rev() {
            res.extend(buckets[c].drain(..));
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} features
     * @param {string[]} responses
     * @return {string[]}
     */
    sortFeatures(features: string[], responses: string[]): string[] {
        const n = features.length;
        const index = new Map<string, number>();
        features.forEach((f, i) => index.set(f, i));

        const count: number[] = new Array(n).fill(0);
        for (const r of responses) {
            for (const w of new Set(r.split(' '))) {
                if (index.has(w)) {
                    count[index.get(w) as number]++;
                }
            }
        }

        const buckets: string[][] = Array.from({ length: responses.length + 1 }, () => []);
        for (let i = 0; i < n; i++) {
            buckets[count[i]].push(features[i]);
        }

        const res: string[] = [];
        for (let c = responses.length; c >= 0; c--) {
            res.push(...buckets[c]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(f + r * L)$
- Space complexity: $O(f + r + L)$

> Where $f$ is the number of features, $r$ is the number of responses, and $L$ is the maximum length of a response.
