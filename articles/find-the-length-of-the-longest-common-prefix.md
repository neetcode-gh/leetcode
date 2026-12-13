## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation and Integer Division** - Comparing decimal prefixes can be done character-by-character on strings or numerically by repeatedly dividing by `10`.
- **Hash Sets** - Storing all prefixes from one array in a hash set enables $O(1)$ membership checks for every prefix of the second array.
- **Trie (Prefix Tree)** - A 10-way digit trie stores shared decimal prefixes compactly and finds the longest matching prefix for a query number in $O(d)$ time.

---

## 1. Brute Force

### Intuition

To compare decimal digits from left to right, we can convert the numbers into strings and inspect every pair consisting of one element from `arr1` and one from `arr2`. For each pair, we advance a pointer `k` while the characters at position `k` match, and track the largest `k` seen across all pairs. Pre-converting `arr2` to strings avoids repeating those conversions inside the inner loop.

### Algorithm

1. Convert every integer in `arr2` into its string representation and store the results in `strs2`.
2. Initialize `res = 0`.
3. For each integer `a` in `arr1`:
   - Convert `a` to string `s1`.
   - For each string `s2` in `strs2`:
     - Count the number of matching leading characters `k` starting from index `0` until reaching the end of either string or a mismatch.
     - Update `res = max(res, k)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonPrefix(self, arr1: List[int], arr2: List[int]) -> int:
        strs2 = [str(b) for b in arr2]
        res = 0
        for a in arr1:
            s1 = str(a)
            for s2 in strs2:
                k = 0
                while k < min(len(s1), len(s2)) and s1[k] == s2[k]:
                    k += 1
                res = max(res, k)
        return res
```

```java
public class Solution {
    public int longestCommonPrefix(int[] arr1, int[] arr2) {
        String[] strs2 = new String[arr2.length];
        for (int i = 0; i < arr2.length; i++) {
            strs2[i] = String.valueOf(arr2[i]);
        }

        int res = 0;
        for (int a : arr1) {
            String s1 = String.valueOf(a);
            for (String s2 : strs2) {
                int k = 0;
                while (k < Math.min(s1.length(), s2.length()) && s1.charAt(k) == s2.charAt(k)) {
                    k++;
                }
                res = Math.max(res, k);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        vector<string> strs2;
        for (int b : arr2) {
            strs2.push_back(to_string(b));
        }

        int res = 0;
        for (int a : arr1) {
            string s1 = to_string(a);
            for (string& s2 : strs2) {
                int k = 0;
                while (k < min(s1.size(), s2.size()) && s1[k] == s2[k]) {
                    k++;
                }
                res = max(res, k);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1, arr2) {
        const strs2 = arr2.map(String);
        let res = 0;
        for (const a of arr1) {
            const s1 = String(a);
            for (const s2 of strs2) {
                let k = 0;
                while (k < Math.min(s1.length, s2.length) && s1[k] === s2[k]) {
                    k++;
                }
                res = Math.max(res, k);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestCommonPrefix(int[] arr1, int[] arr2) {
        string[] strs2 = new string[arr2.Length];
        for (int i = 0; i < arr2.Length; i++) {
            strs2[i] = arr2[i].ToString();
        }

        int res = 0;
        foreach (int a in arr1) {
            string s1 = a.ToString();
            foreach (string s2 in strs2) {
                int k = 0;
                while (k < Math.Min(s1.Length, s2.Length) && s1[k] == s2[k]) {
                    k++;
                }
                res = Math.Max(res, k);
            }
        }
        return res;
    }
}
```

