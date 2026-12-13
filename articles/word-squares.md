## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Building a solution row by row and undoing choices when a branch cannot be completed
- **Prefix Hash Maps** - Indexing words by every prefix so candidate words can be retrieved in $O(1)$ average lookup time
- **Trie (Prefix Tree)** - Storing words in a character tree to look up all words sharing a prefix without allocating prefix substrings

---

## 1. Backtracking with Prefix Hash Map

### Intuition

A word square of word length $L$ is symmetric across its main diagonal: `square[i][j] == square[j][i]` for all $0 \le i, j < L$. Notice what this implies as we build the square one row at a time from row `0` to row `L - 1`.

Once rows `0` through `step - 1` have been chosen, the first `step` characters of row `step` are already completely determined—they must match column `step` of the rows placed so far:
`prefix = square[0][step] + square[1][step] + ... + square[step - 1][step]`.

Instead of scanning all $N$ words at each step to find matches, we precompute a hash map from every prefix of length `1` to `L - 1` to the list of words starting with that prefix. At each step, we only branch over words that match the required prefix, dramatically pruning the search tree.

### Algorithm

1. Let `n = words[0].length`.
2. Build a hash map `prefixes`: for each `word` in `words` and each length `k` from `1` to `n - 1`, append `word` to `prefixes[word[0..k)]`.
3. Define `backtrack(step, square, res)`:
    - If `step == n`, append a copy of `square` to `res` and return.
    - Build `prefix` by concatenating `square[r][step]` for `r` from `0` to `step - 1`.
    - For each candidate `word` in `prefixes.get(prefix, [])`:
        - Append `word` to `square`, recurse with `backtrack(step + 1, square, res)`, and pop `word`.
4. For each `word` in `words`, start with `square = [word]` and call `backtrack(1, square, res)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def wordSquares(self, words: List[str]) -> List[List[str]]:
        n = len(words[0])
        prefixes = {}
        for word in words:
            for k in range(1, n):
                prefixes.setdefault(word[:k], []).append(word)

        res = []
        square = []

        def backtrack(step: int) -> None:
            if step == n:
                res.append(square[:])
                return
            prefix = "".join(row[step] for row in square)
            for candidate in prefixes.get(prefix, ()):
                square.append(candidate)
                backtrack(step + 1)
                square.pop()

        for word in words:
            square.append(word)
            backtrack(1)
            square.pop()

        return res
```

```java
public class Solution {
    public List<List<String>> wordSquares(String[] words) {
        int n = words[0].length();
        Map<String, List<String>> prefixes = new HashMap<>();
        for (String word : words) {
            for (int k = 1; k < n; k++) {
                prefixes.computeIfAbsent(word.substring(0, k), key -> new ArrayList<>()).add(word);
            }
        }

        List<List<String>> res = new ArrayList<>();
        List<String> square = new ArrayList<>();
        for (String word : words) {
            square.add(word);
            backtrack(1, n, prefixes, square, res);
            square.remove(square.size() - 1);
        }
        return res;
    }

    private void backtrack(
        int step,
        int n,
        Map<String, List<String>> prefixes,
        List<String> square,
        List<List<String>> res
    ) {
        if (step == n) {
            res.add(new ArrayList<>(square));
            return;
        }
        StringBuilder prefix = new StringBuilder();
        for (String row : square) {
            prefix.append(row.charAt(step));
        }
        List<String> candidates = prefixes.get(prefix.toString());
        if (candidates == null) {
            return;
        }
        for (String candidate : candidates) {
            square.add(candidate);
            backtrack(step + 1, n, prefixes, square, res);
            square.remove(square.size() - 1);
        }
    }
}
```

