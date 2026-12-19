## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Two Pointers** - Matching a word against a string by advancing one pointer through each
- **Hash Maps / Buckets** - Grouping items by a key such as the next character they are waiting for
- **Binary Search** - Finding the first position greater than a given index in a sorted list

---

## 1. Two Pointers (Check Each Word)

### Intuition

A word is a subsequence of `s` if we can read its characters out of `s` in order. We can test this greedily: walk through `s` once, and every time the current character equals the next unmatched character of the word, advance in the word. If we match every character of the word, it is a subsequence.

Doing this for every word is simple, but each word rescans all of `s`, which is slow when there are many words and `s` is long.

### Algorithm

1. Initialize `res = 0`.
2. For each word `w` in `words`:
    - Set `i = 0`, the number of characters of `w` matched so far.
    - Scan each character `c` of `s`. If `i < len(w)` and `c == w[i]`, increment `i`.
    - If `i == len(w)`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numMatchingSubseq(self, s: str, words: List[str]) -> int:
        res = 0

        for w in words:
            i = 0
            for c in s:
                if i < len(w) and c == w[i]:
                    i += 1
            if i == len(w):
                res += 1

        return res
```

```java
public class Solution {
    public int numMatchingSubseq(String s, String[] words) {
        int res = 0;

        for (String w : words) {
            int i = 0;
            for (int p = 0; p < s.length() && i < w.length(); p++) {
                if (s.charAt(p) == w.charAt(i)) {
                    i++;
                }
            }
            if (i == w.length()) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numMatchingSubseq(string s, vector<string>& words) {
        int res = 0;

        for (const string& w : words) {
            int i = 0;
            for (int p = 0; p < (int)s.size() && i < (int)w.size(); p++) {
                if (s[p] == w[i]) {
                    i++;
                }
            }
            if (i == (int)w.size()) {
                res++;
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
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s, words) {
        let res = 0;

        for (const w of words) {
            let i = 0;
            for (let p = 0; p < s.length && i < w.length; p++) {
                if (s[p] === w[i]) {
                    i++;
                }
            }
            if (i === w.length) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumMatchingSubseq(string s, string[] words) {
        int res = 0;

        foreach (string w in words) {
            int i = 0;
            for (int p = 0; p < s.Length && i < w.Length; p++) {
                if (s[p] == w[i]) {
                    i++;
                }
            }
            if (i == w.Length) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func numMatchingSubseq(s string, words []string) int {
    res := 0

    for _, w := range words {
        i := 0
        for p := 0; p < len(s) && i < len(w); p++ {
            if s[p] == w[i] {
                i++
            }
        }
        if i == len(w) {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numMatchingSubseq(s: String, words: Array<String>): Int {
        var res = 0

        for (w in words) {
            var i = 0
            var p = 0
            while (p < s.length && i < w.length) {
                if (s[p] == w[i]) {
                    i++
                }
                p++
            }
            if (i == w.length) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numMatchingSubseq(_ s: String, _ words: [String]) -> Int {
        let str = Array(s.utf8)
        var res = 0

        for w in words {
            let word = Array(w.utf8)
            var i = 0
            var p = 0
            while p < str.count && i < word.count {
                if str[p] == word[i] {
                    i += 1
                }
                p += 1
            }
            if i == word.count {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_matching_subseq(s: String, words: Vec<String>) -> i32 {
        let s = s.as_bytes();
        let mut res = 0;

        for w in &words {
            let w = w.as_bytes();
            let mut i = 0;
            let mut p = 0;
            while p < s.len() && i < w.len() {
                if s[p] == w[i] {
                    i += 1;
                }
                p += 1;
            }
            if i == w.len() {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s: string, words: string[]): number {
        let res = 0;

        for (const w of words) {
            let i = 0;
            for (let p = 0; p < s.length && i < w.length; p++) {
                if (s[p] === w[i]) {
                    i++;
                }
            }
            if (i === w.length) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(w \cdot n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `s` and $w$ is the number of strings in `words`.

---

## 2. Binary Search on Character Positions

### Intuition

Instead of rescanning `s` for every word, we can index `s` once. For each letter, store the sorted list of indices where it occurs in `s`.

To check a word, keep `prev`, the index in `s` of the last matched character (start at `-1`). For the next character of the word, binary search its position list for the first index greater than `prev`. If none exists, the word is not a subsequence; otherwise jump to that index and continue. Each character of a word now costs a logarithmic lookup instead of a scan of `s`.

### Algorithm

1. Build `pos`, where `pos[c]` is the sorted list of indices in `s` holding letter `c`.
2. Initialize `res = 0`.
3. For each word `w`:
    - Set `prev = -1`.
    - For each character `c` of `w`, binary search `pos[c]` for the first index greater than `prev`.
        - If there is none, the word fails; stop checking it.
        - Otherwise set `prev` to that index.
    - If every character was matched, increment `res`.
4. Return `res`.

::tabs-start

```python
from bisect import bisect_right

class Solution:
    def numMatchingSubseq(self, s: str, words: List[str]) -> int:
        pos = [[] for _ in range(26)]
        for i, c in enumerate(s):
            pos[ord(c) - ord('a')].append(i)

        res = 0
        for w in words:
            prev = -1
            matched = True
            for c in w:
                lst = pos[ord(c) - ord('a')]
                j = bisect_right(lst, prev)
                if j == len(lst):
                    matched = False
                    break
                prev = lst[j]
            if matched:
                res += 1

        return res
```

```java
public class Solution {
    public int numMatchingSubseq(String s, String[] words) {
        List<Integer>[] pos = new List[26];
        for (int c = 0; c < 26; c++) {
            pos[c] = new ArrayList<>();
        }
        for (int i = 0; i < s.length(); i++) {
            pos[s.charAt(i) - 'a'].add(i);
        }

        int res = 0;
        for (String w : words) {
            int prev = -1;
            boolean matched = true;
            for (int k = 0; k < w.length(); k++) {
                List<Integer> lst = pos[w.charAt(k) - 'a'];
                int lo = 0, hi = lst.size();
                while (lo < hi) {
                    int mid = (lo + hi) / 2;
                    if (lst.get(mid) > prev) {
                        hi = mid;
                    } else {
                        lo = mid + 1;
                    }
                }
                if (lo == lst.size()) {
                    matched = false;
                    break;
                }
                prev = lst.get(lo);
            }
            if (matched) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numMatchingSubseq(string s, vector<string>& words) {
        vector<vector<int>> pos(26);
        for (int i = 0; i < (int)s.size(); i++) {
            pos[s[i] - 'a'].push_back(i);
        }

        int res = 0;
        for (const string& w : words) {
            int prev = -1;
            bool matched = true;
            for (char c : w) {
                const vector<int>& lst = pos[c - 'a'];
                auto it = upper_bound(lst.begin(), lst.end(), prev);
                if (it == lst.end()) {
                    matched = false;
                    break;
                }
                prev = *it;
            }
            if (matched) {
                res++;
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
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s, words) {
        const pos = Array.from({ length: 26 }, () => []);
        for (let i = 0; i < s.length; i++) {
            pos[s.charCodeAt(i) - 97].push(i);
        }

        let res = 0;
        for (const w of words) {
            let prev = -1;
            let matched = true;
            for (let k = 0; k < w.length; k++) {
                const lst = pos[w.charCodeAt(k) - 97];
                let lo = 0;
                let hi = lst.length;
                while (lo < hi) {
                    const mid = (lo + hi) >> 1;
                    if (lst[mid] > prev) {
                        hi = mid;
                    } else {
                        lo = mid + 1;
                    }
                }
                if (lo === lst.length) {
                    matched = false;
                    break;
                }
                prev = lst[lo];
            }
            if (matched) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumMatchingSubseq(string s, string[] words) {
        List<int>[] pos = new List<int>[26];
        for (int c = 0; c < 26; c++) {
            pos[c] = new List<int>();
        }
        for (int i = 0; i < s.Length; i++) {
            pos[s[i] - 'a'].Add(i);
        }

        int res = 0;
        foreach (string w in words) {
            int prev = -1;
            bool matched = true;
            foreach (char c in w) {
                List<int> lst = pos[c - 'a'];
                int lo = 0, hi = lst.Count;
                while (lo < hi) {
                    int mid = (lo + hi) / 2;
                    if (lst[mid] > prev) {
                        hi = mid;
                    } else {
                        lo = mid + 1;
                    }
                }
                if (lo == lst.Count) {
                    matched = false;
                    break;
                }
                prev = lst[lo];
            }
            if (matched) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func numMatchingSubseq(s string, words []string) int {
    pos := make([][]int, 26)
    for i := 0; i < len(s); i++ {
        pos[s[i]-'a'] = append(pos[s[i]-'a'], i)
    }

    res := 0
    for _, w := range words {
        prev := -1
        matched := true
        for k := 0; k < len(w); k++ {
            lst := pos[w[k]-'a']
            lo, hi := 0, len(lst)
            for lo < hi {
                mid := (lo + hi) / 2
                if lst[mid] > prev {
                    hi = mid
                } else {
                    lo = mid + 1
                }
            }
            if lo == len(lst) {
                matched = false
                break
            }
            prev = lst[lo]
        }
        if matched {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numMatchingSubseq(s: String, words: Array<String>): Int {
        val pos = Array(26) { mutableListOf<Int>() }
        for (i in s.indices) {
            pos[s[i] - 'a'].add(i)
        }

        var res = 0
        for (w in words) {
            var prev = -1
            var matched = true
            for (c in w) {
                val lst = pos[c - 'a']
                var lo = 0
                var hi = lst.size
                while (lo < hi) {
                    val mid = (lo + hi) / 2
                    if (lst[mid] > prev) {
                        hi = mid
                    } else {
                        lo = mid + 1
                    }
                }
                if (lo == lst.size) {
                    matched = false
                    break
                }
                prev = lst[lo]
            }
            if (matched) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numMatchingSubseq(_ s: String, _ words: [String]) -> Int {
        var pos = [[Int]](repeating: [], count: 26)
        for (i, c) in s.utf8.enumerated() {
            pos[Int(c) - 97].append(i)
        }

        var res = 0
        for w in words {
            var prev = -1
            var matched = true
            for c in w.utf8 {
                let lst = pos[Int(c) - 97]
                var lo = 0
                var hi = lst.count
                while lo < hi {
                    let mid = (lo + hi) / 2
                    if lst[mid] > prev {
                        hi = mid
                    } else {
                        lo = mid + 1
                    }
                }
                if lo == lst.count {
                    matched = false
                    break
                }
                prev = lst[lo]
            }
            if matched {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_matching_subseq(s: String, words: Vec<String>) -> i32 {
        let mut pos: Vec<Vec<i32>> = vec![Vec::new(); 26];
        for (i, &c) in s.as_bytes().iter().enumerate() {
            pos[(c - b'a') as usize].push(i as i32);
        }

        let mut res = 0;
        for w in &words {
            let mut prev = -1;
            let mut matched = true;
            for &c in w.as_bytes() {
                let lst = &pos[(c - b'a') as usize];
                let j = lst.partition_point(|&x| x <= prev);
                if j == lst.len() {
                    matched = false;
                    break;
                }
                prev = lst[j];
            }
            if matched {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s: string, words: string[]): number {
        const pos: number[][] = Array.from({ length: 26 }, () => []);
        for (let i = 0; i < s.length; i++) {
            pos[s.charCodeAt(i) - 97].push(i);
        }

        let res = 0;
        for (const w of words) {
            let prev = -1;
            let matched = true;
            for (let k = 0; k < w.length; k++) {
                const lst = pos[w.charCodeAt(k) - 97];
                let lo = 0;
                let hi = lst.length;
                while (lo < hi) {
                    const mid = (lo + hi) >> 1;
                    if (lst[mid] > prev) {
                        hi = mid;
                    } else {
                        lo = mid + 1;
                    }
                }
                if (lo === lst.length) {
                    matched = false;
                    break;
                }
                prev = lst[lo];
            }
            if (matched) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `s` and $m$ is the total length of all strings in `words`.

---

## 3. Waiting Buckets (Single Pass Over `s`)

### Intuition

Rather than processing one word at a time, process `s` once and advance all words together. Each unfinished word is "waiting" for exactly one letter: the next unmatched character. Keep 26 buckets, one per letter, holding the words waiting for that letter.

When we read character `c` of `s`, every word in bucket `c` has just matched one more character. Take the whole bucket out, and for each word either count it as finished (all characters matched) or move it into the bucket of its new next letter. Each word moves at most once per character it contains, so the total work is proportional to the total word length, plus one pass over `s`.

The bucket must be emptied before reinserting, because a word may be waiting for the same letter again (such as `"aaa"`) and must not be processed twice for the same character of `s`.

### Algorithm

1. Create 26 empty buckets. Put the index of each word into the bucket of its first letter, and keep `matched[i] = 0` for each word.
2. Initialize `res = 0`.
3. For each character `c` of `s`:
    - Detach the current bucket for `c` and leave an empty bucket in its place.
    - For each word index `i` in the detached bucket, increment `matched[i]`.
        - If `matched[i]` equals the length of the word, increment `res`.
        - Otherwise append `i` to the bucket of `words[i][matched[i]]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numMatchingSubseq(self, s: str, words: List[str]) -> int:
        waiting = [[] for _ in range(26)]
        matched = [0] * len(words)
        for i, w in enumerate(words):
            waiting[ord(w[0]) - ord('a')].append(i)

        res = 0
        for c in s:
            bucket = waiting[ord(c) - ord('a')]
            waiting[ord(c) - ord('a')] = []
            for i in bucket:
                matched[i] += 1
                if matched[i] == len(words[i]):
                    res += 1
                else:
                    waiting[ord(words[i][matched[i]]) - ord('a')].append(i)

        return res
```

```java
public class Solution {
    public int numMatchingSubseq(String s, String[] words) {
        List<Integer>[] waiting = new List[26];
        for (int c = 0; c < 26; c++) {
            waiting[c] = new ArrayList<>();
        }
        int[] matched = new int[words.length];
        for (int i = 0; i < words.length; i++) {
            waiting[words[i].charAt(0) - 'a'].add(i);
        }

        int res = 0;
        for (int p = 0; p < s.length(); p++) {
            int c = s.charAt(p) - 'a';
            List<Integer> bucket = waiting[c];
            waiting[c] = new ArrayList<>();
            for (int i : bucket) {
                matched[i]++;
                if (matched[i] == words[i].length()) {
                    res++;
                } else {
                    waiting[words[i].charAt(matched[i]) - 'a'].add(i);
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numMatchingSubseq(string s, vector<string>& words) {
        vector<vector<int>> waiting(26);
        vector<int> matched(words.size(), 0);
        for (int i = 0; i < (int)words.size(); i++) {
            waiting[words[i][0] - 'a'].push_back(i);
        }

        int res = 0;
        for (char ch : s) {
            int c = ch - 'a';
            vector<int> bucket;
            bucket.swap(waiting[c]);
            for (int i : bucket) {
                matched[i]++;
                if (matched[i] == (int)words[i].size()) {
                    res++;
                } else {
                    waiting[words[i][matched[i]] - 'a'].push_back(i);
                }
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
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s, words) {
        const waiting = Array.from({ length: 26 }, () => []);
        const matched = new Array(words.length).fill(0);
        for (let i = 0; i < words.length; i++) {
            waiting[words[i].charCodeAt(0) - 97].push(i);
        }

        let res = 0;
        for (let p = 0; p < s.length; p++) {
            const c = s.charCodeAt(p) - 97;
            const bucket = waiting[c];
            waiting[c] = [];
            for (const i of bucket) {
                matched[i]++;
                if (matched[i] === words[i].length) {
                    res++;
                } else {
                    waiting[words[i].charCodeAt(matched[i]) - 97].push(i);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumMatchingSubseq(string s, string[] words) {
        List<int>[] waiting = new List<int>[26];
        for (int c = 0; c < 26; c++) {
            waiting[c] = new List<int>();
        }
        int[] matched = new int[words.Length];
        for (int i = 0; i < words.Length; i++) {
            waiting[words[i][0] - 'a'].Add(i);
        }

        int res = 0;
        foreach (char ch in s) {
            int c = ch - 'a';
            List<int> bucket = waiting[c];
            waiting[c] = new List<int>();
            foreach (int i in bucket) {
                matched[i]++;
                if (matched[i] == words[i].Length) {
                    res++;
                } else {
                    waiting[words[i][matched[i]] - 'a'].Add(i);
                }
            }
        }

        return res;
    }
}
```

```go
func numMatchingSubseq(s string, words []string) int {
    waiting := make([][]int, 26)
    matched := make([]int, len(words))
    for i, w := range words {
        waiting[w[0]-'a'] = append(waiting[w[0]-'a'], i)
    }

    res := 0
    for p := 0; p < len(s); p++ {
        c := s[p] - 'a'
        bucket := waiting[c]
        waiting[c] = nil
        for _, i := range bucket {
            matched[i]++
            if matched[i] == len(words[i]) {
                res++
            } else {
                next := words[i][matched[i]] - 'a'
                waiting[next] = append(waiting[next], i)
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numMatchingSubseq(s: String, words: Array<String>): Int {
        val waiting = Array(26) { mutableListOf<Int>() }
        val matched = IntArray(words.size)
        for (i in words.indices) {
            waiting[words[i][0] - 'a'].add(i)
        }

        var res = 0
        for (ch in s) {
            val c = ch - 'a'
            val bucket = waiting[c]
            waiting[c] = mutableListOf()
            for (i in bucket) {
                matched[i]++
                if (matched[i] == words[i].length) {
                    res++
                } else {
                    waiting[words[i][matched[i]] - 'a'].add(i)
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numMatchingSubseq(_ s: String, _ words: [String]) -> Int {
        let ws = words.map { Array($0.utf8) }
        var waiting = [[Int]](repeating: [], count: 26)
        var matched = [Int](repeating: 0, count: ws.count)
        for i in 0..<ws.count {
            waiting[Int(ws[i][0]) - 97].append(i)
        }

        var res = 0
        for ch in s.utf8 {
            let c = Int(ch) - 97
            let bucket = waiting[c]
            waiting[c] = []
            for i in bucket {
                matched[i] += 1
                if matched[i] == ws[i].count {
                    res += 1
                } else {
                    waiting[Int(ws[i][matched[i]]) - 97].append(i)
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_matching_subseq(s: String, words: Vec<String>) -> i32 {
        let ws: Vec<&[u8]> = words.iter().map(|w| w.as_bytes()).collect();
        let mut waiting: Vec<Vec<usize>> = vec![Vec::new(); 26];
        let mut matched = vec![0usize; ws.len()];
        for (i, w) in ws.iter().enumerate() {
            waiting[(w[0] - b'a') as usize].push(i);
        }

        let mut res = 0;
        for &ch in s.as_bytes() {
            let c = (ch - b'a') as usize;
            let bucket = std::mem::take(&mut waiting[c]);
            for i in bucket {
                matched[i] += 1;
                if matched[i] == ws[i].len() {
                    res += 1;
                } else {
                    waiting[(ws[i][matched[i]] - b'a') as usize].push(i);
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @param {string[]} words
     * @return {number}
     */
    numMatchingSubseq(s: string, words: string[]): number {
        const waiting: number[][] = Array.from({ length: 26 }, () => []);
        const matched: number[] = new Array(words.length).fill(0);
        for (let i = 0; i < words.length; i++) {
            waiting[words[i].charCodeAt(0) - 97].push(i);
        }

        let res = 0;
        for (let p = 0; p < s.length; p++) {
            const c = s.charCodeAt(p) - 97;
            const bucket = waiting[c];
            waiting[c] = [];
            for (const i of bucket) {
                matched[i]++;
                if (matched[i] === words[i].length) {
                    res++;
                } else {
                    waiting[words[i].charCodeAt(matched[i]) - 97].push(i);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(w)$

> Where $n$ is the length of `s`, $m$ is the total length of all strings in `words`, and $w$ is the number of strings in `words`.

---

## Common Pitfalls

### Forgetting That Duplicate Words Count Separately

If `words` contains the same string twice and it is a subsequence, both copies add to the answer. Deduplicating with a set (or storing results in a map keyed by the word and counting it once) undercounts unless you multiply by the frequency.

### Reusing a Character of `s` for the Same Word

In the bucket approach, a word waiting for `'a'` that is moved back into the `'a'` bucket must not be handled again for the same character of `s`. Detach the bucket before processing it, so a word consumes at most one character of `s` per step.

### Using Non-Strict Comparison in the Binary Search

When looking up the next character of a word, you need the first position strictly greater than the previous matched index. Using "greater than or equal" can match the same position of `s` twice, so `"aa"` would wrongly be a subsequence of `"a"`.
