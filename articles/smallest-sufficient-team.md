## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitmasks** - Encoding a set of up to 16 skills as the bits of a single integer
- **Backtracking** - Trying to include or skip each person and undoing the choice afterward
- **Dynamic Programming (Bitmask)** - Using the set of covered skills as the state

---

## 1. Backtracking (Include or Skip Each Person)

### Intuition

First, turn each person into a bitmask: bit `b` is set if the person has the `b`-th skill of `req_skills`. A team covers a skill set simply by OR-ing the masks of its members, and it is sufficient when the OR equals `full`, the mask with every skill bit set.

The most direct idea is to decide, person by person, whether to include them. We keep the current team and the best sufficient team found so far, and record a new best whenever the team covers all skills with fewer people. Since a sufficient team is guaranteed to exist, everyone together is a valid starting answer. If the current team plus one more person can no longer be smaller than the best team, we stop exploring that branch.

### Algorithm

1. Build `masks[i]` for every person, and let `full = (1 << m) - 1` where `m = len(req_skills)`.
2. Set `best` to the list of all people.
3. Define `dfs(i, covered, team)`:
    - If `covered == full`, copy `team` into `best` when it is shorter, then return.
    - If `i == n` or `len(team) + 1 >= len(best)`, return, because no smaller sufficient team can come from this branch.
    - Include person `i`: push `i`, call `dfs(i + 1, covered | masks[i], team)`, then pop.
    - Skip person `i`: call `dfs(i + 1, covered, team)`.
4. Run `dfs(0, 0, [])` and return `best`.

::tabs-start

```python
class Solution:
    def smallestSufficientTeam(self, req_skills: List[str], people: List[List[str]]) -> List[int]:
        index = {skill: b for b, skill in enumerate(req_skills)}
        masks = [sum(1 << index[skill] for skill in person) for person in people]
        n = len(people)
        full = (1 << len(req_skills)) - 1
        best = list(range(n))

        def dfs(i, covered, team):
            nonlocal best
            if covered == full:
                if len(team) < len(best):
                    best = team[:]
                return
            if i == n or len(team) + 1 >= len(best):
                return

            team.append(i)
            dfs(i + 1, covered | masks[i], team)
            team.pop()
            dfs(i + 1, covered, team)

        dfs(0, 0, [])
        return best
```

```java
public class Solution {
    private int[] masks;
    private int full;
    private List<Integer> best;

    public int[] smallestSufficientTeam(String[] req_skills, List<List<String>> people) {
        Map<String, Integer> index = new HashMap<>();
        for (int b = 0; b < req_skills.length; b++) {
            index.put(req_skills[b], b);
        }
        int n = people.size();
        masks = new int[n];
        for (int i = 0; i < n; i++) {
            for (String skill : people.get(i)) {
                masks[i] |= 1 << index.get(skill);
            }
        }
        full = (1 << req_skills.length) - 1;
        best = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            best.add(i);
        }

        dfs(0, 0, new ArrayList<>());

        int[] res = new int[best.size()];
        for (int i = 0; i < res.length; i++) {
            res[i] = best.get(i);
        }
        return res;
    }

    private void dfs(int i, int covered, List<Integer> team) {
        if (covered == full) {
            if (team.size() < best.size()) {
                best = new ArrayList<>(team);
            }
            return;
        }
        if (i == masks.length || team.size() + 1 >= best.size()) {
            return;
        }

        team.add(i);
        dfs(i + 1, covered | masks[i], team);
        team.remove(team.size() - 1);
        dfs(i + 1, covered, team);
    }
}
```

```cpp
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        unordered_map<string, int> index;
        for (int b = 0; b < (int)req_skills.size(); b++) {
            index[req_skills[b]] = b;
        }
        int n = people.size();
        masks.assign(n, 0);
        for (int i = 0; i < n; i++) {
            for (auto& skill : people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        full = (1 << req_skills.size()) - 1;
        best.resize(n);
        for (int i = 0; i < n; i++) {
            best[i] = i;
        }

        vector<int> team;
        dfs(0, 0, team);
        return best;
    }

private:
    vector<int> masks;
    vector<int> best;
    int full;

    void dfs(int i, int covered, vector<int>& team) {
        if (covered == full) {
            if (team.size() < best.size()) {
                best = team;
            }
            return;
        }
        if (i == (int)masks.size() || team.size() + 1 >= best.size()) {
            return;
        }

        team.push_back(i);
        dfs(i + 1, covered | masks[i], team);
        team.pop_back();
        dfs(i + 1, covered, team);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills, people) {
        const index = new Map();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)), 0)
        );
        const n = people.length;
        const full = (1 << req_skills.length) - 1;
        let best = Array.from({ length: n }, (_, i) => i);

        const dfs = (i, covered, team) => {
            if (covered === full) {
                if (team.length < best.length) {
                    best = team.slice();
                }
                return;
            }
            if (i === n || team.length + 1 >= best.length) {
                return;
            }

            team.push(i);
            dfs(i + 1, covered | masks[i], team);
            team.pop();
            dfs(i + 1, covered, team);
        };

        dfs(0, 0, []);
        return best;
    }
}
```

