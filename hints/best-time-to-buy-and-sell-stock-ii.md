<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Compare holding a share from price 2 to 7 with taking both rises in <code>[2, 4, 7]</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Any gain across several days is a sum of daily price changes. Which changes would you prefer to skip?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Add each positive difference between consecutive prices. Adjacent profitable days can be combined into one trade, so you never need two shares.</p>
</details>
