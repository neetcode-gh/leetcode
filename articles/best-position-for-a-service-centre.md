## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Euclidean Distance** - Computing the straight-line distance between two points
- **Convex Functions** - Knowing that a function with a single valley can be minimized by repeatedly narrowing a range
- **Ternary Search** - Locating the minimum of a one-variable convex function by comparing two interior points
- **Iterative Numerical Methods** - Repeating an update step until the answer stops changing

---

## 1. Nested Ternary Search

### Intuition

Let $f(x, y)$ be the sum of distances from the point $(x, y)$ to every customer. Each distance is a convex function of $(x, y)$, and a sum of convex functions is convex, so $f$ has a single valley with no separate local minima.

That makes a search on each axis safe. If we fix `x`, then $f(x, y)$ as a function of `y` is convex, so we can find its minimum with ternary search. Let $g(x)$ be that minimum over `y`. Minimizing a convex function over one variable keeps it convex, so $g(x)$ is convex too, and a second ternary search over `x` finds its minimum.

Each ternary search compares two interior points of the current range and discards the third of the range that cannot contain the minimum. The coordinates are between `0` and `100`, so both searches start on `[0, 100]`. Repeating a fixed number of times shrinks the range far below the required precision.

### Algorithm

1. Define `distSum(x, y)` as the sum of the distances from `(x, y)` to every customer.
2. Define `bestForX(x)`:
    - Set `lo = 0` and `hi = 100`.
    - Repeat `100` times: let `m1 = lo + (hi - lo) / 3` and `m2 = hi - (hi - lo) / 3`. If `distSum(x, m1) < distSum(x, m2)`, set `hi = m2`, otherwise set `lo = m1`.
    - Return `distSum(x, (lo + hi) / 2)`.
3. Run the same ternary search over `x` on `[0, 100]`, comparing `bestForX(m1)` with `bestForX(m2)`.
4. Return `bestForX` at the midpoint of the final range.

::tabs-start

```python
class Solution:
    def getMinDistSum(self, positions: List[List[int]]) -> float:
        def dist_sum(x, y):
            return sum(math.hypot(px - x, py - y) for px, py in positions)

        def best_for_x(x):
            lo, hi = 0.0, 100.0
            for _ in range(100):
                m1 = lo + (hi - lo) / 3
                m2 = hi - (hi - lo) / 3
                if dist_sum(x, m1) < dist_sum(x, m2):
                    hi = m2
                else:
                    lo = m1
            return dist_sum(x, (lo + hi) / 2)

        lo, hi = 0.0, 100.0
        for _ in range(100):
            m1 = lo + (hi - lo) / 3
            m2 = hi - (hi - lo) / 3
            if best_for_x(m1) < best_for_x(m2):
                hi = m2
            else:
                lo = m1

        return best_for_x((lo + hi) / 2)
```