```csharp
public class Solution {
    private int[] masks;
    private int full;
    private List<int> best;

    public int[] SmallestSufficientTeam(string[] req_skills, IList<IList<string>> people) {
        var index = new Dictionary<string, int>();
        for (int b = 0; b < req_skills.Length; b++) {
            index[req_skills[b]] = b;
        }
        int n = people.Count;
        masks = new int[n];
        for (int i = 0; i < n; i++) {
            foreach (string skill in people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        full = (1 << req_skills.Length) - 1;
        best = new List<int>();
        for (int i = 0; i < n; i++) {
            best.Add(i);
        }

        Dfs(0, 0, new List<int>());
        return best.ToArray();
    }

    private void Dfs(int i, int covered, List<int> team) {
        if (covered == full) {
            if (team.Count < best.Count) {
                best = new List<int>(team);
            }
            return;
        }
        if (i == masks.Length || team.Count + 1 >= best.Count) {
            return;
        }

        team.Add(i);
        Dfs(i + 1, covered | masks[i], team);
        team.RemoveAt(team.Count - 1);
        Dfs(i + 1, covered, team);
    }
}
```

```go
func smallestSufficientTeam(req_skills []string, people [][]string) []int {
    index := make(map[string]int)
    for b, skill := range req_skills {
        index[skill] = b
    }
    n := len(people)
    masks := make([]int, n)
    for i, person := range people {
        for _, skill := range person {
            masks[i] |= 1 << index[skill]
        }
    }
    full := (1 << len(req_skills)) - 1
    best := make([]int, n)
    for i := range best {
        best[i] = i
    }

    team := []int{}
    var dfs func(i, covered int)
    dfs = func(i, covered int) {
        if covered == full {
            if len(team) < len(best) {
                best = append([]int(nil), team...)
            }
            return
        }
        if i == n || len(team)+1 >= len(best) {
            return
        }

        team = append(team, i)
        dfs(i+1, covered|masks[i])
        team = team[:len(team)-1]
        dfs(i+1, covered)
    }

    dfs(0, 0)
    return best
}
```

```kotlin
class Solution {
    fun smallestSufficientTeam(req_skills: Array<String>, people: List<List<String>>): IntArray {
        val index = HashMap<String, Int>()
        for ((b, skill) in req_skills.withIndex()) {
            index[skill] = b
        }
        val n = people.size
        val masks = IntArray(n)
        for (i in 0 until n) {
            for (skill in people[i]) {
                masks[i] = masks[i] or (1 shl index[skill]!!)
            }
        }
        val full = (1 shl req_skills.size) - 1
        var best = IntArray(n) { it }.toMutableList()

        fun dfs(i: Int, covered: Int, team: MutableList<Int>) {
            if (covered == full) {
                if (team.size < best.size) {
                    best = team.toMutableList()
                }
                return
            }
            if (i == n || team.size + 1 >= best.size) {
                return
            }

            team.add(i)
            dfs(i + 1, covered or masks[i], team)
            team.removeAt(team.size - 1)
            dfs(i + 1, covered, team)
        }

        dfs(0, 0, mutableListOf())
        return best.toIntArray()
    }
}
```

