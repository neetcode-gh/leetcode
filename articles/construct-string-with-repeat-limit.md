## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Placing the lexicographically largest available character first and inserting only a single separator when hitting the repeat limit
- **Frequency Counting** - Tracking remaining occurrences of each lowercase letter in a fixed-size array
- **Heap / Priority Queue** - Efficiently retrieving the largest and second-largest available characters

---

## 1. Greedy (Max-Heap)

### Intuition

To build the lexicographically largest valid string, we always want the largest remaining character placed as early as possible. We can append up to `repeatLimit` copies of that character consecutively. If copies of it still remain, we cannot append another copy right away, so we must insert **exactly one** copy of the next largest available character as a separator—only one, because immediately returning to the larger character produces a lexicographically bigger string than using more copies of the smaller character. If no smaller character is available, we must stop and discard the leftover copies.

A max-heap keyed by character value lets us pull the largest available character, and whenever copies remain, pull the next largest character as a separator in $O(\log k)$ time.

### Algorithm

1. Count the frequency of each lowercase letter in an array `freq` of size `26`.
2. Push every character index `0..25` with `freq[i] > 0` into a max-heap.
3. While the max-heap is non-empty:
    - Pop the largest character index `ch`.
    - Let `use = min(freq[ch], repeatLimit)`. Append `use` copies of `ch` to the result and subtract `use` from `freq[ch]`.
    - If `freq[ch] > 0`:
        - If the max-heap is empty, no separator exists, so break.
        - Pop the next largest character index `nextCh`, append one copy of `nextCh`, and decrement `freq[nextCh]`.
        - If `freq[nextCh] > 0`, push `nextCh` back into the max-heap.
        - Push `ch` back into the max-heap.
4. Return the constructed string.

::tabs-start

```python
class Solution:
    def repeatLimitedString(self, s: str, repeatLimit: int) -> str:
        freq = [0] * 26
        for ch in s:
            freq[ord(ch) - ord("a")] += 1

        max_heap = [-i for i in range(26) if freq[i] > 0]
        heapq.heapify(max_heap)

        res = []
        while max_heap:
            ch = -heapq.heappop(max_heap)
            use = min(freq[ch], repeatLimit)
            res.append(chr(ord("a") + ch) * use)
            freq[ch] -= use

            if freq[ch] > 0:
                if not max_heap:
                    break
                next_ch = -heapq.heappop(max_heap)
                res.append(chr(ord("a") + next_ch))
                freq[next_ch] -= 1
                if freq[next_ch] > 0:
                    heapq.heappush(max_heap, -next_ch)
                heapq.heappush(max_heap, -ch)

        return "".join(res)
```