```cpp
class Solution {
public:
    vector<vector<string>> wordSquares(vector<string>& words) {
        int n = words[0].size();
        unordered_map<string, vector<string>> prefixes;
        for (const string& word : words) {
            for (int k = 1; k < n; k++) {
                prefixes[word.substr(0, k)].push_back(word);
            }
        }

        vector<vector<string>> res;
        vector<string> square;
        for (const string& word : words) {
            square.push_back(word);
            backtrack(1, n, prefixes, square, res);
            square.pop_back();
        }
        return res;
    }

private:
    void backtrack(
        int step,
        int n,
        const unordered_map<string, vector<string>>& prefixes,
        vector<string>& square,
        vector<vector<string>>& res
    ) {
        if (step == n) {
            res.push_back(square);
            return;
        }
        string prefix;
        prefix.reserve(step);
        for (const string& row : square) {
            prefix.push_back(row[step]);
        }
        auto it = prefixes.find(prefix);
        if (it == prefixes.end()) {
            return;
        }
        for (const string& candidate : it->second) {
            square.push_back(candidate);
            backtrack(step + 1, n, prefixes, square, res);
            square.pop_back();
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[][]}
     */
    wordSquares(words) {
        const n = words[0].length;
        const prefixes = new Map();
        for (const word of words) {
            for (let k = 1; k < n; k++) {
                const p = word.slice(0, k);
                if (!prefixes.has(p)) {
                    prefixes.set(p, []);
                }
                prefixes.get(p).push(word);
            }
        }

        const res = [];
        const square = [];

        const backtrack = (step) => {
            if (step === n) {
                res.push([...square]);
                return;
            }
            let prefix = '';
            for (const row of square) {
                prefix += row[step];
            }
            const candidates = prefixes.get(prefix);
            if (!candidates) {
                return;
            }
            for (const candidate of candidates) {
                square.push(candidate);
                backtrack(step + 1);
                square.pop();
            }
        };

        for (const word of words) {
            square.push(word);
            backtrack(1);
            square.pop();
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<string>> WordSquares(string[] words) {
        int n = words[0].Length;
        var prefixes = new Dictionary<string, List<string>>();
        foreach (string word in words) {
            for (int k = 1; k < n; k++) {
                string p = word.Substring(0, k);
                if (!prefixes.ContainsKey(p)) {
                    prefixes[p] = new List<string>();
                }
                prefixes[p].Add(word);
            }
        }

        IList<IList<string>> res = new List<IList<string>>();
        var square = new List<string>();
        foreach (string word in words) {
            square.Add(word);
            Backtrack(1, n, prefixes, square, res);
            square.RemoveAt(square.Count - 1);
        }
        return res;
    }

    private void Backtrack(
        int step,
        int n,
        Dictionary<string, List<string>> prefixes,
        List<string> square,
        IList<IList<string>> res
    ) {
        if (step == n) {
            res.Add(new List<string>(square));
            return;
        }
        char[] prefixChars = new char[step];
        for (int r = 0; r < step; r++) {
            prefixChars[r] = square[r][step];
        }
        string prefix = new string(prefixChars);
        if (!prefixes.TryGetValue(prefix, out var candidates)) {
            return;
        }
        foreach (string candidate in candidates) {
            square.Add(candidate);
            Backtrack(step + 1, n, prefixes, square, res);
            square.RemoveAt(square.Count - 1);
        }
    }
}
```

```go
func wordSquares(words []string) [][]string {
	n := len(words[0])
	prefixes := make(map[string][]string)
	for _, word := range words {
		for k := 1; k < n; k++ {
			p := word[:k]
			prefixes[p] = append(prefixes[p], word)
		}
	}

	res := [][]string{}
	square := make([]string, 0, n)

	var backtrack func(step int)
	backtrack = func(step int) {
		if step == n {
			copySquare := make([]string, n)
			copy(copySquare, square)
			res = append(res, copySquare)
			return
		}
		buf := make([]byte, step)
		for r := 0; r < step; r++ {
			buf[r] = square[r][step]
		}
		for _, candidate := range prefixes[string(buf)] {
			square = append(square, candidate)
			backtrack(step + 1)
			square = square[:len(square)-1]
		}
	}

	for _, word := range words {
		square = append(square, word)
		backtrack(1)
		square = square[:len(square)-1]
	}

	return res
}
```