```java
public class Solution {
    public double getMinDistSum(int[][] positions) {
        double lo = 0, hi = 100;
        for (int i = 0; i < 100; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (bestForX(positions, m1) < bestForX(positions, m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return bestForX(positions, (lo + hi) / 2);
    }

    private double bestForX(int[][] positions, double x) {
        double lo = 0, hi = 100;
        for (int i = 0; i < 100; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (distSum(positions, x, m1) < distSum(positions, x, m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return distSum(positions, x, (lo + hi) / 2);
    }

    private double distSum(int[][] positions, double x, double y) {
        double total = 0;
        for (int[] p : positions) {
            total += Math.hypot(p[0] - x, p[1] - y);
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    double getMinDistSum(vector<vector<int>>& positions) {
        auto distSum = [&](double x, double y) {
            double total = 0;
            for (auto& p : positions) {
                total += hypot(p[0] - x, p[1] - y);
            }
            return total;
        };

        auto bestForX = [&](double x) {
            double lo = 0, hi = 100;
            for (int i = 0; i < 100; i++) {
                double m1 = lo + (hi - lo) / 3;
                double m2 = hi - (hi - lo) / 3;
                if (distSum(x, m1) < distSum(x, m2)) {
                    hi = m2;
                } else {
                    lo = m1;
                }
            }
            return distSum(x, (lo + hi) / 2);
        };

        double lo = 0, hi = 100;
        for (int i = 0; i < 100; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (bestForX(m1) < bestForX(m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return bestForX((lo + hi) / 2);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} positions
     * @return {number}
     */
    getMinDistSum(positions) {
        const distSum = (x, y) => {
            let total = 0;
            for (const [px, py] of positions) {
                total += Math.hypot(px - x, py - y);
            }
            return total;
        };

        const bestForX = (x) => {
            let lo = 0, hi = 100;
            for (let i = 0; i < 100; i++) {
                const m1 = lo + (hi - lo) / 3;
                const m2 = hi - (hi - lo) / 3;
                if (distSum(x, m1) < distSum(x, m2)) {
                    hi = m2;
                } else {
                    lo = m1;
                }
            }
            return distSum(x, (lo + hi) / 2);
        };

        let lo = 0, hi = 100;
        for (let i = 0; i < 100; i++) {
            const m1 = lo + (hi - lo) / 3;
            const m2 = hi - (hi - lo) / 3;
            if (bestForX(m1) < bestForX(m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return bestForX((lo + hi) / 2);
    }
}
```

```csharp
public class Solution {
    public double GetMinDistSum(int[][] positions) {
        double lo = 0, hi = 100;
        for (int i = 0; i < 100; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (BestForX(positions, m1) < BestForX(positions, m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return BestForX(positions, (lo + hi) / 2);
    }

    private double BestForX(int[][] positions, double x) {
        double lo = 0, hi = 100;
        for (int i = 0; i < 100; i++) {
            double m1 = lo + (hi - lo) / 3;
            double m2 = hi - (hi - lo) / 3;
            if (DistSum(positions, x, m1) < DistSum(positions, x, m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return DistSum(positions, x, (lo + hi) / 2);
    }

    private double DistSum(int[][] positions, double x, double y) {
        double total = 0;
        foreach (int[] p in positions) {
            double dx = p[0] - x;
            double dy = p[1] - y;
            total += Math.Sqrt(dx * dx + dy * dy);
        }
        return total;
    }
}
```

```go
func getMinDistSum(positions [][]int) float64 {
    distSum := func(x, y float64) float64 {
        total := 0.0
        for _, p := range positions {
            total += math.Hypot(float64(p[0])-x, float64(p[1])-y)
        }
        return total
    }

    bestForX := func(x float64) float64 {
        lo, hi := 0.0, 100.0
        for i := 0; i < 100; i++ {
            m1 := lo + (hi-lo)/3
            m2 := hi - (hi-lo)/3
            if distSum(x, m1) < distSum(x, m2) {
                hi = m2
            } else {
                lo = m1
            }
        }
        return distSum(x, (lo+hi)/2)
    }

    lo, hi := 0.0, 100.0
    for i := 0; i < 100; i++ {
        m1 := lo + (hi-lo)/3
        m2 := hi - (hi-lo)/3
        if bestForX(m1) < bestForX(m2) {
            hi = m2
        } else {
            lo = m1
        }
    }

    return bestForX((lo + hi) / 2)
}
```

```kotlin
class Solution {
    fun getMinDistSum(positions: Array<IntArray>): Double {
        fun distSum(x: Double, y: Double): Double {
            var total = 0.0
            for (p in positions) {
                total += Math.hypot(p[0] - x, p[1] - y)
            }
            return total
        }

        fun bestForX(x: Double): Double {
            var lo = 0.0
            var hi = 100.0
            repeat(100) {
                val m1 = lo + (hi - lo) / 3
                val m2 = hi - (hi - lo) / 3
                if (distSum(x, m1) < distSum(x, m2)) {
                    hi = m2
                } else {
                    lo = m1
                }
            }
            return distSum(x, (lo + hi) / 2)
        }

        var lo = 0.0
        var hi = 100.0
        repeat(100) {
            val m1 = lo + (hi - lo) / 3
            val m2 = hi - (hi - lo) / 3
            if (bestForX(m1) < bestForX(m2)) {
                hi = m2
            } else {
                lo = m1
            }
        }

        return bestForX((lo + hi) / 2)
    }
}
```

