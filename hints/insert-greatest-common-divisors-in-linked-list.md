<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log(M + 1))</code> time and <code>O(1)</code> extra space beyond the new nodes, for maximum value M.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>After inserting a node, which pair of original nodes should you examine next?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Save the original successor before changing the current link. Euclid's algorithm computes the pair's greatest common divisor.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Insert the new node between the current node and its saved successor. Advance straight to that successor, skipping the inserted node. Stop when there is no original pair left.</p>
</details>