```swift
class Solution {
    func smallestSufficientTeam(_ req_skills: [String], _ people: [[String]]) -> [Int] {
        var index = [String: Int]()
        for (b, skill) in req_skills.enumerated() {
            index[skill] = b
        }
        let n = people.count
        var masks = [Int](repeating: 0, count: n)
        for i in 0..<n {
            for skill in people[i] {
                masks[i] |= 1 << index[skill]!
            }
        }
        let full = (1 << req_skills.count) - 1
        var best = Array(0..<n)
        var team = [Int]()

        func dfs(_ i: Int, _ covered: Int) {
            if covered == full {
                if team.count < best.count {
                    best = team
                }
                return
            }
            if i == n || team.count + 1 >= best.count {
                return
            }

            team.append(i)
            dfs(i + 1, covered | masks[i])
            team.removeLast()
            dfs(i + 1, covered)
        }

        dfs(0, 0)
        return best
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn smallest_sufficient_team(req_skills: Vec<String>, people: Vec<Vec<String>>) -> Vec<i32> {
        let index: HashMap<&str, usize> = req_skills
            .iter()
            .enumerate()
            .map(|(b, skill)| (skill.as_str(), b))
            .collect();
        let masks: Vec<usize> = people
            .iter()
            .map(|person| person.iter().fold(0, |mask, skill| mask | (1 << index[skill.as_str()])))
            .collect();
        let full = (1usize << req_skills.len()) - 1;
        let mut best: Vec<i32> = (0..people.len() as i32).collect();

        Self::dfs(0, 0, full, &masks, &mut Vec::new(), &mut best);
        best
    }

    fn dfs(
        i: usize,
        covered: usize,
        full: usize,
        masks: &Vec<usize>,
        team: &mut Vec<i32>,
        best: &mut Vec<i32>,
    ) {
        if covered == full {
            if team.len() < best.len() {
                *best = team.clone();
            }
            return;
        }
        if i == masks.len() || team.len() + 1 >= best.len() {
            return;
        }

        team.push(i as i32);
        Self::dfs(i + 1, covered | masks[i], full, masks, team, best);
        team.pop();
        Self::dfs(i + 1, covered, full, masks, team, best);
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills: string[], people: string[][]): number[] {
        const index = new Map<string, number>();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks: number[] = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)!), 0)
        );
        const n = people.length;
        const full = (1 << req_skills.length) - 1;
        let best: number[] = Array.from({ length: n }, (_, i) => i);

        const dfs = (i: number, covered: number, team: number[]): void => {
            if (covered === full) {
                if (team.length < best.length) {
                    best = team.slice();
                }
                return;
            }
            if (i === n || team.length + 1 >= best.length) {
                return;
            }

            team.push(i);
            dfs(i + 1, covered | masks[i], team);
            team.pop();
            dfs(i + 1, covered, team);
        };

        dfs(0, 0, []);
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(n)$

> Where $n$ is the number of people.

---

## 2. Dynamic Programming (Top-Down Bitmask)

### Intuition

The include-or-skip search treats people in a fixed order and forgets what actually matters: which skills are already covered. Instead, make the set of covered skills the state. Let `best(covered)` be the fewest additional people needed to cover everything, starting from the skills in `covered`.

To avoid trying the same team in many orders, always pick the lowest-numbered skill that is still uncovered. Some member of the final team must have that skill, so we branch only over the people who hold it. For each such person, the new state is `covered | masks[person]`. There are at most $2^m$ states, and each tries at most `n` people.

We remember which person gave the best result at each state, so we can walk from `covered = 0` to `full` afterward and read off the team.

### Algorithm

1. Build `masks` and `full`, and for each skill `b`, the list `holders[b]` of people who have it.
2. Create `size[covered]` (initially "not computed") and `pick[covered]`.
3. Define `dfs(covered)`:
    - If `covered == full`, return `0`.
    - If `size[covered]` is already computed, return it.
    - Find `low`, the lowest skill bit not in `covered`.
    - For each person `p` in `holders[low]`, compute `1 + dfs(covered | masks[p])` and keep the smallest, remembering that person in `pick[covered]`.
4. Call `dfs(0)`, then start at `covered = 0` and repeatedly add `pick[covered]` to the team and OR in that person's mask until `covered == full`.

::tabs-start

```python
class Solution:
    def smallestSufficientTeam(self, req_skills: List[str], people: List[List[str]]) -> List[int]:
        m = len(req_skills)
        index = {skill: b for b, skill in enumerate(req_skills)}
        masks = [sum(1 << index[skill] for skill in person) for person in people]
        full = (1 << m) - 1
        holders = [[i for i, mask in enumerate(masks) if mask >> b & 1] for b in range(m)]
        size = {full: 0}
        pick = {}

        def dfs(covered):
            if covered in size:
                return size[covered]

            low = 0
            while covered >> low & 1:
                low += 1

            res = float("inf")
            for p in holders[low]:
                cur = 1 + dfs(covered | masks[p])
                if cur < res:
                    res = cur
                    pick[covered] = p

            size[covered] = res
            return res

        dfs(0)

        team = []
        covered = 0
        while covered != full:
            p = pick[covered]
            team.append(p)
            covered |= masks[p]
        return team
```

```java
public class Solution {
    private int[] masks;
    private int full;
    private List<List<Integer>> holders;
    private int[] size;
    private int[] pick;

    public int[] smallestSufficientTeam(String[] req_skills, List<List<String>> people) {
        int m = req_skills.length;
        Map<String, Integer> index = new HashMap<>();
        for (int b = 0; b < m; b++) {
            index.put(req_skills[b], b);
        }
        int n = people.size();
        masks = new int[n];
        for (int i = 0; i < n; i++) {
            for (String skill : people.get(i)) {
                masks[i] |= 1 << index.get(skill);
            }
        }
        full = (1 << m) - 1;
        holders = new ArrayList<>();
        for (int b = 0; b < m; b++) {
            holders.add(new ArrayList<>());
            for (int i = 0; i < n; i++) {
                if ((masks[i] >> b & 1) == 1) {
                    holders.get(b).add(i);
                }
            }
        }
        size = new int[full + 1];
        Arrays.fill(size, -1);
        pick = new int[full + 1];

        dfs(0);

        List<Integer> team = new ArrayList<>();
        int covered = 0;
        while (covered != full) {
            int p = pick[covered];
            team.add(p);
            covered |= masks[p];
        }
        int[] res = new int[team.size()];
        for (int i = 0; i < res.length; i++) {
            res[i] = team.get(i);
        }
        return res;
    }

