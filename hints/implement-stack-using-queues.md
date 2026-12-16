<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> per push with n stored values, <code>O(1)</code> for the other operations, and <code>O(n)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Can you move the newest item to the front using just one queue, as in the follow-up?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>After adding an item, how many older items stand in front of it?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Record the old size, enqueue the new value, then move exactly that many items from front to back. The queue's front is now the stack's top.</p>
</details>