```java
public class Solution {
    public String repeatLimitedString(String s, int repeatLimit) {
        int[] freq = new int[26];
        for (int i = 0; i < s.length(); i++) {
            freq[s.charAt(i) - 'a']++;
        }

        PriorityQueue<Integer> maxHeap = new PriorityQueue<>((a, b) -> b - a);
        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                maxHeap.offer(i);
            }
        }

        StringBuilder res = new StringBuilder();
        while (!maxHeap.isEmpty()) {
            int ch = maxHeap.poll();
            int use = Math.min(freq[ch], repeatLimit);
            for (int k = 0; k < use; k++) {
                res.append((char) ('a' + ch));
            }
            freq[ch] -= use;

            if (freq[ch] > 0) {
                if (maxHeap.isEmpty()) {
                    break;
                }
                int nextCh = maxHeap.poll();
                res.append((char) ('a' + nextCh));
                freq[nextCh]--;
                if (freq[nextCh] > 0) {
                    maxHeap.offer(nextCh);
                }
                maxHeap.offer(ch);
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        int freq[26] = {0};
        for (char ch : s) {
            freq[ch - 'a']++;
        }

        priority_queue<int> maxHeap;
        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                maxHeap.push(i);
            }
        }

        string res;
        res.reserve(s.size());
        while (!maxHeap.empty()) {
            int ch = maxHeap.top();
            maxHeap.pop();

            int use = min(freq[ch], repeatLimit);
            res.append(use, 'a' + ch);
            freq[ch] -= use;

            if (freq[ch] > 0) {
                if (maxHeap.empty()) {
                    break;
                }
                int nextCh = maxHeap.top();
                maxHeap.pop();
                res.push_back('a' + nextCh);
                freq[nextCh]--;
                if (freq[nextCh] > 0) {
                    maxHeap.push(nextCh);
                }
                maxHeap.push(ch);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} repeatLimit
     * @return {string}
     */
    repeatLimitedString(s, repeatLimit) {
        const freq = new Array(26).fill(0);
        for (const ch of s) {
            freq[ch.charCodeAt(0) - 97]++;
        }

        const maxHeap = new MaxPriorityQueue();
        for (let i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                maxHeap.enqueue(i);
            }
        }

        const res = [];
        while (!maxHeap.isEmpty()) {
            const ch = maxHeap.dequeue();
            const use = Math.min(freq[ch], repeatLimit);
            res.push(String.fromCharCode(97 + ch).repeat(use));
            freq[ch] -= use;

            if (freq[ch] > 0) {
                if (maxHeap.isEmpty()) {
                    break;
                }
                const nextCh = maxHeap.dequeue();
                res.push(String.fromCharCode(97 + nextCh));
                freq[nextCh]--;
                if (freq[nextCh] > 0) {
                    maxHeap.enqueue(nextCh);
                }
                maxHeap.enqueue(ch);
            }
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string RepeatLimitedString(string s, int repeatLimit) {
        int[] freq = new int[26];
        foreach (char ch in s) {
            freq[ch - 'a']++;
        }

        var maxHeap = new PriorityQueue<int, int>();
        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                maxHeap.Enqueue(i, -i);
            }
        }

        var res = new StringBuilder();
        while (maxHeap.Count > 0) {
            int ch = maxHeap.Dequeue();
            int use = Math.Min(freq[ch], repeatLimit);
            res.Append((char)('a' + ch), use);
            freq[ch] -= use;

            if (freq[ch] > 0) {
                if (maxHeap.Count == 0) {
                    break;
                }
                int nextCh = maxHeap.Dequeue();
                res.Append((char)('a' + nextCh));
                freq[nextCh]--;
                if (freq[nextCh] > 0) {
                    maxHeap.Enqueue(nextCh, -nextCh);
                }
                maxHeap.Enqueue(ch, -ch);
            }
        }

        return res.ToString();
    }
}
```

