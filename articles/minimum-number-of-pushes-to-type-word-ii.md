## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Frequency Counting** - Counting character occurrences using a hash map or fixed-size array
- **Greedy Algorithms** - Assigning the lowest costs to the highest-frequency items
- **Sorting** - Ordering frequencies from largest to smallest

---

## 1. Hash Map + Sorting

### Intuition

There are $8$ available keys (`2` through `9`), so at most $8$ distinct letters can cost `1` push each, the next $8$ distinct letters can cost `2` pushes each, the next $8$ can cost `3` pushes each, and any remaining letters cost `4` pushes each.

To minimize the total number of pushes, we should greedily assign the smallest push costs to the characters that appear most frequently in `word`. Counting character frequencies in a hash map generalizes cleanly to any alphabet: we collect the frequencies, sort them in descending order, and assign rank `i` (0-indexed) a cost of $\lfloor i / 8 \rfloor + 1$ pushes per occurrence.

### Algorithm

1. Count the frequency of each character in `word` using a hash map.
2. Extract the frequency values into a list and sort it in descending order.
3. Initialize `res = 0`.
4. For each index `i` and frequency `freq` in the sorted list, add `freq * (i // 8 + 1)` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minimumPushes(self, word: str) -> int:
        counts = Counter(word)
        freqs = sorted(counts.values(), reverse=True)

        res = 0
        for i, freq in enumerate(freqs):
            res += freq * (i // 8 + 1)
        return res
```

```java
public class Solution {
    public int minimumPushes(String word) {
        Map<Character, Integer> counts = new HashMap<>();
        for (int i = 0; i < word.length(); i++) {
            char c = word.charAt(i);
            counts.put(c, counts.getOrDefault(c, 0) + 1);
        }

        List<Integer> freqs = new ArrayList<>(counts.values());
        freqs.sort(Collections.reverseOrder());

        int res = 0;
        for (int i = 0; i < freqs.size(); i++) {
            res += freqs.get(i) * (i / 8 + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumPushes(string word) {
        unordered_map<char, int> counts;
        for (char c : word) {
            counts[c]++;
        }

        vector<int> freqs;
        freqs.reserve(counts.size());
        for (const auto& entry : counts) {
            freqs.push_back(entry.second);
        }
        sort(freqs.rbegin(), freqs.rend());

        int res = 0;
        for (int i = 0; i < (int)freqs.size(); i++) {
            res += freqs[i] * (i / 8 + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    minimumPushes(word) {
        const counts = new Map();
        for (const c of word) {
            counts.set(c, (counts.get(c) || 0) + 1);
        }

        const freqs = Array.from(counts.values()).sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < freqs.length; i++) {
            res += freqs[i] * (Math.floor(i / 8) + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumPushes(string word) {
        var counts = new Dictionary<char, int>();
        foreach (char c in word) {
            if (!counts.ContainsKey(c)) {
                counts[c] = 0;
            }
            counts[c]++;
        }

        var freqs = new List<int>(counts.Values);
        freqs.Sort((a, b) => b.CompareTo(a));

        int res = 0;
        for (int i = 0; i < freqs.Count; i++) {
            res += freqs[i] * (i / 8 + 1);
        }
        return res;
    }
}
```

```go
func minimumPushes(word string) int {
    counts := make(map[byte]int)
    for i := 0; i < len(word); i++ {
        counts[word[i]]++
    }

    freqs := make([]int, 0, len(counts))
    for _, count := range counts {
        freqs = append(freqs, count)
    }
    sort.Slice(freqs, func(i, j int) bool {
        return freqs[i] > freqs[j]
    })

    res := 0
    for i, freq := range freqs {
        res += freq * (i/8 + 1)
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumPushes(word: String): Int {
        val counts = HashMap<Char, Int>()
        for (c in word) {
            counts[c] = (counts[c] ?: 0) + 1
        }

        val freqs = counts.values.sortedDescending()
        var res = 0
        for (i in freqs.indices) {
            res += freqs[i] * (i / 8 + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func minimumPushes(_ word: String) -> Int {
        var counts = [UInt8: Int]()
        for c in word.utf8 {
            counts[c, default: 0] += 1
        }

        let freqs = counts.values.sorted(by: >)
        var res = 0
        for i in 0..<freqs.count {
            res += freqs[i] * (i / 8 + 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_pushes(word: String) -> i32 {
        let mut counts: HashMap<u8, i32> = HashMap::new();
        for b in word.bytes() {
            *counts.entry(b).or_insert(0) += 1;
        }

        let mut freqs: Vec<i32> = counts.into_values().collect();
        freqs.sort_unstable_by(|a, b| b.cmp(a));

        let mut res = 0;
        for (i, freq) in freqs.into_iter().enumerate() {
            res += freq * (i as i32 / 8 + 1);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    minimumPushes(word: string): number {
        const counts = new Map<string, number>();
        for (const c of word) {
            counts.set(c, (counts.get(c) || 0) + 1);
        }

        const freqs = Array.from(counts.values()).sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < freqs.length; i++) {
            res += freqs[i] * (Math.floor(i / 8) + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k \log k)$, which simplifies to $O(n)$ since $k \le 26$.
- Space complexity: $O(k)$, which simplifies to $O(1)$ since $k \le 26$.

> Where $n$ is the length of `word` and $k$ is the number of distinct characters in `word`.

---

## 2. Frequency Array + Sorting (Optimal)

### Intuition

Because `word` consists strictly of lowercase English letters `'a'` through `'z'`, we can replace the hash map with a fixed-size integer array of length $26$. Indexing by `c - 'a'` eliminates hashing overhead and dynamic allocations while keeping the same greedy assignment strategy.

After sorting the $26$ frequencies in descending order, we can also stop as soon as we encounter a `0` frequency because no remaining letters appear in `word`.

### Algorithm

1. Create an array `counts` of size `26` initialized to `0`.
2. For each character `c` in `word`, increment `counts[c - 'a']`.
3. Sort `counts` in descending order (or sort ascending and iterate from the largest entry downward).
4. Initialize `res = 0`.
5. For `i` from `0` to `25`:
    - If the current frequency is `0`, break early.
    - Add `freq * (i // 8 + 1)` to `res`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def minimumPushes(self, word: str) -> int:
        counts = [0] * 26
        for c in word:
            counts[ord(c) - ord('a')] += 1

        counts.sort(reverse=True)
        res = 0
        for i, freq in enumerate(counts):
            if freq == 0:
                break
            res += freq * (i // 8 + 1)
        return res
```

```java
public class Solution {
    public int minimumPushes(String word) {
        int[] counts = new int[26];
        for (int i = 0; i < word.length(); i++) {
            counts[word.charAt(i) - 'a']++;
        }

        Arrays.sort(counts);
        int res = 0;
        for (int i = 0; i < 26; i++) {
            int freq = counts[25 - i];
            if (freq == 0) {
                break;
            }
            res += freq * (i / 8 + 1);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumPushes(string word) {
        int counts[26] = {0};
        for (char c : word) {
            counts[c - 'a']++;
        }

        sort(counts, counts + 26, greater<int>());
        int res = 0;
        for (int i = 0; i < 26; i++) {
            if (counts[i] == 0) {
                break;
            }
            res += counts[i] * (i / 8 + 1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    minimumPushes(word) {
        const counts = Array(26).fill(0);
        for (let i = 0; i < word.length; i++) {
            counts[word.charCodeAt(i) - 97]++;
        }

        counts.sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < 26; i++) {
            if (counts[i] === 0) {
                break;
            }
            res += counts[i] * (Math.floor(i / 8) + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumPushes(string word) {
        int[] counts = new int[26];
        foreach (char c in word) {
            counts[c - 'a']++;
        }

        Array.Sort(counts);
        int res = 0;
        for (int i = 0; i < 26; i++) {
            int freq = counts[25 - i];
            if (freq == 0) {
                break;
            }
            res += freq * (i / 8 + 1);
        }
        return res;
    }
}
```

```go
func minimumPushes(word string) int {
    counts := make([]int, 26)
    for i := 0; i < len(word); i++ {
        counts[word[i]-'a']++
    }

    sort.Ints(counts)
    res := 0
    for i := 0; i < 26; i++ {
        freq := counts[25-i]
        if freq == 0 {
            break
        }
        res += freq * (i/8 + 1)
    }
    return res
}
```

```kotlin
class Solution {
    fun minimumPushes(word: String): Int {
        val counts = IntArray(26)
        for (c in word) {
            counts[c - 'a']++
        }

        counts.sortDescending()
        var res = 0
        for (i in 0 until 26) {
            if (counts[i] == 0) {
                break
            }
            res += counts[i] * (i / 8 + 1)
        }
        return res
    }
}
```

```swift
class Solution {
    func minimumPushes(_ word: String) -> Int {
        var counts = Array(repeating: 0, count: 26)
        for c in word.utf8 {
            counts[Int(c - 97)] += 1
        }

        counts.sort(by: >)
        var res = 0
        for i in 0..<26 {
            if counts[i] == 0 {
                break
            }
            res += counts[i] * (i / 8 + 1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_pushes(word: String) -> i32 {
        let mut counts = [0i32; 26];
        for b in word.bytes() {
            counts[(b - b'a') as usize] += 1;
        }

        counts.sort_unstable_by(|a, b| b.cmp(a));
        let mut res = 0;
        for (i, &freq) in counts.iter().enumerate() {
            if freq == 0 {
                break;
            }
            res += freq * (i as i32 / 8 + 1);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} word
     * @return {number}
     */
    minimumPushes(word: string): number {
        const counts: number[] = Array(26).fill(0);
        for (let i = 0; i < word.length; i++) {
            counts[word.charCodeAt(i) - 97]++;
        }

        counts.sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < 26; i++) {
            if (counts[i] === 0) {
                break;
            }
            res += counts[i] * (Math.floor(i / 8) + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `word`. Sorting a fixed-size array of $26$ elements takes $O(26 \log 26) = O(1)$ time.

---

## Common Pitfalls

### Counting Distinct Characters Instead of Frequencies

In the easier variant of this problem where all characters in `word` are distinct, the answer depends only on `word.length`. Here, characters can repeat, so assigning keys by order of appearance instead of descending frequency leads to unnecessary extra pushes for frequent letters.

### Using Floating-Point Division in JavaScript / TypeScript

Writing `(i / 8 + 1)` in JavaScript or TypeScript performs floating-point division rather than integer division, producing fractional costs like `1.125`. Always use `Math.floor(i / 8) + 1` (or `((i / 8) | 0) + 1`) to compute the push tier.