    private int dfs(int covered) {
        if (covered == full) {
            return 0;
        }
        if (size[covered] != -1) {
            return size[covered];
        }

        int low = 0;
        while ((covered >> low & 1) == 1) {
            low++;
        }

        int res = Integer.MAX_VALUE;
        for (int p : holders.get(low)) {
            int cur = 1 + dfs(covered | masks[p]);
            if (cur < res) {
                res = cur;
                pick[covered] = p;
            }
        }

        size[covered] = res;
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        int m = req_skills.size();
        unordered_map<string, int> index;
        for (int b = 0; b < m; b++) {
            index[req_skills[b]] = b;
        }
        int n = people.size();
        masks.assign(n, 0);
        for (int i = 0; i < n; i++) {
            for (auto& skill : people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        full = (1 << m) - 1;
        holders.assign(m, {});
        for (int b = 0; b < m; b++) {
            for (int i = 0; i < n; i++) {
                if (masks[i] >> b & 1) {
                    holders[b].push_back(i);
                }
            }
        }
        size.assign(full + 1, -1);
        pick.assign(full + 1, 0);

        dfs(0);

        vector<int> team;
        int covered = 0;
        while (covered != full) {
            int p = pick[covered];
            team.push_back(p);
            covered |= masks[p];
        }
        return team;
    }

private:
    vector<int> masks;
    vector<vector<int>> holders;
    vector<int> size;
    vector<int> pick;
    int full;

    int dfs(int covered) {
        if (covered == full) {
            return 0;
        }
        if (size[covered] != -1) {
            return size[covered];
        }

        int low = 0;
        while (covered >> low & 1) {
            low++;
        }

        int res = INT_MAX;
        for (int p : holders[low]) {
            int cur = 1 + dfs(covered | masks[p]);
            if (cur < res) {
                res = cur;
                pick[covered] = p;
            }
        }

        size[covered] = res;
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills, people) {
        const m = req_skills.length;
        const index = new Map();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)), 0)
        );
        const full = (1 << m) - 1;
        const holders = Array.from({ length: m }, () => []);
        for (let i = 0; i < masks.length; i++) {
            for (let b = 0; b < m; b++) {
                if ((masks[i] >> b) & 1) {
                    holders[b].push(i);
                }
            }
        }
        const size = new Array(full + 1).fill(-1);
        const pick = new Array(full + 1).fill(0);

        const dfs = (covered) => {
            if (covered === full) {
                return 0;
            }
            if (size[covered] !== -1) {
                return size[covered];
            }

            let low = 0;
            while ((covered >> low) & 1) {
                low++;
            }

            let res = Infinity;
            for (const p of holders[low]) {
                const cur = 1 + dfs(covered | masks[p]);
                if (cur < res) {
                    res = cur;
                    pick[covered] = p;
                }
            }

            size[covered] = res;
            return res;
        };

        dfs(0);

        const team = [];
        let covered = 0;
        while (covered !== full) {
            const p = pick[covered];
            team.push(p);
            covered |= masks[p];
        }
        return team;
    }
}
```

```csharp
public class Solution {
    private int[] masks;
    private int full;
    private List<int>[] holders;
    private int[] size;
    private int[] pick;

