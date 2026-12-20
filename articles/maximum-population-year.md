## Prerequisites

- **Difference Arrays** - Represent a range update by recording its two boundaries.
- **Prefix Sums** - Recover an active count from changes over time.

---

## 1. Sweep the Years With a Difference Array

### Intuition

Someone with the record `[1980,1990]` contributes one person to every year from `1980` through `1989`. We can represent all ten contributions with two changes. Add one when the person is born and subtract one in the year of death. A running sum carries the contribution through the intervening years.

Consider `[[1980,1990],[1986,1997],[1990,2002]]`. The population rises to one in `1980` and two in `1986`. In `1990`, one person leaves and another arrives, so the net change is zero. The population stays at two until `1997`. The earliest year at that peak is `1986`.

By recording all changes for a year before the sweep, we count births and deaths in that year together. This prevents a temporary overcount when both occur in the same year.

### Algorithm

1. Create an array of zero changes with one position for each year from `1950` through `2050`.
2. For each record `[birth, death]`, increment `delta[birth - 1950]` and decrement `delta[death - 1950]`.
3. Scan the array in chronological order, adding each change to the current population.
4. Whenever the population strictly exceeds the previous peak, save the new peak and the corresponding year.
5. Return the saved year.

::tabs-start

```python
class Solution:
    def maximumPopulation(self, logs: List[List[int]]) -> int:
        delta = [0] * 101
        for birth, death in logs:
            delta[birth - 1950] += 1
            delta[death - 1950] -= 1
        alive = peak = first = 0
        for i, change in enumerate(delta):
            alive += change
            if alive > peak:
                peak = alive
                first = 1950 + i
        return first
```

```java
class Solution {
    public int maximumPopulation(int[][] logs) {
        int[] delta = new int[101];
        for (int[] row : logs) {
            delta[row[0] - 1950]++;
            delta[row[1] - 1950]--;
        }
        int alive = 0, peak = 0, first = 1950;
        for (int i = 0; i < delta.length; i++) {
            alive += delta[i];
            if (alive > peak) {
                peak = alive;
                first = 1950 + i;
            }
        }
        return first;
    }
}
```

```cpp
class Solution {
public:
    int maximumPopulation(vector<vector<int>>& logs) {
        int delta[101] = {};
        for (const auto& row : logs) {
            delta[row[0] - 1950]++;
            delta[row[1] - 1950]--;
        }
        int alive = 0, peak = 0, first = 1950;
        for (int i = 0; i < 101; ++i) {
            alive += delta[i];
            if (alive > peak) {
                peak = alive;
                first = 1950 + i;
            }
        }
        return first;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} logs
     * @return {number}
     */
    maximumPopulation(logs) {
        const delta = new Array(101).fill(0);
        for (const [birth, death] of logs) {
            delta[birth - 1950]++;
            delta[death - 1950]--;
        }
        let alive = 0,
            peak = 0,
            first = 1950;
        for (let i = 0; i < delta.length; i++) {
            alive += delta[i];
            if (alive > peak) {
                peak = alive;
                first = 1950 + i;
            }
        }
        return first;
    }
}
```

```csharp
public class Solution {
    public int MaximumPopulation(int[][] logs) {
        int[] delta = new int[101];
        foreach (int[] row in logs) {
            delta[row[0] - 1950]++;
            delta[row[1] - 1950]--;
        }
        int alive = 0, peak = 0, first = 1950;
        for (int i = 0; i < delta.Length; i++) {
            alive += delta[i];
            if (alive > peak) {
                peak = alive;
                first = 1950 + i;
            }
        }
        return first;
    }
}
```

```go
func maximumPopulation(logs [][]int) int {
    var delta [101]int
    for _, row := range logs {
        delta[row[0]-1950]++
        delta[row[1]-1950]--
    }
    alive, peak, first := 0, 0, 1950
    for i, change := range delta {
        alive += change
        if alive > peak {
            peak = alive
            first = 1950 + i
        }
    }
    return first
}
```

```kotlin
class Solution {
    fun maximumPopulation(logs: Array<IntArray>): Int {
        val delta = IntArray(101)
        for ((birth, death) in logs) {
            delta[birth - 1950]++
            delta[death - 1950]--
        }
        var alive = 0
        var peak = 0
        var first = 1950
        for (i in delta.indices) {
            alive += delta[i]
            if (alive > peak) {
                peak = alive
                first = 1950 + i
            }
        }
        return first
    }
}
```

```swift
class Solution {
    func maximumPopulation(_ logs: [[Int]]) -> Int {
        var delta = Array(repeating: 0, count: 101)
        for row in logs {
            delta[row[0] - 1950] += 1
            delta[row[1] - 1950] -= 1
        }
        var alive = 0, peak = 0, first = 1950
        for i in delta.indices {
            alive += delta[i]
            if alive > peak {
                peak = alive
                first = 1950 + i
            }
        }
        return first
    }
}
```

```rust
impl Solution {
    pub fn maximum_population(logs: Vec<Vec<i32>>) -> i32 {
        let mut delta = [0; 101];
        for row in logs {
            delta[(row[0] - 1950) as usize] += 1;
            delta[(row[1] - 1950) as usize] -= 1;
        }
        let (mut alive, mut peak, mut first) = (0, 0, 1950);
        for (i, &change) in delta.iter().enumerate() {
            alive += change;
            if alive > peak {
                peak = alive;
                first = 1950 + i as i32;
            }
        }
        first
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} logs
     * @return {number}
     */
    maximumPopulation(logs: number[][]): number {
        const delta = new Array(101).fill(0);
        for (const [birth, death] of logs) {
            delta[birth - 1950]++;
            delta[death - 1950]--;
        }
        let alive = 0,
            peak = 0,
            first = 1950;
        for (let i = 0; i < delta.length; i++) {
            alive += delta[i];
            if (alive > peak) {
                peak = alive;
                first = 1950 + i;
            }
        }
        return first;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity is $O(n + Y)$ for recording the changes and scanning the years.
- Space complexity is $O(Y)$ for the difference array.

> Here $n$ is the number of records and $Y$ is the number of calendar years covered. The fixed range gives $Y = 101$, so time is $O(n)$ and extra space is $O(1)$.

---

## Common Pitfalls

### Counting the Year of Death

Subtracting at `death + 1` keeps a person in the population one year too long. A person who dies in `1990` makes their final contribution in `1989`.

### Overwriting the Earliest Peak

An update using `>=` would keep moving the answer forward during a tie. Using `>` preserves the first year when the maximum was reached.
