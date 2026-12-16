<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n²)</code> time for an n by n grid, with <code>O(log n)</code> stack space beyond the output using bottom-up merging.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>A uniform square needs only a leaf. What is the smallest square guaranteed to be uniform?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build the four equal quadrants recursively. What would let you replace all four children with a single leaf?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Merge only when all four results are leaves with the same value. Otherwise keep them in top-left, top-right, bottom-left and bottom-right order.</p>
</details>