    public int[] SmallestSufficientTeam(string[] req_skills, IList<IList<string>> people) {
        int m = req_skills.Length;
        var index = new Dictionary<string, int>();
        for (int b = 0; b < m; b++) {
            index[req_skills[b]] = b;
        }
        int n = people.Count;
        masks = new int[n];
        for (int i = 0; i < n; i++) {
            foreach (string skill in people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        full = (1 << m) - 1;
        holders = new List<int>[m];
        for (int b = 0; b < m; b++) {
            holders[b] = new List<int>();
            for (int i = 0; i < n; i++) {
                if ((masks[i] >> b & 1) == 1) {
                    holders[b].Add(i);
                }
            }
        }
        size = new int[full + 1];
        Array.Fill(size, -1);
        pick = new int[full + 1];

        Dfs(0);

        var team = new List<int>();
        int covered = 0;
        while (covered != full) {
            int p = pick[covered];
            team.Add(p);
            covered |= masks[p];
        }
        return team.ToArray();
    }

    private int Dfs(int covered) {
        if (covered == full) {
            return 0;
        }
        if (size[covered] != -1) {
            return size[covered];
        }

        int low = 0;
        while ((covered >> low & 1) == 1) {
            low++;
        }

        int res = int.MaxValue;
        foreach (int p in holders[low]) {
            int cur = 1 + Dfs(covered | masks[p]);
            if (cur < res) {
                res = cur;
                pick[covered] = p;
            }
        }

        size[covered] = res;
        return res;
    }
}
```

```go
func smallestSufficientTeam(req_skills []string, people [][]string) []int {
    m := len(req_skills)
    index := make(map[string]int)
    for b, skill := range req_skills {
        index[skill] = b
    }
    n := len(people)
    masks := make([]int, n)
    for i, person := range people {
        for _, skill := range person {
            masks[i] |= 1 << index[skill]
        }
    }
    full := (1 << m) - 1
    holders := make([][]int, m)
    for b := 0; b < m; b++ {
        for i := 0; i < n; i++ {
            if masks[i]>>b&1 == 1 {
                holders[b] = append(holders[b], i)
            }
        }
    }
    size := make([]int, full+1)
    for i := range size {
        size[i] = -1
    }
    pick := make([]int, full+1)

    var dfs func(covered int) int
    dfs = func(covered int) int {
        if covered == full {
            return 0
        }
        if size[covered] != -1 {
            return size[covered]
        }

        low := 0
        for covered>>low&1 == 1 {
            low++
        }

        res := math.MaxInt32
        for _, p := range holders[low] {
            if cur := 1 + dfs(covered|masks[p]); cur < res {
                res = cur
                pick[covered] = p
            }
        }

        size[covered] = res
        return res
    }

    dfs(0)

    team := []int{}
    covered := 0
    for covered != full {
        p := pick[covered]
        team = append(team, p)
        covered |= masks[p]
    }
    return team
}
```

```kotlin
class Solution {
    fun smallestSufficientTeam(req_skills: Array<String>, people: List<List<String>>): IntArray {
        val m = req_skills.size
        val index = HashMap<String, Int>()
        for ((b, skill) in req_skills.withIndex()) {
            index[skill] = b
        }
        val n = people.size
        val masks = IntArray(n)
        for (i in 0 until n) {
            for (skill in people[i]) {
                masks[i] = masks[i] or (1 shl index[skill]!!)
            }
        }
        val full = (1 shl m) - 1
        val holders = Array(m) { b -> (0 until n).filter { masks[it] shr b and 1 == 1 } }
        val size = IntArray(full + 1) { -1 }
        val pick = IntArray(full + 1)

        fun dfs(covered: Int): Int {
            if (covered == full) {
                return 0
            }
            if (size[covered] != -1) {
                return size[covered]
            }

            var low = 0
            while (covered shr low and 1 == 1) {
                low++
            }

            var res = Int.MAX_VALUE
            for (p in holders[low]) {
                val cur = 1 + dfs(covered or masks[p])
                if (cur < res) {
                    res = cur
                    pick[covered] = p
                }
            }

            size[covered] = res
            return res
        }

        dfs(0)

        val team = ArrayList<Int>()
        var covered = 0
        while (covered != full) {
            val p = pick[covered]
            team.add(p)
            covered = covered or masks[p]
        }
        return team.toIntArray()
    }
}
```

```swift
class Solution {
    func smallestSufficientTeam(_ req_skills: [String], _ people: [[String]]) -> [Int] {
        let m = req_skills.count
        var index = [String: Int]()
        for (b, skill) in req_skills.enumerated() {
            index[skill] = b
        }
        let n = people.count
        var masks = [Int](repeating: 0, count: n)
        for i in 0..<n {
            for skill in people[i] {
                masks[i] |= 1 << index[skill]!
            }
        }
        let full = (1 << m) - 1
        let holders: [[Int]] = (0..<m).map { b in
            (0..<n).filter { masks[$0] >> b & 1 == 1 }
        }
        var size = [Int](repeating: -1, count: full + 1)
        var pick = [Int](repeating: 0, count: full + 1)

        func dfs(_ covered: Int) -> Int {
            if covered == full {
                return 0
            }
            if size[covered] != -1 {
                return size[covered]
            }

            var low = 0
            while covered >> low & 1 == 1 {
                low += 1
            }

            var res = Int.max
            for p in holders[low] {
                let cur = 1 + dfs(covered | masks[p])
                if cur < res {
                    res = cur
                    pick[covered] = p
                }
            }

            size[covered] = res
            return res
        }

        _ = dfs(0)

        var team = [Int]()
        var covered = 0
        while covered != full {
            let p = pick[covered]
            team.append(p)
            covered |= masks[p]
        }
        return team
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn smallest_sufficient_team(req_skills: Vec<String>, people: Vec<Vec<String>>) -> Vec<i32> {
        let m = req_skills.len();
        let index: HashMap<&str, usize> = req_skills
            .iter()
            .enumerate()
            .map(|(b, skill)| (skill.as_str(), b))
            .collect();
        let masks: Vec<usize> = people
            .iter()
            .map(|person| person.iter().fold(0, |mask, skill| mask | (1 << index[skill.as_str()])))
            .collect();
        let full = (1usize << m) - 1;
        let holders: Vec<Vec<usize>> = (0..m)
            .map(|b| (0..masks.len()).filter(|&i| masks[i] >> b & 1 == 1).collect())
            .collect();
        let mut size = vec![-1; full + 1];
        let mut pick = vec![0usize; full + 1];

        Self::dfs(0, full, &masks, &holders, &mut size, &mut pick);

        let mut team = Vec::new();
        let mut covered = 0;
        while covered != full {
            let p = pick[covered];
            team.push(p as i32);
            covered |= masks[p];
        }
        team
    }

    fn dfs(
        covered: usize,
        full: usize,
        masks: &Vec<usize>,
        holders: &Vec<Vec<usize>>,
        size: &mut Vec<i32>,
        pick: &mut Vec<usize>,
    ) -> i32 {
        if covered == full {
            return 0;
        }
        if size[covered] != -1 {
            return size[covered];
        }

        let low = (!covered).trailing_zeros() as usize;
        let mut res = i32::MAX;
        for &p in &holders[low] {
            let cur = 1 + Self::dfs(covered | masks[p], full, masks, holders, size, pick);
            if cur < res {
                res = cur;
                pick[covered] = p;
            }
        }

        size[covered] = res;
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills: string[], people: string[][]): number[] {
        const m = req_skills.length;
        const index = new Map<string, number>();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks: number[] = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)!), 0)
        );
        const full = (1 << m) - 1;
        const holders: number[][] = Array.from({ length: m }, () => []);
        for (let i = 0; i < masks.length; i++) {
            for (let b = 0; b < m; b++) {
                if ((masks[i] >> b) & 1) {
                    holders[b].push(i);
                }
            }
        }
        const size: number[] = new Array(full + 1).fill(-1);
        const pick: number[] = new Array(full + 1).fill(0);