```kotlin
class Solution {
    fun wordSquares(words: Array<String>): List<List<String>> {
        val n = words[0].length
        val prefixes = HashMap<String, MutableList<String>>()
        for (word in words) {
            for (k in 1 until n) {
                prefixes.getOrPut(word.substring(0, k)) { mutableListOf() }.add(word)
            }
        }

        val res = mutableListOf<List<String>>()
        val square = mutableListOf<String>()

        fun backtrack(step: Int) {
            if (step == n) {
                res.add(square.toList())
                return
            }
            val prefix = StringBuilder(step)
            for (row in square) {
                prefix.append(row[step])
            }
            val candidates = prefixes[prefix.toString()] ?: return
            for (candidate in candidates) {
                square.add(candidate)
                backtrack(step + 1)
                square.removeAt(square.lastIndex)
            }
        }

        for (word in words) {
            square.add(word)
            backtrack(1)
            square.removeAt(square.lastIndex)
        }

        return res
    }
}
```

```swift
class Solution {
    func wordSquares(_ words: [String]) -> [[String]] {
        let n = words[0].count
        let charWords = words.map { Array($0) }
        var prefixes = [String: [Int]]()
        for (idx, word) in words.enumerated() {
            for k in 1..<n {
                prefixes[String(word.prefix(k)), default: []].append(idx)
            }
        }

        var res = [[String]]()
        var square = [Int]()

        func backtrack(_ step: Int) {
            if step == n {
                res.append(square.map { words[$0] })
                return
            }
            var prefixChars = [Character]()
            prefixChars.reserveCapacity(step)
            for idx in square {
                prefixChars.append(charWords[idx][step])
            }
            guard let candidates = prefixes[String(prefixChars)] else {
                return
            }
            for idx in candidates {
                square.append(idx)
                backtrack(step + 1)
                square.removeLast()
            }
        }

        for idx in words.indices {
            square.append(idx)
            backtrack(1)
            square.removeLast()
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn word_squares(words: Vec<String>) -> Vec<Vec<String>> {
        use std::collections::HashMap;

        let n = words[0].len();
        let mut prefixes: HashMap<String, Vec<usize>> = HashMap::new();
        for (idx, word) in words.iter().enumerate() {
            for k in 1..n {
                prefixes.entry(word[..k].to_string()).or_default().push(idx);
            }
        }

        fn backtrack(
            step: usize,
            n: usize,
            words: &[String],
            prefixes: &HashMap<String, Vec<usize>>,
            square: &mut Vec<usize>,
            res: &mut Vec<Vec<String>>,
        ) {
            if step == n {
                res.push(square.iter().map(|&idx| words[idx].clone()).collect());
                return;
            }
            let prefix: String = square.iter().map(|&idx| words[idx].as_bytes()[step] as char).collect();
            if let Some(candidates) = prefixes.get(&prefix) {
                for &idx in candidates {
                    square.push(idx);
                    backtrack(step + 1, n, words, prefixes, square, res);
                    square.pop();
                }
            }
        }

        let mut res = Vec::new();
        let mut square = Vec::with_capacity(n);
        for idx in 0..words.len() {
            square.push(idx);
            backtrack(1, n, &words, &prefixes, &mut square, &mut res);
            square.pop();
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[][]}
     */
    wordSquares(words: string[]): string[][] {
        const n = words[0].length;
        const prefixes = new Map<string, string[]>();
        for (const word of words) {
            for (let k = 1; k < n; k++) {
                const p = word.slice(0, k);
                if (!prefixes.has(p)) {
                    prefixes.set(p, []);
                }
                prefixes.get(p)!.push(word);
            }
        }

        const res: string[][] = [];
        const square: string[] = [];

        const backtrack = (step: number): void => {
            if (step === n) {
                res.push([...square]);
                return;
            }
            let prefix = '';
            for (const row of square) {
                prefix += row[step];
            }
            const candidates = prefixes.get(prefix);
            if (!candidates) {
                return;
            }
            for (const candidate of candidates) {
                square.push(candidate);
                backtrack(step + 1);
                square.pop();
            }
        };

        for (const word of words) {
            square.push(word);
            backtrack(1);
            square.pop();
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \cdot L^2 + N \cdot L \cdot 26^{L(L-1)/2})$
- Space complexity: $O(N \cdot L^2)$ auxiliary space for the prefix hash map and recursion stack, excluding the returned output.

> Where $N$ is the number of words and $L$ is the length of each word. Precomputing all prefix keys takes $O(N \cdot L^2)$ time and space. During backtracking, row `0` has $N$ choices and row `k` ($1 \le k < L$) has at most $26^{L - k}$ distinct words matching its length-$k$ prefix, bounding the search tree by $O(N \cdot 26^{L(L-1)/2})$ states with $O(L)$ work per state.

---

## 2. Backtracking with Trie

### Intuition

Building a prefix hash map copies every prefix substring into separate string keys, spending $O(N \cdot L^2)$ preprocessing time and space and allocating a new prefix string at every recursive call.

A **Trie** shares common prefixes naturally across words. We insert every word into a Trie and store its index in `wordIndices` at each node along its path (from depth `1` to `L - 1`). Then, at backtracking `step`, we simply walk `step` pointers down the Trie following the characters `square[0][step], square[1][step], ..., square[step - 1][step]`. If any transition is missing, we prune immediately; otherwise, `node.wordIndices` gives the exact list of matching candidate words with zero string allocation or hashing.

### Algorithm

1. Define a Trie node containing `children[26]` and a list `wordIndices` of word indices sharing that prefix.
2. Insert each word `words[idx]` into the Trie, walking characters `0` through `n - 2` and appending `idx` to each visited node's `wordIndices`.
3. Define `backtrack(step, square, res)`:
    - If `step == n`, convert the indices in `square` to strings, append to `res`, and return.
    - Start at the Trie `root` and follow transitions for `words[square[r]][step]` for `r` from `0` to `step - 1`. If a child is missing, return immediately.
    - For each candidate index `idx` in `node.wordIndices`:
        - Push `idx` to `square`, recurse with `backtrack(step + 1, square, res)`, and pop `idx`.
4. For each index `idx` in `0..words.length - 1`, push `idx` onto `square`, call `backtrack(1, square, res)`, and pop `idx`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def wordSquares(self, words: List[str]) -> List[List[str]]:
        n = len(words[0])
        root = {}

        for idx, word in enumerate(words):
            node = root
            for k in range(n - 1):
                ch = word[k]
                if ch not in node:
                    node[ch] = {"#": []}
                node = node[ch]
                node["#"].append(idx)

        res = []
        square = []

        def backtrack(step: int) -> None:
            if step == n:
                res.append([words[idx] for idx in square])
                return
            node = root
            for idx in square:
                ch = words[idx][step]
                if ch not in node:
                    return
                node = node[ch]
            for idx in node["#"]:
                square.append(idx)
                backtrack(step + 1)
                square.pop()

        for idx in range(len(words)):
            square.append(idx)
            backtrack(1)
            square.pop()

        return res
```

