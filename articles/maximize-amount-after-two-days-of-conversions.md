## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Graphs (Adjacency List)** - Modeling currencies as nodes and exchange offers as weighted edges, one graph for each day
- **Depth First Search (DFS)** - Walking from a starting currency to every currency reachable by exchanges
- **Hash Maps** - Mapping currency names to their neighbors and to the amount obtained
- **Multiplying Rates Along a Path** - Combining exchange rates by multiplying them, and reversing an offer by dividing

---

## 1. Brute Force (Try Every Day-2 Starting Currency)

### Intuition

Each day's offers form their own graph. An offer from `A` to `B` with rate `r` is an edge `A -> B` that multiplies the amount by `r`, and also an edge `B -> A` that multiplies it by `1 / r`. Because neither day's offers contain a contradiction or a cycle, there is exactly one way to move between two connected currencies, so the amount you end up with after a path is just the product of the rates along it.

On day 1 we can only end up in a currency connected to `initialCurrency`. One DFS from `initialCurrency` gives the amount of every reachable currency, starting from `1.0`.

For each of those currencies `c` holding amount `a`, we want to know how much `initialCurrency` we can turn it into on day 2. We run another DFS from `c` in the day-2 graph, and if it reaches `initialCurrency` the result is `a` times the amount found there. The answer is the best such value. Staying in `initialCurrency` the whole time gives `1.0`, which this search already covers.

This runs a new DFS on day 2 for every currency we reached on day 1.

### Algorithm

1. Build an adjacency list for each day, adding both `A -> B` with rate `r` and `B -> A` with rate `1 / r` for every offer.
2. Define `explore(graph, source)`: a DFS that starts with `amount[source] = 1.0` and, for every unvisited neighbor, sets `amount[neighbor] = amount[current] * rate`. It returns the `amount` map.
3. Run `explore` on the day-1 graph from `initialCurrency` to get `day1`.
4. Set `res = 1.0`. For each currency `c` in `day1`:
    - Run `explore` on the day-2 graph from `c`.
    - If `initialCurrency` is reachable, update `res = max(res, day1[c] * day2[initialCurrency])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maxAmount(self, initialCurrency: str, pairs1: List[List[str]], rates1: List[float], pairs2: List[List[str]], rates2: List[float]) -> float:
        def build(pairs, rates):
            graph = defaultdict(list)
            for (start, target), rate in zip(pairs, rates):
                graph[start].append((target, rate))
                graph[target].append((start, 1 / rate))
            return graph

        def explore(graph, source):
            amount = {source: 1.0}
            stack = [source]
            while stack:
                cur = stack.pop()
                for nxt, rate in graph[cur]:
                    if nxt not in amount:
                        amount[nxt] = amount[cur] * rate
                        stack.append(nxt)
            return amount

        graph1 = build(pairs1, rates1)
        graph2 = build(pairs2, rates2)
        day1 = explore(graph1, initialCurrency)

        res = 1.0
        for currency, amt in day1.items():
            day2 = explore(graph2, currency)
            if initialCurrency in day2:
                res = max(res, amt * day2[initialCurrency])
        return res
```

```java
public class Solution {
    public double maxAmount(String initialCurrency, List<List<String>> pairs1, double[] rates1, List<List<String>> pairs2, double[] rates2) {
        Map<String, Map<String, Double>> graph1 = build(pairs1, rates1);
        Map<String, Map<String, Double>> graph2 = build(pairs2, rates2);
        Map<String, Double> day1 = explore(graph1, initialCurrency);

        double res = 1.0;
        for (Map.Entry<String, Double> entry : day1.entrySet()) {
            Map<String, Double> day2 = explore(graph2, entry.getKey());
            if (day2.containsKey(initialCurrency)) {
                res = Math.max(res, entry.getValue() * day2.get(initialCurrency));
            }
        }
        return res;
    }

    private Map<String, Map<String, Double>> build(List<List<String>> pairs, double[] rates) {
        Map<String, Map<String, Double>> graph = new HashMap<>();
        for (int i = 0; i < pairs.size(); i++) {
            String start = pairs.get(i).get(0);
            String target = pairs.get(i).get(1);
            graph.computeIfAbsent(start, k -> new HashMap<>()).put(target, rates[i]);
            graph.computeIfAbsent(target, k -> new HashMap<>()).put(start, 1.0 / rates[i]);
        }
        return graph;
    }

    private Map<String, Double> explore(Map<String, Map<String, Double>> graph, String source) {
        Map<String, Double> amount = new HashMap<>();
        amount.put(source, 1.0);
        Deque<String> stack = new ArrayDeque<>();
        stack.push(source);

        while (!stack.isEmpty()) {
            String cur = stack.pop();
            Map<String, Double> neighbors = graph.getOrDefault(cur, new HashMap<>());
            for (Map.Entry<String, Double> e : neighbors.entrySet()) {
                if (!amount.containsKey(e.getKey())) {
                    amount.put(e.getKey(), amount.get(cur) * e.getValue());
                    stack.push(e.getKey());
                }
            }
        }
        return amount;
    }
}
```

