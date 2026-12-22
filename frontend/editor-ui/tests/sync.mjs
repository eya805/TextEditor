import assert from "node:assert/strict";
import { difference } from "../src/api/api.js";
import { plainDoc } from "../src/api/document.js";

const samples = ["", "A😀ب", "A😁ب", "😀", "سلام", "\n\n", "<p>test</p>", "a\nب\n"];
for (const before of samples) {
  for (const after of samples) {
    const { position, deleteLength, text } = difference(before, after);
    const left = before.slice(0, position);
    const right = before.slice(position + deleteLength);
    assert.equal(left + text + right, after);
    for (const part of [left, text, right]) assert.ok(part.isWellFormed());
  }
  const doc = plainDoc(before);
  assert.equal(doc.content.map(p => p.content[0]?.text || "").join("\n"), before);
}
