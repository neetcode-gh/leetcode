## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Trie Data Structure** - Storing strings in a prefix tree where each node represents a shared prefix
- **String Manipulation** - Iterating through characters and computing longest common prefixes
- **Monotonic Stack** - Maintaining a running sum of subarray minimums in linear time

---

## 1. Sorting + Monotonic Stack

### Intuition

Instead of summing scores over all prefixes of a word `w`, we can flip the perspective: how much does another word `v` contribute to `w`'s total score? Every shared prefix between `w` and `v` adds `1` to `w`'s score, so `v` contributes exactly `LCP(w, v)` (the length of their longest common prefix). Thus, the answer for `w` is the sum of `LCP(w, v)` over all `v` in `words` (including `w` itself, which contributes `len(w)`).

If we sort the words lexicographically and compute `lcp[i] = LCP(sorted[i - 1], sorted[i])`, then the LCP of any two sorted words `i < j` is `min(lcp[i + 1], ..., lcp[j])`. We can compute the sum of these minimums over all `j < i` in a single left-to-right pass using a monotonic increasing stack, and over all `j > i` in a symmetric right-to-left pass, avoiding trie memory overhead altogether.

### Algorithm

1. Sort the indices `0..n - 1` by their corresponding strings in `words` in lexicographical order.
2. Compute `lcp[i]` as the longest common prefix length between `words[order[i - 1]]` and `words[order[i]]` for `i = 1..n - 1`.
3. Initialize `res[i] = words[i].length` to account for each word's contribution to itself.
4. Perform a left-to-right pass with a monotonic stack of `(value, count)` pairs and a `runningSum`:
   - For each `i` from `1` to `n - 1`, pop all stack entries with `topVal >= lcp[i]`, merging their counts and adjusting `runningSum`.
   - Push `(lcp[i], count)`, add `lcp[i] * count` to `runningSum`, and add `runningSum` to `res[order[i]]`.
5. Repeat the same stack sweep from right to left (`i` from `n - 2` down to `0`) using `lcp[i + 1]`, adding `runningSum` to `res[order[i]]`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def sumPrefixScores(self, words: List[str]) -> List[int]:
        n = len(words)
        order = sorted(range(n), key=lambda i: words[i])

        lcp = [0] * n
        for i in range(1, n):
            a, b = words[order[i - 1]], words[order[i]]
            k = 0
            limit = min(len(a), len(b))
            while k < limit and a[k] == b[k]:
                k += 1
            lcp[i] = k

        res = [len(w) for w in words]

        stack = []
        running = 0
        for i in range(1, n):
            v = lcp[i]
            cnt = 1
            while stack and stack[-1][0] >= v:
                val, c = stack.pop()
                running -= val * c
                cnt += c
            stack.append((v, cnt))
            running += v * cnt
            res[order[i]] += running

        stack.clear()
        running = 0
        for i in range(n - 2, -1, -1):
            v = lcp[i + 1]
            cnt = 1
            while stack and stack[-1][0] >= v:
                val, c = stack.pop()
                running -= val * c
                cnt += c
            stack.append((v, cnt))
            running += v * cnt
            res[order[i]] += running

        return res
```

```java
public class Solution {
    public int[] sumPrefixScores(String[] words) {
        int n = words.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> words[a].compareTo(words[b]));

        int[] lcp = new int[n];
        for (int i = 1; i < n; i++) {
            String a = words[order[i - 1]];
            String b = words[order[i]];
            int k = 0;
            int limit = Math.min(a.length(), b.length());
            while (k < limit && a.charAt(k) == b.charAt(k)) {
                k++;
            }
            lcp[i] = k;
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = words[i].length();
        }

        int[] stVal = new int[n];
        int[] stCnt = new int[n];
        int top = 0;
        int running = 0;

        for (int i = 1; i < n; i++) {
            int v = lcp[i];
            int cnt = 1;
            while (top > 0 && stVal[top - 1] >= v) {
                top--;
                running -= stVal[top] * stCnt[top];
                cnt += stCnt[top];
            }
            stVal[top] = v;
            stCnt[top] = cnt;
            top++;
            running += v * cnt;
            res[order[i]] += running;
        }

