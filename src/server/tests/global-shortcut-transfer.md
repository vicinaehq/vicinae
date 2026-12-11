# Global shortcut transfer on macOS

Use a disposable extension command with an observable action and a script
command that appends one line to an empty log each time it runs.

1. Start Vicinae with `make dev-run`. Assign Super+Alt+Left to the extension
   command and press it once. Verify that the extension action runs and the
   script log is empty.
2. In one settings save, remove the extension binding and assign Super+Alt+Left
   to the script. Immediately press and release the shortcut once. Verify that
   the log contains exactly one line and the extension action did not run again.
3. Restore the extension binding, remove the script binding, and confirm the
   extension action runs again. Delete the disposable extension directory and
   wait for its binding to disappear from settings.
4. Assign Super+Alt+Left to the script. Immediately press and release it once.
   Verify that exactly one additional line appears in the log.

Keep the same server running throughout. Check each transfer before making
another settings change.
