## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Grouping word occurrences by mapping each word to its list of indices
- **Binary Search** - Finding the closest element to a target in a sorted list in logarithmic time
- **Two Pointers** - Merging or scanning two sorted arrays simultaneously in linear time

---

## 1. Hash Map + Binary Search

### Intuition

Since `shortest(word1, word2)` can be called up to `5000` times on the same array, scanning `wordsDict` from scratch on every query would repeat a lot of work. Instead, during initialization we can record every index where each word appears in a hash map. Because we iterate through `wordsDict` from left to right, each word's index list is automatically sorted in ascending order.

For a query, we iterate through the shorter index list and use binary search on the longer list to find the insertion position for each index. The closest occurrence in the longer list must be either at that insertion position or immediately before it.

### Algorithm

1. In the constructor, build a hash map `locations` mapping each word in `wordsDict` to a sorted list of its indices.
2. In `shortest(word1, word2)`:
   - Retrieve the index lists `loc1` and `loc2` for `word1` and `word2`.
   - Swap them if `loc1` is longer than `loc2`, so we iterate over the smaller list.
   - Initialize `res` to infinity (or the maximum integer value).
   - For each `idx` in `loc1`:
     - Binary search `loc2` for the first position `l` where `loc2[l] >= idx`.
     - If `l < len(loc2)`, update `res = min(res, loc2[l] - idx)`.
     - If `l > 0`, update `res = min(res, idx - loc2[l - 1])`.
3. Return `res`.

::tabs-start

```python
class WordDistance:

    def __init__(self, wordsDict: List[str]):
        self.locations = defaultdict(list)
        for i, w in enumerate(wordsDict):
            self.locations[w].append(i)

    def shortest(self, word1: str, word2: str) -> int:
        loc1, loc2 = self.locations[word1], self.locations[word2]
        if len(loc1) > len(loc2):
            loc1, loc2 = loc2, loc1

        res = float("inf")
        n = len(loc2)
        for idx in loc1:
            l, r = 0, n
            while l < r:
                mid = (l + r) // 2
                if loc2[mid] < idx:
                    l = mid + 1
                else:
                    r = mid
            if l < n:
                res = min(res, loc2[l] - idx)
            if l > 0:
                res = min(res, idx - loc2[l - 1])
        return res
```

```java
public class WordDistance {
    private Map<String, List<Integer>> locations;

    public WordDistance(String[] wordsDict) {
        locations = new HashMap<>();
        for (int i = 0; i < wordsDict.length; i++) {
            locations.computeIfAbsent(wordsDict[i], k -> new ArrayList<>()).add(i);
        }
    }

    public int shortest(String word1, String word2) {
        List<Integer> loc1 = locations.get(word1);
        List<Integer> loc2 = locations.get(word2);
        if (loc1.size() > loc2.size()) {
            List<Integer> temp = loc1;
            loc1 = loc2;
            loc2 = temp;
        }

        int res = Integer.MAX_VALUE;
        int n = loc2.size();
        for (int idx : loc1) {
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (loc2.get(mid) < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n) {
                res = Math.min(res, loc2.get(l) - idx);
            }
            if (l > 0) {
                res = Math.min(res, idx - loc2.get(l - 1));
            }
        }
        return res;
    }
}
```

```cpp
class WordDistance {
private:
    unordered_map<string, vector<int>> locations;

public:
    WordDistance(vector<string>& wordsDict) {
        for (int i = 0; i < wordsDict.size(); i++) {
            locations[wordsDict[i]].push_back(i);
        }
    }

    int shortest(string word1, string word2) {
        const vector<int>* loc1 = &locations[word1];
        const vector<int>* loc2 = &locations[word2];
        if (loc1->size() > loc2->size()) {
            swap(loc1, loc2);
        }

        int res = INT_MAX;
        int n = loc2->size();
        for (int idx : *loc1) {
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if ((*loc2)[mid] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n) {
                res = min(res, (*loc2)[l] - idx);
            }
            if (l > 0) {
                res = min(res, idx - (*loc2)[l - 1]);
            }
        }
        return res;
    }
};
```

