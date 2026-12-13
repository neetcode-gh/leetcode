## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Trees and Parent Pointers** - Representing a rooted hierarchy by mapping each node to its direct parent
- **Hash Maps and Hash Sets** - Storing child-to-parent links and checking ancestor membership in $O(1)$ average time
- **Lowest Common Ancestor (LCA)** - Finding the deepest shared ancestor of two nodes in a rooted tree

---

## 1. Ancestor Path Comparison

### Intuition

Each list in `regions` has the parent region at index `0` and its direct subregions at indices `1` onward. Because every region has at most one direct parent and the hierarchy forms a single rooted tree, mapping each subregion to its parent lets us walk upward from any region to the root.

If we collect the full path from `region1` to the root and the full path from `region2` to the root, both paths end at the overall root and share a common suffix from the lowest common ancestor up to the root. Comparing both paths from their root ends inward until they diverge gives the smallest common region.

### Algorithm

1. Build a hash map `parent` where `parent[child] = row[0]` for every `child` in `row[1:]` of each `row` in `regions`.
2. Build a helper that walks upward from a starting region using `parent` until reaching a region with no parent, returning the list of ancestors from the node to the root.
3. Compute `path1` for `region1` and `path2` for `region2`.
4. Start two indices at the ends of `path1` and `path2` (both pointing to the root). While both indices are in bounds and `path1[i] == path2[j]`, record `path1[i]` as `res` and decrement both `i` and `j`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def findSmallestRegion(self, regions: List[List[str]], region1: str, region2: str) -> str:
        parent = {}
        for row in regions:
            for i in range(1, len(row)):
                parent[row[i]] = row[0]

        def get_path(region: str) -> List[str]:
            path = []
            while True:
                path.append(region)
                if region not in parent:
                    break
                region = parent[region]
            return path

        path1 = get_path(region1)
        path2 = get_path(region2)

        i, j = len(path1) - 1, len(path2) - 1
        res = ""
        while i >= 0 and j >= 0 and path1[i] == path2[j]:
            res = path1[i]
            i -= 1
            j -= 1
        return res
```

```java
class Solution {
    public String findSmallestRegion(List<List<String>> regions, String region1, String region2) {
        Map<String, String> parent = new HashMap<>();
        for (List<String> row : regions) {
            for (int i = 1; i < row.size(); i++) {
                parent.put(row.get(i), row.get(0));
            }
        }

        List<String> path1 = getPath(region1, parent);
        List<String> path2 = getPath(region2, parent);

        int i = path1.size() - 1;
        int j = path2.size() - 1;
        String res = "";
        while (i >= 0 && j >= 0 && path1.get(i).equals(path2.get(j))) {
            res = path1.get(i);
            i--;
            j--;
        }
        return res;
    }

