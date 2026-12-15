------------------------------------------------------------------------------
--                                                                          --
--                         GNAT RUN-TIME COMPONENTS                         --
--                                                                          --
--                             W A S I _ R U N                              --
--                                                                          --
--                                 S p e c                                  --
--                                                                          --
------------------------------------------------------------------------------

--  Entry point of WASI command programs (rts-wasm-wasi-eh only).

--  wasi-libc's crt1 (_start -> __main_void) calls __main_argc_argv, defined
--  in argv.o (wasi_argv.c), which calls Main below. Main runs the
--  binder-generated main (argc, argv, envp), which C code can't call: on
--  WebAssembly, clang names a C function "main" with parameters
--  __main_argc_argv. The binder's main itself reports the exceptions that
--  nothing handles.

with System;

package Wasi_Run is

   function Main
     (Argc : Integer;
      Argv : System.Address;
      Envp : System.Address) return Integer;
   pragma Export (C, Main, "__gnat_wasi_main");

end Wasi_Run;