        top = 0;
        running = 0;
        for (int i = n - 2; i >= 0; i--) {
            int v = lcp[i + 1];
            int cnt = 1;
            while (top > 0 && stVal[top - 1] >= v) {
                top--;
                running -= stVal[top] * stCnt[top];
                cnt += stCnt[top];
            }
            stVal[top] = v;
            stCnt[top] = cnt;
            top++;
            running += v * cnt;
            res[order[i]] += running;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> sumPrefixScores(vector<string>& words) {
        int n = words.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return words[a] < words[b];
        });

        vector<int> lcp(n, 0);
        for (int i = 1; i < n; i++) {
            const string& a = words[order[i - 1]];
            const string& b = words[order[i]];
            int k = 0;
            int limit = min(a.size(), b.size());
            while (k < limit && a[k] == b[k]) {
                k++;
            }
            lcp[i] = k;
        }

        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = words[i].size();
        }

        vector<pair<int, int>> st;
        int running = 0;
        for (int i = 1; i < n; i++) {
            int v = lcp[i];
            int cnt = 1;
            while (!st.empty() && st.back().first >= v) {
                running -= st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.push_back({v, cnt});
            running += v * cnt;
            res[order[i]] += running;
        }

        st.clear();
        running = 0;
        for (int i = n - 2; i >= 0; i--) {
            int v = lcp[i + 1];
            int cnt = 1;
            while (!st.empty() && st.back().first >= v) {
                running -= st.back().first * st.back().second;
                cnt += st.back().second;
                st.pop_back();
            }
            st.push_back({v, cnt});
            running += v * cnt;
            res[order[i]] += running;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @return {number[]}
     */
    sumPrefixScores(words) {
        const n = words.length;
        const order = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) =>
            words[a] < words[b] ? -1 : words[a] > words[b] ? 1 : 0,
        );

        const lcp = new Int32Array(n);
        for (let i = 1; i < n; i++) {
            const a = words[order[i - 1]];
            const b = words[order[i]];
            let k = 0;
            const limit = Math.min(a.length, b.length);
            while (k < limit && a[k] === b[k]) {
                k++;
            }
            lcp[i] = k;
        }

        const res = words.map(w => w.length);

        const stVal = [];
        const stCnt = [];
        let running = 0;
        for (let i = 1; i < n; i++) {
            const v = lcp[i];
            let cnt = 1;
            while (stVal.length > 0 && stVal[stVal.length - 1] >= v) {
                const val = stVal.pop();
                const c = stCnt.pop();
                running -= val * c;
                cnt += c;
            }
            stVal.push(v);
            stCnt.push(cnt);
            running += v * cnt;
            res[order[i]] += running;
        }

        stVal.length = 0;
        stCnt.length = 0;
        running = 0;
        for (let i = n - 2; i >= 0; i--) {
            const v = lcp[i + 1];
            let cnt = 1;
            while (stVal.length > 0 && stVal[stVal.length - 1] >= v) {
                const val = stVal.pop();
                const c = stCnt.pop();
                running -= val * c;
                cnt += c;
            }
            stVal.push(v);
            stCnt.push(cnt);
            running += v * cnt;
            res[order[i]] += running;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] SumPrefixScores(string[] words) {
        int n = words.Length;
        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => string.CompareOrdinal(words[a], words[b]));

        int[] lcp = new int[n];
        for (int i = 1; i < n; i++) {
            string a = words[order[i - 1]];
            string b = words[order[i]];
            int k = 0;
            int limit = Math.Min(a.Length, b.Length);
            while (k < limit && a[k] == b[k]) {
                k++;
            }
            lcp[i] = k;
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = words[i].Length;
        }

        int[] stVal = new int[n];
        int[] stCnt = new int[n];
        int top = 0;
        int running = 0;

        for (int i = 1; i < n; i++) {
            int v = lcp[i];
            int cnt = 1;
            while (top > 0 && stVal[top - 1] >= v) {
                top--;
                running -= stVal[top] * stCnt[top];
                cnt += stCnt[top];
            }
            stVal[top] = v;
            stCnt[top] = cnt;
            top++;
            running += v * cnt;
            res[order[i]] += running;
        }

        top = 0;
        running = 0;
        for (int i = n - 2; i >= 0; i--) {
            int v = lcp[i + 1];
            int cnt = 1;
            while (top > 0 && stVal[top - 1] >= v) {
                top--;
                running -= stVal[top] * stCnt[top];
                cnt += stCnt[top];
            }
            stVal[top] = v;
            stCnt[top] = cnt;
            top++;
            running += v * cnt;
            res[order[i]] += running;
        }

        return res;
    }
}
```

```go
func sumPrefixScores(words []string) []int {
    n := len(words)
    order := make([]int, n)
    for i := range order {
        order[i] = i
    }
    buf := make([]int, n)
    var mergeSort func(lo, hi int)
    mergeSort = func(lo, hi int) {
        if hi-lo <= 1 {
            return
        }
        mid := lo + (hi-lo)/2
        mergeSort(lo, mid)
        mergeSort(mid, hi)
        i, j, k := lo, mid, lo
        for i < mid && j < hi {
            if words[order[i]] <= words[order[j]] {
                buf[k] = order[i]
                i++
            } else {
                buf[k] = order[j]
                j++
            }
            k++
        }
        for i < mid {
            buf[k] = order[i]
            i++
            k++
        }
        for j < hi {
            buf[k] = order[j]
            j++
            k++
        }
        copy(order[lo:hi], buf[lo:hi])
    }
    mergeSort(0, n)

    lcp := make([]int, n)
    for i := 1; i < n; i++ {
        a, b := words[order[i-1]], words[order[i]]
        k := 0
        for k < len(a) && k < len(b) && a[k] == b[k] {
            k++
        }
        lcp[i] = k
    }

    res := make([]int, n)
    for i, w := range words {
        res[i] = len(w)
    }

    type pair struct{ val, cnt int }
    st := make([]pair, 0, n)
    running := 0

    for i := 1; i < n; i++ {
        v := lcp[i]
        cnt := 1
        for len(st) > 0 && st[len(st)-1].val >= v {
            top := st[len(st)-1]
            st = st[:len(st)-1]
            running -= top.val * top.cnt
            cnt += top.cnt
        }
        st = append(st, pair{v, cnt})
        running += v * cnt
        res[order[i]] += running
    }

    st = st[:0]
    running = 0
    for i := n - 2; i >= 0; i-- {
        v := lcp[i+1]
        cnt := 1
        for len(st) > 0 && st[len(st)-1].val >= v {
            top := st[len(st)-1]
            st = st[:len(st)-1]
            running -= top.val * top.cnt
            cnt += top.cnt
        }
        st = append(st, pair{v, cnt})
        running += v * cnt
        res[order[i]] += running
    }

    return res
}
```

```kotlin
class Solution {
    fun sumPrefixScores(words: Array<String>): IntArray {
        val n = words.size
        val order = Array(n) { it }
        order.sortWith(compareBy { words[it] })

        val lcp = IntArray(n)
        for (i in 1 until n) {
            val a = words[order[i - 1]]
            val b = words[order[i]]
            var k = 0
            val limit = minOf(a.length, b.length)
            while (k < limit && a[k] == b[k]) {
                k++
            }
            lcp[i] = k
        }

        val res = IntArray(n) { words[it].length }
        val stVal = IntArray(n)
        val stCnt = IntArray(n)
        var top = 0
        var running = 0

        for (i in 1 until n) {
            val v = lcp[i]
            var cnt = 1
            while (top > 0 && stVal[top - 1] >= v) {
                top--
                running -= stVal[top] * stCnt[top]
                cnt += stCnt[top]
            }
            stVal[top] = v
            stCnt[top] = cnt
            top++
            running += v * cnt
            res[order[i]] += running
        }

        top = 0
        running = 0
        for (i in n - 2 downTo 0) {
            val v = lcp[i + 1]
            var cnt = 1
            while (top > 0 && stVal[top - 1] >= v) {
                top--
                running -= stVal[top] * stCnt[top]
                cnt += stCnt[top]
            }
            stVal[top] = v
            stCnt[top] = cnt
            top++
            running += v * cnt
            res[order[i]] += running
        }

        return res
    }
}
```

```swift
class Solution {
    func sumPrefixScores(_ words: [String]) -> [Int] {
        let n = words.count
        let bytes = words.map { Array($0.utf8) }
        var order = Array(0..<n)
        order.sort { bytes[$0].lexicographicallyPrecedes(bytes[$1]) }

        var lcp = [Int](repeating: 0, count: n)
        if n > 1 {
            for i in 1..<n {
                let a = bytes[order[i - 1]]
                let b = bytes[order[i]]
                var k = 0
                let limit = min(a.count, b.count)
                while k < limit && a[k] == b[k] {
                    k += 1
                }
                lcp[i] = k
            }
        }

        var res = bytes.map { $0.count }
        var st = [(Int, Int)]()
        var running = 0

        if n > 1 {
            for i in 1..<n {
                let v = lcp[i]
                var cnt = 1
                while let last = st.last, last.0 >= v {
                    st.removeLast()
                    running -= last.0 * last.1
                    cnt += last.1
                }
                st.append((v, cnt))
                running += v * cnt
                res[order[i]] += running
            }

            st.removeAll(keepingCapacity: true)
            running = 0
            for i in stride(from: n - 2, through: 0, by: -1) {
                let v = lcp[i + 1]
                var cnt = 1
                while let last = st.last, last.0 >= v {
                    st.removeLast()
                    running -= last.0 * last.1
                    cnt += last.1
                }
                st.append((v, cnt))
                running += v * cnt
                res[order[i]] += running
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn sum_prefix_scores(words: Vec<String>) -> Vec<i32> {
        let n = words.len();
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_unstable_by(|&a, &b| words[a].cmp(&words[b]));

        let mut lcp = vec![0i32; n];
        for i in 1..n {
            let a = words[order[i - 1]].as_bytes();
            let b = words[order[i]].as_bytes();
            let k = a.iter().zip(b.iter()).take_while(|(x, y)| x == y).count();
            lcp[i] = k as i32;
        }

        let mut res: Vec<i32> = words.iter().map(|w| w.len() as i32).collect();
        let mut st: Vec<(i32, i32)> = Vec::with_capacity(n);
        let mut running = 0i32;

        for i in 1..n {
            let v = lcp[i];
            let mut cnt = 1i32;
            while let Some(&(val, c)) = st.last() {
                if val < v {
                    break;
                }
                st.pop();
                running -= val * c;
                cnt += c;
            }
            st.push((v, cnt));
            running += v * cnt;
            res[order[i]] += running;
        }

        st.clear();
        running = 0;
        for i in (0..n.saturating_sub(1)).rev() {
            let v = lcp[i + 1];
            let mut cnt = 1i32;
            while let Some(&(val, c)) = st.last() {
                if val < v {
                    break;
                }
                st.pop();
                running -= val * c;
                cnt += c;
            }
            st.push((v, cnt));
            running += v * cnt;
            res[order[i]] += running;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @return {number[]}
     */
    sumPrefixScores(words: string[]): number[] {
        const n = words.length;
        const order: number[] = Array.from({ length: n }, (_, i) => i);
        order.sort((a, b) =>
            words[a] < words[b] ? -1 : words[a] > words[b] ? 1 : 0,
        );

        const lcp = new Int32Array(n);
        for (let i = 1; i < n; i++) {
            const a = words[order[i - 1]];
            const b = words[order[i]];
            let k = 0;
            const limit = Math.min(a.length, b.length);
            while (k < limit && a[k] === b[k]) {
                k++;
            }
            lcp[i] = k;
        }

        const res = words.map(w => w.length);

        const stVal: number[] = [];
        const stCnt: number[] = [];
        let running = 0;
        for (let i = 1; i < n; i++) {
            const v = lcp[i];
            let cnt = 1;
            while (stVal.length > 0 && stVal[stVal.length - 1] >= v) {
                const val = stVal.pop()!;
                const c = stCnt.pop()!;
                running -= val * c;
                cnt += c;
            }
            stVal.push(v);
            stCnt.push(cnt);
            running += v * cnt;
            res[order[i]] += running;
        }

        stVal.length = 0;
        stCnt.length = 0;
        running = 0;
        for (let i = n - 2; i >= 0; i--) {
            const v = lcp[i + 1];
            let cnt = 1;
            while (stVal.length > 0 && stVal[stVal.length - 1] >= v) {
                const val = stVal.pop()!;
                const c = stCnt.pop()!;
                running -= val * c;
                cnt += c;
            }
            stVal.push(v);
            stCnt.push(cnt);
            running += v * cnt;
            res[order[i]] += running;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of words in `words` and $m$ is the maximum length of a word. Sorting $n$ strings takes up to $O(n * m \log n)$ time, while the LCP computation and monotonic stack sweeps take $O(n * m)$ time using only $O(n)$ extra space.

---

## 2. Trie

### Intuition

A trie naturally groups all words by their shared prefixes. Each node in the trie represents a specific prefix, and if we maintain a `count` field on every node, incrementing it whenever a word passes through that node during insertion, then `node.count` equals the exact score of that prefix.

After inserting all words into the trie, computing the total prefix score for any word is as simple as traversing its path from the root and summing `node.count` at each step.

### Algorithm

1. Create a trie where every node holds up to 26 child pointers (for `'a'` to `'z'`) and an integer `count` initialized to `0`.
2. For each `word` in `words`:
   - Start at the root and walk through every character `c` of `word`.
   - Create the child node if missing, move to it, and increment its `count`.
3. Create an answer array `res` of size `words.length`.
4. For each `word` at index `i`:
   - Traverse from the root along the characters of `word`, accumulating `node.count` into `res[i]`.
5. Return `res`.

::tabs-start

```python
class TrieNode:
    def __init__(self):
        self.children = {}
        self.count = 0


class Solution:
    def sumPrefixScores(self, words: List[str]) -> List[int]:
        root = TrieNode()

        for word in words:
            cur = root
            for ch in word:
                if ch not in cur.children:
                    cur.children[ch] = TrieNode()
                cur = cur.children[ch]
                cur.count += 1

        res = []
        for word in words:
            cur = root
            score = 0
            for ch in word:
                cur = cur.children[ch]
                score += cur.count
            res.append(score)

        return res
```

```java
class TrieNode {
    TrieNode[] children = new TrieNode[26];
    int count = 0;
}

public class Solution {
    public int[] sumPrefixScores(String[] words) {
        TrieNode root = new TrieNode();

        for (String word : words) {
            TrieNode cur = root;
            for (int i = 0; i < word.length(); i++) {
                int idx = word.charAt(i) - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
                cur.count++;
            }
        }

        int[] res = new int[words.length];
        for (int i = 0; i < words.length; i++) {
            TrieNode cur = root;
            int score = 0;
            String word = words[i];
            for (int j = 0; j < word.length(); j++) {
                cur = cur.children[word.charAt(j) - 'a'];
                score += cur.count;
            }
            res[i] = score;
        }
        return res;
    }
}
```

```cpp
class Solution {
    struct TrieNode {
        int children[26] = {};
        int count = 0;
    };

public:
    vector<int> sumPrefixScores(vector<string>& words) {
        vector<TrieNode> nodes(1);

        for (const string& word : words) {
            int cur = 0;
            for (char c : word) {
                int idx = c - 'a';
                if (nodes[cur].children[idx] == 0) {
                    nodes[cur].children[idx] = nodes.size();
                    nodes.emplace_back();
                }
                cur = nodes[cur].children[idx];
                nodes[cur].count++;
            }
        }

        vector<int> res;
        res.reserve(words.size());
        for (const string& word : words) {
            int cur = 0;
            int score = 0;
            for (char c : word) {
                cur = nodes[cur].children[c - 'a'];
                score += nodes[cur].count;
            }
            res.push_back(score);
        }
        return res;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = new Array(26).fill(null);
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {number[]}
     */
    sumPrefixScores(words) {
        const root = new TrieNode();

        for (const word of words) {
            let cur = root;
            for (let i = 0; i < word.length; i++) {
                const idx = word.charCodeAt(i) - 97;
                if (cur.children[idx] === null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
                cur.count++;
            }
        }

        const res = new Array(words.length);
        for (let i = 0; i < words.length; i++) {
            let cur = root;
            let score = 0;
            const word = words[i];
            for (let j = 0; j < word.length; j++) {
                cur = cur.children[word.charCodeAt(j) - 97];
                score += cur.count;
            }
            res[i] = score;
        }
        return res;
    }
}
```

```csharp
public class TrieNode {
    public TrieNode[] children = new TrieNode[26];
    public int count = 0;
}

public class Solution {
    public int[] SumPrefixScores(string[] words) {
        TrieNode root = new TrieNode();

        foreach (string word in words) {
            TrieNode cur = root;
            foreach (char c in word) {
                int idx = c - 'a';
                if (cur.children[idx] == null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx];
                cur.count++;
            }
        }

        int[] res = new int[words.Length];
        for (int i = 0; i < words.Length; i++) {
            TrieNode cur = root;
            int score = 0;
            foreach (char c in words[i]) {
                cur = cur.children[c - 'a'];
                score += cur.count;
            }
            res[i] = score;
        }
        return res;
    }
}
```

```go
type TrieNode struct {
    children [26]*TrieNode
    count    int
}

func sumPrefixScores(words []string) []int {
    root := &TrieNode{}

    for _, word := range words {
        cur := root
        for i := 0; i < len(word); i++ {
            idx := word[i] - 'a'
            if cur.children[idx] == nil {
                cur.children[idx] = &TrieNode{}
            }
            cur = cur.children[idx]
            cur.count++
        }
    }

    res := make([]int, len(words))
    for i, word := range words {
        cur := root
        score := 0
        for j := 0; j < len(word); j++ {
            cur = cur.children[word[j]-'a']
            score += cur.count
        }
        res[i] = score
    }
    return res
}
```

```kotlin
class TrieNode {
    val children = arrayOfNulls<TrieNode>(26)
    var count = 0
}

class Solution {
    fun sumPrefixScores(words: Array<String>): IntArray {
        val root = TrieNode()

        for (word in words) {
            var cur = root
            for (c in word) {
                val idx = c - 'a'
                if (cur.children[idx] == null) {
                    cur.children[idx] = TrieNode()
                }
                cur = cur.children[idx]!!
                cur.count++
            }
        }

        val res = IntArray(words.size)
        for (i in words.indices) {
            var cur = root
            var score = 0
            for (c in words[i]) {
                cur = cur.children[c - 'a']!!
                score += cur.count
            }
            res[i] = score
        }
        return res
    }
}
```

```swift
class Solution {
    func sumPrefixScores(_ words: [String]) -> [Int] {
        var children = [[Int]](repeating: [Int](repeating: 0, count: 26), count: 1)
        var counts = [0]

        for word in words {
            var cur = 0
            for b in word.utf8 {
                let idx = Int(b) - 97
                if children[cur][idx] == 0 {
                    children[cur][idx] = counts.count
                    children.append([Int](repeating: 0, count: 26))
                    counts.append(0)
                }
                cur = children[cur][idx]
                counts[cur] += 1
            }
        }

        var res = [Int]()
        res.reserveCapacity(words.count)
        for word in words {
            var cur = 0
            var score = 0
            for b in word.utf8 {
                cur = children[cur][Int(b) - 97]
                score += counts[cur]
            }
            res.append(score)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn sum_prefix_scores(words: Vec<String>) -> Vec<i32> {
        let mut children = vec![[0usize; 26]];
        let mut counts = vec![0i32];

        for word in &words {
            let mut cur = 0;
            for &b in word.as_bytes() {
                let idx = (b - b'a') as usize;
                if children[cur][idx] == 0 {
                    children[cur][idx] = counts.len();
                    children.push([0usize; 26]);
                    counts.push(0);
                }
                cur = children[cur][idx];
                counts[cur] += 1;
            }
        }

        words
            .iter()
            .map(|word| {
                let mut cur = 0;
                let mut score = 0;
                for &b in word.as_bytes() {
                    cur = children[cur][(b - b'a') as usize];
                    score += counts[cur];
                }
                score
            })
            .collect()
    }
}
```

```typescript
class TrieNode {
    children: (TrieNode | null)[];
    count: number;

    constructor() {
        this.children = new Array(26).fill(null);
        this.count = 0;
    }
}

class Solution {
    /**
     * @param {string[]} words
     * @return {number[]}
     */
    sumPrefixScores(words: string[]): number[] {
        const root = new TrieNode();

        for (const word of words) {
            let cur = root;
            for (let i = 0; i < word.length; i++) {
                const idx = word.charCodeAt(i) - 97;
                if (cur.children[idx] === null) {
                    cur.children[idx] = new TrieNode();
                }
                cur = cur.children[idx]!;
                cur.count++;
            }
        }

        const res: number[] = new Array(words.length);
        for (let i = 0; i < words.length; i++) {
            let cur = root;
            let score = 0;
            const word = words[i];
            for (let j = 0; j < word.length; j++) {
                cur = cur.children[word.charCodeAt(j) - 97]!;
                score += cur.count;
            }
            res[i] = score;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of characters across all strings in `words`. Every character is processed once during insertion and once during scoring.

---

## Common Pitfalls

### Storing Explicit Prefix Substrings in a Hash Map

Building every prefix slice `word[:i]` and inserting it into a hash map takes $O(m ^ 2)$ time and memory per word of length $m$. When `words` contains `1000` words of length `1000`, this creates up to $5 * 10 ^ 8$ characters of substring allocations and triggers Time Limit Exceeded or Memory Limit Exceeded.

### Deduplicating Identical Words Before Counting

Repeated entries in `words` must be counted separately. For `words = ["go", "go"]`, both `"g"` and `"go"` have a score of `2`, giving `[4, 4]`. Converting `words` into a set before building the trie drops duplicate occurrences and produces wrong answers.
