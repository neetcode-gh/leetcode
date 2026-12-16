<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n * √n)</code> time and <code>O(n)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If the final square you use is 9, what smaller total must the other squares cover?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Store the fewest squares needed for each total from zero through <code>n</code>. The entry for zero is zero.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For a total <code>t</code>, try each positive square <code>s &lt;= t</code>. The candidate cost is <code>1 + dp[t - s]</code>. Keep the minimum so a greedy choice cannot trap you.</p>
</details>