        const dfs = (covered: number): number => {
            if (covered === full) {
                return 0;
            }
            if (size[covered] !== -1) {
                return size[covered];
            }

            let low = 0;
            while ((covered >> low) & 1) {
                low++;
            }

            let res = Infinity;
            for (const p of holders[low]) {
                const cur = 1 + dfs(covered | masks[p]);
                if (cur < res) {
                    res = cur;
                    pick[covered] = p;
                }
            }

            size[covered] = res;
            return res;
        };

        dfs(0);

        const team: number[] = [];
        let covered = 0;
        while (covered !== full) {
            const p = pick[covered];
            team.push(p);
            covered |= masks[p];
        }
        return team;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^m \cdot (n + m))$
- Space complexity: $O(2^m + n \cdot m)$

> Where $m$ is the number of required skills and $n$ is the number of people. Each state tries the holders of one skill and spends $O(m)$ finding the lowest uncovered skill.

---

## 3. Dynamic Programming (Bottom-Up Bitmask)

### Intuition

We can also build up from the empty skill set. Let `dp[mask]` be the fewest people whose combined skills are exactly `mask`, with `parentMask[mask]` and `parentPerson[mask]` recording how that value was reached. Start with `dp[0] = 0`.

For each person in turn, look at every mask we can already reach. Adding this person turns it into `mask | masks[person]`; if that uses fewer people than the best known way to reach the new mask, update it. An update only happens when the person adds a new skill (otherwise the mask stays the same and the count only grows), so the new mask is always numerically larger than the old one. Following the parent links therefore from `full` strictly decreases the mask and ends at `0`, giving the team.

### Algorithm

1. Build `masks` and `full`. Create `dp` of size `full + 1` filled with infinity, and set `dp[0] = 0`.
2. For each person `i`:
    - For each `mask` from `0` to `full` with `dp[mask]` finite, let `next = mask | masks[i]`.
    - If `dp[mask] + 1 < dp[next]`, set `dp[next] = dp[mask] + 1`, `parentMask[next] = mask` and `parentPerson[next] = i`.
3. Starting at `mask = full`, repeatedly add `parentPerson[mask]` to the team and move to `parentMask[mask]` until `mask == 0`.
4. Return the team.

::tabs-start

```python
class Solution:
    def smallestSufficientTeam(self, req_skills: List[str], people: List[List[str]]) -> List[int]:
        index = {skill: b for b, skill in enumerate(req_skills)}
        masks = [sum(1 << index[skill] for skill in person) for person in people]
        full = (1 << len(req_skills)) - 1
        INF = float("inf")
        dp = [INF] * (full + 1)
        dp[0] = 0
        parent_mask = [0] * (full + 1)
        parent_person = [0] * (full + 1)

        for i, person_mask in enumerate(masks):
            for mask in range(full + 1):
                if dp[mask] == INF:
                    continue
                nxt = mask | person_mask
                if dp[mask] + 1 < dp[nxt]:
                    dp[nxt] = dp[mask] + 1
                    parent_mask[nxt] = mask
                    parent_person[nxt] = i

        team = []
        mask = full
        while mask != 0:
            team.append(parent_person[mask])
            mask = parent_mask[mask]
        return team
```

```java
public class Solution {
    public int[] smallestSufficientTeam(String[] req_skills, List<List<String>> people) {
        Map<String, Integer> index = new HashMap<>();
        for (int b = 0; b < req_skills.length; b++) {
            index.put(req_skills[b], b);
        }
        int n = people.size();
        int[] masks = new int[n];
        for (int i = 0; i < n; i++) {
            for (String skill : people.get(i)) {
                masks[i] |= 1 << index.get(skill);
            }
        }
        int full = (1 << req_skills.length) - 1;
        int INF = Integer.MAX_VALUE / 2;
        int[] dp = new int[full + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        int[] parentMask = new int[full + 1];
        int[] parentPerson = new int[full + 1];

        for (int i = 0; i < n; i++) {
            for (int mask = 0; mask <= full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                int next = mask | masks[i];
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1;
                    parentMask[next] = mask;
                    parentPerson[next] = i;
                }
            }
        }

        int[] team = new int[dp[full]];
        int mask = full;
        int k = 0;
        while (mask != 0) {
            team[k++] = parentPerson[mask];
            mask = parentMask[mask];
        }
        return team;
    }
}
```

