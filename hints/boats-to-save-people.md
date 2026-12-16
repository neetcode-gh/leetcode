<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log n)</code> time and <code>O(1)</code> extra space with an in-place constant-space sort.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Consider the heaviest person still waiting. Which partner gives them the best chance to share?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>If even the lightest person is too heavy to join them, the heaviest must go alone.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Sort by weight. Send the heaviest on every trip and take the lightest along whenever the pair fits. Count the last unpaired person only once.</p>
</details>