```javascript
class WordDistance {
    /**
     * @param {string[]} wordsDict
     */
    constructor(wordsDict) {
        this.locations = new Map();
        for (let i = 0; i < wordsDict.length; i++) {
            if (!this.locations.has(wordsDict[i])) {
                this.locations.set(wordsDict[i], []);
            }
            this.locations.get(wordsDict[i]).push(i);
        }
    }

    /**
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortest(word1, word2) {
        let loc1 = this.locations.get(word1);
        let loc2 = this.locations.get(word2);
        if (loc1.length > loc2.length) {
            [loc1, loc2] = [loc2, loc1];
        }

        let res = Infinity;
        const n = loc2.length;
        for (const idx of loc1) {
            let l = 0, r = n;
            while (l < r) {
                const mid = (l + r) >> 1;
                if (loc2[mid] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n) {
                res = Math.min(res, loc2[l] - idx);
            }
            if (l > 0) {
                res = Math.min(res, idx - loc2[l - 1]);
            }
        }
        return res;
    }
}
```

```csharp
public class WordDistance {
    private Dictionary<string, List<int>> locations;

    public WordDistance(string[] wordsDict) {
        locations = new Dictionary<string, List<int>>();
        for (int i = 0; i < wordsDict.Length; i++) {
            if (!locations.ContainsKey(wordsDict[i])) {
                locations[wordsDict[i]] = new List<int>();
            }
            locations[wordsDict[i]].Add(i);
        }
    }

    public int Shortest(string word1, string word2) {
        List<int> loc1 = locations[word1];
        List<int> loc2 = locations[word2];
        if (loc1.Count > loc2.Count) {
            List<int> temp = loc1;
            loc1 = loc2;
            loc2 = temp;
        }

        int res = int.MaxValue;
        int n = loc2.Count;
        foreach (int idx in loc1) {
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (loc2[mid] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n) {
                res = Math.Min(res, loc2[l] - idx);
            }
            if (l > 0) {
                res = Math.Min(res, idx - loc2[l - 1]);
            }
        }
        return res;
    }
}
```

```go
type WordDistance struct {
    locations map[string][]int
}

func Constructor(wordsDict []string) WordDistance {
    locations := make(map[string][]int)
    for i, w := range wordsDict {
        locations[w] = append(locations[w], i)
    }
    return WordDistance{locations: locations}
}

func (this *WordDistance) Shortest(word1 string, word2 string) int {
    loc1 := this.locations[word1]
    loc2 := this.locations[word2]
    if len(loc1) > len(loc2) {
        loc1, loc2 = loc2, loc1
    }

    res := int(^uint(0) >> 1)
    n := len(loc2)
    for _, idx := range loc1 {
        l, r := 0, n
        for l < r {
            mid := l + (r-l)/2
            if loc2[mid] < idx {
                l = mid + 1
            } else {
                r = mid
            }
        }
        if l < n && loc2[l]-idx < res {
            res = loc2[l] - idx
        }
        if l > 0 && idx-loc2[l-1] < res {
            res = idx - loc2[l-1]
        }
    }
    return res
}
```

```kotlin
class WordDistance(wordsDict: Array<String>) {
    private val locations = mutableMapOf<String, MutableList<Int>>()

    init {
        for (i in wordsDict.indices) {
            locations.getOrPut(wordsDict[i]) { mutableListOf() }.add(i)
        }
    }

    fun shortest(word1: String, word2: String): Int {
        var loc1 = locations[word1]!!
        var loc2 = locations[word2]!!
        if (loc1.size > loc2.size) {
            val temp = loc1
            loc1 = loc2
            loc2 = temp
        }

        var res = Int.MAX_VALUE
        val n = loc2.size
        for (idx in loc1) {
            var l = 0
            var r = n
            while (l < r) {
                val mid = l + (r - l) / 2
                if (loc2[mid] < idx) {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            if (l < n) {
                res = minOf(res, loc2[l] - idx)
            }
            if (l > 0) {
                res = minOf(res, idx - loc2[l - 1])
            }
        }
        return res
    }
}
```