```cpp
class Solution {
public:
    vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
        unordered_map<string, int> index;
        for (int b = 0; b < (int)req_skills.size(); b++) {
            index[req_skills[b]] = b;
        }
        int n = people.size();
        vector<int> masks(n, 0);
        for (int i = 0; i < n; i++) {
            for (auto& skill : people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        int full = (1 << req_skills.size()) - 1;
        int INF = INT_MAX / 2;
        vector<int> dp(full + 1, INF);
        dp[0] = 0;
        vector<int> parentMask(full + 1, 0);
        vector<int> parentPerson(full + 1, 0);

        for (int i = 0; i < n; i++) {
            for (int mask = 0; mask <= full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                int next = mask | masks[i];
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1;
                    parentMask[next] = mask;
                    parentPerson[next] = i;
                }
            }
        }

        vector<int> team;
        int mask = full;
        while (mask != 0) {
            team.push_back(parentPerson[mask]);
            mask = parentMask[mask];
        }
        return team;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills, people) {
        const index = new Map();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)), 0)
        );
        const full = (1 << req_skills.length) - 1;
        const dp = new Array(full + 1).fill(Infinity);
        dp[0] = 0;
        const parentMask = new Array(full + 1).fill(0);
        const parentPerson = new Array(full + 1).fill(0);

        for (let i = 0; i < masks.length; i++) {
            for (let mask = 0; mask <= full; mask++) {
                if (dp[mask] === Infinity) {
                    continue;
                }
                const next = mask | masks[i];
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1;
                    parentMask[next] = mask;
                    parentPerson[next] = i;
                }
            }
        }

        const team = [];
        let mask = full;
        while (mask !== 0) {
            team.push(parentPerson[mask]);
            mask = parentMask[mask];
        }
        return team;
    }
}
```

```csharp
public class Solution {
    public int[] SmallestSufficientTeam(string[] req_skills, IList<IList<string>> people) {
        var index = new Dictionary<string, int>();
        for (int b = 0; b < req_skills.Length; b++) {
            index[req_skills[b]] = b;
        }
        int n = people.Count;
        int[] masks = new int[n];
        for (int i = 0; i < n; i++) {
            foreach (string skill in people[i]) {
                masks[i] |= 1 << index[skill];
            }
        }
        int full = (1 << req_skills.Length) - 1;
        int INF = int.MaxValue / 2;
        int[] dp = new int[full + 1];
        Array.Fill(dp, INF);
        dp[0] = 0;
        int[] parentMask = new int[full + 1];
        int[] parentPerson = new int[full + 1];

        for (int i = 0; i < n; i++) {
            for (int mask = 0; mask <= full; mask++) {
                if (dp[mask] == INF) {
                    continue;
                }
                int next = mask | masks[i];
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1;
                    parentMask[next] = mask;
                    parentPerson[next] = i;
                }
            }
        }

        var team = new List<int>();
        int cur = full;
        while (cur != 0) {
            team.Add(parentPerson[cur]);
            cur = parentMask[cur];
        }
        return team.ToArray();
    }
}
```

```go
func smallestSufficientTeam(req_skills []string, people [][]string) []int {
    index := make(map[string]int)
    for b, skill := range req_skills {
        index[skill] = b
    }
    n := len(people)
    masks := make([]int, n)
    for i, person := range people {
        for _, skill := range person {
            masks[i] |= 1 << index[skill]
        }
    }
    full := (1 << len(req_skills)) - 1
    const INF = math.MaxInt32
    dp := make([]int, full+1)
    for i := range dp {
        dp[i] = INF
    }
    dp[0] = 0
    parentMask := make([]int, full+1)
    parentPerson := make([]int, full+1)

    for i := 0; i < n; i++ {
        for mask := 0; mask <= full; mask++ {
            if dp[mask] == INF {
                continue
            }
            next := mask | masks[i]
            if dp[mask]+1 < dp[next] {
                dp[next] = dp[mask] + 1
                parentMask[next] = mask
                parentPerson[next] = i
            }
        }
    }

    team := []int{}
    mask := full
    for mask != 0 {
        team = append(team, parentPerson[mask])
        mask = parentMask[mask]
    }
    return team
}
```

```kotlin
class Solution {
    fun smallestSufficientTeam(req_skills: Array<String>, people: List<List<String>>): IntArray {
        val index = HashMap<String, Int>()
        for ((b, skill) in req_skills.withIndex()) {
            index[skill] = b
        }
        val n = people.size
        val masks = IntArray(n)
        for (i in 0 until n) {
            for (skill in people[i]) {
                masks[i] = masks[i] or (1 shl index[skill]!!)
            }
        }
        val full = (1 shl req_skills.size) - 1
        val INF = Int.MAX_VALUE / 2
        val dp = IntArray(full + 1) { INF }
        dp[0] = 0
        val parentMask = IntArray(full + 1)
        val parentPerson = IntArray(full + 1)

        for (i in 0 until n) {
            for (mask in 0..full) {
                if (dp[mask] == INF) {
                    continue
                }
                val next = mask or masks[i]
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1
                    parentMask[next] = mask
                    parentPerson[next] = i
                }
            }
        }

        val team = ArrayList<Int>()
        var mask = full
        while (mask != 0) {
            team.add(parentPerson[mask])
            mask = parentMask[mask]
        }
        return team.toIntArray()
    }
}
```

