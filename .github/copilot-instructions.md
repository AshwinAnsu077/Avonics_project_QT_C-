# Copilot / AI Agent Instructions — Oct2022 C++ Examples

Purpose
- This repository is a collection of C++ learning and competitive-programming examples (not a single buildable project). Treat it as example snippets rather than a library or service.

Quick orientation
- Top-level example folders: `Static data nd function/`, `Comp Coding/`, `Constructor/`, `Pointer/`, `Virtual_Sept_25/`.
- Representative files: `Static data nd function/Cpp_All_LAng.cpp` (many annotated examples: copy/move constructors, virtual/dtor notes), `Static data nd function/Pointer/Pointer.cpp` (pointer examples), `Static data nd function/Comp Coding/STL_Map_2025.cpp` (algorithmic samples).

Key patterns & constraints for agents
- Many `.cpp` files contain multiple example blocks separated by comments and often multiple `main()` functions. Do NOT attempt to compile the whole file as-is. Extract a single example into a new file (or comment out other mains) before compiling.
- Examples sometimes include undefined or unsafe code (uninitialized pointers, deliberate "wrong" examples). When proposing fixes, explicitly call out the unsafe lines and include corrected, safe code and a short rationale.
- The repo contains pre-built `.exe` files in several folders. Do not execute repository binaries without confirmation from the user.

Build & run guidance (Windows-focused)
- There is no central build system. Prefer single-file compilation. Use quotes for paths with spaces.

PowerShell examples:

```powershell
g++ -std=c++17 "Static data nd function/Pointer/Pointer.cpp" -o pointer.exe
g++ -std=c++17 -g -O0 -Wall -Wextra "Static data nd function/Cpp_All_LAng.cpp" -o examples.exe
```

- If using Visual Studio `cl`, open a Developer Command Prompt and compile the chosen single-file example.
- For debugging, compile with `-g -O0` and run under `gdb`/VS debugger. Avoid running unknown `.exe` files in-repo.

Editing and contribution conventions
- When adding or modifying examples, create a new file under `examples/` (create this folder) with a descriptive name (e.g., `examples/copy_move_constructor_2026.cpp`). This preserves the original learning files.
- Keep a single `main()` per file. If you must add multiple examples into one file, wrap each example behind `#if 0 / #endif` blocks and document which one to enable.

Search & discovery tips
- Look for comment markers and dates (e.g. `/*Virtual Inheritance... Date - 17/April/2025*/`) to find topical examples.
- Use these filenames when giving examples to the user to make references concrete.

Safety & correctness
- Many examples intentionally demonstrate wrong behavior (see destructor and pointer examples). Flag potential UB and memory leaks, and provide minimal safe rewrites.

When to ask the user
- Ask before compiling or executing binaries found in the repo.
- Confirm intent if a change would rewrite an existing example file instead of adding a new example file.

If something is ambiguous, useful quick lookups
- Open `Static data nd function/Cpp_All_LAng.cpp` for canonical teaching examples in this repo.

Feedback
- If any section is unclear or you'd like more explicit rules (naming, commit hygiene, where to place tests), tell me which area to expand.
