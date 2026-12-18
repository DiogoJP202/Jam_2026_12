"""Servidor MCP (stdio) para o Unreal Editor, sem dependencias externas.

Roda com o Python embutido da engine e fala com o editor pelo
"Python Remote Execution" (Project Settings > Plugins > Python).
"""
import json
import os
import socket
import sys
import time

PROJECT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PROJECT_NAME = next(
    (os.path.splitext(f)[0] for f in os.listdir(PROJECT_DIR) if f.endswith(".uproject")), "")
# sys.prefix = <UE>/Engine/Binaries/ThirdParty/Python3/Win64
ENGINE_DIR = os.path.abspath(os.path.join(sys.prefix, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(
    ENGINE_DIR, "Plugins", "Experimental", "PythonScriptPlugin", "Content", "Python"))
import remote_execution as ue  # noqa: E402

DISCOVERY_SECONDS = 4
PROTOCOL_VERSIONS = ("2025-06-18", "2025-03-26", "2024-11-05")


def _receive_message(self, expected_type):
    """Le ate o JSON ficar completo (o original corta respostas grandes)."""
    data = b""
    while True:
        part = self._command_channel_socket.recv(65536)
        if not part:
            raise RuntimeError("O editor fechou a conexao antes de responder.")
        data += part
        try:
            json.loads(data.decode("utf-8"))
        except ValueError:
            continue
        message = ue._RemoteExecutionMessage(None, None)
        if (message.from_json_bytes(data) and message.passes_receive_filter(self._node_id)
                and message.type_ == expected_type):
            return message
        raise RuntimeError("Resposta invalida do editor.")


ue._RemoteExecutionCommandConnection._receive_message = _receive_message


def with_editor(action):
    config = ue.RemoteExecutionConfig()
    with socket.socket() as probe:
        probe.bind(("127.0.0.1", 0))
        config.command_endpoint = probe.getsockname()
    session = ue.RemoteExecution(config)
    session.start()
    try:
        deadline = time.time() + DISCOVERY_SECONDS
        while time.time() < deadline:
            for node in session.remote_nodes:
                if node.get("project_name") == PROJECT_NAME:
                    return action(session, node)
            time.sleep(0.1)
        raise RuntimeError(
            "Editor do projeto '%s' nao encontrado. Abra o projeto e confira se "
            "Project Settings > Plugins > Python > Enable Remote Execution esta ligado."
            % PROJECT_NAME)
    finally:
        session.stop()


def run_python(code):
    def action(session, node):
        session.open_command_connection(node["node_id"])
        return session.run_command(code, unattended=True, exec_mode=ue.MODE_EXEC_FILE)

    data = with_editor(action)
    lines = [entry["output"].rstrip() for entry in data.get("output") or []]
    if not data.get("success"):
        raise RuntimeError("\n".join(lines + [str(data.get("result"))]))
    return "\n".join(lines) or "OK (sem saida)"


def status(_args):
    return with_editor(lambda _session, node: json.dumps(node, indent=2))


def execute_python(args):
    return run_python(args["code"])


def list_actors(args):
    return run_python("""
import unreal
_f = %r.lower()
for _a in unreal.get_editor_subsystem(unreal.EditorActorSubsystem).get_all_level_actors():
    _label, _cls = _a.get_actor_label(), _a.get_class().get_name()
    if _f in _label.lower() or _f in _cls.lower():
        _l = _a.get_actor_location()
        print("%%s | %%s | (%%.1f, %%.1f, %%.1f)" %% (_label, _cls, _l.x, _l.y, _l.z))
""" % args.get("filter", ""))


def list_assets(args):
    return run_python("""
import unreal
for _p in unreal.EditorAssetLibrary.list_assets(%r, recursive=True):
    print(_p)
""" % args.get("path", "/Game"))


def read_log(args):
    path = os.path.join(PROJECT_DIR, "Saved", "Logs", PROJECT_NAME + ".log")
    needle = args.get("filter", "").lower()
    with open(path, encoding="utf-8-sig", errors="replace") as handle:
        lines = [line.rstrip() for line in handle if needle in line.lower()]
    return "\n".join(lines[-max(1, int(args.get("lines", 100))):]) or "(nenhuma linha)"


def tool(handler, description, properties=None, required=()):
    return handler, description, {
        "type": "object", "properties": properties or {}, "required": list(required)}


TOOLS = {
    "unreal_status": tool(status, "Checks the connection to the running Unreal Editor."),
    "execute_python": tool(
        execute_python,
        "Runs Python inside the Unreal Editor (`import unreal`). Use print() to return data. "
        "Can modify or delete project content.",
        {"code": {"type": "string"}}, ["code"]),
    "list_actors": tool(
        list_actors, "Lists actors in the open level: label | class | location.",
        {"filter": {"type": "string", "description": "Text to match in label or class"}}),
    "list_assets": tool(
        list_assets, "Lists assets recursively under a content path.",
        {"path": {"type": "string", "description": "Default: /Game"}}),
    "read_log": tool(
        read_log, "Reads the last lines of the editor log (works without a connection).",
        {"lines": {"type": "integer", "description": "Default: 100"},
         "filter": {"type": "string", "description": "e.g. Error"}}),
}


def handle(method, params):
    if method == "initialize":
        wanted = params.get("protocolVersion")
        return {
            "protocolVersion": wanted if wanted in PROTOCOL_VERSIONS else PROTOCOL_VERSIONS[0],
            "capabilities": {"tools": {}},
            "serverInfo": {"name": "unreal", "version": "1.0.0"},
        }
    if method == "ping":
        return {}
    if method == "tools/list":
        return {"tools": [{"name": n, "description": t[1], "inputSchema": t[2]}
                          for n, t in TOOLS.items()]}
    if method == "tools/call":
        try:
            text = TOOLS[params["name"]][0](params.get("arguments") or {})
            return {"content": [{"type": "text", "text": text}]}
        except Exception as error:  # devolvido ao cliente como erro da ferramenta
            return {"isError": True, "content": [
                {"type": "text", "text": "%s: %s" % (type(error).__name__, error)}]}
    return None


def main():
    for raw in sys.stdin.buffer:
        if not raw.strip():
            continue
        try:
            request = json.loads(raw)
        except ValueError:
            continue
        if "id" not in request or "method" not in request:
            continue  # notificacao
        response = {"jsonrpc": "2.0", "id": request["id"]}
        result = handle(request["method"], request.get("params") or {})
        if result is None:
            response["error"] = {"code": -32601, "message": "Method not found"}
        else:
            response["result"] = result
        sys.stdout.buffer.write(json.dumps(response).encode("utf-8") + b"\n")
        sys.stdout.buffer.flush()


if __name__ == "__main__":
    main()