```java
public class Solution {
    private class TrieNode {
        TrieNode[] children = new TrieNode[26];
        List<Integer> wordIndices = new ArrayList<>();
    }

    public List<List<String>> wordSquares(String[] words) {
        int n = words[0].length();
        TrieNode root = new TrieNode();

        for (int idx = 0; idx < words.length; idx++) {
            TrieNode node = root;
            for (int k = 0; k < n - 1; k++) {
                int c = words[idx].charAt(k) - 'a';
                if (node.children[c] == null) {
                    node.children[c] = new TrieNode();
                }
                node = node.children[c];
                node.wordIndices.add(idx);
            }
        }

        List<List<String>> res = new ArrayList<>();
        int[] square = new int[n];
        for (int idx = 0; idx < words.length; idx++) {
            square[0] = idx;
            backtrack(1, n, words, root, square, res);
        }
        return res;
    }

    private void backtrack(
        int step,
        int n,
        String[] words,
        TrieNode root,
        int[] square,
        List<List<String>> res
    ) {
        if (step == n) {
            List<String> rowList = new ArrayList<>(n);
            for (int idx : square) {
                rowList.add(words[idx]);
            }
            res.add(rowList);
            return;
        }
        TrieNode node = root;
        for (int r = 0; r < step; r++) {
            int c = words[square[r]].charAt(step) - 'a';
            if (node.children[c] == null) {
                return;
            }
            node = node.children[c];
        }
        for (int idx : node.wordIndices) {
            square[step] = idx;
            backtrack(step + 1, n, words, root, square, res);
        }
    }
}
```

