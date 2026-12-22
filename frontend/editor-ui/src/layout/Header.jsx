import {
  Feather, Save, FolderOpen, ChartColumn,
  CheckCheck,
  Download,
  Search,
  Settings2,
  FilePlus2,
  Image,
  Trash2,
  X,
  ChevronDown,
  ChevronUp,
} from "lucide-react";
import { useState, useRef } from "react";
import { BackgroundPicker } from "../components/BackgroundPicker";
import { highlight } from "../api/document";
import { useTheme } from "../hooks/useTheme";

export function Header({
  editor,
  name,
  setName,
  saved,
  download,
  cover,
  setCover,
  bgApi,
  reset, server, saveFile,
}) {
  const { theme, setTheme, themes } = useTheme("light");
  const [query, change] = useState("");
  const [replacement, setReplacement] = useState("");
  const [sensitive, setSensitive] = useState(false);
  const [notice, setNotice] = useState("");
  const [files, setFiles] = useState([]);
  const [words, setWords] = useState([]);
  const search = useRef(null);
  function find(back) {
    if (!query) return;
    if (server.online) {
      return server.run("search", { query, caseSensitive: sensitive }, ({ positions }) => {
        setNotice(positions.length + " matches");
        highlight(editor, positions, query.length, back);
      });
    }
    const hits = [];
    editor.state.doc.descendants((node, pos) => {
      if (!node.isTextblock) return;
      const value = node.textBetween(0, node.content.size, "", "\n");
      const regex = new RegExp(
        query.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"),
        "gi",
      );
      for (const m of value.matchAll(regex)) hits.push(pos + 1 + m.index);
    });
    const { from, to } = editor.state.selection;
    const start = back
      ? hits.reverse().find((n) => n < from)
      : hits.find((n) => n >= to);
    const at = start ?? hits[0];
    if (!at) return alert("No matches found.");
    editor
      .chain()
      .focus()
      .setTextSelection({ from: at, to: at + query.length })
      .scrollIntoView()
      .run();
  }
  function replace(replaceAll) {
    server.run("replace", { oldText: query, newText: replacement, replaceAll, caseSensitive: sensitive },
      result => setNotice(result.replacedCount + " replaced"));
  }
  function open(filename) {
    if (!editor.isEmpty && !confirm("Replace this draft with " + filename + "?")) return;
    document.getElementById("files").hidePopover();
    server.run("open", { filename });
  }
  return (
    <header>
      <div className="brand">
        <b>
          <Feather />
        </b>
        Quill
      </div>
      <i />
      <input
        className="name"
        aria-label="Document name"
        value={name}
        placeholder="Untitled"
        onChange={(ev) => setName(ev.target.value)}
      />
      <span className="status" role="status">
        {saved ? (
          <>
            <CheckCheck /> {server.online ? server.label : "Local draft"}
          </>
        ) : (
          "Unsaved"
        )}
      </span>
      {!server.online && <button className="retry" onClick={server.retry}>{server.label}</button>}
      {server.online && <>
        <button title="Open file" aria-label="Open file" popoverTarget="files"
          onClick={() => server.run("files", undefined, r => setFiles(r.files))}><FolderOpen /></button>
        <button title="Save TXT to server (Ctrl+S)" aria-label="Save file" onClick={saveFile}><Save /></button>
        <button title="Word frequency" aria-label="Word frequency" popoverTarget="counts"
          onClick={() => server.run("frequency", undefined, r => setWords(Object.entries(r.frequency).sort((a,b) => b[1]-a[1])))}><ChartColumn /></button>
        <div id="files" popover="auto">
          <strong>Open a text file</strong>
          {files.length ? files.map(f => <button key={f} onClick={() => open(f)}>{f}</button>) : <p>No saved files yet.</p>}
        </div>
        <div id="counts" popover="auto">
          <strong>Word frequency</strong>
          {words.length ? words.map(([w,n]) => <p key={w}><b>{n}</b> · {w}</p>) : <p>Start writing to count words.</p>}
        </div>
      </>}
      <button
        title="New document"
        aria-label="New document"
        onClick={() => reset(true)}
      >
        <FilePlus2 />
      </button>
      <button title="Find" aria-label="Find" popoverTarget="find">
        <Search />
      </button>
      <button title="Settings" aria-label="Settings" popoverTarget="settings">
        <Settings2 />
      </button>
      <button
        aria-label="Export TXT"
        className="save"
        onClick={download}
        title="Download plain text"
      >
        <Download />
        <span>Export TXT</span>
      </button>
      <div
        id="find"
        popover="manual"
        ref={search}
        onToggle={(ev) => {
          if (ev.newState === "open")
            search.current?.querySelector("input").focus();
        }}
      >
        <input
          placeholder="Find in document"
          aria-label="Find in document"
          value={query}
          onChange={(ev) => { change(ev.target.value); setNotice(""); }}
          onKeyDown={(ev) => {
            if (ev.key === "Enter") find(ev.shiftKey);
            if (ev.key === "Escape") search.current.hidePopover();
          }}
        />
        <button aria-label="Previous match" onClick={() => find(true)}>
          <ChevronUp />
        </button>
        <button aria-label="Next match" onClick={() => find(false)}>
          <ChevronDown />
        </button>
        <button aria-label="Close search" popoverTarget="find">
          <X />
        </button>
        {server.online && <>
          <input aria-label="Replace with" placeholder="Replace with" value={replacement}
            onChange={ev => setReplacement(ev.target.value)} />
          <button disabled={!query} onClick={() => replace(false)}>First</button>
          <button disabled={!query} onClick={() => replace(true)}>All</button>
          <label><input type="checkbox" checked={sensitive} onChange={ev => setSensitive(ev.target.checked)} /> Match case</label>
          <output>{notice}</output>
        </>}
      </div>
      <div id="settings" popover="auto">
        <label>
          Theme{" "}
          <select value={theme} onChange={(ev) => setTheme(ev.target.value)}>
            {themes.map((t) => (
              <option key={t.id} value={t.id}>
                {t.label}
              </option>
            ))}
          </select>
        </label>
        <button onClick={() => setCover(!cover)}>
          <Image />
          {cover ? "Hide" : "Show"} cover
        </button>
        <BackgroundPicker api={bgApi} />
        <button onClick={() => reset(false)}>
          <Trash2 />
          Clear text
        </button>
      </div>
    </header>
  );
}