```go
func longestCommonPrefix(arr1 []int, arr2 []int) int {
    strs2 := make([]string, len(arr2))
    for i, b := range arr2 {
        strs2[i] = strconv.Itoa(b)
    }

    res := 0
    for _, a := range arr1 {
        s1 := strconv.Itoa(a)
        for _, s2 := range strs2 {
            k := 0
            for k < min(len(s1), len(s2)) && s1[k] == s2[k] {
                k++
            }
            res = max(res, k)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonPrefix(arr1: IntArray, arr2: IntArray): Int {
        val strs2 = arr2.map { it.toString() }
        var res = 0
        for (a in arr1) {
            val s1 = a.toString()
            for (s2 in strs2) {
                var k = 0
                while (k < minOf(s1.length, s2.length) && s1[k] == s2[k]) {
                    k++
                }
                res = maxOf(res, k)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func longestCommonPrefix(_ arr1: [Int], _ arr2: [Int]) -> Int {
        let strs2 = arr2.map { Array(String($0)) }
        var res = 0
        for a in arr1 {
            let s1 = Array(String(a))
            for s2 in strs2 {
                var k = 0
                while k < min(s1.count, s2.count) && s1[k] == s2[k] {
                    k += 1
                }
                res = max(res, k)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn longest_common_prefix(arr1: Vec<i32>, arr2: Vec<i32>) -> i32 {
        let strs2: Vec<String> = arr2.iter().map(|b| b.to_string()).collect();
        let mut res = 0;
        for a in &arr1 {
            let s1 = a.to_string();
            let s1 = s1.as_bytes();
            for s2 in &strs2 {
                let s2 = s2.as_bytes();
                let mut k = 0;
                while k < s1.len().min(s2.len()) && s1[k] == s2[k] {
                    k += 1;
                }
                res = res.max(k);
            }
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1: number[], arr2: number[]): number {
        const strs2 = arr2.map(String);
        let res = 0;
        for (const a of arr1) {
            const s1 = String(a);
            for (const s2 of strs2) {
                let k = 0;
                while (k < Math.min(s1.length, s2.length) && s1[k] === s2[k]) {
                    k++;
                }
                res = Math.max(res, k);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m * d)$
- Space complexity: $O(m * d)$

> Where $n$ is the length of $arr1$, $m$ is the length of $arr2$, and $d$ is the maximum number of digits in any number ($d \le 9$).

---

## 2. Hash Set

### Intuition

Every positive integer has at most $d \le 9$ decimal prefixes, obtained by repeatedly stripping its last digit via integer division by `10`. If we insert all numeric prefixes of every number in `arr1` into a hash set, we can then check each number in `arr2` from longest prefix to shortest by dividing by `10` until we hit a prefix present in the set. The first match for a number in `arr2` is automatically its longest common prefix with any element of `arr1`.

### Algorithm

1. Initialize an empty hash set `prefixes`.
2. For each `num` in `arr1`:
   - While `num > 0`, add `num` to `prefixes` and update `num = num // 10`.
3. Initialize `res = 0`.
4. For each `num` in `arr2`:
   - While `num > 0` and `num` is not in `prefixes`, update `num = num // 10`.
   - If `num > 0`, update `res` with the maximum of `res` and the number of digits in `num`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def longestCommonPrefix(self, arr1: List[int], arr2: List[int]) -> int:
        prefixes = set()
        for num in arr1:
            while num > 0:
                prefixes.add(num)
                num //= 10

        res = 0
        for num in arr2:
            while num > 0 and num not in prefixes:
                num //= 10
            if num > 0:
                res = max(res, len(str(num)))
        return res