```cpp
class Solution {
public:
    vector<vector<string>> wordSquares(vector<string>& words) {
        int n = words[0].size();
        vector<TrieNode> nodes(1);

        for (int idx = 0; idx < static_cast<int>(words.size()); idx++) {
            int cur = 0;
            for (int k = 0; k < n - 1; k++) {
                int c = words[idx][k] - 'a';
                if (nodes[cur].children[c] == -1) {
                    nodes[cur].children[c] = static_cast<int>(nodes.size());
                    nodes.emplace_back();
                }
                cur = nodes[cur].children[c];
                nodes[cur].wordIndices.push_back(idx);
            }
        }

        vector<vector<string>> res;
        vector<int> square(n);
        for (int idx = 0; idx < static_cast<int>(words.size()); idx++) {
            square[0] = idx;
            backtrack(1, n, words, nodes, square, res);
        }
        return res;
    }

private:
    struct TrieNode {
        int children[26];
        vector<int> wordIndices;
        TrieNode() { fill(begin(children), end(children), -1); }
    };

    void backtrack(
        int step,
        int n,
        const vector<string>& words,
        const vector<TrieNode>& nodes,
        vector<int>& square,
        vector<vector<string>>& res
    ) {
        if (step == n) {
            vector<string> rowList;
            rowList.reserve(n);
            for (int idx : square) {
                rowList.push_back(words[idx]);
            }
            res.push_back(std::move(rowList));
            return;
        }
        int cur = 0;
        for (int r = 0; r < step; r++) {
            int c = words[square[r]][step] - 'a';
            if (nodes[cur].children[c] == -1) {
                return;
            }
            cur = nodes[cur].children[c];
        }
        for (int idx : nodes[cur].wordIndices) {
            square[step] = idx;
            backtrack(step + 1, n, words, nodes, square, res);
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[][]}
     */
    wordSquares(words) {
        const n = words[0].length;
        const root = { children: new Array(26).fill(null), wordIndices: [] };

        for (let idx = 0; idx < words.length; idx++) {
            let node = root;
            for (let k = 0; k < n - 1; k++) {
                const c = words[idx].charCodeAt(k) - 97;
                if (!node.children[c]) {
                    node.children[c] = {
                        children: new Array(26).fill(null),
                        wordIndices: [],
                    };
                }
                node = node.children[c];
                node.wordIndices.push(idx);
            }
        }

        const res = [];
        const square = new Array(n);

        const backtrack = (step) => {
            if (step === n) {
                res.push(square.map((idx) => words[idx]));
                return;
            }
            let node = root;
            for (let r = 0; r < step; r++) {
                const c = words[square[r]].charCodeAt(step) - 97;
                if (!node.children[c]) {
                    return;
                }
                node = node.children[c];
            }
            for (const idx of node.wordIndices) {
                square[step] = idx;
                backtrack(step + 1);
            }
        };

        for (let idx = 0; idx < words.length; idx++) {
            square[0] = idx;
            backtrack(1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    private class TrieNode {
        public TrieNode[] Children = new TrieNode[26];
        public List<int> WordIndices = new List<int>();
    }

    public IList<IList<string>> WordSquares(string[] words) {
        int n = words[0].Length;
        var root = new TrieNode();

        for (int idx = 0; idx < words.Length; idx++) {
            var node = root;
            for (int k = 0; k < n - 1; k++) {
                int c = words[idx][k] - 'a';
                if (node.Children[c] == null) {
                    node.Children[c] = new TrieNode();
                }
                node = node.Children[c];
                node.WordIndices.Add(idx);
            }
        }

        IList<IList<string>> res = new List<IList<string>>();
        int[] square = new int[n];
        for (int idx = 0; idx < words.Length; idx++) {
            square[0] = idx;
            Backtrack(1, n, words, root, square, res);
        }
        return res;
    }

    private void Backtrack(
        int step,
        int n,
        string[] words,
        TrieNode root,
        int[] square,
        IList<IList<string>> res
    ) {
        if (step == n) {
            var rowList = new List<string>(n);
            foreach (int idx in square) {
                rowList.Add(words[idx]);
            }
            res.Add(rowList);
            return;
        }
        var node = root;
        for (int r = 0; r < step; r++) {
            int c = words[square[r]][step] - 'a';
            if (node.Children[c] == null) {
                return;
            }
            node = node.Children[c];
        }
        foreach (int idx in node.WordIndices) {
            square[step] = idx;
            Backtrack(step + 1, n, words, root, square, res);
        }
    }
}
```

