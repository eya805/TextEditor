// Paragraphs contribute exactly one LF, including empty lines and list items.
export function readDoc(doc) {
  const blocks = [];
  let text = "";
  doc.descendants((node, pos) => {
    if (!node.isTextblock) return;
    if (blocks.length) text += "\n";
    blocks.push({ offset: text.length, pos: pos + 1 });
    text += node.textBetween(0, node.content.size, "", "\n");
    return false;
  });
  function position(offset) {
    const b = blocks.findLast((block) => block.offset <= offset);
    return b ? b.pos + offset - b.offset : 0;
  }
  return { text, position };
}

export function plainDoc(text) {
  return {
    type: "doc",
    content: text.split("\n").map((line) => ({
      type: "paragraph",
      content: line ? [{ type: "text", text: line }] : [],
    })),
  };
}

export function showDoc(editor, state, snapshot) {
  if (readDoc(editor.state.doc).text !== state.text) {
    const rich = snapshot && readDoc(snapshot).text === state.text;
    editor.commands.setContent(rich ? snapshot : plainDoc(state.text), { emitUpdate: false });
  }
  editor.commands.setTextSelection(readDoc(editor.state.doc).position(state.cursor));
}

export function highlight(editor, offsets, width, back) {
  const { position } = readDoc(editor.state.doc);
  const { from, to } = editor.state.selection;
  const hits = offsets.map(position);
  if (back) hits.reverse();
  const start = hits.find((p) => back ? p < from : p >= to) ?? hits[0];
  if (start !== undefined) {
    editor.chain().focus().setTextSelection({ from: start, to: start + width })
      .scrollIntoView().run();
  }
}

// Replace backwards so earlier ProseMirror offsets remain valid.
export function replacedDoc(editor, request, offsets) {
  const { position } = readDoc(editor.state.doc);
  const tr = editor.state.tr;
  const hits = request.replaceAll ? offsets : offsets.slice(0, 1);
  for (const start of hits.reverse()) {
    tr.insertText(request.newText, position(start), position(start + request.oldText.length));
  }
  return tr.doc;
}