```swift
class Solution {
    func getMinDistSum(_ positions: [[Int]]) -> Double {
        func distSum(_ x: Double, _ y: Double) -> Double {
            var total = 0.0
            for p in positions {
                total += hypot(Double(p[0]) - x, Double(p[1]) - y)
            }
            return total
        }

        func bestForX(_ x: Double) -> Double {
            var lo = 0.0
            var hi = 100.0
            for _ in 0..<100 {
                let m1 = lo + (hi - lo) / 3
                let m2 = hi - (hi - lo) / 3
                if distSum(x, m1) < distSum(x, m2) {
                    hi = m2
                } else {
                    lo = m1
                }
            }
            return distSum(x, (lo + hi) / 2)
        }

        var lo = 0.0
        var hi = 100.0
        for _ in 0..<100 {
            let m1 = lo + (hi - lo) / 3
            let m2 = hi - (hi - lo) / 3
            if bestForX(m1) < bestForX(m2) {
                hi = m2
            } else {
                lo = m1
            }
        }

        return bestForX((lo + hi) / 2)
    }
}
```

```rust
impl Solution {
    pub fn get_min_dist_sum(positions: Vec<Vec<i32>>) -> f64 {
        let dist_sum = |x: f64, y: f64| -> f64 {
            positions
                .iter()
                .map(|p| (p[0] as f64 - x).hypot(p[1] as f64 - y))
                .sum()
        };

        let best_for_x = |x: f64| -> f64 {
            let (mut lo, mut hi) = (0.0_f64, 100.0_f64);
            for _ in 0..100 {
                let m1 = lo + (hi - lo) / 3.0;
                let m2 = hi - (hi - lo) / 3.0;
                if dist_sum(x, m1) < dist_sum(x, m2) {
                    hi = m2;
                } else {
                    lo = m1;
                }
            }
            dist_sum(x, (lo + hi) / 2.0)
        };

        let (mut lo, mut hi) = (0.0_f64, 100.0_f64);
        for _ in 0..100 {
            let m1 = lo + (hi - lo) / 3.0;
            let m2 = hi - (hi - lo) / 3.0;
            if best_for_x(m1) < best_for_x(m2) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        best_for_x((lo + hi) / 2.0)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} positions
     * @return {number}
     */
    getMinDistSum(positions: number[][]): number {
        const distSum = (x: number, y: number): number => {
            let total = 0;
            for (const [px, py] of positions) {
                total += Math.hypot(px - x, py - y);
            }
            return total;
        };

        const bestForX = (x: number): number => {
            let lo = 0, hi = 100;
            for (let i = 0; i < 100; i++) {
                const m1 = lo + (hi - lo) / 3;
                const m2 = hi - (hi - lo) / 3;
                if (distSum(x, m1) < distSum(x, m2)) {
                    hi = m2;
                } else {
                    lo = m1;
                }
            }
            return distSum(x, (lo + hi) / 2);
        };

        let lo = 0, hi = 100;
        for (let i = 0; i < 100; i++) {
            const m1 = lo + (hi - lo) / 3;
            const m2 = hi - (hi - lo) / 3;
            if (bestForX(m1) < bestForX(m2)) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        return bestForX((lo + hi) / 2);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot I^2)$
- Space complexity: $O(1)$

> Where $n$ is the number of customers (the length of `positions`) and $I$ is the number of ternary-search iterations per axis (`100` here).

---

## 2. Weiszfeld's Iteration

### Intuition

The point that minimizes the sum of distances is where the pulls of all customers balance out. If the center is at `(x, y)` and customer `i` is at distance $d_i$, setting the gradient to zero shows the best point is a weighted average of the customers, with weights $1 / d_i$:

$$x = \frac{\sum p_x / d_i}{\sum 1 / d_i}, \qquad y = \frac{\sum p_y / d_i}{\sum 1 / d_i}$$

The weights depend on the point itself, so we cannot solve this directly. Instead, start at the average of all customers, compute the weights, move to the weighted average, and repeat. Each step lowers the total distance, and we stop when the step becomes tiny.

One case needs care. If the center lands exactly on a customer, its distance is `0` and the weight $1 / d_i$ is undefined. We skip such customers and count them as `coincident`. The center is optimal when it sits on customers whose combined pull from everyone else is no larger than the number of customers there. Otherwise we blend the new point with the current one by the factor `t = coincident / pull`, which moves the center off the spot in the direction of decrease. Finally, we also compare the result with the total at each customer's own location, since the minimum can be exactly on a customer.

### Algorithm

1. Start with `(x, y)` set to the average of all customers.
2. Repeat up to `100000` times:
    - For each customer at distance `d` from `(x, y)`: if `d < 1e-12`, increment `coincident` and skip it. Otherwise add `1 / d` to `weight`, `px / d` to `sumX`, `py / d` to `sumY`, and the vector `(px - x, py - y) / d` to `(pullX, pullY)`.
    - If `weight == 0`, stop.
    - Let `(nx, ny) = (sumX / weight, sumY / weight)`.
    - If `coincident > 0`, let `pull = hypot(pullX, pullY)`. If `pull <= coincident`, stop since the current point is optimal. Otherwise let `t = coincident / pull` and set `nx = (1 - t) * nx + t * x`, `ny = (1 - t) * ny + t * y`.
    - Let `moved` be the distance from `(x, y)` to `(nx, ny)`. Set `(x, y) = (nx, ny)`, and stop if `moved < 1e-10`.
3. Take the smaller of the total at the final `(x, y)` and the total at each customer's location.
4. Return it.

::tabs-start

```python
class Solution:
    def getMinDistSum(self, positions: List[List[int]]) -> float:
        def total(x, y):
            return sum(math.hypot(px - x, py - y) for px, py in positions)

        n = len(positions)
        x = sum(p[0] for p in positions) / n
        y = sum(p[1] for p in positions) / n

        for _ in range(100000):
            coincident = 0
            weight = sum_x = sum_y = pull_x = pull_y = 0.0
            for px, py in positions:
                d = math.hypot(px - x, py - y)
                if d < 1e-12:
                    coincident += 1
                    continue
                weight += 1 / d
                sum_x += px / d
                sum_y += py / d
                pull_x += (px - x) / d
                pull_y += (py - y) / d

            if weight == 0:
                break

            nx, ny = sum_x / weight, sum_y / weight
            if coincident > 0:
                pull = math.hypot(pull_x, pull_y)
                if pull <= coincident:
                    break
                t = coincident / pull
                nx = (1 - t) * nx + t * x
                ny = (1 - t) * ny + t * y

            moved = math.hypot(nx - x, ny - y)
            x, y = nx, ny
            if moved < 1e-10:
                break

        best = total(x, y)
        for px, py in positions:
            best = min(best, total(px, py))
        return best