```swift
class WordDistance {
    private var locations: [String: [Int]]

    init(_ wordsDict: [String]) {
        self.locations = [:]
        for (i, w) in wordsDict.enumerated() {
            self.locations[w, default: []].append(i)
        }
    }

    func shortest(_ word1: String, _ word2: String) -> Int {
        var loc1 = locations[word1]!
        var loc2 = locations[word2]!
        if loc1.count > loc2.count {
            swap(&loc1, &loc2)
        }

        var res = Int.max
        let n = loc2.count
        for idx in loc1 {
            var l = 0
            var r = n
            while l < r {
                let mid = l + (r - l) / 2
                if loc2[mid] < idx {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            if l < n {
                res = min(res, loc2[l] - idx)
            }
            if l > 0 {
                res = min(res, idx - loc2[l - 1])
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

struct WordDistance {
    locations: HashMap<String, Vec<i32>>,
}

impl WordDistance {
    pub fn new(words_dict: Vec<String>) -> Self {
        let mut locations: HashMap<String, Vec<i32>> = HashMap::new();
        for (i, w) in words_dict.into_iter().enumerate() {
            locations.entry(w).or_default().push(i as i32);
        }
        WordDistance { locations }
    }

    pub fn shortest(&mut self, word1: String, word2: String) -> i32 {
        let mut loc1 = &self.locations[&word1];
        let mut loc2 = &self.locations[&word2];
        if loc1.len() > loc2.len() {
            std::mem::swap(&mut loc1, &mut loc2);
        }

        let mut res = i32::MAX;
        let n = loc2.len();
        for &idx in loc1 {
            let (mut l, mut r) = (0, n);
            while l < r {
                let mid = l + (r - l) / 2;
                if loc2[mid] < idx {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if l < n {
                res = res.min(loc2[l] - idx);
            }
            if l > 0 {
                res = res.min(idx - loc2[l - 1]);
            }
        }
        res
    }
}
```

```typescript
class WordDistance {
    private locations: Map<string, number[]>;

    /**
     * @param {string[]} wordsDict
     */
    constructor(wordsDict: string[]) {
        this.locations = new Map();
        for (let i = 0; i < wordsDict.length; i++) {
            if (!this.locations.has(wordsDict[i])) {
                this.locations.set(wordsDict[i], []);
            }
            this.locations.get(wordsDict[i])!.push(i);
        }
    }

    /**
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortest(word1: string, word2: string): number {
        let loc1 = this.locations.get(word1)!;
        let loc2 = this.locations.get(word2)!;
        if (loc1.length > loc2.length) {
            [loc1, loc2] = [loc2, loc1];
        }

        let res = Infinity;
        const n = loc2.length;
        for (const idx of loc1) {
            let l = 0, r = n;
            while (l < r) {
                const mid = (l + r) >> 1;
                if (loc2[mid] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n) {
                res = Math.min(res, loc2[l] - idx);
            }
            if (l > 0) {
                res = Math.min(res, idx - loc2[l - 1]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for initialization.
  - $O(\min(k_1, k_2) \log(\max(k_1, k_2)))$ for each `shortest` query.
- Space complexity: $O(n)$ to store all indices across the hash map.

> Where $n$ is the length of `wordsDict`, and $k_1, k_2$ are the frequencies of `word1` and `word2` in `wordsDict`.

---

## 2. Hash Map + Two Pointers

### Intuition

Because both index lists `loc1` and `loc2` are already sorted in ascending order, we can find the minimum difference between any pair of elements using two pointers. At each step, we compute the distance between the two current indices and advance whichever pointer points to the smaller index. Moving the larger pointer could only increase the gap, so advancing the smaller pointer is guaranteed not to miss the optimal pair.

### Algorithm

1. In the constructor, build a hash map `locations` mapping each word to its sorted list of indices.
2. In `shortest(word1, word2)`:
   - Retrieve `loc1` and `loc2` from `locations`.
   - Initialize pointers `i = 0`, `j = 0`, and `res` to infinity.
   - While `i < len(loc1)` and `j < len(loc2)`:
     - If `loc1[i] < loc2[j]`, update `res = min(res, loc2[j] - loc1[i])` and increment `i`.
     - Otherwise, update `res = min(res, loc1[i] - loc2[j])` and increment `j`.
3. Return `res`.

::tabs-start

```python
class WordDistance:

    def __init__(self, wordsDict: List[str]):
        self.locations = defaultdict(list)
        for i, w in enumerate(wordsDict):
            self.locations[w].append(i)

    def shortest(self, word1: str, word2: str) -> int:
        loc1, loc2 = self.locations[word1], self.locations[word2]
        i = j = 0
        res = float("inf")

        while i < len(loc1) and j < len(loc2):
            if loc1[i] < loc2[j]:
                res = min(res, loc2[j] - loc1[i])
                i += 1
            else:
                res = min(res, loc1[i] - loc2[j])
                j += 1

        return res
```

```java
public class WordDistance {
    private Map<String, List<Integer>> locations;

