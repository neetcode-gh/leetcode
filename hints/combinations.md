<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(k * C(n,k))</code> time and <code>O(k)</code> stack and path space beyond the output, with pruning.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Why would generating both <code>[1, 3]</code> and <code>[3, 1]</code> count the same answer twice?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Build the path in increasing order. After choosing <code>x</code>, the next choice starts at <code>x + 1</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>If you need <code>r</code> more values, the next pick can be at most <code>n - r + 1</code>. Record a copy at length <code>k</code> and undo each pick before trying another.</p>
</details>
