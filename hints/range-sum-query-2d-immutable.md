<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(mn)</code> setup time and space for an m by n matrix, then <code>O(1)</code> per query.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>How could a running sum in one dimension extend to rectangles that start at the top left?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build a table with an extra zero row and column. For each cell, add the totals above and to the left, then subtract their overlap and add the cell.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with the rectangle ending at the query's bottom right. Subtract the strips above and to the left of the query. Which corner did those strips subtract twice?</p>
</details>