```cpp
class Solution {
public:
    double maxAmount(string initialCurrency, vector<vector<string>>& pairs1, vector<double>& rates1, vector<vector<string>>& pairs2, vector<double>& rates2) {
        auto graph1 = build(pairs1, rates1);
        auto graph2 = build(pairs2, rates2);
        auto day1 = explore(graph1, initialCurrency);

        double res = 1.0;
        for (auto& [currency, amt] : day1) {
            auto day2 = explore(graph2, currency);
            if (day2.count(initialCurrency)) {
                res = max(res, amt * day2[initialCurrency]);
            }
        }
        return res;
    }

private:
    unordered_map<string, vector<pair<string, double>>> build(vector<vector<string>>& pairs, vector<double>& rates) {
        unordered_map<string, vector<pair<string, double>>> graph;
        for (int i = 0; i < pairs.size(); i++) {
            graph[pairs[i][0]].push_back({pairs[i][1], rates[i]});
            graph[pairs[i][1]].push_back({pairs[i][0], 1.0 / rates[i]});
        }
        return graph;
    }

    unordered_map<string, double> explore(unordered_map<string, vector<pair<string, double>>>& graph, const string& source) {
        unordered_map<string, double> amount;
        amount[source] = 1.0;
        vector<string> stack = {source};

        while (!stack.empty()) {
            string cur = stack.back();
            stack.pop_back();
            double curAmount = amount[cur];
            for (auto& [nxt, rate] : graph[cur]) {
                if (!amount.count(nxt)) {
                    amount[nxt] = curAmount * rate;
                    stack.push_back(nxt);
                }
            }
        }
        return amount;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} initialCurrency
     * @param {string[][]} pairs1
     * @param {number[]} rates1
     * @param {string[][]} pairs2
     * @param {number[]} rates2
     * @return {number}
     */
    maxAmount(initialCurrency, pairs1, rates1, pairs2, rates2) {
        const build = (pairs, rates) => {
            const graph = new Map();
            for (let i = 0; i < pairs.length; i++) {
                const [start, target] = pairs[i];
                if (!graph.has(start)) graph.set(start, []);
                if (!graph.has(target)) graph.set(target, []);
                graph.get(start).push([target, rates[i]]);
                graph.get(target).push([start, 1 / rates[i]]);
            }
            return graph;
        };

        const explore = (graph, source) => {
            const amount = new Map([[source, 1.0]]);
            const stack = [source];
            while (stack.length) {
                const cur = stack.pop();
                for (const [nxt, rate] of graph.get(cur) || []) {
                    if (!amount.has(nxt)) {
                        amount.set(nxt, amount.get(cur) * rate);
                        stack.push(nxt);
                    }
                }
            }
            return amount;
        };

        const graph1 = build(pairs1, rates1);
        const graph2 = build(pairs2, rates2);
        const day1 = explore(graph1, initialCurrency);

        let res = 1.0;
        for (const [currency, amt] of day1) {
            const day2 = explore(graph2, currency);
            if (day2.has(initialCurrency)) {
                res = Math.max(res, amt * day2.get(initialCurrency));
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public double MaxAmount(string initialCurrency, IList<IList<string>> pairs1, double[] rates1, IList<IList<string>> pairs2, double[] rates2) {
        var graph1 = Build(pairs1, rates1);
        var graph2 = Build(pairs2, rates2);
        var day1 = Explore(graph1, initialCurrency);

        double res = 1.0;
        foreach (var entry in day1) {
            var day2 = Explore(graph2, entry.Key);
            if (day2.ContainsKey(initialCurrency)) {
                res = Math.Max(res, entry.Value * day2[initialCurrency]);
            }
        }
        return res;
    }

    private Dictionary<string, List<(string, double)>> Build(IList<IList<string>> pairs, double[] rates) {
        var graph = new Dictionary<string, List<(string, double)>>();
        for (int i = 0; i < pairs.Count; i++) {
            string start = pairs[i][0], target = pairs[i][1];
            if (!graph.ContainsKey(start)) graph[start] = new List<(string, double)>();
            if (!graph.ContainsKey(target)) graph[target] = new List<(string, double)>();
            graph[start].Add((target, rates[i]));
            graph[target].Add((start, 1.0 / rates[i]));
        }
        return graph;
    }

    private Dictionary<string, double> Explore(Dictionary<string, List<(string, double)>> graph, string source) {
        var amount = new Dictionary<string, double> { [source] = 1.0 };
        var stack = new Stack<string>();
        stack.Push(source);

        while (stack.Count > 0) {
            string cur = stack.Pop();
            if (!graph.ContainsKey(cur)) continue;
            foreach (var (nxt, rate) in graph[cur]) {
                if (!amount.ContainsKey(nxt)) {
                    amount[nxt] = amount[cur] * rate;
                    stack.Push(nxt);
                }
            }
        }
        return amount;
    }
}
```