```

```java
public class Solution {
    public double getMinDistSum(int[][] positions) {
        int n = positions.length;
        double x = 0, y = 0;
        for (int[] p : positions) {
            x += p[0];
            y += p[1];
        }
        x /= n;
        y /= n;

        for (int iter = 0; iter < 100000; iter++) {
            int coincident = 0;
            double weight = 0, sumX = 0, sumY = 0, pullX = 0, pullY = 0;
            for (int[] p : positions) {
                double d = Math.hypot(p[0] - x, p[1] - y);
                if (d < 1e-12) {
                    coincident++;
                    continue;
                }
                weight += 1 / d;
                sumX += p[0] / d;
                sumY += p[1] / d;
                pullX += (p[0] - x) / d;
                pullY += (p[1] - y) / d;
            }

            if (weight == 0) {
                break;
            }

            double nx = sumX / weight;
            double ny = sumY / weight;
            if (coincident > 0) {
                double pull = Math.hypot(pullX, pullY);
                if (pull <= coincident) {
                    break;
                }
                double t = coincident / pull;
                nx = (1 - t) * nx + t * x;
                ny = (1 - t) * ny + t * y;
            }

            double moved = Math.hypot(nx - x, ny - y);
            x = nx;
            y = ny;
            if (moved < 1e-10) {
                break;
            }
        }

        double best = total(positions, x, y);
        for (int[] p : positions) {
            best = Math.min(best, total(positions, p[0], p[1]));
        }
        return best;
    }