```go
func wordSquares(words []string) [][]string {
	type trieNode struct {
		children    [26]*trieNode
		wordIndices []int
	}

	n := len(words[0])
	root := &trieNode{}

	for idx, word := range words {
		node := root
		for k := 0; k < n-1; k++ {
			c := word[k] - 'a'
			if node.children[c] == nil {
				node.children[c] = &trieNode{}
			}
			node = node.children[c]
			node.wordIndices = append(node.wordIndices, idx)
		}
	}

	res := [][]string{}
	square := make([]int, n)

	var backtrack func(step int)
	backtrack = func(step int) {
		if step == n {
			rowList := make([]string, n)
			for i, idx := range square {
				rowList[i] = words[idx]
			}
			res = append(res, rowList)
			return
		}
		node := root
		for r := 0; r < step; r++ {
			c := words[square[r]][step] - 'a'
			if node.children[c] == nil {
				return
			}
			node = node.children[c]
		}
		for _, idx := range node.wordIndices {
			square[step] = idx
			backtrack(step + 1)
		}
	}

	for idx := range words {
		square[0] = idx
		backtrack(1)
	}

	return res
}
```

```kotlin
class Solution {
    private class TrieNode {
        val children = arrayOfNulls<TrieNode>(26)
        val wordIndices = mutableListOf<Int>()
    }

    fun wordSquares(words: Array<String>): List<List<String>> {
        val n = words[0].length
        val root = TrieNode()

        for (idx in words.indices) {
            var node = root
            for (k in 0 until n - 1) {
                val c = words[idx][k] - 'a'
                if (node.children[c] == null) {
                    node.children[c] = TrieNode()
                }
                node = node.children[c]!!
                node.wordIndices.add(idx)
            }
        }

        val res = mutableListOf<List<String>>()
        val square = IntArray(n)

        fun backtrack(step: Int) {
            if (step == n) {
                res.add(square.map { words[it] })
                return
            }
            var node = root
            for (r in 0 until step) {
                val c = words[square[r]][step] - 'a'
                node = node.children[c] ?: return
            }
            for (idx in node.wordIndices) {
                square[step] = idx
                backtrack(step + 1)
            }
        }

        for (idx in words.indices) {
            square[0] = idx
            backtrack(1)
        }

        return res
    }
}
```