```go
type CharMaxHeap []int

func (h CharMaxHeap) Len() int           { return len(h) }
func (h CharMaxHeap) Less(i, j int) bool { return h[i] > h[j] }
func (h CharMaxHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *CharMaxHeap) Push(x any)        { *h = append(*h, x.(int)) }
func (h *CharMaxHeap) Pop() any {
    old := *h
    n := len(old)
    x := old[n-1]
    *h = old[:n-1]
    return x
}

func repeatLimitedString(s string, repeatLimit int) string {
    var freq [26]int
    for i := 0; i < len(s); i++ {
        freq[s[i]-'a']++
    }

    h := &CharMaxHeap{}
    heap.Init(h)
    for i := 0; i < 26; i++ {
        if freq[i] > 0 {
            heap.Push(h, i)
        }
    }

    res := make([]byte, 0, len(s))
    for h.Len() > 0 {
        ch := heap.Pop(h).(int)
        use := freq[ch]
        if repeatLimit < use {
            use = repeatLimit
        }
        for k := 0; k < use; k++ {
            res = append(res, byte('a'+ch))
        }
        freq[ch] -= use

        if freq[ch] > 0 {
            if h.Len() == 0 {
                break
            }
            nextCh := heap.Pop(h).(int)
            res = append(res, byte('a'+nextCh))
            freq[nextCh]--
            if freq[nextCh] > 0 {
                heap.Push(h, nextCh)
            }
            heap.Push(h, ch)
        }
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun repeatLimitedString(s: String, repeatLimit: Int): String {
        val freq = IntArray(26)
        for (ch in s) {
            freq[ch - 'a']++
        }

        val maxHeap = PriorityQueue<Int> { a, b -> b - a }
        for (i in 0 until 26) {
            if (freq[i] > 0) {
                maxHeap.offer(i)
            }
        }

        val res = StringBuilder()
        while (maxHeap.isNotEmpty()) {
            val ch = maxHeap.poll()
            val use = minOf(freq[ch], repeatLimit)
            repeat(use) {
                res.append(('a' + ch))
            }
            freq[ch] -= use

            if (freq[ch] > 0) {
                if (maxHeap.isEmpty()) {
                    break
                }
                val nextCh = maxHeap.poll()
                res.append(('a' + nextCh))
                freq[nextCh]--
                if (freq[nextCh] > 0) {
                    maxHeap.offer(nextCh)
                }
                maxHeap.offer(ch)
            }
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    private struct MaxHeap {
        private var data = [Int]()

        var isEmpty: Bool { data.isEmpty }

        mutating func push(_ val: Int) {
            data.append(val)
            var i = data.count - 1
            while i > 0 {
                let parent = (i - 1) / 2
                if data[parent] < data[i] {
                    data.swapAt(parent, i)
                    i = parent
                } else {
                    break
                }
            }
        }

        mutating func pop() -> Int {
            let top = data[0]
            let last = data.removeLast()
            if !data.isEmpty {
                data[0] = last
                var i = 0
                while true {
                    let left = 2 * i + 1
                    let right = 2 * i + 2
                    var largest = i
                    if left < data.count && data[left] > data[largest] {
                        largest = left
                    }
                    if right < data.count && data[right] > data[largest] {
                        largest = right
                    }
                    if largest == i {
                        break
                    }
                    data.swapAt(i, largest)
                    i = largest
                }
            }
            return top
        }
    }

    func repeatLimitedString(_ s: String, _ repeatLimit: Int) -> String {
        var freq = [Int](repeating: 0, count: 26)
        for ch in s.utf8 {
            freq[Int(ch) - 97] += 1
        }

        var maxHeap = MaxHeap()
        for i in 0..<26 {
            if freq[i] > 0 {
                maxHeap.push(i)
            }
        }

        var res = [UInt8]()
        res.reserveCapacity(s.utf8.count)
        while !maxHeap.isEmpty {
            let ch = maxHeap.pop()
            let use = min(freq[ch], repeatLimit)
            for _ in 0..<use {
                res.append(UInt8(97 + ch))
            }
            freq[ch] -= use

            if freq[ch] > 0 {
                if maxHeap.isEmpty {
                    break
                }
                let nextCh = maxHeap.pop()
                res.append(UInt8(97 + nextCh))
                freq[nextCh] -= 1
                if freq[nextCh] > 0 {
                    maxHeap.push(nextCh)
                }
                maxHeap.push(ch)
            }
        }

        return String(decoding: res, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn repeat_limited_string(s: String, repeat_limit: i32) -> String {
        let mut freq = [0i32; 26];
        for b in s.bytes() {
            freq[(b - b'a') as usize] += 1;
        }

        let mut max_heap = std::collections::BinaryHeap::new();
        for i in 0..26 {
            if freq[i] > 0 {
                max_heap.push(i);
            }
        }

        let mut res = Vec::with_capacity(s.len());
        while let Some(ch) = max_heap.pop() {
            let use_cnt = freq[ch].min(repeat_limit);
            for _ in 0..use_cnt {
                res.push(b'a' + ch as u8);
            }
            freq[ch] -= use_cnt;

            if freq[ch] > 0 {
                let Some(next_ch) = max_heap.pop() else {
                    break;
                };
                res.push(b'a' + next_ch as u8);
                freq[next_ch] -= 1;
                if freq[next_ch] > 0 {
                    max_heap.push(next_ch);
                }
                max_heap.push(ch);
            }
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} repeatLimit
     * @return {string}
     */
    repeatLimitedString(s: string, repeatLimit: number): string {
        const freq: number[] = new Array(26).fill(0);
        for (const ch of s) {
            freq[ch.charCodeAt(0) - 97]++;
        }

        const maxHeap = new MaxPriorityQueue();
        for (let i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                maxHeap.enqueue(i);
            }
        }

        const res: string[] = [];
        while (!maxHeap.isEmpty()) {
            const ch: number = maxHeap.dequeue();
            const use = Math.min(freq[ch], repeatLimit);
            res.push(String.fromCharCode(97 + ch).repeat(use));
            freq[ch] -= use;

            if (freq[ch] > 0) {
                if (maxHeap.isEmpty()) {
                    break;
                }
                const nextCh: number = maxHeap.dequeue();
                res.push(String.fromCharCode(97 + nextCh));
                freq[nextCh]--;
                if (freq[nextCh] > 0) {
                    maxHeap.enqueue(nextCh);
                }
                maxHeap.enqueue(ch);
            }
        }

        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log k)$ (which simplifies to $O(n)$ since $k \le 26$)
- Space complexity:
    - $O(k)$ extra space ($O(1)$ for fixed alphabet size $26$).
    - $O(n)$ space for the output string.

> Where $n$ is the length of `s` and $k$ is the number of distinct characters ($k \le 26$).

---

## 2. Greedy (Frequency Array + Two Pointers)

### Intuition

Because the characters are already ordered from `'z'` (`25`) down to `'a'` (`0`) inside the frequency array, we do not need a heap at all. We can maintain two monotonically decreasing pointers over `freq`:

- `i` tracks the largest character with remaining occurrences.
- `j` tracks the next smaller character (`j < i`) available to serve as a single separator whenever `freq[i]` still has leftovers after emitting `repeatLimit` copies.

Since both `i` and `j` only ever move leftward from `25` down to `-1`, locating characters and separators takes $O(k)$ total work across the entire algorithm, leaving only the $O(n)$ work of appending characters to the output.

### Algorithm

1. Count character frequencies into `freq[26]`.
2. Initialize `i = 25` and `j = 24`.
3. While `i >= 0`:
    - If `freq[i] == 0`, decrement `i` and continue.
    - Let `use = min(freq[i], repeatLimit)`. Append `use` copies of `i` and subtract `use` from `freq[i]`.
    - If `freq[i] > 0`:
        - Set `j = min(j, i - 1)` and move `j` left while `j >= 0` and `freq[j] == 0`.
        - If `j < 0`, no separator is available, so break.
        - Append one copy of `j` and decrement `freq[j]`.
    - Else, decrement `i`.
4. Return the constructed string.

::tabs-start

```python
class Solution:
    def repeatLimitedString(self, s: str, repeatLimit: int) -> str:
        freq = [0] * 26
        for ch in s:
            freq[ord(ch) - ord("a")] += 1

        res = []
        i, j = 25, 24
        while i >= 0:
            if freq[i] == 0:
                i -= 1
                continue

            use = min(freq[i], repeatLimit)
            res.append(chr(ord("a") + i) * use)
            freq[i] -= use

            if freq[i] > 0:
                j = min(j, i - 1)
                while j >= 0 and freq[j] == 0:
                    j -= 1
                if j < 0:
                    break
                res.append(chr(ord("a") + j))
                freq[j] -= 1
            else:
                i -= 1

        return "".join(res)
