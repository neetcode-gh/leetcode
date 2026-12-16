<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(1)</code> amortized time per operation and <code>O(n)</code> space for n stored values.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Moving a stack onto another stack reverses its order. Which item ends up on top?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Let new arrivals collect in one stack while the other serves the oldest items.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Transfer all incoming items only when the outgoing stack is empty and you need its top. Transferring sooner would put new arrivals ahead of older ones.</p>
</details>
