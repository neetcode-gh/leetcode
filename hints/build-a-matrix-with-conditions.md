<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(k² + E)</code> time and <code>O(k + E)</code> extra space beyond the output for E total conditions.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Do the row conditions constrain which column a value must occupy?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build two directed graphs over all values from 1 through <code>k</code>. One orders rows and the other orders columns.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Topologically sort each graph. If either order misses a value, a cycle makes the task impossible. Otherwise put each value at its row rank and column rank in a zero-filled matrix.</p>
</details>
