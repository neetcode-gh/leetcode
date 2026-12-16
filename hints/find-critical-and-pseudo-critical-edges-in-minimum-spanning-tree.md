<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(E² log V)</code> time and <code>O(V + E)</code> space for E edges and V vertices using union by size.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>First find the weight of a minimum spanning tree. What would prove that every optimal tree needs a particular edge?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Run Kruskal's algorithm while skipping that edge. Disconnection or a higher weight means the edge is critical.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For each noncritical edge, try taking it first in a fresh union-find, then finish in sorted order. Matching the baseline makes it pseudo-critical. Keep original edge indices.</p>
</details>
