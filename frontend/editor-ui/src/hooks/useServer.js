import { useEffect, useRef, useState } from "react";
import { api, syncText } from "../api/api";
import { readDoc, showDoc, replacedDoc } from "../api/document";

export function useServer(editor, draft, setName, setCover, persist) {
  const [status, setStatus] = useState({ label: "Connecting…" });
  const [attempt, retry] = useState(0);
  const session = useRef(null);

  useEffect(() => {
    if (!editor) return;
    let active = true, online = false, applied, previous;
    let tail = Promise.resolve();
    let stats, timer, generation = 0, pending = 0, label = "Connected";
    const undo = [], redo = [];
    function report() {
      if (active) setStatus({
        label: pending && online ? "Syncing…" : label, online, stats,
        canUndo: pending > 0 || applied?.canUndo, canRedo: applied?.canRedo,
      });
    }
    function disconnect(message) {
      online = false;
      label = message;
      stats = null;
      report();
    }
    function refresh() {
      const ticket = ++generation;
      clearTimeout(timer);
      timer = setTimeout(async () => {
        try {
          const latest = await api("stats");
          if (ticket === generation && online) {
            stats = latest;
            report();
          }
        } catch { /* The next edit retries. */ }
      }, 200);
    }
    function remember(stack, doc) {
      stack.push(doc);
      if (stack.length > 100) stack.shift();
    }
    function schedule(task) {
      pending++;
      report();
      tail = tail.then(async () => {
        if (active && online) await task();
      }).catch((error) => {
        if (!active) return;
        if (!error.code || error.code === "INVALID_POSITION" || error.syncFailed) {
          disconnect("Local draft · Reconnect");
        }
        alert(error.code ? error.message : "Connection lost. Export your draft or reconnect.");
      }).finally(() => {
        pending--;
        report();
      });
      return tail;
    }
    function changed() {
      if (!online) return;
      const doc = editor.state.doc;
      const { text } = readDoc(doc);
      schedule(async () => {
        if (applied.text !== text) {
          const next = await syncText(applied.text, text).catch((error) => {
            error.syncFailed = true;
            throw error;
          });
          if (next.text !== text) throw new Error("Text mismatch");
          remember(undo, previous);
          redo.length = 0;
          applied = next;
          label = "Synced";
          refresh();
        }
        previous = doc;
      });
    }
    async function connect() {
      try {
        await api("health");
        applied = await api("text");
        if (!active) return;
        const local = readDoc(editor.state.doc).text;
        if (local !== applied.text) {
          if (draft.exists || attempt) {
            if (confirm("Draft differs from server. Send your draft to the server?")) {
              applied = await syncText(applied.text, local);
            } else if (confirm("Replace this draft with the server text?")) {
              showDoc(editor, applied);
              setName("Untitled");
              setCover(false);
            } else {
              disconnect("Local draft · Reconnect");
              return;
            }
          } else {
            showDoc(editor, applied);
            setCover(false);
            setName("Untitled");
          }
        } else {
          showDoc(editor, applied);
        }
        if (!active) return;
        previous = editor.state.doc;
        persist();
        online = true;
        report();
        refresh();
      } catch {
        disconnect("Offline · Retry");
      } finally {
        if (active) editor.setEditable(true, false);
      }
    }
    function run(op, body, done) {
      if (!online || !editor.isEditable) return;
      editor.setEditable(false, false);
      return schedule(async () => {
        let result, formatted;
        if (op === "replace") {
          const matches = await api("search", { query: body.oldText, caseSensitive: body.caseSensitive });
          formatted = replacedDoc(editor, body, matches.positions);
        }
        try {
          result = await api(op, body);
        } catch (e) {
          if (e.code !== "FILE_EXISTS") throw e;
          if (!confirm("Overwrite " + body.filename + "?")) return;
          result = await api(op, { ...body, overwrite: true });
        }
        if (!active) return;
        if (result.text !== undefined) {
          let snapshot;
          if (op === "undo" || op === "redo") {
            remember(op === "undo" ? redo : undo, previous);
            snapshot = (op === "undo" ? undo : redo).pop();
          } else if (op === "open" || op === "new") {
            undo.length = redo.length = 0;
            setName(result.filename || "Untitled");
            setCover(false);
          } else if (result.text !== applied.text) {
            remember(undo, previous);
            redo.length = 0;
          }
          applied = result;
          showDoc(editor, result, snapshot || formatted);
          previous = editor.state.doc;
          persist();
          refresh();
          label = op === "open" ? "Opened" : "Synced";
        }
        if (op === "save") {
          setName(result.filename);
          label = "Saved to disk";
        }
        done?.(result);
      }).finally(() => {
        if (active) {
          editor.setEditable(true, false);
          if (["new","open","undo","redo"].includes(op)) editor.commands.focus();
        }
      });
    }
    session.current = run;
    editor.setEditable(false, false);
    editor.on("update", changed);
    connect();
    return () => {
      active = online = false;
      clearTimeout(timer);
      editor.off("update", changed);
    };
  }, [editor, draft, attempt, setName, setCover, persist]);
  return { ...status, run: (...args) => session.current?.(...args), retry: () => retry(n => n+1) };
}