    private double total(int[][] positions, double x, double y) {
        double sum = 0;
        for (int[] p : positions) {
            sum += Math.hypot(p[0] - x, p[1] - y);
        }
        return sum;
    }
}
```

```cpp
class Solution {
public:
    double getMinDistSum(vector<vector<int>>& positions) {
        auto total = [&](double x, double y) {
            double sum = 0;
            for (auto& p : positions) {
                sum += hypot(p[0] - x, p[1] - y);
            }
            return sum;
        };

        int n = positions.size();
        double x = 0, y = 0;
        for (auto& p : positions) {
            x += p[0];
            y += p[1];
        }
        x /= n;
        y /= n;

        for (int iter = 0; iter < 100000; iter++) {
            int coincident = 0;
            double weight = 0, sumX = 0, sumY = 0, pullX = 0, pullY = 0;
            for (auto& p : positions) {
                double d = hypot(p[0] - x, p[1] - y);
                if (d < 1e-12) {
                    coincident++;
                    continue;
                }
                weight += 1 / d;
                sumX += p[0] / d;
                sumY += p[1] / d;
                pullX += (p[0] - x) / d;
                pullY += (p[1] - y) / d;
            }

            if (weight == 0) {
                break;
            }

            double nx = sumX / weight;
            double ny = sumY / weight;
            if (coincident > 0) {
                double pull = hypot(pullX, pullY);
                if (pull <= coincident) {
                    break;
                }
                double t = coincident / pull;
                nx = (1 - t) * nx + t * x;
                ny = (1 - t) * ny + t * y;
            }

            double moved = hypot(nx - x, ny - y);
            x = nx;
            y = ny;
            if (moved < 1e-10) {
                break;
            }
        }

        double best = total(x, y);
        for (auto& p : positions) {
            best = min(best, total(p[0], p[1]));
        }
        return best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} positions
     * @return {number}
     */
    getMinDistSum(positions) {
        const total = (x, y) => {
            let sum = 0;
            for (const [px, py] of positions) {
                sum += Math.hypot(px - x, py - y);
            }
            return sum;
        };

        const n = positions.length;
        let x = 0, y = 0;
        for (const [px, py] of positions) {
            x += px;
            y += py;
        }
        x /= n;
        y /= n;

        for (let iter = 0; iter < 100000; iter++) {
            let coincident = 0;
            let weight = 0, sumX = 0, sumY = 0, pullX = 0, pullY = 0;
            for (const [px, py] of positions) {
                const d = Math.hypot(px - x, py - y);
                if (d < 1e-12) {
                    coincident++;
                    continue;
                }
                weight += 1 / d;
                sumX += px / d;
                sumY += py / d;
                pullX += (px - x) / d;
                pullY += (py - y) / d;
            }

            if (weight === 0) {
                break;
            }

            let nx = sumX / weight;
            let ny = sumY / weight;
            if (coincident > 0) {
                const pull = Math.hypot(pullX, pullY);
                if (pull <= coincident) {
                    break;
                }
                const t = coincident / pull;
                nx = (1 - t) * nx + t * x;
                ny = (1 - t) * ny + t * y;
            }

            const moved = Math.hypot(nx - x, ny - y);
            x = nx;
            y = ny;
            if (moved < 1e-10) {
                break;
            }
        }

        let best = total(x, y);
        for (const [px, py] of positions) {
            best = Math.min(best, total(px, py));
        }
        return best;
    }
}
```

```csharp
public class Solution {
    public double GetMinDistSum(int[][] positions) {
        int n = positions.Length;
        double x = 0, y = 0;
        foreach (int[] p in positions) {
            x += p[0];
            y += p[1];
        }
        x /= n;
        y /= n;

        for (int iter = 0; iter < 100000; iter++) {
            int coincident = 0;
            double weight = 0, sumX = 0, sumY = 0, pullX = 0, pullY = 0;
            foreach (int[] p in positions) {
                double d = Dist(p[0] - x, p[1] - y);
                if (d < 1e-12) {
                    coincident++;
                    continue;
                }
                weight += 1 / d;
                sumX += p[0] / d;
                sumY += p[1] / d;
                pullX += (p[0] - x) / d;
                pullY += (p[1] - y) / d;
            }

            if (weight == 0) {
                break;
            }

            double nx = sumX / weight;
            double ny = sumY / weight;
            if (coincident > 0) {
                double pull = Dist(pullX, pullY);
                if (pull <= coincident) {
                    break;
                }
                double t = coincident / pull;
                nx = (1 - t) * nx + t * x;
                ny = (1 - t) * ny + t * y;
            }

            double moved = Dist(nx - x, ny - y);
            x = nx;
            y = ny;
            if (moved < 1e-10) {
                break;
            }
        }

        double best = Total(positions, x, y);
        foreach (int[] p in positions) {
            best = Math.Min(best, Total(positions, p[0], p[1]));
        }
        return best;
    }