```go
type edge struct {
    to   string
    rate float64
}

func buildGraph(pairs [][]string, rates []float64) map[string][]edge {
    graph := map[string][]edge{}
    for i, pair := range pairs {
        graph[pair[0]] = append(graph[pair[0]], edge{pair[1], rates[i]})
        graph[pair[1]] = append(graph[pair[1]], edge{pair[0], 1 / rates[i]})
    }
    return graph
}

func explore(graph map[string][]edge, source string) map[string]float64 {
    amount := map[string]float64{source: 1.0}
    stack := []string{source}

    for len(stack) > 0 {
        cur := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        for _, e := range graph[cur] {
            if _, seen := amount[e.to]; !seen {
                amount[e.to] = amount[cur] * e.rate
                stack = append(stack, e.to)
            }
        }
    }
    return amount
}

func maxAmount(initialCurrency string, pairs1 [][]string, rates1 []float64, pairs2 [][]string, rates2 []float64) float64 {
    graph1 := buildGraph(pairs1, rates1)
    graph2 := buildGraph(pairs2, rates2)
    day1 := explore(graph1, initialCurrency)

    res := 1.0
    for currency, amt := range day1 {
        day2 := explore(graph2, currency)
        if back, ok := day2[initialCurrency]; ok && amt*back > res {
            res = amt * back
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxAmount(initialCurrency: String, pairs1: List<List<String>>, rates1: DoubleArray, pairs2: List<List<String>>, rates2: DoubleArray): Double {
        val graph1 = build(pairs1, rates1)
        val graph2 = build(pairs2, rates2)
        val day1 = explore(graph1, initialCurrency)

        var res = 1.0
        for ((currency, amt) in day1) {
            val day2 = explore(graph2, currency)
            val back = day2[initialCurrency]
            if (back != null) {
                res = maxOf(res, amt * back)
            }
        }
        return res
    }

    private fun build(pairs: List<List<String>>, rates: DoubleArray): Map<String, List<Pair<String, Double>>> {
        val graph = HashMap<String, MutableList<Pair<String, Double>>>()
        for (i in pairs.indices) {
            val start = pairs[i][0]
            val target = pairs[i][1]
            graph.getOrPut(start) { mutableListOf() }.add(Pair(target, rates[i]))
            graph.getOrPut(target) { mutableListOf() }.add(Pair(start, 1.0 / rates[i]))
        }
        return graph
    }

    private fun explore(graph: Map<String, List<Pair<String, Double>>>, source: String): Map<String, Double> {
        val amount = HashMap<String, Double>()
        amount[source] = 1.0
        val stack = ArrayDeque<String>()
        stack.addLast(source)

        while (stack.isNotEmpty()) {
            val cur = stack.removeLast()
            for ((nxt, rate) in graph[cur] ?: emptyList()) {
                if (nxt !in amount) {
                    amount[nxt] = amount[cur]!! * rate
                    stack.addLast(nxt)
                }
            }
        }
        return amount
    }
}
```

