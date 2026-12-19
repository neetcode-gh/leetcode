## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how many times each word appears
- **Sorting with Custom Comparators** - Ordering items by one rule and breaking ties with another
- **Heap / Priority Queue** - Keeping only the best `k` candidates while scanning the distinct words

---

## 1. Sorting

### Intuition

First count how often each word appears with a hash map. Then the problem is only about ordering. A word should come before another if it has a higher count, and when the counts match, the word that is smaller in alphabetical order comes first. If we sort all distinct words by that rule, the answer is simply the first `k` words of the sorted list.

### Algorithm

1. Count the occurrences of every word in a hash map.
2. Collect the distinct words into a list.
3. Sort the list so that a word with a larger count comes first, and words with equal counts are ordered alphabetically.
4. Return the first `k` words.

::tabs-start

```python
class Solution:
    def topKFrequent(self, words: List[str], k: int) -> List[str]:
        count = Counter(words)
        res = sorted(count.keys(), key=lambda w: (-count[w], w))
        return res[:k]
```

```java
public class Solution {
    public List<String> topKFrequent(String[] words, int k) {
        Map<String, Integer> count = new HashMap<>();
        for (String word : words) {
            count.put(word, count.getOrDefault(word, 0) + 1);
        }

        List<String> res = new ArrayList<>(count.keySet());
        res.sort((a, b) -> {
            if (!count.get(a).equals(count.get(b))) {
                return count.get(b) - count.get(a);
            }
            return a.compareTo(b);
        });

        return new ArrayList<>(res.subList(0, k));
    }
}
```

```cpp
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> count;
        for (const string& word : words) {
            count[word]++;
        }

        vector<string> res;
        for (auto& [word, c] : count) {
            res.push_back(word);
        }

        sort(res.begin(), res.end(), [&](const string& a, const string& b) {
            if (count[a] != count[b]) {
                return count[a] > count[b];
            }
            return a < b;
        });

        res.resize(k);
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @param {number} k
     * @return {string[]}
     */
    topKFrequent(words, k) {
        const count = new Map();
        for (const word of words) {
            count.set(word, (count.get(word) || 0) + 1);
        }

        const res = [...count.keys()];
        res.sort((a, b) => {
            if (count.get(a) !== count.get(b)) {
                return count.get(b) - count.get(a);
            }
            return a < b ? -1 : 1;
        });

        return res.slice(0, k);
    }
}
```

```csharp
public class Solution {
    public IList<string> TopKFrequent(string[] words, int k) {
        Dictionary<string, int> count = new Dictionary<string, int>();
        foreach (string word in words) {
            count[word] = count.GetValueOrDefault(word, 0) + 1;
        }

        List<string> res = new List<string>(count.Keys);
        res.Sort((a, b) => {
            if (count[a] != count[b]) {
                return count[b] - count[a];
            }
            return string.CompareOrdinal(a, b);
        });

        return res.GetRange(0, k);
    }
}
```

```go
func topKFrequent(words []string, k int) []string {
    count := map[string]int{}
    for _, word := range words {
        count[word]++
    }

    res := make([]string, 0, len(count))
    for word := range count {
        res = append(res, word)
    }

    sort.Slice(res, func(i, j int) bool {
        if count[res[i]] != count[res[j]] {
            return count[res[i]] > count[res[j]]
        }
        return res[i] < res[j]
    })

    return res[:k]
}
```

```kotlin
class Solution {
    fun topKFrequent(words: Array<String>, k: Int): List<String> {
        val count = HashMap<String, Int>()
        for (word in words) {
            count[word] = count.getOrDefault(word, 0) + 1
        }

        val res = count.keys.sortedWith { a, b ->
            if (count[a] != count[b]) {
                count[b]!! - count[a]!!
            } else {
                a.compareTo(b)
            }
        }

        return res.take(k)
    }
}
```

```swift
class Solution {
    func topKFrequent(_ words: [String], _ k: Int) -> [String] {
        var count = [String: Int]()
        for word in words {
            count[word, default: 0] += 1
        }

        let res = count.keys.sorted { a, b in
            if count[a]! != count[b]! {
                return count[a]! > count[b]!
            }
            return a < b
        }

        return Array(res.prefix(k))
    }
}
```

