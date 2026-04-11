import Lake
open System Lake DSL

package LeanCBLibPQ where
  buildType := match get_config? buildType with | some "debug" => Lake.BuildType.debug | _ => Lake.BuildType.release

def linkArgs : Array String := run_io do
  match (← IO.getEnv "LEAN_CB_LIBPQ_LIB_DIR") with
  | some libDir => pure #["-L", libDir, "-lpq"]
  | none => do
    IO.eprintln "Warning: LEAN_CB_LIBPQ_LIB_DIR environment variable not set. Attempting to link without libpq library directory."
    pure #["-lpq"]

lean_lib LibPQ
lean_lib LibPQTest

@[default_target]
lean_exe Test where
  moreLinkArgs := linkArgs

target libpq_glue_o pkg : FilePath := do
  let libpq_glue_c := pkg.dir / "LibPQ_glue.c"
  let libpq_glue_o := pkg.buildDir / "LibPQ_glue.o"
  IO.FS.createDirAll libpq_glue_o.parent.get!

  let lean_include_dir_args := #["-I", (← getLeanIncludeDir).toString]

  let libpq_include_dir_args <- match (<- IO.getEnv "LEAN_CB_LIBPQ_INCLUDE_DIR") with
  | some libpq_include_dir => pure #["-I", libpq_include_dir]
  | none => do
    IO.eprintln "Warning: LEAN_CB_LIBPQ_INCLUDE_DIR environment variable not set. Attempting to compile without libpq include directory."
    pure #[]

  buildO libpq_glue_o (← inputTextFile libpq_glue_c) (lean_include_dir_args ++ libpq_include_dir_args) #["-fPIC"]

@[default_target]
extern_lib libpq_glue pkg := do
  buildStaticLib (pkg.sharedLibDir / nameToStaticLib "libpq_glue") #[(<- libpq_glue_o.fetch)]
