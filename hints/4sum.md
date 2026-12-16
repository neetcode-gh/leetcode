<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n³)</code> time and <code>O(n)</code> extra space with a linear-space sort, excluding the output.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If two values are fixed, what sum must the remaining pair reach?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Sort the array, choose the first two indices in order, then scan the suffix from both ends.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Skip repeated choices at each fixed depth. After a match, advance past duplicate values at both ends. Use a sum type wide enough for four large integers.</p>
</details>
