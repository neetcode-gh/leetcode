<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which pair of directions lets two neighboring asteroids approach each other?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Store survivors in order. Only a right-moving survivor followed by a new left-moving asteroid can collide.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Pop smaller opponents and keep testing the incoming asteroid. On a tie both disappear. A larger opponent stops it. Append the incoming asteroid only if it survives.</p>
</details>