```swift
class Solution {
    func maxAmount(_ initialCurrency: String, _ pairs1: [[String]], _ rates1: [Double], _ pairs2: [[String]], _ rates2: [Double]) -> Double {
        func build(_ pairs: [[String]], _ rates: [Double]) -> [String: [(String, Double)]] {
            var graph = [String: [(String, Double)]]()
            for i in 0..<pairs.count {
                graph[pairs[i][0], default: []].append((pairs[i][1], rates[i]))
                graph[pairs[i][1], default: []].append((pairs[i][0], 1.0 / rates[i]))
            }
            return graph
        }

        func explore(_ graph: [String: [(String, Double)]], _ source: String) -> [String: Double] {
            var amount = [source: 1.0]
            var stack = [source]
            while let cur = stack.popLast() {
                for (nxt, rate) in graph[cur] ?? [] {
                    if amount[nxt] == nil {
                        amount[nxt] = amount[cur]! * rate
                        stack.append(nxt)
                    }
                }
            }
            return amount
        }

        let graph1 = build(pairs1, rates1)
        let graph2 = build(pairs2, rates2)
        let day1 = explore(graph1, initialCurrency)

        var res = 1.0
        for (currency, amt) in day1 {
            let day2 = explore(graph2, currency)
            if let back = day2[initialCurrency] {
                res = max(res, amt * back)
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_amount(initial_currency: String, pairs1: Vec<Vec<String>>, rates1: Vec<f64>, pairs2: Vec<Vec<String>>, rates2: Vec<f64>) -> f64 {
        let graph1 = Self::build(&pairs1, &rates1);
        let graph2 = Self::build(&pairs2, &rates2);
        let day1 = Self::explore(&graph1, &initial_currency);

        let mut res = 1.0f64;
        for (currency, amt) in &day1 {
            let day2 = Self::explore(&graph2, currency);
            if let Some(back) = day2.get(&initial_currency) {
                res = res.max(amt * back);
            }
        }
        res
    }

    fn build(pairs: &[Vec<String>], rates: &[f64]) -> HashMap<String, Vec<(String, f64)>> {
        let mut graph: HashMap<String, Vec<(String, f64)>> = HashMap::new();
        for i in 0..pairs.len() {
            graph.entry(pairs[i][0].clone()).or_default().push((pairs[i][1].clone(), rates[i]));
            graph.entry(pairs[i][1].clone()).or_default().push((pairs[i][0].clone(), 1.0 / rates[i]));
        }
        graph
    }

    fn explore(graph: &HashMap<String, Vec<(String, f64)>>, source: &str) -> HashMap<String, f64> {
        let mut amount: HashMap<String, f64> = HashMap::new();
        amount.insert(source.to_string(), 1.0);
        let mut stack = vec![source.to_string()];

        while let Some(cur) = stack.pop() {
            let base = amount[&cur];
            if let Some(edges) = graph.get(&cur) {
                for (nxt, rate) in edges {
                    if !amount.contains_key(nxt) {
                        amount.insert(nxt.clone(), base * rate);
                        stack.push(nxt.clone());
                    }
                }
            }
        }
        amount
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} initialCurrency
     * @param {string[][]} pairs1
     * @param {number[]} rates1
     * @param {string[][]} pairs2
     * @param {number[]} rates2
     * @return {number}
     */
    maxAmount(
        initialCurrency: string,
        pairs1: string[][],
        rates1: number[],
        pairs2: string[][],
        rates2: number[],
    ): number {
        const build = (pairs: string[][], rates: number[]): Map<string, [string, number][]> => {
            const graph = new Map<string, [string, number][]>();
            for (let i = 0; i < pairs.length; i++) {
                const [start, target] = pairs[i];
                if (!graph.has(start)) graph.set(start, []);
                if (!graph.has(target)) graph.set(target, []);
                graph.get(start)!.push([target, rates[i]]);
                graph.get(target)!.push([start, 1 / rates[i]]);
            }
            return graph;
        };

        const explore = (graph: Map<string, [string, number][]>, source: string): Map<string, number> => {
            const amount = new Map<string, number>([[source, 1.0]]);
            const stack: string[] = [source];
            while (stack.length) {
                const cur = stack.pop()!;
                for (const [nxt, rate] of graph.get(cur) || []) {
                    if (!amount.has(nxt)) {
                        amount.set(nxt, amount.get(cur)! * rate);
                        stack.push(nxt);
                    }
                }
            }
            return amount;
        };

        const graph1 = build(pairs1, rates1);
        const graph2 = build(pairs2, rates2);
        const day1 = explore(graph1, initialCurrency);

        let res = 1.0;
        for (const [currency, amt] of day1) {
            const day2 = explore(graph2, currency);
            if (day2.has(initialCurrency)) {
                res = Math.max(res, amt * day2.get(initialCurrency)!);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(c^2)$
- Space complexity: $O(c)$

> Where $c$ is the number of distinct currencies, which is at most $2 * (n + m)$ since $n$ is the length of `pairs1` and $m$ is the length of `pairs2`.

---

## 2. Graph Traversal From the Starting Currency Twice

### Intuition

The brute force runs a separate day-2 search from every reachable currency, but those searches all look for the same target, `initialCurrency`. Offers work in both directions, so the rate from `c` to `initialCurrency` is the reciprocal of the rate from `initialCurrency` to `c`.

So one DFS from `initialCurrency` in the day-2 graph is enough. If it gives `day2[c]` units of `c` for `1` unit of `initialCurrency`, then one unit of `c` is worth `1 / day2[c]` units of `initialCurrency`. After holding `day1[c]` units of `c` at the end of day 1, the final amount is `day1[c] / day2[c]`.

Only currencies present in both traversals can be used as the day-1 destination and the day-2 starting point. The currency `initialCurrency` itself is in both with value `1`, so the answer is at least `1.0`.

### Algorithm

1. Define `amounts(pairs, rates)`: build the adjacency list with both directions for every offer (the reverse edge has rate `1 / r`), then run a DFS from `initialCurrency` that sets `amount[neighbor] = amount[current] * rate` for every unvisited neighbor, and return the `amount` map.
2. Compute `day1 = amounts(pairs1, rates1)` and `day2 = amounts(pairs2, rates2)`.
3. For every currency `c` that appears in both maps, compute `day1[c] / day2[c]`.
4. Return the largest of these values.

::tabs-start

```python
class Solution:
    def maxAmount(self, initialCurrency: str, pairs1: List[List[str]], rates1: List[float], pairs2: List[List[str]], rates2: List[float]) -> float:
        def amounts(pairs, rates):
            graph = defaultdict(list)
            for (start, target), rate in zip(pairs, rates):
                graph[start].append((target, rate))
                graph[target].append((start, 1 / rate))

            amount = {initialCurrency: 1.0}
            stack = [initialCurrency]
            while stack:
                cur = stack.pop()
                for nxt, rate in graph[cur]:
                    if nxt not in amount:
                        amount[nxt] = amount[cur] * rate
                        stack.append(nxt)
            return amount

        day1 = amounts(pairs1, rates1)
        day2 = amounts(pairs2, rates2)
        return max(day1[c] / day2[c] for c in day1 if c in day2)
