## Prerequisites

- **Breadth-first search** — Visit nodes of an unweighted graph in order of distance from the source.

---

## 1. Search the Gene Bank

### Intuition

Think of each allowed gene as a vertex. Two genes are neighbors when they differ in exactly one position. Since the bank has at most ten entries, we can scan it for neighbors each time we visit a gene. A breadth-first traversal reaches the target using the fewest mutations.

### Walkthrough

Start at `GATTACAG` with target `GCTTACCG` and bank `["GCTTACAG", "GATTACAT", "GCTTACCG"]`. The first two genes in the bank are one mutation from the start. Only `GCTTACAG` differs from the target in a single position, so the shortest route takes two mutations.

### Algorithm

1. Start with the initial gene at distance zero and mark it visited.
2. Remove the next gene from the queue. Return its distance if it is the target.
3. Compare it with every unvisited bank entry. If they differ at exactly one letter, mark that entry visited and enqueue it at distance one greater.
4. Return `-1` if the queue becomes empty.

::tabs-start

```python
class Solution:
    def minMutation(self, startGene: str, endGene: str, bank: List[str]) -> int:
        queue = deque([(startGene, 0)])
        seen = {startGene}
        while queue:
            gene, steps = queue.popleft()
            if gene == endGene:
                return steps
            for other in bank:
                if other not in seen and sum(a != b for a, b in zip(gene, other)) == 1:
                    seen.add(other)
                    queue.append((other, steps + 1))
        return -1
```

```java
class Solution {
    public int minMutation(String startGene, String endGene, String[] bank) {
        Queue<String> q = new ArrayDeque<>();
        Set<String> seen = new HashSet<>();
        q.add(startGene);
        seen.add(startGene);
        for (int steps = 0; !q.isEmpty(); steps++) {
            for (int count = q.size(); count > 0; count--) {
                String gene = q.remove();
                if (gene.equals(endGene)) return steps;
                for (String other : bank) {
                    int diff = 0;
                    for (int i = 0; i < 8; i++) {
                        if (gene.charAt(i) != other.charAt(i)) diff++;
                    }
                    if (diff == 1 && seen.add(other)) q.add(other);
                }
            }
        }
        return -1;
    }
}
```

```cpp
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        queue<string> q;
        q.push(startGene);
        unordered_set<string> seen{startGene};
        for (int steps = 0; !q.empty(); steps++) {
            for (int count = q.size(); count > 0; count--) {
                string gene = q.front();
                q.pop();
                if (gene == endGene) return steps;
                for (const string& next : bank) {
                    int diff = 0;
                    for (int i = 0; i < 8; i++) diff += gene[i] != next[i];
                    if (diff == 1 && seen.insert(next).second) q.push(next);
                }
            }
        }
        return -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} startGene
     * @param {string} endGene
     * @param {string[]} bank
     * @return {number}
     */
    minMutation(startGene, endGene, bank) {
        const queue = [[startGene, 0]];
        const seen = new Set([startGene]);
        for (let i = 0; i < queue.length; i++) {
            const [gene, steps] = queue[i];
            if (gene === endGene) return steps;
            for (const other of bank) {
                let diff = 0;
                for (let j = 0; j < 8; j++) if (gene[j] !== other[j]) diff++;
                if (diff === 1 && !seen.has(other)) {
                    seen.add(other);
                    queue.push([other, steps + 1]);
                }
            }
        }
        return -1;
    }
}
```

```csharp
public class Solution {
    public int MinMutation(string startGene, string endGene, string[] bank) {
        var q = new Queue<string>();
        var seen = new HashSet<string>();
        q.Enqueue(startGene);
        seen.Add(startGene);
        for (int steps = 0; q.Count > 0; steps++) {
            for (int count = q.Count; count > 0; count--) {
                string gene = q.Dequeue();
                if (gene == endGene) return steps;
                foreach (string other in bank) {
                    int diff = 0;
                    for (int i = 0; i < 8; i++) {
                        if (gene[i] != other[i]) diff++;
                    }
                    if (diff == 1 && seen.Add(other)) q.Enqueue(other);
                }
            }
        }
        return -1;
    }
}
```