    public WordDistance(String[] wordsDict) {
        locations = new HashMap<>();
        for (int i = 0; i < wordsDict.length; i++) {
            locations.computeIfAbsent(wordsDict[i], k -> new ArrayList<>()).add(i);
        }
    }

    public int shortest(String word1, String word2) {
        List<Integer> loc1 = locations.get(word1);
        List<Integer> loc2 = locations.get(word2);
        int i = 0, j = 0, res = Integer.MAX_VALUE;

        while (i < loc1.size() && j < loc2.size()) {
            if (loc1.get(i) < loc2.get(j)) {
                res = Math.min(res, loc2.get(j) - loc1.get(i));
                i++;
            } else {
                res = Math.min(res, loc1.get(i) - loc2.get(j));
                j++;
            }
        }

        return res;
    }
}
```

```cpp
class WordDistance {
private:
    unordered_map<string, vector<int>> locations;

public:
    WordDistance(vector<string>& wordsDict) {
        for (int i = 0; i < wordsDict.size(); i++) {
            locations[wordsDict[i]].push_back(i);
        }
    }

    int shortest(string word1, string word2) {
        const vector<int>& loc1 = locations[word1];
        const vector<int>& loc2 = locations[word2];
        int i = 0, j = 0, res = INT_MAX;

        while (i < loc1.size() && j < loc2.size()) {
            if (loc1[i] < loc2[j]) {
                res = min(res, loc2[j] - loc1[i]);
                i++;
            } else {
                res = min(res, loc1[i] - loc2[j]);
                j++;
            }
        }

        return res;
    }
};
```

```javascript
class WordDistance {
    /**
     * @param {string[]} wordsDict
     */
    constructor(wordsDict) {
        this.locations = new Map();
        for (let i = 0; i < wordsDict.length; i++) {
            if (!this.locations.has(wordsDict[i])) {
                this.locations.set(wordsDict[i], []);
            }
            this.locations.get(wordsDict[i]).push(i);
        }
    }

