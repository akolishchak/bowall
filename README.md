# BOWall

BOWall checks for stack buffer overflows in Windows NT 4.0 applications.
The checks run inside patched DLLs, so the applications don't need to be
recompiled.

1. **[Monitor vulnerable functions](#monitoring-vulnerable-functions).**
   After a call to a function such as `strcpy`, BOWall checks whether the
   saved frame pointer has changed.
2. **[Block DLL calls from writable memory](#blocking-dll-calls-from-writable-memory).**
   Before an exported function runs, BOWall checks for signs that the
   caller is executing code on the stack or in a data buffer.

Both methods can stop a process after an overflow. Neither prevents the
write that caused it.

![BOWall showing the DLLs found in the Windows NT system directory and the functions exported by KERNEL32.DLL](images/scrshot1.gif)

## How BOWall patches a DLL

When a program imports `strcpy` from `MSVCRT.DLL`, Windows looks up the
function's address in the DLL's export table. BOWall changes that entry in
a copy of the DLL. It leaves the code of `strcpy` intact.

Each patched entry points to a short piece of x86 code that passes the
function's address to a shared handler. Depending on the
[option selected in BOWall](#using-bowall), the handler checks the caller
before the function runs or examines the stack when it returns.

The application still calls `strcpy` with the same arguments. Once it loads
the patched DLL, the checks run inside the application. BOWall itself can
be closed.

## Monitoring vulnerable functions

Functions such as `strcpy`, `strcat`, `sprintf` and `gets` can write past
the end of a buffer. For example, `strcpy` takes two pointers. Neither
tells it how much space the caller has reserved for the destination.

With source code available, a programmer can use functions that accept a
length, such as `strncpy`, `strncat` or `snprintf`. The programmer still has
to supply the right limit. In a compiled program, changing `strcpy` to
`strncpy` would also mean changing every call to pass a third argument.

BOWall can detect some of these overflows without knowing the size of
the buffer. The key is what lies next to the buffer on the stack.

### Where the return address is stored

Consider a function that reads a string into a local buffer.

```c
void func(void)
{
    char buf[30];
    gets(buf);
}
```

On 32-bit x86, a compiler that uses a frame pointer might generate this
simplified function prologue.

```asm
push ebp
mov  ebp, esp
sub  esp, 30
```

`push ebp` saves the caller's frame pointer. `mov ebp, esp` sets `EBP` to
the base of the new stack frame. Finally, `sub esp, 30` moves the stack
pointer down by 30 bytes to make room for `buf`. The compiler can now load
the address of `buf` into `EAX` with a single instruction.

```asm
lea eax, [ebp - 30]
```

![A 30-byte local buffer followed at higher addresses by the saved frame pointer and the return address](images/monitoring1.gif)

The stack grows toward lower addresses, but `gets` writes successive bytes
of the string toward higher addresses. In this layout, a long string first
overwrites the saved frame pointer at `[EBP]`, then the return address at
`[EBP + 4]`. That address tells the processor where to resume execution when
`func` returns.

One way to detect a change to the return address is to save the value at
`[EBP + 4]` before calling `gets`, let `gets` run, then read the same location
again and compare the two values.

BOWall 1.21 checks the saved frame pointer at `[EBP]`. In the layout above,
this lets it detect an overwrite even if the string hasn't reached the
return address.

### Finding the stack frame that owns the buffer

A function can pass its local buffer to another function, which in turn
calls `gets`. In that case, checking the most recent stack frame would
miss the damage. The buffer belongs to an earlier frame.

![Two stack frames with the current frame pointing back to the earlier frame that contains the buffer](images/monitoring2.gif)

In the diagram, the current `EBP` is below the address of the buffer.
The value stored at `[EBP]` points to the previous frame. BOWall follows
these links until it finds the first frame whose base address is higher
than the address of the buffer.

For a call to `gets(buf)`, the handler performs four steps.

1. Check that the first argument points into the current thread's stack
   and find the frame that contains `buf`.
2. Save the frame's address, the value stored at its base and the address
   where the caller expects `gets` to return. BOWall keeps these values in
   a separate area for each thread.
3. Run `gets`, arranging for it to return to the handler.
4. Compare the saved frame pointer with the value now at the same location.
   If it has changed, stop the process. Otherwise, return to the caller.

This method relies on a chain of frame pointers. Some compilers omit the
frame pointer and address local variables relative to `ESP`. If BOWall
can't follow the chain or the first argument points outside the stack,
it passes the call through without checking the frame.

### Monitored functions

BOWall 1.21 looks for these 27 names in the DLL's export table.

| Operation | Export names |
| --- | --- |
| Copy a string | `strcpy`, `wstrcpy`, `strncpy`, `wstrncpy`, `lstrcpy`, `lstrcpyA`, `lstrcpyW`, `lstrcpyn`, `lstrcpynA`, `lstrcpynW` |
| Append a string | `strcat`, `wcscat`, `strncat`, `wstrncat`, `lstrcat`, `lstrcatA`, `lstrcatW` |
| Copy or move memory | `memcpy`, `memmove` |
| Format output | `sprintf`, `swprintf` |
| Read formatted input | `scanf`, `wscanf` |
| Read a line | `gets`, `getws`, `fgets`, `fgetws` |

The handler always examines the first argument. For `strcpy`, that's the
destination buffer. For `scanf`, it's the format string, so the check
doesn't reliably cover the buffers that receive the input.

## Blocking DLL calls from writable memory

An overflow can overwrite a return address and redirect execution to
code in a buffer. Like any other code, it often needs to call Windows
functions to open a file, start a process or communicate with a device.
The second method checks where those calls come from.

### How an application calls Windows NT services

On 32-bit Windows NT 4.0, applications run in user mode (ring 3). The
kernel and device drivers run in kernel mode (ring 0). Applications
request operating system services to perform privileged operations.

![Windows NT 4.0 system service calls from an application through the Win32 subsystem and NTDLL.DLL to the kernel](images/avoidcalls1.gif)

A typical Win32 call goes through `KERNEL32.DLL` or another Win32 library
to `NTDLL.DLL`. An application can also call `NTDLL.DLL` directly.

On this version of Windows NT, `NTDLL.DLL` uses the software interrupt
`INT 2Eh` to enter the kernel. The `EAX` register holds the service number.
The interrupt handler uses that number to look up the service in the
system service table and transfer control to it. The diagram also shows
the direct path from an application to the interrupt handler.

### Checking where a call came from

A `CALL` instruction leaves a return address on the stack. It points to
the instruction in the caller that should run when the DLL function
returns. Normally, that instruction is in a read-only code section.
An address on the stack or in a writable data section is unusual.

The stack slot that holds the return address is normally writable.
What matters is whether the memory **at the return address** is writable.
Before the exported function runs, BOWall installs a temporary exception
handler and tries to write to that location.

- If the write raises an access violation, BOWall restores the previous
  exception handler and lets the DLL function run.
- If the write succeeds, BOWall treats the call as coming from writable
  memory and stops the process.

This test also explains why some self-modifying programs fail with this
method enabled. Their own code can legitimately reside in writable memory.

### Which calls are covered

The second method applies to all functions exported by the selected DLL
except those it forwards to another DLL. It covers calls through a
program's import table and calls to functions looked up at run time with
`LoadLibrary` and `GetProcAddress`. Both use the addresses published in
the DLL's export table.

The check only runs when a call passes through a patched entry. Calls
directly to the underlying code fall outside its scope. Those addresses
can vary with the DLL version and its load address. Rebasing a DLL changes
the addresses but doesn't extend the coverage of the check.

Version 1.21 also leaves statically linked library functions untouched.
Support for those functions was planned for a later release.

## Using BOWall

The following procedure is for 32-bit Windows NT 4.0. Use a disposable
virtual machine if you want to try it.

1. Set **Search directory** to the folder containing the DLLs. The default
   is `%SystemRoot%\System32`.
2. Choose **Find DLLs**. BOWall scans the directory and displays two tabs.
3. Select the libraries to patch on the tab for the method you want.
   - **Vulnerable DLL to protect** lists libraries that export one or more
     monitored functions. Choose **Protect DLLs** to check the stack.
   - **DLL to block calls** lists all the DLLs BOWall found. Choose
     **Block DLL calls** to check callers.
4. Read the **Protecting Result** pane for the function names, output
   files and any errors. BOWall displays a message when it finishes.

BOWall leaves each input file in place and writes a copy with the prefix
`new_` in the same directory. For example, patching `MSVCRT.DLL` produces
`new_MSVCRT.DLL`. Subsequent scans skip files with that prefix.

### Loading the patched DLL

Creating the copy doesn't activate the checks. A program that asks Windows
for `MSVCRT.DLL` will keep loading the unmodified library until the patched
copy takes its place. The NT 4.0 installation procedure was to back up the
library, rename `MSVCRT.DLL` to `orig_MSVCRT.DLL`, rename `new_MSVCRT.DLL`
to `MSVCRT.DLL`, then reboot.

The NT 4.0 tests included system libraries such as `KERNEL32.DLL` and
`NTDLL.DLL`. The only compatibility problem observed in those tests was
with self-modifying programs when **Block DLL calls** was enabled.

## Testing the stack check with `botest`

The release includes `botest.c`, `botest.mak` and `botest.exe`. The test
program loads `MSVCRT.DLL`, looks up `strcpy` with `GetProcAddress` and
copies its command-line argument into a local array declared as
`char buf[10]`.

```text
botest.exe <string>
```

With the stack check enabled, the test build printed `without overflow`
for strings of up to about 15 characters. That message only means the
test function returned to its caller. The array holds nine characters
plus the terminating zero. A longer string could already have overwritten
adjacent bytes without reaching the saved frame pointer. The exact string
length that triggers the check depends on how the compiler lays out the
stack frame.

Once the string overwrote the saved frame pointer, Windows NT displayed
this dialog.

![Windows NT reporting a privileged instruction exception in botest.exe](images/scrshot2.gif)

The exception was intentional. Both checks use the privileged x86
instruction `HLT` to stop the process. Executing it in user mode raises
a privileged instruction exception (`0xC0000096`).