```

```java
public class Solution {
    public int longestCommonPrefix(int[] arr1, int[] arr2) {
        Set<Integer> prefixes = new HashSet<>();
        for (int num : arr1) {
            while (num > 0) {
                prefixes.add(num);
                num /= 10;
            }
        }

        int res = 0;
        for (int num : arr2) {
            while (num > 0 && !prefixes.contains(num)) {
                num /= 10;
            }
            if (num > 0) {
                res = Math.max(res, String.valueOf(num).length());
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        unordered_set<int> prefixes;
        for (int num : arr1) {
            while (num > 0) {
                prefixes.insert(num);
                num /= 10;
            }
        }

        int res = 0;
        for (int num : arr2) {
            while (num > 0 && !prefixes.count(num)) {
                num /= 10;
            }
            if (num > 0) {
                res = max(res, (int)to_string(num).size());
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1, arr2) {
        const prefixes = new Set();
        for (let num of arr1) {
            while (num > 0) {
                prefixes.add(num);
                num = Math.floor(num / 10);
            }
        }

        let res = 0;
        for (let num of arr2) {
            while (num > 0 && !prefixes.has(num)) {
                num = Math.floor(num / 10);
            }
            if (num > 0) {
                res = Math.max(res, String(num).length);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int LongestCommonPrefix(int[] arr1, int[] arr2) {
        var prefixes = new HashSet<int>();
        foreach (int a in arr1) {
            int num = a;
            while (num > 0) {
                prefixes.Add(num);
                num /= 10;
            }
        }

        int res = 0;
        foreach (int b in arr2) {
            int num = b;
            while (num > 0 && !prefixes.Contains(num)) {
                num /= 10;
            }
            if (num > 0) {
                res = Math.Max(res, num.ToString().Length);
            }
        }
        return res;
    }
}
```

```go
func longestCommonPrefix(arr1 []int, arr2 []int) int {
    prefixes := make(map[int]bool)
    for _, num := range arr1 {
        for num > 0 {
            prefixes[num] = true
            num /= 10
        }
    }

    res := 0
    for _, num := range arr2 {
        for num > 0 && !prefixes[num] {
            num /= 10
        }
        if num > 0 {
            res = max(res, len(strconv.Itoa(num)))
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun longestCommonPrefix(arr1: IntArray, arr2: IntArray): Int {
        val prefixes = HashSet<Int>()
        for (a in arr1) {
            var num = a
            while (num > 0) {
                prefixes.add(num)
                num /= 10
            }
        }

        var res = 0
        for (b in arr2) {
            var num = b
            while (num > 0 && num !in prefixes) {
                num /= 10
            }
            if (num > 0) {
                res = maxOf(res, num.toString().length)
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func longestCommonPrefix(_ arr1: [Int], _ arr2: [Int]) -> Int {
        var prefixes = Set<Int>()
        for a in arr1 {
            var num = a
            while num > 0 {
                prefixes.insert(num)
                num /= 10
            }
        }

        var res = 0
        for b in arr2 {
            var num = b
            while num > 0 && !prefixes.contains(num) {
                num /= 10
            }
            if num > 0 {
                res = max(res, String(num).count)
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn longest_common_prefix(arr1: Vec<i32>, arr2: Vec<i32>) -> i32 {
        let mut prefixes = HashSet::new();
        for &a in &arr1 {
            let mut num = a;
            while num > 0 {
                prefixes.insert(num);
                num /= 10;
            }
        }

        let mut res = 0;
        for &b in &arr2 {
            let mut num = b;
            while num > 0 && !prefixes.contains(&num) {
                num /= 10;
            }
            if num > 0 {
                res = res.max(num.to_string().len());
            }
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1: number[], arr2: number[]): number {
        const prefixes = new Set<number>();
        for (let num of arr1) {
            while (num > 0) {
                prefixes.add(num);
                num = Math.floor(num / 10);
            }
        }

        let res = 0;
        for (let num of arr2) {
            while (num > 0 && !prefixes.has(num)) {
                num = Math.floor(num / 10);
            }
            if (num > 0) {
                res = Math.max(res, String(num).length);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) * d)$
- Space complexity: $O(n * d)$

> Where $n$ is the length of $arr1$, $m$ is the length of $arr2$, and $d$ is the maximum number of digits in any number ($d \le 9$).

---

## 3. Trie

### Intuition

A trie (prefix tree) naturally organizes decimal strings by their shared leading digits, with each node branching on digits `'0'` through `'9'`. By inserting the string representation of every number in `arr1` into the trie, finding the longest common prefix for a number in `arr2` becomes a single walk down from the root. We advance one digit at a time and stop as soon as the next digit has no matching child node, with the number of steps taken giving the exact prefix length.

### Algorithm

1. Define a `Trie` with `insert(num)` (inserting each digit character of `num` from left to right) and `longestPrefix(num)` (walking digit by digit until a missing child is encountered and returning the matched depth).
2. Insert every number from `arr1` into the trie.
3. Initialize `res = 0`.
4. For each number in `arr2`, query `trie.longestPrefix(num)` and update `res = max(res, length)`.
5. Return `res`.

::tabs-start

```python
class TrieNode:
    def __init__(self):
        self.children = {}


class Trie:
    def __init__(self):
        self.root = TrieNode()

    def insert(self, num):
        curr = self.root
        for c in str(num):
            if c not in curr.children:
                curr.children[c] = TrieNode()
            curr = curr.children[c]

    def longestPrefix(self, num):
        curr = self.root
        length = 0
        for c in str(num):
            if c not in curr.children:
                break
            curr = curr.children[c]
            length += 1
        return length


class Solution:
    def longestCommonPrefix(self, arr1: List[int], arr2: List[int]) -> int:
        trie = Trie()
        for num in arr1:
            trie.insert(num)

        res = 0
        for num in arr2:
            res = max(res, trie.longestPrefix(num))
        return res
```

```java
class TrieNode {
    TrieNode[] children;

    TrieNode() {
        children = new TrieNode[10];
    }
}

class Trie {
    TrieNode root;

    Trie() {
        root = new TrieNode();
    }

    void insert(int num) {
        TrieNode curr = root;
        for (char c : String.valueOf(num).toCharArray()) {
            int idx = c - '0';
            if (curr.children[idx] == null) {
                curr.children[idx] = new TrieNode();
            }
            curr = curr.children[idx];
        }
    }

    int longestPrefix(int num) {
        TrieNode curr = root;
        int length = 0;
        for (char c : String.valueOf(num).toCharArray()) {
            int idx = c - '0';
            if (curr.children[idx] == null) {
                break;
            }
            curr = curr.children[idx];
            length++;
        }
        return length;
    }
}

public class Solution {
    public int longestCommonPrefix(int[] arr1, int[] arr2) {
        Trie trie = new Trie();
        for (int num : arr1) {
            trie.insert(num);
        }

        int res = 0;
        for (int num : arr2) {
            res = Math.max(res, trie.longestPrefix(num));
        }
        return res;
    }
}
```

```cpp
class TrieNode {
public:
    TrieNode* children[10];

    TrieNode() {
        for (int i = 0; i < 10; i++) {
            children[i] = nullptr;
        }
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

    void insert(int num) {
        TrieNode* curr = root;
        for (char c : to_string(num)) {
            int idx = c - '0';
            if (!curr->children[idx]) {
                curr->children[idx] = new TrieNode();
            }
            curr = curr->children[idx];
        }
    }

    int longestPrefix(int num) {
        TrieNode* curr = root;
        int length = 0;
        for (char c : to_string(num)) {
            int idx = c - '0';
            if (!curr->children[idx]) {
                break;
            }
            curr = curr->children[idx];
            length++;
        }
        return length;
    }
};

class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        Trie trie;
        for (int num : arr1) {
            trie.insert(num);
        }

        int res = 0;
        for (int num : arr2) {
            res = max(res, trie.longestPrefix(num));
        }
        return res;
    }
};
```

```javascript
class TrieNode {
    constructor() {
        this.children = {};
    }
}

class Trie {
    constructor() {
        this.root = new TrieNode();
    }

    /**
     * @param {number} num
     * @return {void}
     */
    insert(num) {
        let curr = this.root;
        for (const c of String(num)) {
            if (!curr.children[c]) {
                curr.children[c] = new TrieNode();
            }
            curr = curr.children[c];
        }
    }

    /**
     * @param {number} num
     * @return {number}
     */
    longestPrefix(num) {
        let curr = this.root;
        let length = 0;
        for (const c of String(num)) {
            if (!curr.children[c]) {
                break;
            }
            curr = curr.children[c];
            length++;
        }
        return length;
    }
}

class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1, arr2) {
        const trie = new Trie();
        for (const num of arr1) {
            trie.insert(num);
        }

        let res = 0;
        for (const num of arr2) {
            res = Math.max(res, trie.longestPrefix(num));
        }
        return res;
    }
}
```

```csharp
public class TrieNode {
    public TrieNode[] Children = new TrieNode[10];
}

public class Trie {
    public TrieNode Root = new TrieNode();

    public void Insert(int num) {
        TrieNode curr = Root;
        foreach (char c in num.ToString()) {
            int idx = c - '0';
            if (curr.Children[idx] == null) {
                curr.Children[idx] = new TrieNode();
            }
            curr = curr.Children[idx];
        }
    }

    public int LongestPrefix(int num) {
        TrieNode curr = Root;
        int length = 0;
        foreach (char c in num.ToString()) {
            int idx = c - '0';
            if (curr.Children[idx] == null) {
                break;
            }
            curr = curr.Children[idx];
            length++;
        }
        return length;
    }
}

public class Solution {
    public int LongestCommonPrefix(int[] arr1, int[] arr2) {
        Trie trie = new Trie();
        foreach (int num in arr1) {
            trie.Insert(num);
        }

        int res = 0;
        foreach (int num in arr2) {
            res = Math.Max(res, trie.LongestPrefix(num));
        }
        return res;
    }
}
```

```go
type TrieNode struct {
    children [10]*TrieNode
}

type Trie struct {
    root *TrieNode
}

func newTrie() *Trie {
    return &Trie{root: &TrieNode{}}
}

func (t *Trie) insert(num int) {
    curr := t.root
    for _, c := range strconv.Itoa(num) {
        idx := c - '0'
        if curr.children[idx] == nil {
            curr.children[idx] = &TrieNode{}
        }
        curr = curr.children[idx]
    }
}

func (t *Trie) longestPrefix(num int) int {
    curr := t.root
    length := 0
    for _, c := range strconv.Itoa(num) {
        idx := c - '0'
        if curr.children[idx] == nil {
            break
        }
        curr = curr.children[idx]
        length++
    }
    return length
}

func longestCommonPrefix(arr1 []int, arr2 []int) int {
    trie := newTrie()
    for _, num := range arr1 {
        trie.insert(num)
    }

    res := 0
    for _, num := range arr2 {
        res = max(res, trie.longestPrefix(num))
    }
    return res
}
```

```kotlin
class TrieNode {
    val children = arrayOfNulls<TrieNode>(10)
}

class Trie {
    val root = TrieNode()

    fun insert(num: Int) {
        var curr = root
        for (c in num.toString()) {
            val idx = c - '0'
            if (curr.children[idx] == null) {
                curr.children[idx] = TrieNode()
            }
            curr = curr.children[idx]!!
        }
    }

    fun longestPrefix(num: Int): Int {
        var curr = root
        var length = 0
        for (c in num.toString()) {
            val idx = c - '0'
            val next = curr.children[idx] ?: break
            curr = next
            length++
        }
        return length
    }
}

class Solution {
    fun longestCommonPrefix(arr1: IntArray, arr2: IntArray): Int {
        val trie = Trie()
        for (num in arr1) {
            trie.insert(num)
        }

        var res = 0
        for (num in arr2) {
            res = maxOf(res, trie.longestPrefix(num))
        }
        return res
    }
}
```

```swift
class TrieNode {
    var children = [Character: TrieNode]()
}

class Trie {
    let root = TrieNode()

    func insert(_ num: Int) {
        var curr = root
        for c in String(num) {
            if curr.children[c] == nil {
                curr.children[c] = TrieNode()
            }
            curr = curr.children[c]!
        }
    }

    func longestPrefix(_ num: Int) -> Int {
        var curr = root
        var length = 0
        for c in String(num) {
            guard let next = curr.children[c] else {
                break
            }
            curr = next
            length += 1
        }
        return length
    }
}

class Solution {
    func longestCommonPrefix(_ arr1: [Int], _ arr2: [Int]) -> Int {
        let trie = Trie()
        for num in arr1 {
            trie.insert(num)
        }

        var res = 0
        for num in arr2 {
            res = max(res, trie.longestPrefix(num))
        }
        return res
    }
}
```

```rust
struct TrieNode {
    children: [Option<Box<TrieNode>>; 10],
}

impl TrieNode {
    fn new() -> Self {
        TrieNode {
            children: Default::default(),
        }
    }
}

struct Trie {
    root: TrieNode,
}

impl Trie {
    fn new() -> Self {
        Trie { root: TrieNode::new() }
    }

    fn insert(&mut self, num: i32) {
        let mut curr = &mut self.root;
        for b in num.to_string().bytes() {
            let idx = (b - b'0') as usize;
            curr = curr.children[idx].get_or_insert_with(|| Box::new(TrieNode::new()));
        }
    }

    fn longest_prefix(&self, num: i32) -> i32 {
        let mut curr = &self.root;
        let mut length = 0;
        for b in num.to_string().bytes() {
            let idx = (b - b'0') as usize;
            match &curr.children[idx] {
                Some(next) => {
                    curr = next;
                    length += 1;
                }
                None => break,
            }
        }
        length
    }
}

impl Solution {
    pub fn longest_common_prefix(arr1: Vec<i32>, arr2: Vec<i32>) -> i32 {
        let mut trie = Trie::new();
        for &num in &arr1 {
            trie.insert(num);
        }

        let mut res = 0;
        for &num in &arr2 {
            res = res.max(trie.longest_prefix(num));
        }
        res
    }
}
```

```typescript
class TrieNode {
    children: { [key: string]: TrieNode };

    constructor() {
        this.children = {};
    }
}

class Trie {
    root: TrieNode;

    constructor() {
        this.root = new TrieNode();
    }

    /**
     * @param {number} num
     * @return {void}
     */
    insert(num: number): void {
        let curr = this.root;
        for (const c of String(num)) {
            if (!curr.children[c]) {
                curr.children[c] = new TrieNode();
            }
            curr = curr.children[c];
        }
    }

    /**
     * @param {number} num
     * @return {number}
     */
    longestPrefix(num: number): number {
        let curr = this.root;
        let length = 0;
        for (const c of String(num)) {
            if (!curr.children[c]) {
                break;
            }
            curr = curr.children[c];
            length++;
        }
        return length;
    }
}

class Solution {
    /**
     * @param {number[]} arr1
     * @param {number[]} arr2
     * @return {number}
     */
    longestCommonPrefix(arr1: number[], arr2: number[]): number {
        const trie = new Trie();
        for (const num of arr1) {
            trie.insert(num);
        }

        let res = 0;
        for (const num of arr2) {
            res = Math.max(res, trie.longestPrefix(num));
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n + m) * d)$
- Space complexity: $O(n * d)$

> Where $n$ is the length of $arr1$, $m$ is the length of $arr2$, and $d$ is the maximum number of digits in any number ($d \le 9$).

---

## Common Pitfalls

### Comparing Numbers Within the Same Array

The pair must consist of one number from `arr1` and one number from `arr2`. Inserting both arrays into the same hash set or trie before querying will mistakenly count common prefixes between two numbers from the same array.

### Returning the Prefix Value Instead of Its Length

In the integer hash set approach, the matched `num` is the prefix value itself (for example, `45`) rather than its length (`2`). Always convert the matched prefix to its digit count when updating `res`.

### Truncating From the Wrong End

A prefix starts at the leftmost (most significant) digit. Using `num % 10` examines trailing digits instead of prefixes; always strip from the right with `num //= 10` or iterate strings starting from index `0`.
