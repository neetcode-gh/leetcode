<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n * n!)</code> worst-case time and <code>O(n)</code> extra space beyond the output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If two positions store the same number, does choosing one or the other change the next value in your permutation?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Count how many copies of each distinct value remain.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>At each depth try each value with a positive count once. Decrease its count, recurse, then restore it. Copy the path when it uses every input position.</p>
</details>
