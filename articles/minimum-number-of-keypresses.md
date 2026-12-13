## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Frequency Counting** - Tallying occurrences of each character with a hash map or fixed-size array
- **Greedy Algorithms** - Assigning higher-frequency items to lower-cost slots to minimize total weighted cost
- **Sorting** - Ordering character frequencies from highest to lowest

---

## 1. Hash Map + Sorting

### Intuition

Every keypad has 9 buttons, so there are 9 slots that cost 1 press, 9 slots that cost 2 presses, and up to 9 slots that cost 3 presses (enough for all 26 lowercase letters). The exact buttons chosen do not matter—only whether a letter is placed in a 1-press, 2-press, or 3-press position.

By a greedy exchange argument, if a more frequent character costs more presses than a less frequent character, swapping their positions strictly reduces the total keypresses. Therefore, we should count each character's frequency, sort the frequencies in descending order, and assign the top 9 frequencies to cost `1`, the next 9 to cost `2`, and the remaining frequencies to cost `3`.

### Algorithm

1. Count the frequency of every character in `s` using a hash map.
2. Extract the frequency values and sort them in descending order.
3. Iterate through the sorted frequencies with index `i` (starting from `0`):
    - Add `counts[i] * (i // 9 + 1)` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def minimumKeypresses(self, s: str) -> int:
        freq = Counter(s)
        counts = sorted(freq.values(), reverse=True)
        res = 0

        for i, count in enumerate(counts):
            res += count * (i // 9 + 1)

        return res
```

```java
public class Solution {
    public int minimumKeypresses(String s) {
        Map<Character, Integer> freq = new HashMap<>();
        for (char c : s.toCharArray()) {
            freq.put(c, freq.getOrDefault(c, 0) + 1);
        }

        List<Integer> counts = new ArrayList<>(freq.values());
        counts.sort(Collections.reverseOrder());

        int res = 0;
        for (int i = 0; i < counts.size(); i++) {
            res += counts.get(i) * (i / 9 + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumKeypresses(string s) {
        unordered_map<char, int> freq;
        for (char c : s) {
            freq[c]++;
        }

        vector<int> counts;
        counts.reserve(freq.size());
        for (const auto& entry : freq) {
            counts.push_back(entry.second);
        }
        sort(counts.rbegin(), counts.rend());

        int res = 0;
        for (int i = 0; i < (int)counts.size(); i++) {
            res += counts[i] * (i / 9 + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumKeypresses(s) {
        const freq = new Map();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        const counts = Array.from(freq.values()).sort((a, b) => b - a);
        let res = 0;

        for (let i = 0; i < counts.length; i++) {
            res += counts[i] * (Math.floor(i / 9) + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumKeypresses(string s) {
        var freq = new Dictionary<char, int>();
        foreach (char c in s) {
            if (freq.ContainsKey(c)) {
                freq[c]++;
            } else {
                freq[c] = 1;
            }
        }

        var counts = new List<int>(freq.Values);
        counts.Sort((a, b) => b.CompareTo(a));

        int res = 0;
        for (int i = 0; i < counts.Count; i++) {
            res += counts[i] * (i / 9 + 1);
        }

        return res;
    }
}
```

```go
func minimumKeypresses(s string) int {
    freq := make(map[byte]int)
    for i := 0; i < len(s); i++ {
        freq[s[i]]++
    }

    counts := make([]int, 0, len(freq))
    for _, count := range freq {
        counts = append(counts, count)
    }
    sort.Slice(counts, func(i, j int) bool {
        return counts[i] > counts[j]
    })

    res := 0
    for i, count := range counts {
        res += count * (i/9 + 1)
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumKeypresses(s: String): Int {
        val freq = HashMap<Char, Int>()
        for (c in s) {
            freq[c] = (freq[c] ?: 0) + 1
        }

        val counts = freq.values.sortedDescending()
        var res = 0
        for (i in counts.indices) {
            res += counts[i] * (i / 9 + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumKeypresses(_ s: String) -> Int {
        var freq = [UInt8: Int]()
        for c in s.utf8 {
            freq[c, default: 0] += 1
        }

        let counts = freq.values.sorted(by: >)
        var res = 0
        for i in counts.indices {
            res += counts[i] * (i / 9 + 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_keypresses(s: String) -> i32 {
        let mut freq: HashMap<u8, i32> = HashMap::new();
        for c in s.bytes() {
            *freq.entry(c).or_insert(0) += 1;
        }

        let mut counts: Vec<i32> = freq.into_values().collect();
        counts.sort_unstable_by(|a, b| b.cmp(a));

        counts
            .iter()
            .enumerate()
            .map(|(i, &count)| count * (i as i32 / 9 + 1))
            .sum()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumKeypresses(s: string): number {
        const freq = new Map<string, number>();
        for (const c of s) {
            freq.set(c, (freq.get(c) || 0) + 1);
        }

        const counts = Array.from(freq.values()).sort((a, b) => b - a);
        let res = 0;

        for (let i = 0; i < counts.length; i++) {
            res += counts[i] * (Math.floor(i / 9) + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k \log k)$, which simplifies to $O(n)$ since $k \le 26$
- Space complexity: $O(k)$, which simplifies to $O(1)$ since $k \le 26$

> Where $n$ is the length of `s` and $k$ is the number of distinct characters in `s` (at most $26$).

---

## 2. Frequency Array + Sorting

### Intuition

Since `s` contains only lowercase English letters `'a'` through `'z'`, we can replace the hash map with a fixed-size array of length `26`. This eliminates hashing overhead and dynamic allocations while keeping the same greedy assignment: sort the 26 counts from largest to smallest and multiply each rank `i` by `i // 9 + 1`. Any letter that does not appear in `s` has count `0` and contributes nothing to the total.

### Algorithm

1. Initialize an integer array `counts` of length `26` filled with `0`.
2. For each character `c` in `s`, increment `counts[c - 'a']`.
3. Sort `counts` in descending order (or sort ascending and read from index `25` down to `0`).
4. For `i` from `0` to `25`:
    - If the current count is `0`, stop early.
    - Add `count * (i // 9 + 1)` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minimumKeypresses(self, s: str) -> int:
        counts = [0] * 26
        for c in s:
            counts[ord(c) - ord('a')] += 1

        counts.sort(reverse=True)
        res = 0
        for i, count in enumerate(counts):
            if count == 0:
                break
            res += count * (i // 9 + 1)

        return res
```

```java
public class Solution {
    public int minimumKeypresses(String s) {
        int[] counts = new int[26];
        for (char c : s.toCharArray()) {
            counts[c - 'a']++;
        }

        Arrays.sort(counts);
        int res = 0;
        for (int i = 0; i < 26; i++) {
            int count = counts[25 - i];
            if (count == 0) {
                break;
            }
            res += count * (i / 9 + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumKeypresses(string s) {
        int counts[26] = {0};
        for (char c : s) {
            counts[c - 'a']++;
        }

        sort(counts, counts + 26, greater<int>());
        int res = 0;
        for (int i = 0; i < 26 && counts[i] > 0; i++) {
            res += counts[i] * (i / 9 + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumKeypresses(s) {
        const counts = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        counts.sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < 26 && counts[i] > 0; i++) {
            res += counts[i] * (Math.floor(i / 9) + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumKeypresses(string s) {
        int[] counts = new int[26];
        foreach (char c in s) {
            counts[c - 'a']++;
        }

        Array.Sort(counts);
        int res = 0;
        for (int i = 0; i < 26; i++) {
            int count = counts[25 - i];
            if (count == 0) {
                break;
            }
            res += count * (i / 9 + 1);
        }

        return res;
    }
}
```

```go
func minimumKeypresses(s string) int {
    counts := make([]int, 26)
    for i := 0; i < len(s); i++ {
        counts[s[i]-'a']++
    }

    sort.Ints(counts)
    res := 0
    for i := 0; i < 26; i++ {
        count := counts[25-i]
        if count == 0 {
            break
        }
        res += count * (i/9 + 1)
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumKeypresses(s: String): Int {
        val counts = IntArray(26)
        for (c in s) {
            counts[c - 'a']++
        }

        counts.sortDescending()
        var res = 0
        for (i in 0 until 26) {
            if (counts[i] == 0) {
                break
            }
            res += counts[i] * (i / 9 + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumKeypresses(_ s: String) -> Int {
        var counts = Array(repeating: 0, count: 26)
        for c in s.utf8 {
            counts[Int(c - 97)] += 1
        }

        counts.sort(by: >)
        var res = 0
        for i in 0..<26 {
            if counts[i] == 0 {
                break
            }
            res += counts[i] * (i / 9 + 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_keypresses(s: String) -> i32 {
        let mut counts = [0; 26];
        for c in s.bytes() {
            counts[(c - b'a') as usize] += 1;
        }

        counts.sort_unstable_by(|a, b| b.cmp(a));
        let mut res = 0;
        for (i, &count) in counts.iter().enumerate() {
            if count == 0 {
                break;
            }
            res += count * (i as i32 / 9 + 1);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    minimumKeypresses(s: string): number {
        const counts: number[] = new Array(26).fill(0);
        for (const c of s) {
            counts[c.charCodeAt(0) - 97]++;
        }

        counts.sort((a, b) => b - a);
        let res = 0;
        for (let i = 0; i < 26 && counts[i] > 0; i++) {
            res += counts[i] * (Math.floor(i / 9) + 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s` (sorting a fixed array of size $26$ takes $O(1)$ time and space).

---

## Common Pitfalls

### Sorting in Ascending Order Without Reversing the Index

If you sort `counts` in ascending order and iterate from `i = 0` to `25` using `counts[i] * (i / 9 + 1)`, you assign the most frequent letters to the 3-press slots and zero-count letters to the 1-press slots. Either sort in descending order or index from the back (`counts[25 - i]`).

### Using Floating-Point Division in JavaScript or TypeScript

In JavaScript and TypeScript, `i / 9` produces a floating-point number rather than an integer quotient, which yields non-integer press multipliers. Always wrap the division in `Math.floor(i / 9) + 1`.
