------------------------------------------------------------------------------
--                                                                          --
--                         GNAT RUN-TIME COMPONENTS                         --
--                                                                          --
--                             W A S I _ R U N                              --
--                                                                          --
--                                 B o d y                                  --
--                                                                          --
------------------------------------------------------------------------------

package body Wasi_Run is

   ----------
   -- Main --
   ----------

   function Main
     (Argc : Integer;
      Argv : System.Address;
      Envp : System.Address) return Integer
   is
      function Binder_Main
        (Argc : Integer;
         Argv : System.Address;
         Envp : System.Address) return Integer;
      pragma Import (C, Binder_Main, "main");

   begin
      --  The binder's main reports the exceptions that nothing handles
      --  itself (see Catch_Unhandled in GNAT-LLVM).

      return Binder_Main (Argc, Argv, Envp);
   end Main;

end Wasi_Run;
