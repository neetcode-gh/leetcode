<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(1)</code> average time per get or put and <code>O(capacity)</code> space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>An eviction compares two things in order. Which keys have the lowest frequency, and which of those was used least recently?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Map each key to a node. Group nodes by frequency in doubly linked lists ordered by recency. Track the minimum active frequency.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>On a hit or update, move the node to the next list. Remove empty lists and advance the minimum if needed. For a new key, evict the oldest node in the minimum list only if the cache is full. Insert the new key at frequency one and reset the minimum to one.</p>
</details>