```

```java
public class Solution {
    public String repeatLimitedString(String s, int repeatLimit) {
        int[] freq = new int[26];
        for (int k = 0; k < s.length(); k++) {
            freq[s.charAt(k) - 'a']++;
        }

        StringBuilder res = new StringBuilder();
        int i = 25;
        int j = 24;
        while (i >= 0) {
            if (freq[i] == 0) {
                i--;
                continue;
            }

            int use = Math.min(freq[i], repeatLimit);
            for (int k = 0; k < use; k++) {
                res.append((char) ('a' + i));
            }
            freq[i] -= use;

            if (freq[i] > 0) {
                j = Math.min(j, i - 1);
                while (j >= 0 && freq[j] == 0) {
                    j--;
                }
                if (j < 0) {
                    break;
                }
                res.append((char) ('a' + j));
                freq[j]--;
            } else {
                i--;
            }
        }

        return res.toString();
    }
}
```

```cpp
class Solution {
public:
    string repeatLimitedString(string s, int repeatLimit) {
        int freq[26] = {0};
        for (char ch : s) {
            freq[ch - 'a']++;
        }

        string res;
        res.reserve(s.size());
        int i = 25;
        int j = 24;
        while (i >= 0) {
            if (freq[i] == 0) {
                i--;
                continue;
            }

            int use = min(freq[i], repeatLimit);
            res.append(use, 'a' + i);
            freq[i] -= use;

            if (freq[i] > 0) {
                j = min(j, i - 1);
                while (j >= 0 && freq[j] == 0) {
                    j--;
                }
                if (j < 0) {
                    break;
                }
                res.push_back('a' + j);
                freq[j]--;
            } else {
                i--;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @param {number} repeatLimit
     * @return {string}
     */
    repeatLimitedString(s, repeatLimit) {
        const freq = new Array(26).fill(0);
        for (const ch of s) {
            freq[ch.charCodeAt(0) - 97]++;
        }

        const res = [];
        let i = 25;
        let j = 24;
        while (i >= 0) {
            if (freq[i] === 0) {
                i--;
                continue;
            }

            const use = Math.min(freq[i], repeatLimit);
            res.push(String.fromCharCode(97 + i).repeat(use));
            freq[i] -= use;

            if (freq[i] > 0) {
                j = Math.min(j, i - 1);
                while (j >= 0 && freq[j] === 0) {
                    j--;
                }
                if (j < 0) {
                    break;
                }
                res.push(String.fromCharCode(97 + j));
                freq[j]--;
            } else {
                i--;
            }
        }

        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string RepeatLimitedString(string s, int repeatLimit) {
        int[] freq = new int[26];
        foreach (char ch in s) {
            freq[ch - 'a']++;
        }

        var res = new StringBuilder();
        int i = 25;
        int j = 24;
        while (i >= 0) {
            if (freq[i] == 0) {
                i--;
                continue;
            }

            int use = Math.Min(freq[i], repeatLimit);
            res.Append((char)('a' + i), use);
            freq[i] -= use;

            if (freq[i] > 0) {
                j = Math.Min(j, i - 1);
                while (j >= 0 && freq[j] == 0) {
                    j--;
                }
                if (j < 0) {
                    break;
                }
                res.Append((char)('a' + j));
                freq[j]--;
            } else {
                i--;
            }
        }

        return res.ToString();
    }
}
```

```go
func repeatLimitedString(s string, repeatLimit int) string {
    var freq [26]int
    for k := 0; k < len(s); k++ {
        freq[s[k]-'a']++
    }

    res := make([]byte, 0, len(s))
    i, j := 25, 24
    for i >= 0 {
        if freq[i] == 0 {
            i--
            continue
        }

        use := freq[i]
        if repeatLimit < use {
            use = repeatLimit
        }
        for k := 0; k < use; k++ {
            res = append(res, byte('a'+i))
        }
        freq[i] -= use

        if freq[i] > 0 {
            if j >= i {
                j = i - 1
            }
            for j >= 0 && freq[j] == 0 {
                j--
            }
            if j < 0 {
                break
            }
            res = append(res, byte('a'+j))
            freq[j]--
        } else {
            i--
        }
    }

    return string(res)
}
```

```kotlin
class Solution {
    fun repeatLimitedString(s: String, repeatLimit: Int): String {
        val freq = IntArray(26)
        for (ch in s) {
            freq[ch - 'a']++
        }

        val res = StringBuilder()
        var i = 25
        var j = 24
        while (i >= 0) {
            if (freq[i] == 0) {
                i--
                continue
            }

            val use = minOf(freq[i], repeatLimit)
            repeat(use) {
                res.append(('a' + i))
            }
            freq[i] -= use

            if (freq[i] > 0) {
                j = minOf(j, i - 1)
                while (j >= 0 && freq[j] == 0) {
                    j--
                }
                if (j < 0) {
                    break
                }
                res.append(('a' + j))
                freq[j]--
            } else {
                i--
            }
        }

        return res.toString()
    }
}
```

```swift
class Solution {
    func repeatLimitedString(_ s: String, _ repeatLimit: Int) -> String {
        var freq = [Int](repeating: 0, count: 26)
        for ch in s.utf8 {
            freq[Int(ch) - 97] += 1
        }

        var res = [UInt8]()
        res.reserveCapacity(s.utf8.count)
        var i = 25
        var j = 24
        while i >= 0 {
            if freq[i] == 0 {
                i -= 1
                continue
            }

            let use = min(freq[i], repeatLimit)
            for _ in 0..<use {
                res.append(UInt8(97 + i))
            }
            freq[i] -= use

            if freq[i] > 0 {
                j = min(j, i - 1)
                while j >= 0 && freq[j] == 0 {
                    j -= 1
                }
                if j < 0 {
                    break
                }
                res.append(UInt8(97 + j))
                freq[j] -= 1
            } else {
                i -= 1
            }
        }

        return String(decoding: res, as: UTF8.self)
    }
}
```

```rust
impl Solution {
    pub fn repeat_limited_string(s: String, repeat_limit: i32) -> String {
        let mut freq = [0i32; 26];
        for b in s.bytes() {
            freq[(b - b'a') as usize] += 1;
        }

        let mut res = Vec::with_capacity(s.len());
        let mut i: i32 = 25;
        let mut j: i32 = 24;
        while i >= 0 {
            let ui = i as usize;
            if freq[ui] == 0 {
                i -= 1;
                continue;
            }

            let use_cnt = freq[ui].min(repeat_limit);
            for _ in 0..use_cnt {
                res.push(b'a' + ui as u8);
            }
            freq[ui] -= use_cnt;

            if freq[ui] > 0 {
                j = j.min(i - 1);
                while j >= 0 && freq[j as usize] == 0 {
                    j -= 1;
                }
                if j < 0 {
                    break;
                }
                let uj = j as usize;
                res.push(b'a' + uj as u8);
                freq[uj] -= 1;
            } else {
                i -= 1;
            }
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {number} repeatLimit
     * @return {string}
     */
    repeatLimitedString(s: string, repeatLimit: number): string {
        const freq: number[] = new Array(26).fill(0);
        for (const ch of s) {
            freq[ch.charCodeAt(0) - 97]++;
        }

        const res: string[] = [];
        let i = 25;
        let j = 24;
        while (i >= 0) {
            if (freq[i] === 0) {
                i--;
                continue;
            }

            const use = Math.min(freq[i], repeatLimit);
            res.push(String.fromCharCode(97 + i).repeat(use));
            freq[i] -= use;

            if (freq[i] > 0) {
                j = Math.min(j, i - 1);
                while (j >= 0 && freq[j] === 0) {
                    j--;
                }
                if (j < 0) {
                    break;
                }
                res.push(String.fromCharCode(97 + j));
                freq[j]--;
            } else {
                i--;
            }
        }

        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$ (which simplifies to $O(n)$ since $k = 26$)
- Space complexity:
    - $O(k)$ extra space ($O(1)$ for fixed alphabet size $26$).
    - $O(n)$ space for the output string.

> Where $n$ is the length of `s` and $k = 26$ is the size of the lowercase English alphabet.

---

## Common Pitfalls

### Appending Multiple Copies of the Separator Character

When the largest character `i` hits `repeatLimit` with remaining copies, you must insert only **one** copy of the next largest character `j` before switching back to `i`. Appending `min(freq[j], repeatLimit)` copies of `j` delays returning to the larger character `i`, producing a lexicographically smaller string (for example, `"zzbbzz"` instead of `"zzbzzb"`).

### Using Immutable String Concatenation in a Loop

Building the result with `res += ch` inside the main loop in languages with immutable strings (such as Java, C#, or Python) degrades the runtime to $O(n^2)$ and causes Time Limit Exceeded on inputs of length $10^5$. Always append to a `StringBuilder`, byte slice, or list and join once at the end.

### Forgetting That Leftover Characters May Remain Unused

The problem allows leaving characters unused. If the largest remaining character still has count greater than `0` after emitting `repeatLimit` copies and no smaller character exists (`j < 0` or the heap is empty), you must stop immediately rather than appending more copies or returning an empty string.
