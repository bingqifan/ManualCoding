# Created by Fanbingqi at 2026-12-14T11:51:00+08:00
"""One-time setup of private replication for ManualCoding's committed main."""
import http.client
import json
import os
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]
NAME = "bingqifan/ManualCoding"
GITHUB = f"https://github.com/{NAME}.git"
HOST = "127.0.0.1:3000"
FORGEJO = f"http://{HOST}/{NAME}.git"


def require(ok, reason):
    if not ok:
        raise SystemExit(reason)


def api(path, payload=None, allow_missing=False):
    # Send credentials only to the direct loopback connection. No proxy or redirects.
    conn = http.client.HTTPConnection(HOST, timeout=5)
    try:
        conn.request("GET" if payload is None else "POST", "/api/v1" + path,
                     body=None if payload is None else json.dumps(payload),
                     headers={"Authorization": "token " + os.environ["FORGEJO_TOKEN"],
                              "Content-Type": "application/json"})
        response = conn.getresponse()
        if response.status == 404 and allow_missing:
            return None
        require(response.status in (200, 201), f"Forgejo {path} HTTP {response.status}")
        return json.load(response)
    finally:
        conn.close()


def verify_private():
    github = json.loads(subprocess.check_output(
        ["gh", "api", "--hostname", "github.com", "repos/" + NAME], cwd=ROOT))
    require(github["full_name"] == NAME and github["private"] is True,
            "The GitHub repository must be private and owned by bingqifan.")
    require(os.getenv("FORGEJO_TOKEN"), "Forgejo requires FORGEJO_TOKEN.")
    require(api("/user")["login"] == "bingqifan", "Forgejo owner mismatch.")
    path = "/repos/" + NAME
    if api(path, allow_missing=True) is None:
        api("/user/repos", {"name": "ManualCoding", "private": True,
                            "auto_init": False, "default_branch": "main"})
    repo = api(path)
    require(repo["full_name"] == NAME and repo["private"] is True,
            "The Forgejo repository must be private and owned by bingqifan.")


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def remote_sha(remote):
    row = git("ls-remote", "--heads", remote, "refs/heads/main")
    return row.split()[0] if row else None


def targets(remote, push=False):
    flags = ["--push"] if push else []
    return git("remote", "get-url", *flags, "--all", remote).splitlines()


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
        """!f() { if test "$1" = get && test -n "$FORGEJO_TOKEN"; then printf 'username=bingqifan\\npassword=%s\\n' "$FORGEJO_TOKEN"; fi; }; f""")
    for remote in ("origin", "forgejo"):
        git("fetch", "--no-tags", remote)
        sha = remote_sha(remote)
        if sha:
            git("merge-base", "--is-ancestor", sha, local)
        print(remote, sha or "(new)", "->", local, flush=True)

    if targets("origin", True) == [GITHUB]:
        git("config", "--local", "--replace-all", "remote.origin.pushurl", GITHUB)
        git("config", "--local", "--add", "remote.origin.pushurl", FORGEJO)
    require(targets("origin", True) == [GITHUB, FORGEJO], "Unexpected push URLs.")
    require(git("rev-parse", "refs/heads/main") == local, "Local main changed during fetch.")
    git("push", "origin", "refs/heads/main:refs/heads/main")
    for remote in ("origin", "forgejo"):
        require(remote_sha(remote) == local, f"{remote}/main needs verification.")
    require(git("rev-parse", "refs/heads/main") == local, "Local main changed during sync.")
    print("GitHub and Forgejo match local main", local)


if __name__ == "__main__":
    try:
        verify_private()
        sync()
    except (OSError, http.client.HTTPException, ValueError, KeyError,
            subprocess.CalledProcessError) as error:
        raise SystemExit(f"Sync stopped ({type(error).__name__}). Both refs require verification.")
