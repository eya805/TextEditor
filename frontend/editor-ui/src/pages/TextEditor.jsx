import { useState, useEffect, useCallback } from "react";
import { useEditor } from "@tiptap/react";
import StarterKit from "@tiptap/starter-kit";
import Highlight from "@tiptap/extension-highlight";
import TextAlign from "@tiptap/extension-text-align";
import { useServer } from "../hooks/useServer";
import { readDoc } from "../api/document";
import { Header } from "../layout/Header";
import { Editor } from "../layout/Editor";
import { Footer } from "../layout/Footer";

const key = "quill.draft.v1";
function initial() {
  const empty = { name: "Untitled", cover: false, content: "", exists: false };
  try {
    const draft = JSON.parse(localStorage.getItem(key));
    return draft ? { ...draft, exists: true } : empty;
  } catch {
    return empty;
  }
}
export function TextEditor({ bgApi }) {
  const [draft] = useState(initial);
  const [name, setName] = useState(draft.name);
  const [cover, setCover] = useState(draft.cover);
  const [saved, setSaved] = useState(true);
  const [focus, setFocus] = useState(false);
  const [zoom, setZoom] = useState(100);
  const editor = useEditor({
    extensions: [
      StarterKit.configure({ link: { openOnClick: false } }),
      Highlight,
      TextAlign.configure({ types: ["paragraph", "heading"] }),
    ],
    content: draft.content,
    textDirection: "auto",
    editorProps: {
      attributes: {
        role: "textbox",
        "aria-label": "Document",
        "aria-multiline": "true",
      },
    },
    shouldRerenderOnTransaction: true,
  });
  const [version, bump] = useState(0);
  const persist = useCallback(() => bump(n => n + 1), []);
  const server = useServer(editor, draft, setName, setCover, persist);
  useEffect(() => {
    if (!editor) return;
    function save() {
      try {
        localStorage.setItem(
          key,
          JSON.stringify({ name, cover, content: editor.getJSON() }),
        );
        setSaved(true);
      } catch {
        setSaved(false);
      }
    }
    save();
    editor.on("update", save);
    return () => {
      editor.off("update", save);
    };
  }, [editor, name, cover, version]);
  function download() {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(
      new Blob([readDoc(editor.state.doc).text], { type: "text/plain;charset=utf-8" }),
    );
    a.download = (name.trim().replace(/\.txt$/i, "") || "Untitled") + ".txt";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  }
  function saveFile() {
    if (!server.online) return download();
    const proposed = name.trim().replace(/\.txt$/i, "").replace(/\s+/g, "_");
    const filename = prompt("Save plain text as (letters, digits, _ or -)", proposed + ".txt")?.trim();
    if (filename) server.run("save", { filename, overwrite: false });
  }
  function reset(fresh) {
    if (
      !editor.isEmpty &&
      !confirm(
        "Replace the current local draft? Export first to keep a text copy.",
      )
    )
      return;
    if (fresh && server.online) return server.run("new", {});
    editor.commands.clearContent();
    if (fresh) {
      editor.commands.setParagraph();
      setName("Untitled");
      setCover(false);
    }
    editor.commands.focus();
  }
  if (!editor) return null;
  return (
    <div
      className={focus ? "focused" : ""}
      style={{ "--zoom": zoom / 100 }}
      onKeyDownCapture={(ev) => {
        const mod = ev.ctrlKey || ev.metaKey;
        const k = ev.key.toLowerCase();
        if (mod && server.online && editor.isFocused && ["z","y"].includes(k)) {
          ev.preventDefault();
          ev.stopPropagation();
          const redo = k === "y" || ev.shiftKey;
          if (redo ? server.canRedo : server.canUndo) server.run(redo ? "redo" : "undo", {});
        }
        if (ev.key === "Escape") {
          setFocus(false);
          document.querySelector("#find")?.hidePopover();
        }
        if ((ev.ctrlKey || ev.metaKey) && ev.key.toLowerCase() === "s") {
          ev.preventDefault();
          saveFile();
        }
      }}
    >
      <Header
        {...{
          editor,
          name,
          setName,
          saved,
          download, server, saveFile,
          cover,
          setCover,
          bgApi,
          reset,
        }}
      />
      <main>
        <Editor {...{ editor, cover, focus, setFocus, server }} />
      </main>
      <Footer {...{ editor, zoom, setZoom, server }} />
    </div>
  );
}
