<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space for a path of length n.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Split at slashes. Which pieces change your location, and which leave it unchanged?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep a stack of directory names. Only an entire component equal to <code>..</code> means parent. A name like <code>...</code> is ordinary.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Ignore empty components and <code>.</code>, pop for <code>..</code> only when possible, and push all other names. Join with single slashes and include one leading slash.</p>
</details>
