- Prefer the platform-specific scripts in `run/` over `CMakeLists.txt`, `cmake --build`, or ad-hoc compile commands.
- Treat `CMakeLists.txt` as editor support for CLion/indexing unless the user explicitly asks to maintain or use a CMake build.
- Build and run:
  ```bash
  # Build and run
  sh run/build-linux.sh
  sh run/run-linux.sh
  ```
- Never push to `main`. Every change goes through a pull request that the user
  reviews by hand; no pull request over 200 changed lines (a pull request that
  only deletes whole files is the one accepted exception).
- Never lose file history: move files with pure `git mv` commits (100%
  similarity, check with `git show -M --summary`) and edit them in later
  commits. Never rewrite existing code into a new file.
- Do not remove helpers because they are unused yet (for example in
  `rayext/rayext.h`), and do not rename, namespace or reformat code unless the
  task asks for it.
- Follow the backlog in `docs/tasks/` in order; do not implement later tasks
  early.
- Keep notes for other agents in `docs/`, not in private agent memory.
