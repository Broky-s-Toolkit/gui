# Tests

Every change to GUI behavior comes with a test that runs the real GUI.

```sh
sh run/test-linux.sh
```

The script builds each `tests/*.c` file as its own program and runs it. A test
opens a real raylib window, draws the GUI frame by frame and checks the result
(buffer contents, state). It prints `PASS`/`FAIL` per check and exits with 1 if
any check failed.

When `gamescope` is available (on the host too, from a flatpak editor through
`flatpak-spawn --host`), each test runs inside `gamescope --backend headless`:
no window shows up and the tests do not take the keyboard or mouse. gamescope
does not return the test's exit code, so the script reads it from
`bin/tests-linux/<test>.status`; stderr goes to `bin/tests-linux/<test>.log`.
Without gamescope, or with `TEST_VISIBLE=1`, the windows are shown.

## Scripted input

raylib cannot inject typed characters, so the script links each test with
`-Wl,--wrap=` for the raylib input functions the GUI calls (mouse position,
wheel, buttons, `GetCharPressed`, `IsKeyPressed`). `tests/input.h` defines the
replacements: the GUI code, raylib window and rendering stay real, but each
frame reads only the input that the test sets. Moving the real mouse during a
run does not affect it.

The clipboard (`GetClipboardText`, `SetClipboardText`) is wrapped too: tests
never touch the system clipboard. `TEST_SetClipboard(text)` fills it (`NULL`
makes `GetClipboardText` fail) and `TEST_IN.clipboard` holds what the GUI
copied.

A test script is a list of frames:

```c
TEST_Click(position);   Frame(&gui_state);
TEST_Type("abc");       Frame(&gui_state);
TEST_Key(KEY_HOME);     Frame(&gui_state);
TEST_ExpectString("name", buffer, "expected");
```

`Frame()` (see `tests/input_focus.c`) draws one GUI frame and calls
`TEST_EndFrame()`, which clears the one-frame events. If the GUI starts using
another raylib input function, add it to `WRAP` in `run/test-linux.sh` and to
`tests/input.h`.

## Writing a test

- Write the test first and run it against the current code; a test that
  records a bug must fail before the fix.
- Give controls explicit shapes, so the test knows where to click.
- Keep one scenario per file; name it after the behavior it checks.