```

```java
public class Solution {
    public double maxAmount(String initialCurrency, List<List<String>> pairs1, double[] rates1, List<List<String>> pairs2, double[] rates2) {
        Map<String, Double> day1 = amounts(initialCurrency, pairs1, rates1);
        Map<String, Double> day2 = amounts(initialCurrency, pairs2, rates2);

        double res = 1.0;
        for (Map.Entry<String, Double> entry : day1.entrySet()) {
            Double back = day2.get(entry.getKey());
            if (back != null) {
                res = Math.max(res, entry.getValue() / back);
            }
        }
        return res;
    }

    private Map<String, Double> amounts(String source, List<List<String>> pairs, double[] rates) {
        Map<String, Map<String, Double>> graph = new HashMap<>();
        for (int i = 0; i < pairs.size(); i++) {
            String start = pairs.get(i).get(0);
            String target = pairs.get(i).get(1);
            graph.computeIfAbsent(start, k -> new HashMap<>()).put(target, rates[i]);
            graph.computeIfAbsent(target, k -> new HashMap<>()).put(start, 1.0 / rates[i]);
        }

        Map<String, Double> amount = new HashMap<>();
        amount.put(source, 1.0);
        Deque<String> stack = new ArrayDeque<>();
        stack.push(source);

        while (!stack.isEmpty()) {
            String cur = stack.pop();
            Map<String, Double> neighbors = graph.getOrDefault(cur, new HashMap<>());
            for (Map.Entry<String, Double> e : neighbors.entrySet()) {
                if (!amount.containsKey(e.getKey())) {
                    amount.put(e.getKey(), amount.get(cur) * e.getValue());
                    stack.push(e.getKey());
                }
            }
        }
        return amount;
    }
}
```

```cpp
class Solution {
public:
    double maxAmount(string initialCurrency, vector<vector<string>>& pairs1, vector<double>& rates1, vector<vector<string>>& pairs2, vector<double>& rates2) {
        auto day1 = amounts(initialCurrency, pairs1, rates1);
        auto day2 = amounts(initialCurrency, pairs2, rates2);

        double res = 1.0;
        for (auto& [currency, amt] : day1) {
            if (day2.count(currency)) {
                res = max(res, amt / day2[currency]);
            }
        }
        return res;
    }

private:
    unordered_map<string, double> amounts(const string& source, vector<vector<string>>& pairs, vector<double>& rates) {
        unordered_map<string, vector<pair<string, double>>> graph;
        for (int i = 0; i < pairs.size(); i++) {
            graph[pairs[i][0]].push_back({pairs[i][1], rates[i]});
            graph[pairs[i][1]].push_back({pairs[i][0], 1.0 / rates[i]});
        }

        unordered_map<string, double> amount;
        amount[source] = 1.0;
        vector<string> stack = {source};

        while (!stack.empty()) {
            string cur = stack.back();
            stack.pop_back();
            double curAmount = amount[cur];
            for (auto& [nxt, rate] : graph[cur]) {
                if (!amount.count(nxt)) {
                    amount[nxt] = curAmount * rate;
                    stack.push_back(nxt);
                }
            }
        }
        return amount;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} initialCurrency
     * @param {string[][]} pairs1
     * @param {number[]} rates1
     * @param {string[][]} pairs2
     * @param {number[]} rates2
     * @return {number}
     */
    maxAmount(initialCurrency, pairs1, rates1, pairs2, rates2) {
        const amounts = (pairs, rates) => {
            const graph = new Map();
            for (let i = 0; i < pairs.length; i++) {
                const [start, target] = pairs[i];
                if (!graph.has(start)) graph.set(start, []);
                if (!graph.has(target)) graph.set(target, []);
                graph.get(start).push([target, rates[i]]);
                graph.get(target).push([start, 1 / rates[i]]);
            }

            const amount = new Map([[initialCurrency, 1.0]]);
            const stack = [initialCurrency];
            while (stack.length) {
                const cur = stack.pop();
                for (const [nxt, rate] of graph.get(cur) || []) {
                    if (!amount.has(nxt)) {
                        amount.set(nxt, amount.get(cur) * rate);
                        stack.push(nxt);
                    }
                }
            }
            return amount;
        };

        const day1 = amounts(pairs1, rates1);
        const day2 = amounts(pairs2, rates2);

        let res = 1.0;
        for (const [currency, amt] of day1) {
            if (day2.has(currency)) {
                res = Math.max(res, amt / day2.get(currency));
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public double MaxAmount(string initialCurrency, IList<IList<string>> pairs1, double[] rates1, IList<IList<string>> pairs2, double[] rates2) {
        var day1 = Amounts(initialCurrency, pairs1, rates1);
        var day2 = Amounts(initialCurrency, pairs2, rates2);

        double res = 1.0;
        foreach (var entry in day1) {
            if (day2.ContainsKey(entry.Key)) {
                res = Math.Max(res, entry.Value / day2[entry.Key]);
            }
        }
        return res;
    }

    private Dictionary<string, double> Amounts(string source, IList<IList<string>> pairs, double[] rates) {
        var graph = new Dictionary<string, List<(string, double)>>();
        for (int i = 0; i < pairs.Count; i++) {
            string start = pairs[i][0], target = pairs[i][1];
            if (!graph.ContainsKey(start)) graph[start] = new List<(string, double)>();
            if (!graph.ContainsKey(target)) graph[target] = new List<(string, double)>();
            graph[start].Add((target, rates[i]));
            graph[target].Add((start, 1.0 / rates[i]));
        }

        var amount = new Dictionary<string, double> { [source] = 1.0 };
        var stack = new Stack<string>();
        stack.Push(source);

        while (stack.Count > 0) {
            string cur = stack.Pop();
            if (!graph.ContainsKey(cur)) continue;
            foreach (var (nxt, rate) in graph[cur]) {
                if (!amount.ContainsKey(nxt)) {
                    amount[nxt] = amount[cur] * rate;
                    stack.Push(nxt);
                }
            }
        }
        return amount;
    }
}
```

```go
type edge struct {
    to   string
    rate float64
}

func amounts(source string, pairs [][]string, rates []float64) map[string]float64 {
    graph := map[string][]edge{}
    for i, pair := range pairs {
        graph[pair[0]] = append(graph[pair[0]], edge{pair[1], rates[i]})
        graph[pair[1]] = append(graph[pair[1]], edge{pair[0], 1 / rates[i]})
    }

    amount := map[string]float64{source: 1.0}
    stack := []string{source}
    for len(stack) > 0 {
        cur := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        for _, e := range graph[cur] {
            if _, seen := amount[e.to]; !seen {
                amount[e.to] = amount[cur] * e.rate
                stack = append(stack, e.to)
            }
        }
    }
    return amount
}

func maxAmount(initialCurrency string, pairs1 [][]string, rates1 []float64, pairs2 [][]string, rates2 []float64) float64 {
    day1 := amounts(initialCurrency, pairs1, rates1)
    day2 := amounts(initialCurrency, pairs2, rates2)

    res := 1.0
    for currency, amt := range day1 {
        if back, ok := day2[currency]; ok && amt/back > res {
            res = amt / back
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxAmount(initialCurrency: String, pairs1: List<List<String>>, rates1: DoubleArray, pairs2: List<List<String>>, rates2: DoubleArray): Double {
        val day1 = amounts(initialCurrency, pairs1, rates1)
        val day2 = amounts(initialCurrency, pairs2, rates2)

        var res = 1.0
        for ((currency, amt) in day1) {
            val back = day2[currency]
            if (back != null) {
                res = maxOf(res, amt / back)
            }
        }
        return res
    }

    private fun amounts(source: String, pairs: List<List<String>>, rates: DoubleArray): Map<String, Double> {
        val graph = HashMap<String, MutableList<Pair<String, Double>>>()
        for (i in pairs.indices) {
            val start = pairs[i][0]
            val target = pairs[i][1]
            graph.getOrPut(start) { mutableListOf() }.add(Pair(target, rates[i]))
            graph.getOrPut(target) { mutableListOf() }.add(Pair(start, 1.0 / rates[i]))
        }

        val amount = HashMap<String, Double>()
        amount[source] = 1.0
        val stack = ArrayDeque<String>()
        stack.addLast(source)

        while (stack.isNotEmpty()) {
            val cur = stack.removeLast()
            for ((nxt, rate) in graph[cur] ?: emptyList()) {
                if (nxt !in amount) {
                    amount[nxt] = amount[cur]!! * rate
                    stack.addLast(nxt)
                }
            }
        }
        return amount
    }
}
```

```swift
class Solution {
    func maxAmount(_ initialCurrency: String, _ pairs1: [[String]], _ rates1: [Double], _ pairs2: [[String]], _ rates2: [Double]) -> Double {
        func amounts(_ pairs: [[String]], _ rates: [Double]) -> [String: Double] {
            var graph = [String: [(String, Double)]]()
            for i in 0..<pairs.count {
                graph[pairs[i][0], default: []].append((pairs[i][1], rates[i]))
                graph[pairs[i][1], default: []].append((pairs[i][0], 1.0 / rates[i]))
            }

            var amount = [initialCurrency: 1.0]
            var stack = [initialCurrency]
            while let cur = stack.popLast() {
                for (nxt, rate) in graph[cur] ?? [] {
                    if amount[nxt] == nil {
                        amount[nxt] = amount[cur]! * rate
                        stack.append(nxt)
                    }
                }
            }
            return amount
        }

        let day1 = amounts(pairs1, rates1)
        let day2 = amounts(pairs2, rates2)

        var res = 1.0
        for (currency, amt) in day1 {
            if let back = day2[currency] {
                res = max(res, amt / back)
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn max_amount(initial_currency: String, pairs1: Vec<Vec<String>>, rates1: Vec<f64>, pairs2: Vec<Vec<String>>, rates2: Vec<f64>) -> f64 {
        let day1 = Self::amounts(&initial_currency, &pairs1, &rates1);
        let day2 = Self::amounts(&initial_currency, &pairs2, &rates2);

        let mut res = 1.0f64;
        for (currency, amt) in &day1 {
            if let Some(back) = day2.get(currency) {
                res = res.max(amt / back);
            }
        }
        res
    }

    fn amounts(source: &str, pairs: &[Vec<String>], rates: &[f64]) -> HashMap<String, f64> {
        let mut graph: HashMap<String, Vec<(String, f64)>> = HashMap::new();
        for i in 0..pairs.len() {
            graph.entry(pairs[i][0].clone()).or_default().push((pairs[i][1].clone(), rates[i]));
            graph.entry(pairs[i][1].clone()).or_default().push((pairs[i][0].clone(), 1.0 / rates[i]));
        }

        let mut amount: HashMap<String, f64> = HashMap::new();
        amount.insert(source.to_string(), 1.0);
        let mut stack = vec![source.to_string()];

        while let Some(cur) = stack.pop() {
            let base = amount[&cur];
            if let Some(edges) = graph.get(&cur) {
                for (nxt, rate) in edges {
                    if !amount.contains_key(nxt) {
                        amount.insert(nxt.clone(), base * rate);
                        stack.push(nxt.clone());
                    }
                }
            }
        }
        amount
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} initialCurrency
     * @param {string[][]} pairs1
     * @param {number[]} rates1
     * @param {string[][]} pairs2
     * @param {number[]} rates2
     * @return {number}
     */
    maxAmount(
        initialCurrency: string,
        pairs1: string[][],
        rates1: number[],
        pairs2: string[][],
        rates2: number[],
    ): number {
        const amounts = (pairs: string[][], rates: number[]): Map<string, number> => {
            const graph = new Map<string, [string, number][]>();
            for (let i = 0; i < pairs.length; i++) {
                const [start, target] = pairs[i];
                if (!graph.has(start)) graph.set(start, []);
                if (!graph.has(target)) graph.set(target, []);
                graph.get(start)!.push([target, rates[i]]);
                graph.get(target)!.push([start, 1 / rates[i]]);
            }

            const amount = new Map<string, number>([[initialCurrency, 1.0]]);
            const stack: string[] = [initialCurrency];
            while (stack.length) {
                const cur = stack.pop()!;
                for (const [nxt, rate] of graph.get(cur) || []) {
                    if (!amount.has(nxt)) {
                        amount.set(nxt, amount.get(cur)! * rate);
                        stack.push(nxt);
                    }
                }
            }
            return amount;
        };

        const day1 = amounts(pairs1, rates1);
        const day2 = amounts(pairs2, rates2);

        let res = 1.0;
        for (const [currency, amt] of day1) {
            if (day2.has(currency)) {
                res = Math.max(res, amt / day2.get(currency)!);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$

> Where $n$ is the length of `pairs1` and $m$ is the length of `pairs2`.

---

## Common Pitfalls

### Forgetting That Offers Work in Both Directions

Every offer can also be used backwards at a rate of `1 / rate`. If you only add the forward edge, you miss paths such as the second example, where day 2 converts INR back to JPY using the reversed offer. Add both edges for every offer, with the reciprocal rate on the reverse edge.

### Applying Day 1 and Day 2 Offers to the Same Graph

Day 1 exchanges must all happen before day 2 exchanges, and each day uses only its own offers. Merging both days into one graph lets you mix offers in the wrong order and can produce amounts that are not reachable. Build and search a separate graph for each day.

### Ignoring the Option of Not Exchanging

Making no exchanges on a day is allowed, and sometimes the best answer is to hold `initialCurrency` the whole time, as in the third example where a round trip loses value. Start with `res = 1.0` (or include `initialCurrency` itself as a candidate with amount `1`) so that skipping a day or both days is always considered.

### Mixing Up the Division in the Second Approach

The day-2 traversal starts from `initialCurrency`, so `day2[c]` is how much `c` one unit of `initialCurrency` buys. To go from `c` back to `initialCurrency` you must divide by it, not multiply. Multiplying gives the amount of `c` you would hold after converting in the wrong direction.
