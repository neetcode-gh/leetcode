<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(h)</code> time and <code>O(1)</code> extra space with iteration, for tree height h.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which subtree could contain the new value if it were already present?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Follow the same comparisons as a search. An empty child position tells you where the search ends.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>If the root is empty, the new node becomes the root. Otherwise walk left for smaller values and right for larger ones until you can attach the new leaf. Return the original root.</p>
</details>
