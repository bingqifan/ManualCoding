# Created by Fanbingqi at 2026-12-14T11:51:00+08:00
"""Public main-branch sync for exercise submissions and initial Forgejo setup."""
import http.client
import json
import os
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
NAME = "bingqifan/ManualCoding"
GITHUB = f"https://github.com/{NAME}.git"
HOST = "127.0.0.1:3000"
FORGEJO = f"http://{HOST}/{NAME}.git"


def local_token():
    path = Path.home() / "Library/Application Support/Forgejo/local-access-token"
    return path.read_text().strip() if path.is_file() else os.getenv("FORGEJO_TOKEN")


def require(ok, reason):
    if not ok:
        raise SystemExit(reason)


def api(path, payload=None, allow_missing=False):
    # Send credentials only to the direct loopback connection. No proxy or redirects.
    conn = http.client.HTTPConnection(HOST, timeout=5)
    try:
        conn.request("GET" if payload is None else "POST", "/api/v1" + path,
                     body=None if payload is None else json.dumps(payload),
                     headers={"Authorization": "token " + local_token(),
                              "Content-Type": "application/json"})
        response = conn.getresponse()
        if response.status == 404 and allow_missing:
            return None
        require(response.status in (200, 201), f"Forgejo {path} HTTP {response.status}")
        return json.load(response)
    finally:
        conn.close()


def verify_public(*, forgejo=True, create=False):
    gh = shutil.which("gh") or "/opt/homebrew/bin/gh"
    github = json.loads(subprocess.check_output(
        [gh, "api", "--hostname", "github.com", "repos/" + NAME], cwd=ROOT))
    require(github["full_name"] == NAME and github["private"] is False,
            "The GitHub repository must be public and owned by bingqifan.")
    if not forgejo:
        return
    require(local_token(), "Forgejo requires FORGEJO_TOKEN.")
    require(api("/user")["login"] == "bingqifan", "Forgejo owner mismatch.")
    path = "/repos/" + NAME
    if create and api(path, allow_missing=True) is None:
        api("/user/repos", {"name": "ManualCoding", "private": False,
                            "auto_init": False, "default_branch": "main"})
    repo = api(path)
    require(repo["full_name"] == NAME and repo["private"] is False,
            "The Forgejo repository must be public and owned by bingqifan.")


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def remote_sha(remote):
    row = git("ls-remote", "--heads", remote, "refs/heads/main")
    return row.split()[0] if row else None


def targets(remote, push=False):
    flags = ["--push"] if push else []
    return git("remote", "get-url", *flags, "--all", remote).splitlines()


def submit_main():
    urls = targets("origin", True)
    require(targets("origin") == [GITHUB] and urls in ([GITHUB], [GITHUB, FORGEJO]),
            "Unexpected origin configuration.")
    dual = len(urls) == 2
    if dual:
        require(targets("forgejo") == targets("forgejo", True) == [FORGEJO],
                "Unexpected Forgejo URL.")
    verify_public(forgejo=dual)
    push_main(git("rev-parse", "refs/heads/main"), ("origin", "forgejo") if dual else ("origin",))


def sync():
    local = git("rev-parse", "--verify", "refs/heads/main")
    require(targets("origin") == [GITHUB] and targets("origin", True) in
            ([GITHUB], [GITHUB, FORGEJO]), "Unexpected origin configuration.")
    if "forgejo" not in git("remote").splitlines():
        git("remote", "add", "forgejo", FORGEJO)
    require(targets("forgejo") == targets("forgejo", True) == [FORGEJO],
            "Unexpected Forgejo URL.")

    # The helper reads the token at invocation, never from a saved password.
    key = f"credential.http://{HOST}.helper"
    git("config", "--local", "--replace-all", key, "")
    git("config", "--local", "--add", key,
        """!f() { if test "$1" = get; then file="$HOME/Library/Application Support/Forgejo/local-access-token"; if test -f "$file"; then FORGEJO_TOKEN=$(cat "$file"); fi; printf 'username=bingqifan\\npassword=%s\\n' "$FORGEJO_TOKEN"; fi; }; f""")
    push_main(local, ("origin", "forgejo"), setup=True)


def push_main(local, remotes, *, setup=False):
    for remote in remotes:
        git("fetch", "--no-tags", remote)
        sha = remote_sha(remote)
        require(sha or setup, f"{remote}/main is missing. Local work is preserved.")
        if sha:
            git("merge-base", "--is-ancestor", sha, local)
            if not setup:
                # A retry may contain earlier practice commits, never unrelated local changes.
                pending = git("log", "--format=", "--name-only", f"{sha}..{local}").splitlines()
                require(all(not path or path.startswith(("attempts/", "daily/")) for path in pending),
                        "Pending commits include other files. 本地另有非练习提交，工具已停止推送。")
        print(remote, sha or "(new)", "->", local, flush=True)

    if setup and targets("origin", True) == [GITHUB]:
        git("config", "--local", "--replace-all", "remote.origin.pushurl", GITHUB)
        git("config", "--local", "--add", "remote.origin.pushurl", FORGEJO)
    expected = [GITHUB, FORGEJO] if "forgejo" in remotes else [GITHUB]
    require(targets("origin", True) == expected, "Unexpected push URLs.")
    require(git("rev-parse", "refs/heads/main") == local, "Local main changed during fetch.")
    git("push", "origin", f"{local}:refs/heads/main")
    for remote in remotes:
        require(remote_sha(remote) == local, f"{remote}/main needs verification.")
    require(git("rev-parse", "refs/heads/main") == local, "Local main changed during sync.")
    print("SYNCED ·", ", ".join(remotes), local)


if __name__ == "__main__":
    try:
        verify_public(create=True)
        sync()
    except (OSError, http.client.HTTPException, ValueError, KeyError,
            subprocess.CalledProcessError) as error:
        raise SystemExit(f"Sync stopped ({type(error).__name__}). Both refs require verification.")