```rust
impl Solution {
    pub fn top_k_frequent(words: Vec<String>, k: i32) -> Vec<String> {
        let mut count: HashMap<String, i32> = HashMap::new();
        for word in words {
            *count.entry(word).or_insert(0) += 1;
        }

        let mut entries: Vec<(String, i32)> = count.into_iter().collect();
        entries.sort_by(|a, b| b.1.cmp(&a.1).then(a.0.cmp(&b.0)));

        entries.into_iter().take(k as usize).map(|(word, _)| word).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @param {number} k
     * @return {string[]}
     */
    topKFrequent(words: string[], k: number): string[] {
        const count = new Map<string, number>();
        for (const word of words) {
            count.set(word, (count.get(word) || 0) + 1);
        }

        const res = [...count.keys()];
        res.sort((a, b) => {
            if (count.get(a) !== count.get(b)) {
                return count.get(b)! - count.get(a)!;
            }
            return a < b ? -1 : 1;
        });

        return res.slice(0, k);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `words`. Comparing two words costs at most $10$ characters, so it is treated as constant.

---

## 2. Min-Heap of Size K

### Intuition

Sorting every distinct word does more work than needed, since we only want the top `k`. A heap that stores at most `k` words does the job in $O(n \log k)$.

The heap is a min-heap that puts the **worst** candidate at the top. A word is worse than another if it has a smaller count, or the same count and a larger alphabetical position (since the smaller word is preferred on ties). We push each distinct word, and whenever the heap grows past `k`, we pop the top, which removes the worst candidate. What remains are the `k` best words. They come out of the heap from worst to best, so we reverse them at the end.

### Algorithm

1. Count the occurrences of every word in a hash map.
2. Create a min-heap that orders words by count ascending, and for equal counts, by alphabetical order descending.
3. For each distinct word, push it onto the heap. If the heap size exceeds `k`, pop the top.
4. Pop everything from the heap into a list, then reverse it.
5. Return the list.

::tabs-start

```python
class Entry:
    def __init__(self, word: str, count: int):
        self.word = word
        self.count = count

    def __lt__(self, other: "Entry") -> bool:
        if self.count != other.count:
            return self.count < other.count
        return self.word > other.word


class Solution:
    def topKFrequent(self, words: List[str], k: int) -> List[str]:
        count = Counter(words)
        min_heap = []

        for word, c in count.items():
            heapq.heappush(min_heap, Entry(word, c))
            if len(min_heap) > k:
                heapq.heappop(min_heap)

        res = []
        while min_heap:
            res.append(heapq.heappop(min_heap).word)

        res.reverse()
        return res
