export async function api(path, body) {
  const response = await fetch("/api/" + path, {
    signal: AbortSignal.timeout(15000),
    cache: "no-store",
    ...(body === undefined ? {} : {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(body),
    }),
  });
  const data = await response.json();
  if (!response.ok || !data.success) {
    throw Object.assign(new Error(data.message), { code: data.error });
  }
  return data;
}

// A single range handles typing, paste, deletion and replacing a selection.
export function difference(before, after) {
  let start = 0, end = before.length, stop = after.length;
  while (start < end && start < stop && before[start] === after[start]) start++;
  const low = (c) => c >= 0xdc00 && c <= 0xdfff;
  if (low(before.charCodeAt(start))) start--;
  while (end > start && stop > start && before[end - 1] === after[stop - 1]) {
    end--;
    stop--;
  }
  if (low(before.charCodeAt(end))) {
    end++;
    stop++;
  }
  return { position: start, deleteLength: end - start, text: after.slice(start, stop) };
}

export function syncText(before, after) {
  const edit = difference(before, after);
  if (edit.text) return api("insert", edit);
  return api("delete", { position: edit.position, length: edit.deleteLength });
}
