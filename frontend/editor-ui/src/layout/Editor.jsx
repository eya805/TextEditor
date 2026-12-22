import { EditorContent } from "@tiptap/react";
import {
  Undo2,
  Redo2,
  Bold,
  Italic,
  Underline,
  Strikethrough,
  Highlighter,
  List,
  ListOrdered,
  Quote,
  AlignLeft,
  AlignCenter,
  AlignRight,
  Link2,
  RemoveFormatting,
  Maximize2,
  Minimize2,
} from "lucide-react";

export function Editor({ editor: e, cover, focus, setFocus, server }) {
  const button = (Icon, label, command, active = false, disabled = false) => (
    <button
      title={label}
      aria-label={label}
      aria-pressed={active}
      disabled={disabled}
      onMouseDown={(ev) => ev.preventDefault()}
      onClick={command}
    >
      <Icon />
    </button>
  );
  const run =
    (method, ...args) =>
    () =>
      e
        .chain()
        .focus()[method](...args)
        .run();
  function link() {
    const url = prompt(
      "Link address",
      e.getAttributes("link").href || "https://",
    );
    if (url === null) return;
    const chain = e.chain().focus().extendMarkRange("link");
    if (!url.trim()) chain.unsetLink().run();
    else if (!/^https?:\/\/.+/i.test(url.trim()))
      alert("Enter an http or https address.");
    else if (e.state.selection.empty && !e.isActive("link"))
      chain
        .insertContent({
          type: "text",
          text: url,
          marks: [{ type: "link", attrs: { href: url } }],
        })
        .run();
    else chain.setLink({ href: url }).run();
  }
  return (
    <>
      <div className="tools glass" role="group" aria-label="Text formatting">
        {button(Undo2, "Undo", server.online ? () => server.run("undo", {}) : run("undo"), false, server.online ? !server.canUndo : !e.can().undo())}
        {button(Redo2, "Redo", server.online ? () => server.run("redo", {}) : run("redo"), false, server.online ? !server.canRedo : !e.can().redo())}
        <i />
        <select
          aria-label="Paragraph style"
          value={e.getAttributes("heading").level || 0}
          onChange={(ev) => {
            const level = Number(ev.target.value);
            if (level) run("setHeading", { level })();
            else run("setParagraph")();
          }}
        >
          <option value="0">Normal text</option>
          {[1, 2, 3, 4, 5, 6].map((n) => (
            <option key={n} value={n}>
              Heading {n}
            </option>
          ))}
        </select>
        <i />
        {button(Bold, "Bold", run("toggleBold"), e.isActive("bold"))}
        {button(Italic, "Italic", run("toggleItalic"), e.isActive("italic"))}
        {button(
          Underline,
          "Underline",
          run("toggleUnderline"),
          e.isActive("underline"),
        )}
        {button(
          Strikethrough,
          "Strikethrough",
          run("toggleStrike"),
          e.isActive("strike"),
        )}
        {button(
          Highlighter,
          "Highlight",
          run("toggleHighlight"),
          e.isActive("highlight"),
        )}
        <i />
        {button(
          AlignLeft,
          "Align left",
          run("setTextAlign", "left"),
          e.isActive({ textAlign: "left" }),
        )}
        {button(
          AlignCenter,
          "Center",
          run("setTextAlign", "center"),
          e.isActive({ textAlign: "center" }),
        )}
        {button(
          AlignRight,
          "Align right",
          run("setTextAlign", "right"),
          e.isActive({ textAlign: "right" }),
        )}
        <i />
        {button(
          List,
          "Bullet list",
          run("toggleBulletList"),
          e.isActive("bulletList"),
        )}
        {button(
          ListOrdered,
          "Numbered list",
          run("toggleOrderedList"),
          e.isActive("orderedList"),
        )}
        {button(
          Quote,
          "Quote",
          run("toggleBlockquote"),
          e.isActive("blockquote"),
        )}
        <i />
        {button(Link2, "Edit link", link, e.isActive("link"))}
        {button(RemoveFormatting, "Clear formatting", () =>
          e.chain().focus().unsetAllMarks().clearNodes().run(),
        )}
        <i />
        {button(
          focus ? Minimize2 : Maximize2,
          focus ? "Exit focus mode" : "Focus mode",
          () => setFocus(!focus),
        )}
      </div>
      <article className="glass">
        {cover && <img src="./kyoto.svg" alt="" />}
        <EditorContent editor={e} />
      </article>
    </>
  );
}