    /**
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortest(word1, word2) {
        const loc1 = this.locations.get(word1);
        const loc2 = this.locations.get(word2);
        let i = 0, j = 0, res = Infinity;

        while (i < loc1.length && j < loc2.length) {
            if (loc1[i] < loc2[j]) {
                res = Math.min(res, loc2[j] - loc1[i]);
                i++;
            } else {
                res = Math.min(res, loc1[i] - loc2[j]);
                j++;
            }
        }

        return res;
    }
}
```

```csharp
public class WordDistance {
    private Dictionary<string, List<int>> locations;

    public WordDistance(string[] wordsDict) {
        locations = new Dictionary<string, List<int>>();
        for (int i = 0; i < wordsDict.Length; i++) {
            if (!locations.ContainsKey(wordsDict[i])) {
                locations[wordsDict[i]] = new List<int>();
            }
            locations[wordsDict[i]].Add(i);
        }
    }

    public int Shortest(string word1, string word2) {
        List<int> loc1 = locations[word1];
        List<int> loc2 = locations[word2];
        int i = 0, j = 0, res = int.MaxValue;

        while (i < loc1.Count && j < loc2.Count) {
            if (loc1[i] < loc2[j]) {
                res = Math.Min(res, loc2[j] - loc1[i]);
                i++;
            } else {
                res = Math.Min(res, loc1[i] - loc2[j]);
                j++;
            }
        }

        return res;
    }
}
```

```go
type WordDistance struct {
    locations map[string][]int
}

func Constructor(wordsDict []string) WordDistance {
    locations := make(map[string][]int)
    for i, w := range wordsDict {
        locations[w] = append(locations[w], i)
    }
    return WordDistance{locations: locations}
}

func (this *WordDistance) Shortest(word1 string, word2 string) int {
    loc1 := this.locations[word1]
    loc2 := this.locations[word2]
    i, j := 0, 0
    res := int(^uint(0) >> 1)

    for i < len(loc1) && j < len(loc2) {
        if loc1[i] < loc2[j] {
            if loc2[j]-loc1[i] < res {
                res = loc2[j] - loc1[i]
            }
            i++
        } else {
            if loc1[i]-loc2[j] < res {
                res = loc1[i] - loc2[j]
            }
            j++
        }
    }

    return res
}
```

```kotlin
class WordDistance(wordsDict: Array<String>) {
    private val locations = mutableMapOf<String, MutableList<Int>>()

    init {
        for (i in wordsDict.indices) {
            locations.getOrPut(wordsDict[i]) { mutableListOf() }.add(i)
        }
    }

    fun shortest(word1: String, word2: String): Int {
        val loc1 = locations[word1]!!
        val loc2 = locations[word2]!!
        var i = 0
        var j = 0
        var res = Int.MAX_VALUE

        while (i < loc1.size && j < loc2.size) {
            if (loc1[i] < loc2[j]) {
                res = minOf(res, loc2[j] - loc1[i])
                i++
            } else {
                res = minOf(res, loc1[i] - loc2[j])
                j++
            }
        }

        return res
    }
}
```

```swift
class WordDistance {
    private var locations: [String: [Int]]

    init(_ wordsDict: [String]) {
        self.locations = [:]
        for (i, w) in wordsDict.enumerated() {
            self.locations[w, default: []].append(i)
        }
    }

    func shortest(_ word1: String, _ word2: String) -> Int {
        let loc1 = locations[word1]!
        let loc2 = locations[word2]!
        var i = 0
        var j = 0
        var res = Int.max

        while i < loc1.count && j < loc2.count {
            if loc1[i] < loc2[j] {
                res = min(res, loc2[j] - loc1[i])
                i += 1
            } else {
                res = min(res, loc1[i] - loc2[j])
                j += 1
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

struct WordDistance {
    locations: HashMap<String, Vec<i32>>,
}

impl WordDistance {
    pub fn new(words_dict: Vec<String>) -> Self {
        let mut locations: HashMap<String, Vec<i32>> = HashMap::new();
        for (i, w) in words_dict.into_iter().enumerate() {
            locations.entry(w).or_default().push(i as i32);
        }
        WordDistance { locations }
    }

    pub fn shortest(&mut self, word1: String, word2: String) -> i32 {
        let loc1 = &self.locations[&word1];
        let loc2 = &self.locations[&word2];
        let (mut i, mut j) = (0, 0);
        let mut res = i32::MAX;

        while i < loc1.len() && j < loc2.len() {
            if loc1[i] < loc2[j] {
                res = res.min(loc2[j] - loc1[i]);
                i += 1;
            } else {
                res = res.min(loc1[i] - loc2[j]);
                j += 1;
            }
        }

        res
    }
}
```

```typescript
class WordDistance {
    private locations: Map<string, number[]>;

    /**
     * @param {string[]} wordsDict
     */
    constructor(wordsDict: string[]) {
        this.locations = new Map();
        for (let i = 0; i < wordsDict.length; i++) {
            if (!this.locations.has(wordsDict[i])) {
                this.locations.set(wordsDict[i], []);
            }
            this.locations.get(wordsDict[i])!.push(i);
        }
    }

    /**
     * @param {string} word1
     * @param {string} word2
     * @return {number}
     */
    shortest(word1: string, word2: string): number {
        const loc1 = this.locations.get(word1)!;
        const loc2 = this.locations.get(word2)!;
        let i = 0, j = 0, res = Infinity;

        while (i < loc1.length && j < loc2.length) {
            if (loc1[i] < loc2[j]) {
                res = Math.min(res, loc2[j] - loc1[i]);
                i++;
            } else {
                res = Math.min(res, loc1[i] - loc2[j]);
                j++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for initialization.
  - $O(k_1 + k_2)$ for each `shortest` query.
- Space complexity: $O(n)$ to store all word indices in the hash map.

> Where $n$ is the length of `wordsDict`, and $k_1, k_2$ are the frequencies of `word1` and `word2` in `wordsDict`.

---

## Common Pitfalls

### Scanning `wordsDict` on Every Query

Reusing the single-query linear scan from Shortest Word Distance I inside `shortest` takes $O(n)$ time per call. With up to $3 \times 10^4$ words and $5000$ queries, precomputing word-to-indices mappings in the constructor is essential to avoid redundant work.

### Precomputing All Word Pairs in the Constructor

Attempting to precompute the shortest distance between every unique pair of words during initialization takes $O(n^2)$ time and space in the worst case when all words are distinct. Storing only each word's index list keeps initialization and memory strictly $O(n)$.

### Advancing the Wrong Pointer in Two Pointers

In the two-pointer scan, advancing the pointer with the larger index moves it even further away from the smaller index and can skip the closest pair. Always advance the pointer pointing to the smaller index to narrow the distance.
