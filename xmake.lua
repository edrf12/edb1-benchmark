add_rules("mode.debug", "mode.release")
set_languages("c++23")
add_includedirs("include")
set_optimize("fastest")

target("EDB1-Analise")
  set_kind("binary")
  add_files("src/**.cpp")
  set_rundir("$(projectdir)")
