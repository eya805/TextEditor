import { readDoc } from "../api/document";
import { Clock3, Minus, Plus } from "lucide-react";
export function Footer({ editor, zoom, setZoom, server }) {
  const text = readDoc(editor.state.doc).text;
  const words = server.stats?.words ?? (text.match(/\S+/g)?.length || 0);
  return (
    <footer>
      <span>{words} words</span>·
      <span>{server.stats?.characters ?? Array.from(text).length} characters</span>
      {server.stats && <span className="time">{server.stats.lines} lines · {server.stats.spaces} spaces</span>}
      <span className="time">
        <Clock3 />
        {Math.ceil(words / 200)} min read
      </span>
      <div className="zoom">
        <button
          aria-label="Zoom out"
          disabled={zoom <= 70}
          onClick={() => setZoom(zoom - 10)}
        >
          <Minus />
        </button>
        <button title="Reset zoom" onClick={() => setZoom(100)}>
          {zoom}%
        </button>
        <button
          aria-label="Zoom in"
          disabled={zoom >= 160}
          onClick={() => setZoom(zoom + 10)}
        >
          <Plus />
        </button>
      </div>
    </footer>
  );
}
