<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n²)</code> time and <code>O(n)</code> space with dynamic programming.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Why does splitting a part of size 5 into 2 and 3 increase the product, while splitting 3 into 1 and 2 decreases it?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Try each possible first part. For the remainder, compare leaving it intact with breaking it again.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For each total <code>t</code> starting at 2, maximize <code>x * max(t - x, dp[t - x])</code> over <code>1 &lt;= x &lt; t</code>. Start <code>dp[1]</code> at zero. The first cut guarantees at least two parts.</p>
</details>