```

```java
public class Solution {
    public List<String> topKFrequent(String[] words, int k) {
        Map<String, Integer> count = new HashMap<>();
        for (String word : words) {
            count.put(word, count.getOrDefault(word, 0) + 1);
        }

        PriorityQueue<String> minHeap = new PriorityQueue<>((a, b) -> {
            if (!count.get(a).equals(count.get(b))) {
                return count.get(a) - count.get(b);
            }
            return b.compareTo(a);
        });

        for (String word : count.keySet()) {
            minHeap.offer(word);
            if (minHeap.size() > k) {
                minHeap.poll();
            }
        }

        List<String> res = new ArrayList<>();
        while (!minHeap.isEmpty()) {
            res.add(minHeap.poll());
        }

        Collections.reverse(res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<string> topKFrequent(vector<string>& words, int k) {
        unordered_map<string, int> count;
        for (const string& word : words) {
            count[word]++;
        }

        auto cmp = [](const pair<int, string>& a, const pair<int, string>& b) {
            if (a.first != b.first) {
                return a.first > b.first;
            }
            return a.second < b.second;
        };
        priority_queue<pair<int, string>, vector<pair<int, string>>, decltype(cmp)> minHeap(cmp);

        for (auto& [word, c] : count) {
            minHeap.push({c, word});
            if ((int) minHeap.size() > k) {
                minHeap.pop();
            }
        }

        vector<string> res;
        while (!minHeap.empty()) {
            res.push_back(minHeap.top().second);
            minHeap.pop();
        }

        reverse(res.begin(), res.end());
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} words
     * @param {number} k
     * @return {string[]}
     */
    topKFrequent(words, k) {
        const count = new Map();
        for (const word of words) {
            count.set(word, (count.get(word) || 0) + 1);
        }

        const minHeap = new PriorityQueue((a, b) => {
            if (a[0] !== b[0]) {
                return a[0] - b[0];
            }
            return a[1] > b[1] ? -1 : 1;
        });

        for (const [word, c] of count) {
            minHeap.push([c, word]);
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }

        const res = [];
        while (minHeap.size() > 0) {
            res.push(minHeap.pop()[1]);
        }

        return res.reverse();
    }
}
```

```csharp
public class Solution {
    public IList<string> TopKFrequent(string[] words, int k) {
        Dictionary<string, int> count = new Dictionary<string, int>();
        foreach (string word in words) {
            count[word] = count.GetValueOrDefault(word, 0) + 1;
        }

        PriorityQueue<string, (int, string)> minHeap = new PriorityQueue<string, (int, string)>(
            Comparer<(int, string)>.Create((a, b) => {
                if (a.Item1 != b.Item1) {
                    return a.Item1.CompareTo(b.Item1);
                }
                return string.CompareOrdinal(b.Item2, a.Item2);
            })
        );

        foreach (var entry in count) {
            minHeap.Enqueue(entry.Key, (entry.Value, entry.Key));
            if (minHeap.Count > k) {
                minHeap.Dequeue();
            }
        }

        List<string> res = new List<string>();
        while (minHeap.Count > 0) {
            res.Add(minHeap.Dequeue());
        }

        res.Reverse();
        return res;
    }
}
```

```go
type Entry struct {
    word  string
    count int
}

type MinHeap []Entry

func (h MinHeap) Len() int { return len(h) }
func (h MinHeap) Less(i, j int) bool {
    if h[i].count != h[j].count {
        return h[i].count < h[j].count
    }
    return h[i].word > h[j].word
}
func (h MinHeap) Swap(i, j int)       { h[i], h[j] = h[j], h[i] }
func (h *MinHeap) Push(x interface{}) { *h = append(*h, x.(Entry)) }
func (h *MinHeap) Pop() interface{} {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func topKFrequent(words []string, k int) []string {
    count := map[string]int{}
    for _, word := range words {
        count[word]++
    }

    minHeap := &MinHeap{}
    for word, c := range count {
        heap.Push(minHeap, Entry{word, c})
        if minHeap.Len() > k {
            heap.Pop(minHeap)
        }
    }

    res := make([]string, minHeap.Len())
    for i := len(res) - 1; i >= 0; i-- {
        res[i] = heap.Pop(minHeap).(Entry).word
    }

    return res
}
```

```kotlin
class Solution {
    fun topKFrequent(words: Array<String>, k: Int): List<String> {
        val count = HashMap<String, Int>()
        for (word in words) {
            count[word] = count.getOrDefault(word, 0) + 1
        }

        val minHeap = PriorityQueue<String> { a, b ->
            if (count[a] != count[b]) {
                count[a]!! - count[b]!!
            } else {
                b.compareTo(a)
            }
        }

        for (word in count.keys) {
            minHeap.offer(word)
            if (minHeap.size > k) {
                minHeap.poll()
            }
        }

        val res = ArrayList<String>()
        while (minHeap.isNotEmpty()) {
            res.add(minHeap.poll())
        }

        res.reverse()
        return res
    }
}
```

```swift
struct Entry: Comparable {
    let word: String
    let count: Int

    static func < (lhs: Entry, rhs: Entry) -> Bool {
        if lhs.count != rhs.count {
            return lhs.count < rhs.count
        }
        return lhs.word > rhs.word
    }
}

class Solution {
    func topKFrequent(_ words: [String], _ k: Int) -> [String] {
        var count = [String: Int]()
        for word in words {
            count[word, default: 0] += 1
        }

        var minHeap = Heap<Entry>()
        for (word, c) in count {
            minHeap.insert(Entry(word: word, count: c))
            if minHeap.count > k {
                _ = minHeap.popMin()
            }
        }

        var res = [String]()
        while let entry = minHeap.popMin() {
            res.append(entry.word)
        }

        return res.reversed()
    }
}
```

```rust
impl Solution {
    pub fn top_k_frequent(words: Vec<String>, k: i32) -> Vec<String> {
        let k = k as usize;
        let mut count: HashMap<String, i32> = HashMap::new();
        for word in words {
            *count.entry(word).or_insert(0) += 1;
        }

        let mut heap = BinaryHeap::new();
        for (word, c) in count {
            heap.push((Reverse(c), word));
            if heap.len() > k {
                heap.pop();
            }
        }

        heap.into_sorted_vec()
            .into_iter()
            .map(|(_, word)| word)
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} words
     * @param {number} k
     * @return {string[]}
     */
    topKFrequent(words: string[], k: number): string[] {
        const count = new Map<string, number>();
        for (const word of words) {
            count.set(word, (count.get(word) || 0) + 1);
        }

        const minHeap = new PriorityQueue((a: [number, string], b: [number, string]) => {
            if (a[0] !== b[0]) {
                return a[0] - b[0];
            }
            return a[1] > b[1] ? -1 : 1;
        });

        for (const [word, c] of count) {
            minHeap.push([c, word]);
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }

        const res: string[] = [];
        while (minHeap.size() > 0) {
            res.push(minHeap.pop()[1]);
        }

        return res.reverse();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log k)$
- Space complexity: $O(n)$

> Where $n$ is the length of `words` and $k$ is the number of words to return. Comparing two words costs at most $10$ characters, so it is treated as constant.

---

## Common Pitfalls

### Breaking Ties in the Wrong Direction

When two words have the same count, the alphabetically smaller word must come first in the answer. In a min-heap that evicts the worst candidate, that means the alphabetically larger word has to sit closer to the top, so the tie-break comparison is reversed compared with the final sort order.

### Forgetting to Reverse the Heap Output

A min-heap that keeps the best `k` words pops its worst entry first. If you append the words in pop order, the result runs from least to most frequent. Reverse the list before returning it.

### Sorting by Count Alone

A sort or heap that looks only at the count leaves equal-count words in hash-map order instead of alphabetical order, which gives a wrong answer. In Example 2, `"dog"` and `"cat"` both appear twice, and a stable count-only sort in Python returns `["dog","cat","bird"]` instead of `["cat","dog","bird"]`. Always include the word itself as the second sort key.