```go
func minMutation(startGene string, endGene string, bank []string) int {
	queue := []string{startGene}
	seen := map[string]bool{startGene: true}
	for steps := 0; len(queue) > 0; steps++ {
		for count := len(queue); count > 0; count-- {
			gene := queue[0]
			queue = queue[1:]
			if gene == endGene {
				return steps
			}
			for _, other := range bank {
				diff := 0
				for i := 0; i < 8; i++ {
					if gene[i] != other[i] {
						diff++
					}
				}
				if diff == 1 && !seen[other] {
					seen[other] = true
					queue = append(queue, other)
				}
			}
		}
	}
	return -1
}
```

```kotlin
class Solution {
    fun minMutation(startGene: String, endGene: String, bank: Array<String>): Int {
        val q = ArrayDeque<String>()
        q.add(startGene)
        val seen = mutableSetOf(startGene)
        var steps = 0
        while (q.isNotEmpty()) {
            repeat(q.size) {
                val gene = q.removeFirst()
                if (gene == endGene) return steps
                for (other in bank) {
                    val diff = gene.indices.count { gene[it] != other[it] }
                    if (diff == 1 && seen.add(other)) q.add(other)
                }
            }
            steps++
        }
        return -1
    }
}
```

```swift
class Solution {
    func minMutation(_ startGene: String, _ endGene: String, _ bank: [String]) -> Int {
        var queue = [(startGene, 0)]
        var seen: Set<String> = [startGene]
        var i = 0
        while i < queue.count {
            let (gene, steps) = queue[i]
            i += 1
            if gene == endGene { return steps }
            for other in bank {
                var diff = 0
                for (a, b) in zip(gene, other) where a != b { diff += 1 }
                if diff == 1 && seen.insert(other).inserted {
                    queue.append((other, steps + 1))
                }
            }
        }
        return -1
    }
}
```

```rust
impl Solution {
    pub fn min_mutation(start_gene: String, end_gene: String, bank: Vec<String>) -> i32 {
        let mut queue = VecDeque::from([(start_gene.as_str(), 0)]);
        let mut seen = HashSet::from([start_gene.as_str()]);
        while let Some((gene, steps)) = queue.pop_front() {
            if gene == end_gene {
                return steps;
            }
            for other in &bank {
                let diff = gene
                    .bytes()
                    .zip(other.bytes())
                    .filter(|(a, b)| a != b)
                    .count();
                if diff == 1 && seen.insert(other.as_str()) {
                    queue.push_back((other.as_str(), steps + 1));
                }
            }
        }
        -1
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} startGene
     * @param {string} endGene
     * @param {string[]} bank
     * @return {number}
     */
    minMutation(startGene: string, endGene: string, bank: string[]): number {
        const queue: [string, number][] = [[startGene, 0]];
        const seen = new Set([startGene]);
        for (let i = 0; i < queue.length; i++) {
            const [gene, steps] = queue[i];
            if (gene === endGene) return steps;
            for (const other of bank) {
                let diff = 0;
                for (let j = 0; j < 8; j++) if (gene[j] !== other[j]) diff++;
                if (diff === 1 && !seen.has(other)) {
                    seen.add(other);
                    queue.push([other, steps + 1]);
                }
            }
        }
        return -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** For a bank of $b$ genes of length $L$, each of at most $b + 1$ visited genes requires at most $b$ comparisons, giving $O((b+1)^2 L)$ time.
- **Space complexity:** $O((b+1)L)$ to store the queue and visited genes, allowing for string copies.

---

## Common Pitfalls

The initial gene is a valid starting point even when absent from the bank. Handle a matching start and target before rejecting an empty bank.