    private double Dist(double dx, double dy) {
        return Math.Sqrt(dx * dx + dy * dy);
    }

    private double Total(int[][] positions, double x, double y) {
        double sum = 0;
        foreach (int[] p in positions) {
            sum += Dist(p[0] - x, p[1] - y);
        }
        return sum;
    }
}
```

```go
func getMinDistSum(positions [][]int) float64 {
    total := func(x, y float64) float64 {
        sum := 0.0
        for _, p := range positions {
            sum += math.Hypot(float64(p[0])-x, float64(p[1])-y)
        }
        return sum
    }

    n := float64(len(positions))
    x, y := 0.0, 0.0
    for _, p := range positions {
        x += float64(p[0])
        y += float64(p[1])
    }
    x /= n
    y /= n

    for iter := 0; iter < 100000; iter++ {
        coincident := 0
        weight, sumX, sumY, pullX, pullY := 0.0, 0.0, 0.0, 0.0, 0.0
        for _, p := range positions {
            px, py := float64(p[0]), float64(p[1])
            d := math.Hypot(px-x, py-y)
            if d < 1e-12 {
                coincident++
                continue
            }
            weight += 1 / d
            sumX += px / d
            sumY += py / d
            pullX += (px - x) / d
            pullY += (py - y) / d
        }

        if weight == 0 {
            break
        }

        nx, ny := sumX/weight, sumY/weight
        if coincident > 0 {
            pull := math.Hypot(pullX, pullY)
            if pull <= float64(coincident) {
                break
            }
            t := float64(coincident) / pull
            nx = (1-t)*nx + t*x
            ny = (1-t)*ny + t*y
        }

        moved := math.Hypot(nx-x, ny-y)
        x, y = nx, ny
        if moved < 1e-10 {
            break
        }
    }

    best := total(x, y)
    for _, p := range positions {
        best = math.Min(best, total(float64(p[0]), float64(p[1])))
    }
    return best
}
```

```kotlin
class Solution {
    fun getMinDistSum(positions: Array<IntArray>): Double {
        fun total(x: Double, y: Double): Double {
            var sum = 0.0
            for (p in positions) {
                sum += Math.hypot(p[0] - x, p[1] - y)
            }
            return sum
        }

        val n = positions.size
        var x = positions.sumOf { it[0].toDouble() } / n
        var y = positions.sumOf { it[1].toDouble() } / n

        for (iter in 0 until 100000) {
            var coincident = 0
            var weight = 0.0
            var sumX = 0.0
            var sumY = 0.0
            var pullX = 0.0
            var pullY = 0.0
            for (p in positions) {
                val d = Math.hypot(p[0] - x, p[1] - y)
                if (d < 1e-12) {
                    coincident++
                    continue
                }
                weight += 1 / d
                sumX += p[0] / d
                sumY += p[1] / d
                pullX += (p[0] - x) / d
                pullY += (p[1] - y) / d
            }

            if (weight == 0.0) {
                break
            }

            var nx = sumX / weight
            var ny = sumY / weight
            if (coincident > 0) {
                val pull = Math.hypot(pullX, pullY)
                if (pull <= coincident) {
                    break
                }
                val t = coincident / pull
                nx = (1 - t) * nx + t * x
                ny = (1 - t) * ny + t * y
            }

            val moved = Math.hypot(nx - x, ny - y)
            x = nx
            y = ny
            if (moved < 1e-10) {
                break
            }
        }

        var best = total(x, y)
        for (p in positions) {
            best = minOf(best, total(p[0].toDouble(), p[1].toDouble()))
        }
        return best
    }
}
```

```swift
class Solution {
    func getMinDistSum(_ positions: [[Int]]) -> Double {
        func total(_ x: Double, _ y: Double) -> Double {
            var sum = 0.0
            for p in positions {
                sum += hypot(Double(p[0]) - x, Double(p[1]) - y)
            }
            return sum
        }

        let n = Double(positions.count)
        var x = 0.0
        var y = 0.0
        for p in positions {
            x += Double(p[0])
            y += Double(p[1])
        }
        x /= n
        y /= n

        for _ in 0..<100000 {
            var coincident = 0
            var weight = 0.0
            var sumX = 0.0
            var sumY = 0.0
            var pullX = 0.0
            var pullY = 0.0
            for p in positions {
                let px = Double(p[0])
                let py = Double(p[1])
                let d = hypot(px - x, py - y)
                if d < 1e-12 {
                    coincident += 1
                    continue
                }
                weight += 1 / d
                sumX += px / d
                sumY += py / d
                pullX += (px - x) / d
                pullY += (py - y) / d
            }

            if weight == 0 {
                break
            }

            var nx = sumX / weight
            var ny = sumY / weight
            if coincident > 0 {
                let pull = hypot(pullX, pullY)
                if pull <= Double(coincident) {
                    break
                }
                let t = Double(coincident) / pull
                nx = (1 - t) * nx + t * x
                ny = (1 - t) * ny + t * y
            }

            let moved = hypot(nx - x, ny - y)
            x = nx
            y = ny
            if moved < 1e-10 {
                break
            }
        }

        var best = total(x, y)
        for p in positions {
            best = min(best, total(Double(p[0]), Double(p[1])))
        }
        return best
    }
}
```

```rust
impl Solution {
    pub fn get_min_dist_sum(positions: Vec<Vec<i32>>) -> f64 {
        let total = |x: f64, y: f64| -> f64 {
            positions
                .iter()
                .map(|p| (p[0] as f64 - x).hypot(p[1] as f64 - y))
                .sum()
        };

        let n = positions.len() as f64;
        let mut x = positions.iter().map(|p| p[0] as f64).sum::<f64>() / n;
        let mut y = positions.iter().map(|p| p[1] as f64).sum::<f64>() / n;

        for _ in 0..100000 {
            let mut coincident = 0.0_f64;
            let (mut weight, mut sum_x, mut sum_y) = (0.0_f64, 0.0_f64, 0.0_f64);
            let (mut pull_x, mut pull_y) = (0.0_f64, 0.0_f64);
            for p in &positions {
                let (px, py) = (p[0] as f64, p[1] as f64);
                let d = (px - x).hypot(py - y);
                if d < 1e-12 {
                    coincident += 1.0;
                    continue;
                }
                weight += 1.0 / d;
                sum_x += px / d;
                sum_y += py / d;
                pull_x += (px - x) / d;
                pull_y += (py - y) / d;
            }

            if weight == 0.0 {
                break;
            }

            let mut nx = sum_x / weight;
            let mut ny = sum_y / weight;
            if coincident > 0.0 {
                let pull = pull_x.hypot(pull_y);
                if pull <= coincident {
                    break;
                }
                let t = coincident / pull;
                nx = (1.0 - t) * nx + t * x;
                ny = (1.0 - t) * ny + t * y;
            }

            let moved = (nx - x).hypot(ny - y);
            x = nx;
            y = ny;
            if moved < 1e-10 {
                break;
            }
        }

        let mut best = total(x, y);
        for p in &positions {
            best = best.min(total(p[0] as f64, p[1] as f64));
        }
        best
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} positions
     * @return {number}
     */
    getMinDistSum(positions: number[][]): number {
        const total = (x: number, y: number): number => {
            let sum = 0;
            for (const [px, py] of positions) {
                sum += Math.hypot(px - x, py - y);
            }
            return sum;
        };

        const n = positions.length;
        let x = 0, y = 0;
        for (const [px, py] of positions) {
            x += px;
            y += py;
        }
        x /= n;
        y /= n;

        for (let iter = 0; iter < 100000; iter++) {
            let coincident = 0;
            let weight = 0, sumX = 0, sumY = 0, pullX = 0, pullY = 0;
            for (const [px, py] of positions) {
                const d = Math.hypot(px - x, py - y);
                if (d < 1e-12) {
                    coincident++;
                    continue;
                }
                weight += 1 / d;
                sumX += px / d;
                sumY += py / d;
                pullX += (px - x) / d;
                pullY += (py - y) / d;
            }

            if (weight === 0) {
                break;
            }

            let nx = sumX / weight;
            let ny = sumY / weight;
            if (coincident > 0) {
                const pull = Math.hypot(pullX, pullY);
                if (pull <= coincident) {
                    break;
                }
                const t = coincident / pull;
                nx = (1 - t) * nx + t * x;
                ny = (1 - t) * ny + t * y;
            }

            const moved = Math.hypot(nx - x, ny - y);
            x = nx;
            y = ny;
            if (moved < 1e-10) {
                break;
            }
        }

        let best = total(x, y);
        for (const [px, py] of positions) {
            best = Math.min(best, total(px, py));
        }
        return best;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot T + n^2)$
- Space complexity: $O(1)$

> Where $n$ is the number of customers (the length of `positions`) and $T$ is the number of iterations until the point stops moving (at most `100000`). The final comparison against every customer's location adds $O(n^2)$.

---

## Common Pitfalls

### Using the Average Point as the Answer

The average of the customers minimizes the sum of squared distances, not the sum of distances. In example 3 the best spot is the customer at `(5, 1)`, not the average point `(5, 1/3)`. The correct point is the geometric median, so it needs a search or an iteration like the two above.

### Dividing by a Zero Distance

When the center lands exactly on a customer, the weight $1 / d$ is infinite. Skip customers that are closer than a tiny threshold and handle them separately, otherwise the iteration produces `NaN` or `Infinity` (or, in Python, raises `ZeroDivisionError`).

### Missing a Minimum That Sits on a Customer

The best center can be exactly at one of the customers, as in example 3, where it is `(5, 1)`. Weiszfeld's iteration moves toward such a point but is not guaranteed to land on it, so also compare the final answer against the total at each customer's location. The check is cheap and makes the answer exact in that case.

### Searching Over an Incorrect Range

The coordinates are between `0` and `100`, and the best point is always inside their bounding box. Starting a ternary search on a range that is too narrow misses the minimum, while a range far larger than needed wastes iterations.