```swift
class Solution {
    private class TrieNode {
        var children = [TrieNode?](repeating: nil, count: 26)
        var wordIndices = [Int]()
    }

    func wordSquares(_ words: [String]) -> [[String]] {
        let n = words[0].count
        let byteWords = words.map { Array($0.utf8) }
        let root = TrieNode()

        for idx in words.indices {
            var node = root
            if n > 1 {
                for k in 0..<(n - 1) {
                    let c = Int(byteWords[idx][k] - 97)
                    if node.children[c] == nil {
                        node.children[c] = TrieNode()
                    }
                    node = node.children[c]!
                    node.wordIndices.append(idx)
                }
            }
        }

        var res = [[String]]()
        var square = [Int](repeating: 0, count: n)

        func backtrack(_ step: Int) {
            if step == n {
                res.append(square.map { words[$0] })
                return
            }
            var node = root
            for r in 0..<step {
                let c = Int(byteWords[square[r]][step] - 97)
                guard let nextNode = node.children[c] else {
                    return
                }
                node = nextNode
            }
            for idx in node.wordIndices {
                square[step] = idx
                backtrack(step + 1)
            }
        }

        for idx in words.indices {
            square[0] = idx
            backtrack(1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn word_squares(words: Vec<String>) -> Vec<Vec<String>> {
        struct TrieNode {
            children: [usize; 26],
            word_indices: Vec<usize>,
        }

        impl TrieNode {
            fn new() -> Self {
                Self {
                    children: [usize::MAX; 26],
                    word_indices: Vec::new(),
                }
            }
        }

        let n = words[0].len();
        let mut nodes = vec![TrieNode::new()];

        for (idx, word) in words.iter().enumerate() {
            let mut cur = 0;
            let bytes = word.as_bytes();
            for k in 0..n.saturating_sub(1) {
                let c = (bytes[k] - b'a') as usize;
                if nodes[cur].children[c] == usize::MAX {
                    let next_id = nodes.len();
                    nodes[cur].children[c] = next_id;
                    nodes.push(TrieNode::new());
                }
                cur = nodes[cur].children[c];
                nodes[cur].word_indices.push(idx);
            }
        }

        fn backtrack(
            step: usize,
            n: usize,
            words: &[String],
            nodes: &[TrieNode],
            square: &mut [usize],
            res: &mut Vec<Vec<String>>,
        ) {
            if step == n {
                res.push(square.iter().map(|&idx| words[idx].clone()).collect());
                return;
            }
            let mut cur = 0;
            for r in 0..step {
                let c = (words[square[r]].as_bytes()[step] - b'a') as usize;
                let next_id = nodes[cur].children[c];
                if next_id == usize::MAX {
                    return;
                }
                cur = next_id;
            }
            for &idx in &nodes[cur].word_indices {
                square[step] = idx;
                backtrack(step + 1, n, words, nodes, square, res);
            }
        }

        let mut res = Vec::new();
        let mut square = vec![0; n];
        for idx in 0..words.len() {
            square[0] = idx;
            backtrack(1, n, &words, &nodes, &mut square, &mut res);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {string[][]}
     */
    wordSquares(words: string[]): string[][] {
        interface TrieNode {
            children: (TrieNode | null)[];
            wordIndices: number[];
        }

        const createNode = (): TrieNode => ({
            children: new Array<TrieNode | null>(26).fill(null),
            wordIndices: [],
        });

        const n = words[0].length;
        const root = createNode();

        for (let idx = 0; idx < words.length; idx++) {
            let node = root;
            for (let k = 0; k < n - 1; k++) {
                const c = words[idx].charCodeAt(k) - 97;
                if (!node.children[c]) {
                    node.children[c] = createNode();
                }
                node = node.children[c]!;
                node.wordIndices.push(idx);
            }
        }

        const res: string[][] = [];
        const square: number[] = new Array(n);

        const backtrack = (step: number): void => {
            if (step === n) {
                res.push(square.map((idx) => words[idx]));
                return;
            }
            let node = root;
            for (let r = 0; r < step; r++) {
                const c = words[square[r]].charCodeAt(step) - 97;
                const nextNode = node.children[c];
                if (!nextNode) {
                    return;
                }
                node = nextNode;
            }
            for (const idx of node.wordIndices) {
                square[step] = idx;
                backtrack(step + 1);
            }
        };

        for (let idx = 0; idx < words.length; idx++) {
            square[0] = idx;
            backtrack(1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N \cdot L + N \cdot L \cdot 26^{L(L-1)/2})$
- Space complexity: $O(N \cdot L)$ auxiliary space for the Trie nodes, stored word indices, and recursion stack, excluding the returned output.

> Where $N$ is the number of words and $L$ is the length of each word. Inserting all words into the Trie takes $O(N \cdot L)$ time and space (improving over $O(N \cdot L^2)$ string keys in the hash map approach) and avoids allocating prefix strings during backtracking.

---

## Common Pitfalls

### Disallowing Reuse of Words Within the Same Square

Unlike many backtracking problems that require tracking a `used` set to avoid repeating elements, word squares explicitly allow the same word to appear in multiple rows (for example, `["aa", "aa"]` or `["baba", "abat", "baba", "atan"]`). Marking a word as used will miss valid squares.

### Appending a Reference Instead of a Copy of `square`

Because `square` is mutated in place as rows are pushed and popped during backtracking, pushing `square` directly into `res` leaves every entry in `res` pointing to the same emptied list at the end of recursion. Always copy `square` (e.g., `square[:]`, `new ArrayList<>(square)`, or `[...square]`) when `step == n`.

### Indexing Out of Bounds for Single-Character Words (`L == 1`)

When every word has length `1`, no non-empty prefixes exist, so loops like `0..<(n - 1)` in Swift or `0..n - 1` in Rust (`usize` subtraction if `n == 0`) must handle `n == 1` safely. Every single-character word forms a valid 1-by-1 square `[word]` immediately upon entering `backtrack(1)`.
