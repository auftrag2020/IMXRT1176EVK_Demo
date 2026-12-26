# Run after the link: the OS files are built once for each core, and each of their names must
# say which core it belongs to. Fails the build if one has no cm7_ or cm4_ prefix; add the
# name to src/Os/os_core_names.h then.
#
#   cmake -DNM=<nm> "-DOBJECTS=<the M4's object files>" -P check_core_names.cmake
#
# (The file names are joined with @, because Windows takes | for a pipe.)
# The M4's copy is enough: the M7's is built from the same files with the same list.
string(REPLACE "@" ";" objects "${OBJECTS}")
execute_process(COMMAND ${NM} -A --defined-only ${objects}
    OUTPUT_VARIABLE symbols RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
    message(FATAL_ERROR "check_core_names.cmake: ${NM} failed")
endif()
string(REGEX MATCHALL "[^\n]+ [tTdDbBrRcCwWvV] [A-Za-z_][A-Za-z0-9_.]*\n" lines "${symbols}")
set(missing "")
foreach(line IN LISTS lines)
    string(REGEX REPLACE "^.* ([A-Za-z0-9_]+)[^ \n]*\n$" "\\1" name "${line}")
    if(NOT name MATCHES "^cm4_")
        string(APPEND missing "  ${name}\n")
    endif()
endforeach()
if(NOT lines OR missing)
    message(FATAL_ERROR "Names without a core prefix, add them to src/Os/os_core_names.h:\n${missing}")
endif()
