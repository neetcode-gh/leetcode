<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(E + Q * (V + E))</code> time and <code>O(V + E)</code> space for V variables, E equations and Q queries.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If <code>a / b = 2</code> and <code>b / c = 3</code>, how do you get <code>a / c</code>?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build a graph with a weighted edge for each ratio and a reverse edge with its reciprocal.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Search from numerator to denominator while multiplying weights along the path. Reset visited nodes for each query. Check that both variables exist before treating a self-query as one.</p>
</details>
