## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps & Hash Sets** - Storing available supplies and mapping recipe names to their indices in $O(1)$ average time
- **Depth First Search (DFS) & Cycle Detection** - Detecting cycles in directed dependency graphs while memoizing results
- **Topological Sort (Kahn's Algorithm)** - Processing directed acyclic dependencies in order using in-degrees and a BFS queue

---

## 1. Iterative Simulation

### Intuition

Any recipe whose ingredients are all currently available can be crafted immediately, and once crafted, its name joins the pool of available ingredients. Because making a recipe may unlock other recipes that depend on it, we can repeatedly scan the unmade recipes and craft any that have all required ingredients available. Once a full pass over the remaining recipes makes no progress, every remaining recipe is either missing an unavailable base ingredient or trapped in a dependency cycle, so we stop.

### Algorithm

1. Initialize a hash set `available` with all strings from `supplies`, and a boolean array `made` of length `n` set to `false`.
2. Repeat while the previous pass made at least one new recipe:
   - Set `progress = false`.
   - For each recipe index `i` where `made[i]` is `false`:
     - Check whether every ingredient in `ingredients[i]` is present in `available`.
     - If so, mark `made[i] = true`, add `recipes[i]` to `available`, append `recipes[i]` to `res`, and set `progress = true`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findAllRecipes(self, recipes: List[str], ingredients: List[List[str]], supplies: List[str]) -> List[str]:
        available = set(supplies)
        n = len(recipes)
        made = [False] * n
        res = []
        progress = True

        while progress:
            progress = False
            for i in range(n):
                if made[i]:
                    continue
                if all(item in available for item in ingredients[i]):
                    made[i] = True
                    available.add(recipes[i])
                    res.append(recipes[i])
                    progress = True

        return res
```

```java
class Solution {
    public List<String> findAllRecipes(String[] recipes, List<List<String>> ingredients, String[] supplies) {
        Set<String> available = new HashSet<>(Arrays.asList(supplies));
        int n = recipes.length;
        boolean[] made = new boolean[n];
        List<String> res = new ArrayList<>();
        boolean progress = true;

        while (progress) {
            progress = false;
            for (int i = 0; i < n; i++) {
                if (made[i]) {
                    continue;
                }
                boolean canMake = true;
                for (String item : ingredients.get(i)) {
                    if (!available.contains(item)) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake) {
                    made[i] = true;
                    available.add(recipes[i]);
                    res.add(recipes[i]);
                    progress = true;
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
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_set<string> available(supplies.begin(), supplies.end());
        int n = recipes.size();
        vector<bool> made(n, false);
        vector<string> res;
        bool progress = true;

        while (progress) {
            progress = false;
            for (int i = 0; i < n; i++) {
                if (made[i]) {
                    continue;
                }
                bool canMake = true;
                for (const string& item : ingredients[i]) {
                    if (!available.count(item)) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake) {
                    made[i] = true;
                    available.insert(recipes[i]);
                    res.push_back(recipes[i]);
                    progress = true;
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
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(recipes, ingredients, supplies) {
        const available = new Set(supplies);
        const n = recipes.length;
        const made = new Array(n).fill(false);
        const res = [];
        let progress = true;

        while (progress) {
            progress = false;
            for (let i = 0; i < n; i++) {
                if (made[i]) {
                    continue;
                }
                let canMake = true;
                for (const item of ingredients[i]) {
                    if (!available.has(item)) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake) {
                    made[i] = true;
                    available.add(recipes[i]);
                    res.push(recipes[i]);
                    progress = true;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> FindAllRecipes(string[] recipes, IList<IList<string>> ingredients, string[] supplies) {
        var available = new HashSet<string>(supplies);
        int n = recipes.Length;
        bool[] made = new bool[n];
        var res = new List<string>();
        bool progress = true;

        while (progress) {
            progress = false;
            for (int i = 0; i < n; i++) {
                if (made[i]) {
                    continue;
                }
                bool canMake = true;
                foreach (string item in ingredients[i]) {
                    if (!available.Contains(item)) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake) {
                    made[i] = true;
                    available.Add(recipes[i]);
                    res.Add(recipes[i]);
                    progress = true;
                }
            }
        }

        return res;
    }
}
```

```go
func findAllRecipes(recipes []string, ingredients [][]string, supplies []string) []string {
	available := make(map[string]bool, len(supplies)+len(recipes))
	for _, s := range supplies {
		available[s] = true
	}

	n := len(recipes)
	made := make([]bool, n)
	res := []string{}
	progress := true

	for progress {
		progress = false
		for i := 0; i < n; i++ {
			if made[i] {
				continue
			}
			canMake := true
			for _, item := range ingredients[i] {
				if !available[item] {
					canMake = false
					break
				}
			}
			if canMake {
				made[i] = true
				available[recipes[i]] = true
				res = append(res, recipes[i])
				progress = true
			}
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun findAllRecipes(recipes: Array<String>, ingredients: List<List<String>>, supplies: Array<String>): List<String> {
        val available = supplies.toMutableSet()
        val n = recipes.size
        val made = BooleanArray(n)
        val res = mutableListOf<String>()
        var progress = true

        while (progress) {
            progress = false
            for (i in 0 until n) {
                if (made[i]) continue
                if (ingredients[i].all { it in available }) {
                    made[i] = true
                    available.add(recipes[i])
                    res.add(recipes[i])
                    progress = true
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findAllRecipes(_ recipes: [String], _ ingredients: [[String]], _ supplies: [String]) -> [String] {
        var available = Set(supplies)
        let n = recipes.count
        var made = Array(repeating: false, count: n)
        var res = [String]()
        var progress = true

        while progress {
            progress = false
            for i in 0..<n {
                if made[i] {
                    continue
                }
                if ingredients[i].allSatisfy({ available.contains($0) }) {
                    made[i] = true
                    available.insert(recipes[i])
                    res.append(recipes[i])
                    progress = true
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_all_recipes(recipes: Vec<String>, ingredients: Vec<Vec<String>>, supplies: Vec<String>) -> Vec<String> {
        let mut available: std::collections::HashSet<String> = supplies.into_iter().collect();
        let n = recipes.len();
        let mut made = vec![false; n];
        let mut res = Vec::new();
        let mut progress = true;

        while progress {
            progress = false;
            for i in 0..n {
                if made[i] {
                    continue;
                }
                if ingredients[i].iter().all(|item| available.contains(item)) {
                    made[i] = true;
                    available.insert(recipes[i].clone());
                    res.push(recipes[i].clone());
                    progress = true;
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
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(
        recipes: string[],
        ingredients: string[][],
        supplies: string[],
    ): string[] {
        const available = new Set<string>(supplies);
        const n = recipes.length;
        const made: boolean[] = new Array(n).fill(false);
        const res: string[] = [];
        let progress = true;

        while (progress) {
            progress = false;
            for (let i = 0; i < n; i++) {
                if (made[i]) {
                    continue;
                }
                let canMake = true;
                for (const item of ingredients[i]) {
                    if (!available.has(item)) {
                        canMake = false;
                        break;
                    }
                }
                if (canMake) {
                    made[i] = true;
                    available.add(recipes[i]);
                    res.push(recipes[i]);
                    progress = true;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot m + s)$
- Space complexity: $O(n + s)$

> Where $n$ is the number of recipes, $m$ is the total number of ingredient entries across all recipes, and $s$ is the number of initial supplies (treating each short string hash/comparison as $O(1)$ since every name has at most $10$ characters).

---

## 2. Depth First Search (Memoization & Cycle Detection)

### Intuition

We can treat each recipe as a node in a directed graph with edges pointing to the ingredients it requires. A recipe is craftable if and only if every required ingredient is either in `supplies` or is itself a craftable recipe. By memoizing results in a `canMake` map and setting `canMake[recipe] = false` before recursing into its dependencies, we both cache solved subproblems and break dependency cycles automatically: if recursion ever loops back to an active recipe on the call stack, it immediately sees `false` and unwinds.

### Algorithm

1. Initialize a map `canMake` with `canMake[s] = true` for every `s` in `supplies`.
2. Build a map `recipeIdx` mapping each `recipes[i]` to its index `i`.
3. Define `dfs(item)`:
   - If `item` is already in `canMake`, return `canMake[item]`.
   - If `item` is not in `recipeIdx`, return `false`.
   - Mark `canMake[item] = false` to guard against cycles.
   - For each `ing` in `ingredients[recipeIdx[item]]`:
     - If `dfs(ing)` returns `false`, return `false`.
   - Set `canMake[item] = true` and return `true`.
4. Return all `r` in `recipes` for which `dfs(r)` returns `true`.

::tabs-start

```python
class Solution:
    def findAllRecipes(self, recipes: List[str], ingredients: List[List[str]], supplies: List[str]) -> List[str]:
        canMake = {s: True for s in supplies}
        recipeIdx = {r: i for i, r in enumerate(recipes)}

        def dfs(item: str) -> bool:
            if item in canMake:
                return canMake[item]
            if item not in recipeIdx:
                return False

            canMake[item] = False
            for ing in ingredients[recipeIdx[item]]:
                if not dfs(ing):
                    return False

            canMake[item] = True
            return True

        return [r for r in recipes if dfs(r)]
```

```java
class Solution {
    public List<String> findAllRecipes(String[] recipes, List<List<String>> ingredients, String[] supplies) {
        Map<String, Boolean> canMake = new HashMap<>();
        for (String s : supplies) {
            canMake.put(s, true);
        }

        Map<String, Integer> recipeIdx = new HashMap<>();
        for (int i = 0; i < recipes.length; i++) {
            recipeIdx.put(recipes[i], i);
        }

        List<String> res = new ArrayList<>();
        for (String r : recipes) {
            if (dfs(r, ingredients, recipeIdx, canMake)) {
                res.add(r);
            }
        }
        return res;
    }

    private boolean dfs(
        String item,
        List<List<String>> ingredients,
        Map<String, Integer> recipeIdx,
        Map<String, Boolean> canMake
    ) {
        if (canMake.containsKey(item)) {
            return canMake.get(item);
        }
        Integer idx = recipeIdx.get(item);
        if (idx == null) {
            return false;
        }

        canMake.put(item, false);
        for (String ing : ingredients.get(idx)) {
            if (!dfs(ing, ingredients, recipeIdx, canMake)) {
                return false;
            }
        }

        canMake.put(item, true);
        return true;
    }
}
```

```cpp
class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, bool> canMake;
        for (const string& s : supplies) {
            canMake[s] = true;
        }

        unordered_map<string, int> recipeIdx;
        for (int i = 0; i < (int)recipes.size(); i++) {
            recipeIdx[recipes[i]] = i;
        }

        vector<string> res;
        for (const string& r : recipes) {
            if (dfs(r, ingredients, recipeIdx, canMake)) {
                res.push_back(r);
            }
        }
        return res;
    }

private:
    bool dfs(
        const string& item,
        const vector<vector<string>>& ingredients,
        const unordered_map<string, int>& recipeIdx,
        unordered_map<string, bool>& canMake
    ) {
        auto it = canMake.find(item);
        if (it != canMake.end()) {
            return it->second;
        }
        auto rIt = recipeIdx.find(item);
        if (rIt == recipeIdx.end()) {
            return false;
        }

        canMake[item] = false;
        for (const string& ing : ingredients[rIt->second]) {
            if (!dfs(ing, ingredients, recipeIdx, canMake)) {
                return false;
            }
        }

        canMake[item] = true;
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(recipes, ingredients, supplies) {
        const canMake = new Map();
        for (const s of supplies) {
            canMake.set(s, true);
        }

        const recipeIdx = new Map();
        for (let i = 0; i < recipes.length; i++) {
            recipeIdx.set(recipes[i], i);
        }

        const dfs = (item) => {
            if (canMake.has(item)) {
                return canMake.get(item);
            }
            if (!recipeIdx.has(item)) {
                return false;
            }

            canMake.set(item, false);
            for (const ing of ingredients[recipeIdx.get(item)]) {
                if (!dfs(ing)) {
                    return false;
                }
            }

            canMake.set(item, true);
            return true;
        };

        const res = [];
        for (const r of recipes) {
            if (dfs(r)) {
                res.push(r);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> FindAllRecipes(string[] recipes, IList<IList<string>> ingredients, string[] supplies) {
        var canMake = new Dictionary<string, bool>();
        foreach (string s in supplies) {
            canMake[s] = true;
        }

        var recipeIdx = new Dictionary<string, int>();
        for (int i = 0; i < recipes.Length; i++) {
            recipeIdx[recipes[i]] = i;
        }

        var res = new List<string>();
        foreach (string r in recipes) {
            if (Dfs(r, ingredients, recipeIdx, canMake)) {
                res.Add(r);
            }
        }
        return res;
    }

    private bool Dfs(
        string item,
        IList<IList<string>> ingredients,
        Dictionary<string, int> recipeIdx,
        Dictionary<string, bool> canMake
    ) {
        if (canMake.TryGetValue(item, out bool cached)) {
            return cached;
        }
        if (!recipeIdx.TryGetValue(item, out int idx)) {
            return false;
        }

        canMake[item] = false;
        foreach (string ing in ingredients[idx]) {
            if (!Dfs(ing, ingredients, recipeIdx, canMake)) {
                return false;
            }
        }

        canMake[item] = true;
        return true;
    }
}
```

```go
func findAllRecipes(recipes []string, ingredients [][]string, supplies []string) []string {
	canMake := make(map[string]bool, len(supplies)+len(recipes))
	for _, s := range supplies {
		canMake[s] = true
	}

	recipeIdx := make(map[string]int, len(recipes))
	for i, r := range recipes {
		recipeIdx[r] = i
	}

	var dfs func(item string) bool
	dfs = func(item string) bool {
		if val, ok := canMake[item]; ok {
			return val
		}
		idx, ok := recipeIdx[item]
		if !ok {
			return false
		}

		canMake[item] = false
		for _, ing := range ingredients[idx] {
			if !dfs(ing) {
				return false
			}
		}

		canMake[item] = true
		return true
	}

	res := []string{}
	for _, r := range recipes {
		if dfs(r) {
			res = append(res, r)
		}
	}
	return res
}
```

```kotlin
class Solution {
    fun findAllRecipes(recipes: Array<String>, ingredients: List<List<String>>, supplies: Array<String>): List<String> {
        val canMake = mutableMapOf<String, Boolean>()
        for (s in supplies) {
            canMake[s] = true
        }

        val recipeIdx = mutableMapOf<String, Int>()
        for (i in recipes.indices) {
            recipeIdx[recipes[i]] = i
        }

        fun dfs(item: String): Boolean {
            canMake[item]?.let { return it }
            val idx = recipeIdx[item] ?: return false

            canMake[item] = false
            for (ing in ingredients[idx]) {
                if (!dfs(ing)) {
                    return false
                }
            }

            canMake[item] = true
            return true
        }

        return recipes.filter { dfs(it) }
    }
}
```

```swift
class Solution {
    func findAllRecipes(_ recipes: [String], _ ingredients: [[String]], _ supplies: [String]) -> [String] {
        var canMake = [String: Bool]()
        for s in supplies {
            canMake[s] = true
        }

        var recipeIdx = [String: Int]()
        for (i, r) in recipes.enumerated() {
            recipeIdx[r] = i
        }

        func dfs(_ item: String) -> Bool {
            if let cached = canMake[item] {
                return cached
            }
            guard let idx = recipeIdx[item] else {
                return false
            }

            canMake[item] = false
            for ing in ingredients[idx] {
                if !dfs(ing) {
                    return false
                }
            }

            canMake[item] = true
            return true
        }

        var res = [String]()
        for r in recipes {
            if dfs(r) {
                res.append(r)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_all_recipes(recipes: Vec<String>, ingredients: Vec<Vec<String>>, supplies: Vec<String>) -> Vec<String> {
        let mut can_make: std::collections::HashMap<String, bool> = supplies
            .into_iter()
            .map(|s| (s, true))
            .collect();

        let recipe_idx: std::collections::HashMap<String, usize> = recipes
            .iter()
            .enumerate()
            .map(|(i, r)| (r.clone(), i))
            .collect();

        let mut res = Vec::new();
        for r in &recipes {
            if Self::dfs(r, &ingredients, &recipe_idx, &mut can_make) {
                res.push(r.clone());
            }
        }
        res
    }

    fn dfs(
        item: &str,
        ingredients: &[Vec<String>],
        recipe_idx: &std::collections::HashMap<String, usize>,
        can_make: &mut std::collections::HashMap<String, bool>,
    ) -> bool {
        if let Some(&cached) = can_make.get(item) {
            return cached;
        }
        let Some(&idx) = recipe_idx.get(item) else {
            return false;
        };

        can_make.insert(item.to_string(), false);
        for ing in &ingredients[idx] {
            if !Self::dfs(ing, ingredients, recipe_idx, can_make) {
                return false;
            }
        }

        can_make.insert(item.to_string(), true);
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(
        recipes: string[],
        ingredients: string[][],
        supplies: string[],
    ): string[] {
        const canMake = new Map<string, boolean>();
        for (const s of supplies) {
            canMake.set(s, true);
        }

        const recipeIdx = new Map<string, number>();
        for (let i = 0; i < recipes.length; i++) {
            recipeIdx.set(recipes[i], i);
        }

        const dfs = (item: string): boolean => {
            if (canMake.has(item)) {
                return canMake.get(item)!;
            }
            const idx = recipeIdx.get(item);
            if (idx === undefined) {
                return false;
            }

            canMake.set(item, false);
            for (const ing of ingredients[idx]) {
                if (!dfs(ing)) {
                    return false;
                }
            }

            canMake.set(item, true);
            return true;
        };

        const res: string[] = [];
        for (const r of recipes) {
            if (dfs(r)) {
                res.push(r);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m + s)$
- Space complexity: $O(n + s)$

> Where $n$ is the number of recipes, $m$ is the total number of ingredient entries across all recipes, and $s$ is the number of initial supplies.

---

## 3. Topological Sort (Kahn's Algorithm)

### Intuition

Instead of checking dependencies top-down, reverse the perspective: direct an edge from each required ingredient to every recipe that needs it. Each recipe starts with an `inDegree` equal to the number of ingredients it requires. Start a BFS queue with all initially available `supplies`. Whenever an available item is popped, decrement the `inDegree` of every recipe waiting on it. As soon as a recipe's `inDegree` reaches `0`, all of its requirements are satisfied, so we record it in the answer and push it into the queue to unlock downstream recipes.

### Algorithm

1. Build a map `adj` from each ingredient string to the list of recipe indices that require it, and initialize `inDegree[i] = ingredients[i].length` for each recipe `i`.
2. Push all initial `supplies` into a queue.
3. While the queue is not empty:
   - Pop an available `item`.
   - For each recipe index `i` waiting on `item`:
     - Decrement `inDegree[i]`.
     - If `inDegree[i] == 0`, add `recipes[i]` to `res` and enqueue `recipes[i]`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def findAllRecipes(self, recipes: List[str], ingredients: List[List[str]], supplies: List[str]) -> List[str]:
        adj = {}
        inDegree = [0] * len(recipes)

        for i, reqs in enumerate(ingredients):
            inDegree[i] = len(reqs)
            for item in reqs:
                if item not in adj:
                    adj[item] = []
                adj[item].append(i)

        queue = list(supplies)
        res = []
        head = 0

        while head < len(queue):
            item = queue[head]
            head += 1
            for i in adj.get(item, ()):
                inDegree[i] -= 1
                if inDegree[i] == 0:
                    res.append(recipes[i])
                    queue.append(recipes[i])

        return res
```

```java
class Solution {
    public List<String> findAllRecipes(String[] recipes, List<List<String>> ingredients, String[] supplies) {
        Map<String, List<Integer>> adj = new HashMap<>();
        int[] inDegree = new int[recipes.length];

        for (int i = 0; i < recipes.length; i++) {
            inDegree[i] = ingredients.get(i).size();
            for (String item : ingredients.get(i)) {
                adj.computeIfAbsent(item, k -> new ArrayList<>()).add(i);
            }
        }

        Queue<String> queue = new ArrayDeque<>(Arrays.asList(supplies));
        List<String> res = new ArrayList<>();

        while (!queue.isEmpty()) {
            String item = queue.poll();
            for (int i : adj.getOrDefault(item, Collections.emptyList())) {
                inDegree[i]--;
                if (inDegree[i] == 0) {
                    res.add(recipes[i]);
                    queue.offer(recipes[i]);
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
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, vector<int>> adj;
        vector<int> inDegree(recipes.size());

        for (int i = 0; i < (int)recipes.size(); i++) {
            inDegree[i] = ingredients[i].size();
            for (const string& item : ingredients[i]) {
                adj[item].push_back(i);
            }
        }

        queue<string> q;
        for (const string& s : supplies) {
            q.push(s);
        }

        vector<string> res;
        while (!q.empty()) {
            string item = q.front();
            q.pop();
            auto it = adj.find(item);
            if (it == adj.end()) {
                continue;
            }
            for (int i : it->second) {
                if (--inDegree[i] == 0) {
                    res.push_back(recipes[i]);
                    q.push(recipes[i]);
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
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(recipes, ingredients, supplies) {
        const adj = new Map();
        const inDegree = new Array(recipes.length);

        for (let i = 0; i < recipes.length; i++) {
            inDegree[i] = ingredients[i].length;
            for (const item of ingredients[i]) {
                if (!adj.has(item)) {
                    adj.set(item, []);
                }
                adj.get(item).push(i);
            }
        }

        const queue = [...supplies];
        const res = [];

        for (let head = 0; head < queue.length; head++) {
            const item = queue[head];
            const waiting = adj.get(item);
            if (!waiting) {
                continue;
            }
            for (const i of waiting) {
                inDegree[i]--;
                if (inDegree[i] === 0) {
                    res.push(recipes[i]);
                    queue.push(recipes[i]);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<string> FindAllRecipes(string[] recipes, IList<IList<string>> ingredients, string[] supplies) {
        var adj = new Dictionary<string, List<int>>();
        int[] inDegree = new int[recipes.Length];

        for (int i = 0; i < recipes.Length; i++) {
            inDegree[i] = ingredients[i].Count;
            foreach (string item in ingredients[i]) {
                if (!adj.ContainsKey(item)) {
                    adj[item] = new List<int>();
                }
                adj[item].Add(i);
            }
        }

        var queue = new Queue<string>(supplies);
        var res = new List<string>();

        while (queue.Count > 0) {
            string item = queue.Dequeue();
            if (!adj.TryGetValue(item, out var waiting)) {
                continue;
            }
            foreach (int i in waiting) {
                inDegree[i]--;
                if (inDegree[i] == 0) {
                    res.Add(recipes[i]);
                    queue.Enqueue(recipes[i]);
                }
            }
        }

        return res;
    }
}
```

```go
func findAllRecipes(recipes []string, ingredients [][]string, supplies []string) []string {
	adj := make(map[string][]int)
	inDegree := make([]int, len(recipes))

	for i, reqs := range ingredients {
		inDegree[i] = len(reqs)
		for _, item := range reqs {
			adj[item] = append(adj[item], i)
		}
	}

	queue := append([]string(nil), supplies...)
	res := []string{}

	for head := 0; head < len(queue); head++ {
		item := queue[head]
		for _, i := range adj[item] {
			inDegree[i]--
			if inDegree[i] == 0 {
				res = append(res, recipes[i])
				queue = append(queue, recipes[i])
			}
		}
	}

	return res
}
```

```kotlin
class Solution {
    fun findAllRecipes(recipes: Array<String>, ingredients: List<List<String>>, supplies: Array<String>): List<String> {
        val adj = mutableMapOf<String, MutableList<Int>>()
        val inDegree = IntArray(recipes.size)

        for (i in recipes.indices) {
            inDegree[i] = ingredients[i].size
            for (item in ingredients[i]) {
                adj.getOrPut(item) { mutableListOf() }.add(i)
            }
        }

        val queue = supplies.toMutableList()
        val res = mutableListOf<String>()
        var head = 0

        while (head < queue.size) {
            val item = queue[head++]
            for (i in adj[item] ?: continue) {
                inDegree[i]--
                if (inDegree[i] == 0) {
                    res.add(recipes[i])
                    queue.add(recipes[i])
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findAllRecipes(_ recipes: [String], _ ingredients: [[String]], _ supplies: [String]) -> [String] {
        var adj = [String: [Int]]()
        var inDegree = Array(repeating: 0, count: recipes.count)

        for i in recipes.indices {
            inDegree[i] = ingredients[i].count
            for item in ingredients[i] {
                adj[item, default: []].append(i)
            }
        }

        var queue = supplies
        var res = [String]()
        var head = 0

        while head < queue.count {
            let item = queue[head]
            head += 1
            for i in adj[item] ?? [] {
                inDegree[i] -= 1
                if inDegree[i] == 0 {
                    res.append(recipes[i])
                    queue.append(recipes[i])
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_all_recipes(recipes: Vec<String>, ingredients: Vec<Vec<String>>, supplies: Vec<String>) -> Vec<String> {
        let mut adj: std::collections::HashMap<String, Vec<usize>> = std::collections::HashMap::new();
        let mut in_degree: Vec<usize> = ingredients.iter().map(|reqs| reqs.len()).collect();

        for (i, reqs) in ingredients.iter().enumerate() {
            for item in reqs {
                adj.entry(item.clone()).or_default().push(i);
            }
        }

        let mut queue = supplies;
        let mut res = Vec::new();
        let mut head = 0;

        while head < queue.len() {
            let item = queue[head].clone();
            head += 1;
            if let Some(waiting) = adj.get(&item) {
                for &i in waiting {
                    in_degree[i] -= 1;
                    if in_degree[i] == 0 {
                        res.push(recipes[i].clone());
                        queue.push(recipes[i].clone());
                    }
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
     * @param {string[]} recipes
     * @param {string[][]} ingredients
     * @param {string[]} supplies
     * @return {string[]}
     */
    findAllRecipes(
        recipes: string[],
        ingredients: string[][],
        supplies: string[],
    ): string[] {
        const adj = new Map<string, number[]>();
        const inDegree: number[] = new Array(recipes.length);

        for (let i = 0; i < recipes.length; i++) {
            inDegree[i] = ingredients[i].length;
            for (const item of ingredients[i]) {
                if (!adj.has(item)) {
                    adj.set(item, []);
                }
                adj.get(item)!.push(i);
            }
        }

        const queue: string[] = [...supplies];
        const res: string[] = [];

        for (let head = 0; head < queue.length; head++) {
            const item = queue[head];
            const waiting = adj.get(item);
            if (!waiting) {
                continue;
            }
            for (const i of waiting) {
                inDegree[i]--;
                if (inDegree[i] === 0) {
                    res.push(recipes[i]);
                    queue.push(recipes[i]);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m + s)$
- Space complexity: $O(n + m + s)$

> Where $n$ is the number of recipes, $m$ is the total number of ingredient entries across all recipes, and $s$ is the number of initial supplies.

---

## Common Pitfalls

### Infinite Recursion on Dependency Cycles

Recipes can depend on each other in a cycle (such as `alpha` needing `beta` and `beta` needing `alpha`, or a recipe listing itself). In a DFS approach, forgetting to mark a recipe as currently visiting (or tentatively `false`) before recursing on its ingredients causes infinite recursion and a stack overflow.

### Treating Recipes Only as Base Outputs

A newly crafted recipe becomes available as an ingredient for other recipes. In Kahn's algorithm, forgetting to enqueue `recipes[i]` when `inDegree[i]` drops to `0` misses multi-step chains where recipe B depends on recipe A.

### Re-Adding Supplies to the Result

In topological sort, `supplies` are pushed into the same queue as newly crafted recipes so they can decrement downstream in-degrees. Make sure to append only `recipes[i]` to the result list when its in-degree reaches `0`, never the initial `supplies`.
