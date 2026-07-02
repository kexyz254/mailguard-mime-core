# MailGuard MIME Core

A small C++17 library and CLI for parsing untrusted RFC 5322/MIME email messages.
It decodes transfer encodings, indexes attachments, extracts URLs, and produces
security-oriented diagnostics for mail gateway pipelines.

**Status:** Early development – fuzzing-first design.

## Structure
- `include/mailguard/` – Public headers
- `src/` – Implementation files
- `fuzz/` – Fuzz harnesses & corpus
- `tests/` – Unit tests (Google Test)

## Building
```sh
cmake -B build -S .
cmake --build build
Fuzzing
Used with ClusterFuzzLite.

text

Save (`Ctrl+S`), close Notepad.

---

## Step 2: Fix `.clusterfuzzlite/build.sh`

```bash
notepad .clusterfuzzlite/build.sh
Replace all content with:

text
#!/bin/bash -eu
# build.sh for mailguard-mime-core fuzzing
mkdir -p build
cd build
cmake .. -DBUILD_FUZZERS=ON -DCMAKE_CXX_COMPILER=clang++
make -j$(nproc)