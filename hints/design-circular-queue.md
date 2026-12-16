<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(1)</code> per queue operation and <code>O(k)</code> space for capacity k.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>After the end of a fixed array, which slot should you try next?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep the front index and a count. The count distinguishes empty from full even when the next write position is the front.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Write at <code>(front + count) % k</code> if space remains. On removal advance the front modulo <code>k</code>. For a nonempty queue, the rear is one slot before the next write position, wrapping around.</p>
</details>
