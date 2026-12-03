#!/usr/bin/env python3
"""Publish an IDLab-AIRO board package release via GitHub Releases.

Flow (this is what makes the Arduino IDE keep working):
  1. The platform .zip is uploaded as a *GitHub Release asset* under tag v<version>.
  2. package_airo_index.json gets/updates the entry for <version>, pointing at
     https://github.com/<owner>/<repo>/releases/download/v<version>/<zip>
     and carrying the correct SHA-256 checksum and byte size.
  3. You commit + push the updated index. Boards Manager URL does NOT change,
     so existing users keep getting updates automatically.

Usage:
    tools/publish_release.py 1.3.0                 # zip expected at releases/airo-nrf52840-boards-1.3.0.zip
    tools/publish_release.py 1.3.0 --zip /path/to/file.zip
    tools/publish_release.py 1.2.0 --skip-github   # only rewrite the index entry (URLs follow the pattern)

For an existing version the entry is *updated in place* (boards list preserved);
for a new version the entry is cloned from the newest one — check the boards
list afterwards! GitHub step uses `gh` if installed, otherwise curl + $GITHUB_TOKEN.
"""

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import urllib.error
import urllib.request

ARCHIVE_STEM = "airo-nrf52840-boards"


def repo_root():
    return subprocess.run(
        ["git", "rev-parse", "--show-toplevel"],
        capture_output=True, text=True, check=True,
    ).stdout.strip()


def origin_repo():
    """owner/repo parsed from the origin remote."""
    url = subprocess.run(
        ["git", "remote", "get-url", "origin"],
        capture_output=True, text=True, check=True,
    ).stdout.strip()
    m = re.search(r"github\.com[:/]([^/]+)/(.+?)(\.git)?$", url)
    if not m:
        sys.exit(f"ERROR: could not parse owner/repo from origin URL: {url}")
    return f"{m.group(1)}/{m.group(2)}"


def sha256_of(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def github_release(repo, tag, asset, note):
    """Create release `tag` (or reuse it) and upload `asset`. Idempotent."""
    if shutil.which("gh"):
        r = subprocess.run(["gh", "release", "view", tag, "--repo", repo],
                           capture_output=True, text=True)
        if r.returncode != 0:
            subprocess.run(["gh", "release", "create", tag, asset,
                            "--repo", repo, "--title", tag], check=True)
        else:
            subprocess.run(["gh", "release", "upload", tag, asset,
                            "--repo", repo, "--clobber"], check=True)
        return
    token = os.environ.get("GITHUB_TOKEN")
    if not token:
        sys.exit("ERROR: no `gh` CLI found and GITHUB_TOKEN is not set.\n"
                 "Install gh (https://cli.github.com) or export a token with "
                 "repo scope, or pass --skip-github and upload the asset "
                 "manually at https://github.com/%s/releases/new (tag %s)." % (repo, tag))
    api = "https://api.github.com"
    hdrs = {"Authorization": f"token {token}", "Accept": "application/vnd.github+json",
            "User-Agent": "airo-publish-release"}
    body = json.dumps({"tag_name": tag, "name": tag, "body": note, "draft": False}).encode()
    try:
        req = urllib.request.Request(f"{api}/repos/{repo}/releases", data=body,
                                     headers=hdrs, method="POST")
        rel = json.load(urllib.request.urlopen(req))
    except urllib.error.HTTPError as e:
        payload = e.read().decode()
        if "already exists" not in payload and e.code != 422:
            sys.exit(f"ERROR creating release: {e.code} {payload}")
        rel = json.load(urllib.request.urlopen(
            urllib.request.Request(f"{api}/repos/{repo}/releases/tags/{tag}", headers=hdrs)))
        # delete a previous asset with the same name to stay idempotent
        for a in rel.get("assets", []):
            if a["name"] == os.path.basename(asset):
                urllib.request.urlopen(urllib.request.Request(
                    a["url"], headers=hdrs, method="DELETE"))
    with open(asset, "rb") as f:
        req = urllib.request.Request(
            rel["upload_url"].split("{")[0] + f"?name={os.path.basename(asset)}",
            data=f, headers={**hdrs, "Content-Type": "application/zip"}, method="POST")
        json.load(urllib.request.urlopen(req))


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("version", help="e.g. 1.3.0 (GitHub tag will be v1.3.0)")
    ap.add_argument("--zip", dest="zip_path", help="platform archive (default: releases/<stem>-<version>.zip)")
    ap.add_argument("--skip-github", action="store_true",
                    help="only update package_airo_index.json (don't create tag/release)")
    ap.add_argument("--repo", help="override owner/repo (default: parsed from git origin)")
    args = ap.parse_args()

    root = repo_root()
    os.chdir(root)
    index_path = "package_airo_index.json"
    repo = args.repo or origin_repo()
    zip_name = f"{ARCHIVE_STEM}-{args.version}.zip"
    zip_path = args.zip_path or os.path.join("releases", zip_name)

    with open(index_path) as f:
        index = json.load(f)
    platforms = index["packages"][0]["platforms"]
    latest = max(platforms, key=lambda p: [int(x) for x in p["version"].split(".")])

    entry = next((p for p in platforms if p["version"] == args.version), None)
    if entry is None:
        entry = json.loads(json.dumps(latest))  # deep copy: boards + toolsDependencies
        entry["version"] = args.version
        platforms.append(entry)
        print(f"NOTE: new entry cloned boards list from {latest['version']} — "
              f"verify it in {index_path}!")
    entry["name"] = "IDLab-AIRO Boards"
    entry["category"] = "AIRO"
    entry["archiveFileName"] = zip_name
    entry["url"] = f"https://github.com/{repo}/releases/download/v{args.version}/{zip_name}"

    if os.path.exists(zip_path):
        entry["checksum"] = "SHA-256:" + sha256_of(zip_path)
        entry["size"] = str(os.path.getsize(zip_path))
        print(f"checksum/size computed from {zip_path}")
    elif not args.skip_github:
        sys.exit(f"ERROR: {zip_path} not found — pass --zip <path> or --skip-github")
    else:
        print(f"WARNING: {zip_path} not found — keeping existing checksum/size in the index")

    platforms.sort(key=lambda p: [int(x) for x in p["version"].split(".")], reverse=True)
    tmp = tempfile.NamedTemporaryFile("w", dir=".", delete=False)
    json.dump(index, tmp, indent=2)
    tmp.write("\n")
    tmp.close()
    os.replace(tmp.name, index_path)
    print(f"Updated {index_path} (entry v{args.version})")

    if not args.skip_github:
        github_release(repo, f"v{args.version}", zip_path,
                       f"IDLab-AIRO Boards {args.version} for the Arduino IDE "
                       f"(mbed_nano core).")
        # verify the asset URL answers
        req = urllib.request.Request(entry["url"], method="HEAD",
                                     headers={"User-Agent": "curl/8"})
        try:
            code = urllib.request.urlopen(req).status
            print(f"release asset reachable: HTTP {code}")
        except urllib.error.HTTPError as e:
            sys.exit(f"ERROR: asset URL returned HTTP {e.code} — check the upload "
                     f"at https://github.com/{repo}/releases/tag/v{args.version}")

    print("\nNext steps:")
    print(f"  git add {index_path} && git commit -m 'Release {args.version}'")
    print("  git push   # existing Boards Manager users keep the same index URL")


if __name__ == "__main__":
    main()
