"""Launch a private server with temporary documents and exercise all routes."""
import http.client
import json
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

def request(op, data=None, status=200):
    c = http.client.HTTPConnection("127.0.0.1", port, timeout=5)
    body = json.dumps(data) if data is not None else None
    c.request("POST" if body else "GET", "/api/"+op, body, {"Content-Type":"application/json"})
    response = c.getresponse()
    result = json.loads(response.read())
    c.close()
    assert response.status == status and result["success"] == (status == 200), (op, data, result)
    return result

def test(folder):
    request("new", {})
    request("undo", {}, 409)
    request("redo", {}, 409)
    for bad in [500, -1, 2**63, 0.5, True, "0"]:
        request("insert", dict(position=bad, text="x"), 400)
    request("insert", dict(position=0, text=""), 400)
    assert request("text")["text"] == ""
    assert request("insert", dict(position=0, text="A😀ب"))["cursor"] == 4
    request("delete", dict(position=1, length=1), 400)
    request("insert", dict(position=2, text="X"), 400)
    assert request("search", dict(query="ب", caseSensitive=True))["positions"] == [3]
    assert request("stats")["characters"] == 3
    assert request("delete", dict(position=1,length=2))["text"] == "Aب"
    assert request("undo", {})["text"] == "A😀ب"
    assert request("redo", {})["text"] == "Aب"
    request("undo", {})
    r = request("insert", dict(position=1,deleteLength=2,text="س"))
    assert r["text"] == "Aسب" and not r["canRedo"]
    assert request("undo", {})["text"] == "A😀ب"
    request("new", {})
    request("insert", dict(position=0,text="Hello hello\n"))
    r = request("replace", dict(oldText="hello",newText="Hi",replaceAll=True,caseSensitive=False))
    assert r["replacedCount"] == 2 and r["text"] == "Hi Hi\n"
    assert request("stats") == dict(success=True,lines=2,words=2,characters=6,spaces=1)
    assert request("frequency")["frequency"] == {"Hi":2}
    assert request("undo", {})["text"] == "Hello hello\n"
    request("replace",dict(oldText="absent",newText="",replaceAll=True,caseSensitive=False))
    assert request("redo", {})["text"] == "Hi Hi\n"
    f = dict(filename="notes.txt")
    request("save",dict(**f,overwrite=False))
    request("save",dict(**f,overwrite=False),409)
    assert request("files")["files"] == ["notes.txt"]
    for name in ["../test.txt", "CON.txt", "bad.pdf"]:
        request("open", dict(filename=name),400)
    request("open",dict(filename="missing.txt"),404)
    docs=folder/"backend"/"documents"
    (docs/"bad.txt").write_bytes(b"abc\xff")
    request("open",dict(filename="bad.txt"),400)
    assert request("text")["text"]=="Hi Hi\n"
    request("new",{})
    r=request("open",f)
    assert r["text"]=="Hi Hi\n" and r["cursor"]==0 and not r["canUndo"]
    request("new",{})
    request("save",dict(**f,overwrite=True))
    assert request("open",f)["text"]==""
    with ThreadPoolExecutor(4) as pool:
        list(pool.map(lambda i: request("insert",dict(position=0,text="x")), range(32)))
    assert request("text")["text"]=="x"*32

with tempfile.TemporaryDirectory() as root:
    with socket.socket() as s:
        s.bind(("127.0.0.1",0))
        port=s.getsockname()[1]
    p=subprocess.Popen([str(Path(sys.argv[1]).resolve()),str(port)],cwd=root)
    try:
        for _ in range(100):
            try:
                request("health")
                break
            except OSError:
                time.sleep(.05)
        else:
            raise RuntimeError("Server failed to start")
        test(Path(root))
    finally:
        p.terminate()
        p.wait()