    private List<String> getPath(String region, Map<String, String> parent) {
        List<String> path = new ArrayList<>();
        while (region != null) {
            path.add(region);
            region = parent.get(region);
        }
        return path;
    }
}
```

```cpp
class Solution {
public:
    string findSmallestRegion(vector<vector<string>>& regions, string region1, string region2) {
        unordered_map<string, string> parent;
        for (const auto& row : regions) {
            for (int i = 1; i < (int)row.size(); i++) {
                parent[row[i]] = row[0];
            }
        }

        auto getPath = [&](string cur) {
            vector<string> path;
            while (true) {
                path.push_back(cur);
                auto it = parent.find(cur);
                if (it == parent.end()) {
                    break;
                }
                cur = it->second;
            }
            return path;
        };

        vector<string> path1 = getPath(region1);
        vector<string> path2 = getPath(region2);

        int i = (int)path1.size() - 1;
        int j = (int)path2.size() - 1;
        string res;
        while (i >= 0 && j >= 0 && path1[i] == path2[j]) {
            res = path1[i];
            i--;
            j--;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(regions, region1, region2) {
        const parent = new Map();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        const getPath = (cur) => {
            const path = [];
            while (true) {
                path.push(cur);
                if (!parent.has(cur)) {
                    break;
                }
                cur = parent.get(cur);
            }
            return path;
        };

        const path1 = getPath(region1);
        const path2 = getPath(region2);

        let i = path1.length - 1;
        let j = path2.length - 1;
        let res = '';
        while (i >= 0 && j >= 0 && path1[i] === path2[j]) {
            res = path1[i];
            i--;
            j--;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public string FindSmallestRegion(IList<IList<string>> regions, string region1, string region2) {
        var parent = new Dictionary<string, string>();
        foreach (var row in regions) {
            for (int k = 1; k < row.Count; k++) {
                parent[row[k]] = row[0];
            }
        }

        var path1 = GetPath(region1, parent);
        var path2 = GetPath(region2, parent);

        int i = path1.Count - 1;
        int j = path2.Count - 1;
        string res = "";
        while (i >= 0 && j >= 0 && path1[i] == path2[j]) {
            res = path1[i];
            i--;
            j--;
        }
        return res;
    }

    private List<string> GetPath(string cur, Dictionary<string, string> parent) {
        var path = new List<string>();
        while (true) {
            path.Add(cur);
            if (!parent.TryGetValue(cur, out string p)) {
                break;
            }
            cur = p;
        }
        return path;
    }
}
```

```go
func findSmallestRegion(regions [][]string, region1 string, region2 string) string {
    parent := make(map[string]string)
    for _, row := range regions {
        for i := 1; i < len(row); i++ {
            parent[row[i]] = row[0]
        }
    }

    getPath := func(cur string) []string {
        path := []string{}
        for {
            path = append(path, cur)
            p, ok := parent[cur]
            if !ok {
                break
            }
            cur = p
        }
        return path
    }

    path1 := getPath(region1)
    path2 := getPath(region2)

    i, j := len(path1)-1, len(path2)-1
    res := ""
    for i >= 0 && j >= 0 && path1[i] == path2[j] {
        res = path1[i]
        i--
        j--
    }
    return res
}
```

```kotlin
class Solution {
    fun findSmallestRegion(regions: List<List<String>>, region1: String, region2: String): String {
        val parent = HashMap<String, String>()
        for (row in regions) {
            for (i in 1 until row.size) {
                parent[row[i]] = row[0]
            }
        }

        fun getPath(start: String): List<String> {
            val path = mutableListOf<String>()
            var cur: String? = start
            while (cur != null) {
                path.add(cur)
                cur = parent[cur]
            }
            return path
        }

        val path1 = getPath(region1)
        val path2 = getPath(region2)

        var i = path1.size - 1
        var j = path2.size - 1
        var res = ""
        while (i >= 0 && j >= 0 && path1[i] == path2[j]) {
            res = path1[i]
            i--
            j--
        }
        return res
    }
}
```

```swift
class Solution {
    func findSmallestRegion(_ regions: [[String]], _ region1: String, _ region2: String) -> String {
        var parent = [String: String]()
        for row in regions {
            for i in 1..<row.count {
                parent[row[i]] = row[0]
            }
        }

        func getPath(_ start: String) -> [String] {
            var path = [String]()
            var cur: String? = start
            while let node = cur {
                path.append(node)
                cur = parent[node]
            }
            return path
        }

        let path1 = getPath(region1)
        let path2 = getPath(region2)

        var i = path1.count - 1
        var j = path2.count - 1
        var res = ""
        while i >= 0 && j >= 0 && path1[i] == path2[j] {
            res = path1[i]
            i -= 1
            j -= 1
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_smallest_region(
        regions: Vec<Vec<String>>,
        region1: String,
        region2: String,
    ) -> String {
        let mut parent: HashMap<&str, &str> = HashMap::new();
        for row in &regions {
            for child in &row[1..] {
                parent.insert(child.as_str(), row[0].as_str());
            }
        }

        fn get_path<'a>(mut cur: &'a str, parent: &HashMap<&'a str, &'a str>) -> Vec<&'a str> {
            let mut path = Vec::new();
            loop {
                path.push(cur);
                match parent.get(cur) {
                    Some(&p) => cur = p,
                    None => break,
                }
            }
            path
        }

        let path1 = get_path(region1.as_str(), &parent);
        let path2 = get_path(region2.as_str(), &parent);

        let mut i = path1.len();
        let mut j = path2.len();
        let mut res = "";
        while i > 0 && j > 0 && path1[i - 1] == path2[j - 1] {
            res = path1[i - 1];
            i -= 1;
            j -= 1;
        }
        res.to_string()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(
        regions: string[][],
        region1: string,
        region2: string,
    ): string {
        const parent = new Map<string, string>();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        const getPath = (cur: string): string[] => {
            const path: string[] = [];
            while (true) {
                path.push(cur);
                const p = parent.get(cur);
                if (p === undefined) {
                    break;
                }
                cur = p;
            }
            return path;
        };

        const path1 = getPath(region1);
        const path2 = getPath(region2);

        let i = path1.length - 1;
        let j = path2.length - 1;
        let res = '';
        while (i >= 0 && j >= 0 && path1[i] === path2[j]) {
            res = path1[i];
            i--;
            j--;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot l)$
- Space complexity: $O(n \cdot l)$

> Where $n$ is the total number of region entries across `regions` and $l$ is the maximum length of a region name.

---

## 2. Hash Set of Ancestors

### Intuition

Instead of building both root paths and comparing them from the top down, we can walk upward from `region1` and store every visited ancestor in a hash set.

Then we climb upward from `region2` one parent at a time. The very first region we encounter that is already in the ancestor set must be the deepest (smallest) region containing both `region1` and `region2`.

### Algorithm

1. Build a hash map `parent` mapping each subregion `row[i]` ($i \ge 1$) to `row[0]`.
2. Initialize an empty hash set `ancestors`.
3. Starting at `cur = region1`, repeatedly insert `cur` into `ancestors` and advance `cur = parent[cur]` until `cur` has no parent.
4. Starting at `cur = region2`, while `cur` is not in `ancestors`, advance `cur = parent[cur]`.
5. Return `cur`.

::tabs-start

```python
class Solution:
    def findSmallestRegion(self, regions: List[List[str]], region1: str, region2: str) -> str:
        parent = {}
        for row in regions:
            for i in range(1, len(row)):
                parent[row[i]] = row[0]

        ancestors = set()
        cur = region1
        while True:
            ancestors.add(cur)
            if cur not in parent:
                break
            cur = parent[cur]

        cur = region2
        while cur not in ancestors:
            cur = parent[cur]
        return cur
```

```java
class Solution {
    public String findSmallestRegion(List<List<String>> regions, String region1, String region2) {
        Map<String, String> parent = new HashMap<>();
        for (List<String> row : regions) {
            for (int i = 1; i < row.size(); i++) {
                parent.put(row.get(i), row.get(0));
            }
        }

        Set<String> ancestors = new HashSet<>();
        String cur = region1;
        while (cur != null) {
            ancestors.add(cur);
            cur = parent.get(cur);
        }

        cur = region2;
        while (!ancestors.contains(cur)) {
            cur = parent.get(cur);
        }
        return cur;
    }
}
```

```cpp
class Solution {
public:
    string findSmallestRegion(vector<vector<string>>& regions, string region1, string region2) {
        unordered_map<string, string> parent;
        for (const auto& row : regions) {
            for (int i = 1; i < (int)row.size(); i++) {
                parent[row[i]] = row[0];
            }
        }

        unordered_set<string> ancestors;
        string cur = region1;
        while (true) {
            ancestors.insert(cur);
            auto it = parent.find(cur);
            if (it == parent.end()) {
                break;
            }
            cur = it->second;
        }

        cur = region2;
        while (!ancestors.count(cur)) {
            cur = parent[cur];
        }
        return cur;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(regions, region1, region2) {
        const parent = new Map();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        const ancestors = new Set();
        let cur = region1;
        while (true) {
            ancestors.add(cur);
            if (!parent.has(cur)) {
                break;
            }
            cur = parent.get(cur);
        }

        cur = region2;
        while (!ancestors.has(cur)) {
            cur = parent.get(cur);
        }
        return cur;
    }
}
```

```csharp
public class Solution {
    public string FindSmallestRegion(IList<IList<string>> regions, string region1, string region2) {
        var parent = new Dictionary<string, string>();
        foreach (var row in regions) {
            for (int i = 1; i < row.Count; i++) {
                parent[row[i]] = row[0];
            }
        }

        var ancestors = new HashSet<string>();
        string cur = region1;
        while (true) {
            ancestors.Add(cur);
            if (!parent.TryGetValue(cur, out string p)) {
                break;
            }
            cur = p;
        }

        cur = region2;
        while (!ancestors.Contains(cur)) {
            cur = parent[cur];
        }
        return cur;
    }
}
```

```go
func findSmallestRegion(regions [][]string, region1 string, region2 string) string {
    parent := make(map[string]string)
    for _, row := range regions {
        for i := 1; i < len(row); i++ {
            parent[row[i]] = row[0]
        }
    }

    ancestors := make(map[string]bool)
    cur := region1
    for {
        ancestors[cur] = true
        p, ok := parent[cur]
        if !ok {
            break
        }
        cur = p
    }

    cur = region2
    for !ancestors[cur] {
        cur = parent[cur]
    }
    return cur
}
```

```kotlin
class Solution {
    fun findSmallestRegion(regions: List<List<String>>, region1: String, region2: String): String {
        val parent = HashMap<String, String>()
        for (row in regions) {
            for (i in 1 until row.size) {
                parent[row[i]] = row[0]
            }
        }

        val ancestors = HashSet<String>()
        var cur: String? = region1
        while (cur != null) {
            ancestors.add(cur)
            cur = parent[cur]
        }

        var res = region2
        while (res !in ancestors) {
            res = parent[res]!!
        }
        return res
    }
}
```

```swift
class Solution {
    func findSmallestRegion(_ regions: [[String]], _ region1: String, _ region2: String) -> String {
        var parent = [String: String]()
        for row in regions {
            for i in 1..<row.count {
                parent[row[i]] = row[0]
            }
        }

        var ancestors = Set<String>()
        var cur: String? = region1
        while let node = cur {
            ancestors.insert(node)
            cur = parent[node]
        }

        var res = region2
        while !ancestors.contains(res) {
            res = parent[res]!
        }
        return res
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn find_smallest_region(
        regions: Vec<Vec<String>>,
        region1: String,
        region2: String,
    ) -> String {
        let mut parent: HashMap<&str, &str> = HashMap::new();
        for row in &regions {
            for child in &row[1..] {
                parent.insert(child.as_str(), row[0].as_str());
            }
        }

        let mut ancestors: HashSet<&str> = HashSet::new();
        let mut cur = region1.as_str();
        loop {
            ancestors.insert(cur);
            match parent.get(cur) {
                Some(&p) => cur = p,
                None => break,
            }
        }

        let mut cur = region2.as_str();
        while !ancestors.contains(cur) {
            cur = parent[cur];
        }
        cur.to_string()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(
        regions: string[][],
        region1: string,
        region2: string,
    ): string {
        const parent = new Map<string, string>();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        const ancestors = new Set<string>();
        let cur: string | undefined = region1;
        while (cur !== undefined) {
            ancestors.add(cur);
            cur = parent.get(cur);
        }

        let res = region2;
        while (!ancestors.has(res)) {
            res = parent.get(res)!;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot l)$
- Space complexity: $O(n \cdot l)$

> Where $n$ is the total number of region entries across `regions` and $l$ is the maximum length of a region name.

---

## 3. Two Pointers (Linked List Intersection)

### Intuition

Following `parent` pointers from `region1` and `region2` forms two singly linked lists that merge at the lowest common ancestor and end at the root. Just like finding the intersection of two linked lists, we do not need an extra ancestor set or path array once the `parent` map is built.

We advance two pointers `p1` and `p2` upward one step at a time. Whenever a pointer reaches the root (no parent entry), we redirect it to the other starting region (`region2` for `p1`, `region1` for `p2`). Both pointers travel the exact same total distance before reaching the lowest common ancestor, so they are guaranteed to meet there.

### Algorithm

1. Build a hash map `parent` mapping each subregion `row[i]` ($i \ge 1$) to `row[0]`.
2. Initialize `p1 = region1` and `p2 = region2`.
3. While `p1 != p2`:
    - If `p1` is in `parent`, set `p1 = parent[p1]`; otherwise set `p1 = region2`.
    - If `p2` is in `parent`, set `p2 = parent[p2]`; otherwise set `p2 = region1`.
4. Return `p1`.

::tabs-start

```python
class Solution:
    def findSmallestRegion(self, regions: List[List[str]], region1: str, region2: str) -> str:
        parent = {}
        for row in regions:
            for i in range(1, len(row)):
                parent[row[i]] = row[0]

        p1, p2 = region1, region2
        while p1 != p2:
            p1 = parent[p1] if p1 in parent else region2
            p2 = parent[p2] if p2 in parent else region1
        return p1
```

```java
class Solution {
    public String findSmallestRegion(List<List<String>> regions, String region1, String region2) {
        Map<String, String> parent = new HashMap<>();
        for (List<String> row : regions) {
            for (int i = 1; i < row.size(); i++) {
                parent.put(row.get(i), row.get(0));
            }
        }

        String p1 = region1;
        String p2 = region2;
        while (!p1.equals(p2)) {
            p1 = parent.getOrDefault(p1, region2);
            p2 = parent.getOrDefault(p2, region1);
        }
        return p1;
    }
}
```

```cpp
class Solution {
public:
    string findSmallestRegion(vector<vector<string>>& regions, string region1, string region2) {
        unordered_map<string, string> parent;
        for (const auto& row : regions) {
            for (int i = 1; i < (int)row.size(); i++) {
                parent[row[i]] = row[0];
            }
        }

        string p1 = region1;
        string p2 = region2;
        while (p1 != p2) {
            auto it1 = parent.find(p1);
            p1 = (it1 != parent.end()) ? it1->second : region2;
            auto it2 = parent.find(p2);
            p2 = (it2 != parent.end()) ? it2->second : region1;
        }
        return p1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(regions, region1, region2) {
        const parent = new Map();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        let p1 = region1;
        let p2 = region2;
        while (p1 !== p2) {
            p1 = parent.has(p1) ? parent.get(p1) : region2;
            p2 = parent.has(p2) ? parent.get(p2) : region1;
        }
        return p1;
    }
}
```

```csharp
public class Solution {
    public string FindSmallestRegion(IList<IList<string>> regions, string region1, string region2) {
        var parent = new Dictionary<string, string>();
        foreach (var row in regions) {
            for (int i = 1; i < row.Count; i++) {
                parent[row[i]] = row[0];
            }
        }

        string p1 = region1;
        string p2 = region2;
        while (p1 != p2) {
            p1 = parent.TryGetValue(p1, out string next1) ? next1 : region2;
            p2 = parent.TryGetValue(p2, out string next2) ? next2 : region1;
        }
        return p1;
    }
}
```

```go
func findSmallestRegion(regions [][]string, region1 string, region2 string) string {
    parent := make(map[string]string)
    for _, row := range regions {
        for i := 1; i < len(row); i++ {
            parent[row[i]] = row[0]
        }
    }

    p1, p2 := region1, region2
    for p1 != p2 {
        if next, ok := parent[p1]; ok {
            p1 = next
        } else {
            p1 = region2
        }
        if next, ok := parent[p2]; ok {
            p2 = next
        } else {
            p2 = region1
        }
    }
    return p1
}
```

```kotlin
class Solution {
    fun findSmallestRegion(regions: List<List<String>>, region1: String, region2: String): String {
        val parent = HashMap<String, String>()
        for (row in regions) {
            for (i in 1 until row.size) {
                parent[row[i]] = row[0]
            }
        }

        var p1 = region1
        var p2 = region2
        while (p1 != p2) {
            p1 = parent[p1] ?: region2
            p2 = parent[p2] ?: region1
        }
        return p1
    }
}
```

```swift
class Solution {
    func findSmallestRegion(_ regions: [[String]], _ region1: String, _ region2: String) -> String {
        var parent = [String: String]()
        for row in regions {
            for i in 1..<row.count {
                parent[row[i]] = row[0]
            }
        }

        var p1 = region1
        var p2 = region2
        while p1 != p2 {
            p1 = parent[p1] ?? region2
            p2 = parent[p2] ?? region1
        }
        return p1
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_smallest_region(
        regions: Vec<Vec<String>>,
        region1: String,
        region2: String,
    ) -> String {
        let mut parent: HashMap<&str, &str> = HashMap::new();
        for row in &regions {
            for child in &row[1..] {
                parent.insert(child.as_str(), row[0].as_str());
            }
        }

        let mut p1 = region1.as_str();
        let mut p2 = region2.as_str();
        while p1 != p2 {
            p1 = parent.get(p1).copied().unwrap_or(region2.as_str());
            p2 = parent.get(p2).copied().unwrap_or(region1.as_str());
        }
        p1.to_string()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[][]} regions
     * @param {string} region1
     * @param {string} region2
     * @return {string}
     */
    findSmallestRegion(
        regions: string[][],
        region1: string,
        region2: string,
    ): string {
        const parent = new Map<string, string>();
        for (const row of regions) {
            for (let i = 1; i < row.length; i++) {
                parent.set(row[i], row[0]);
            }
        }

        let p1 = region1;
        let p2 = region2;
        while (p1 !== p2) {
            p1 = parent.get(p1) ?? region2;
            p2 = parent.get(p2) ?? region1;
        }
        return p1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot l)$
- Space complexity: $O(n \cdot l)$ for the `parent` map, with $O(1)$ extra space during the ancestor search.

> Where $n$ is the total number of region entries across `regions` and $l$ is the maximum length of a region name.

---

## Common Pitfalls

### Forgetting That a Region Contains Itself

If `region1` is an ancestor of `region2` (for example, `"East"` and `"Bay"`), the answer is `region1` itself. Skipping `region1` when building the ancestor set or advancing `p1` before checking equality causes you to return the parent of `region1` instead.

### Assuming the First Row Contains the Root

The input rows in `regions` can appear in any order, so `regions[0][0]` is not guaranteed to be the root of the hierarchy. Always build the full `child -> parent` map across all rows and stop climbing only when a region is absent from `parent`.

### Using Recursion on Deep Hierarchies

With up to $10,000$ rows, the hierarchy can form a single skewed chain of depth $10,000$. Traversing top-down with naive recursion can hit stack overflow or recursion depth limits, whereas iterative upward traversal handles any tree depth safely.