```swift
class Solution {
    func smallestSufficientTeam(_ req_skills: [String], _ people: [[String]]) -> [Int] {
        var index = [String: Int]()
        for (b, skill) in req_skills.enumerated() {
            index[skill] = b
        }
        let n = people.count
        var masks = [Int](repeating: 0, count: n)
        for i in 0..<n {
            for skill in people[i] {
                masks[i] |= 1 << index[skill]!
            }
        }
        let full = (1 << req_skills.count) - 1
        let INF = Int.max / 2
        var dp = [Int](repeating: INF, count: full + 1)
        dp[0] = 0
        var parentMask = [Int](repeating: 0, count: full + 1)
        var parentPerson = [Int](repeating: 0, count: full + 1)

        for i in 0..<n {
            for mask in 0...full where dp[mask] != INF {
                let next = mask | masks[i]
                if dp[mask] + 1 < dp[next] {
                    dp[next] = dp[mask] + 1
                    parentMask[next] = mask
                    parentPerson[next] = i
                }
            }
        }

        var team = [Int]()
        var mask = full
        while mask != 0 {
            team.append(parentPerson[mask])
            mask = parentMask[mask]
        }
        return team
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn smallest_sufficient_team(req_skills: Vec<String>, people: Vec<Vec<String>>) -> Vec<i32> {
        let index: HashMap<&str, usize> = req_skills
            .iter()
            .enumerate()
            .map(|(b, skill)| (skill.as_str(), b))
            .collect();
        let masks: Vec<usize> = people
            .iter()
            .map(|person| person.iter().fold(0, |mask, skill| mask | (1 << index[skill.as_str()])))
            .collect();
        let full = (1usize << req_skills.len()) - 1;
        let inf = i32::MAX / 2;
        let mut dp = vec![inf; full + 1];
        dp[0] = 0;
        let mut parent_mask = vec![0usize; full + 1];
        let mut parent_person = vec![0usize; full + 1];

        for (i, &person_mask) in masks.iter().enumerate() {
            for mask in 0..=full {
                if dp[mask] == inf {
                    continue;
                }
                let next = mask | person_mask;
                if dp[mask] + 1 < dp[next] {
                    dp[next] = dp[mask] + 1;
                    parent_mask[next] = mask;
                    parent_person[next] = i;
                }
            }
        }

        let mut team = Vec::new();
        let mut mask = full;
        while mask != 0 {
            team.push(parent_person[mask] as i32);
            mask = parent_mask[mask];
        }
        team
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} req_skills
     * @param {string[][]} people
     * @return {number[]}
     */
    smallestSufficientTeam(req_skills: string[], people: string[][]): number[] {
        const index = new Map<string, number>();
        req_skills.forEach((skill, b) => index.set(skill, b));
        const masks: number[] = people.map((person) =>
            person.reduce((mask, skill) => mask | (1 << index.get(skill)!), 0)
        );
        const full = (1 << req_skills.length) - 1;
        const dp: number[] = new Array(full + 1).fill(Infinity);
        dp[0] = 0;
        const parentMask: number[] = new Array(full + 1).fill(0);
        const parentPerson: number[] = new Array(full + 1).fill(0);

        for (let i = 0; i < masks.length; i++) {
            for (let mask = 0; mask <= full; mask++) {
                if (dp[mask] === Infinity) {
                    continue;
                }
                const next = mask | masks[i];
                if (dp[mask] + 1 < dp[next]) {
                    dp[next] = dp[mask] + 1;
                    parentMask[next] = mask;
                    parentPerson[next] = i;
                }
            }
        }

        const team: number[] = [];
        let mask = full;
        while (mask !== 0) {
            team.push(parentPerson[mask]);
            mask = parentMask[mask];
        }
        return team;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^m \cdot n)$
- Space complexity: $O(2^m + n)$

> Where $m$ is the number of required skills and $n$ is the number of people. The algorithm stores one mask per person in addition to the tables indexed by skill mask.

---

## Common Pitfalls

### Returning the Size Instead of the Members

The answer is the list of indices, not a count. Keep a record of which person produced the best value at each state (a `pick` or parent array) and walk `pick` forward from the empty set, or the parent links backward from `full`. Reconstructing from the final count alone cannot tell you who is on the team.

### Mapping Skills to Bits Incorrectly

Skills are strings, so build a map from skill name to its position in `req_skills` first, and use that position as the bit index. Mixing up the bit positions between `req_skills` and a person's skills makes `full` unreachable or marks skills covered that are not.
