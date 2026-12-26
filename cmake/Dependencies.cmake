include(FetchContent)

# Pin fiction and Catch2 to release commits. Renovate tracks their versions in
# the comments next to the commit IDs. SiQADConn follows master.
set(FICTION_REV 4a73e973782f795f67a383b697ec0faf7a720cc6 # v0.9.0
)
set(FICTION_ALGLIB
    ON
    CACHE BOOL "" FORCE) # Enable ALGLIB by default to support ClusterComplete
FetchContent_Declare(
  fiction
  GIT_REPOSITORY https://github.com/cda-tum/fiction.git
  GIT_TAG ${FICTION_REV})
FetchContent_MakeAvailable(fiction)

# siqadconn uses this project's build settings (see libs/CMakeLists.txt). Its
# own CMakeLists.txt does real work we don't want here (a separate project(),
# forcing CXX_STANDARD 11 on its own library target, requiring Boost/SWIG), so
# it must never be add_subdirectory()'d. Pointing SOURCE_SUBDIR at a path that
# doesn't exist in the populated source tree is CMake's documented way to make
# FetchContent_MakeAvailable() skip that add_subdirectory() step while still
# populating the source -- this avoids FetchContent_Populate()'s single-name
# form, which CMake 3.30's CMP0169 policy makes a hard error under its NEW
# (default) behavior.
set(SIQADCONN_REV 766910907559e53b3e2b8704d04e5d387a5e521e)
FetchContent_Declare(
  siqadconn
  GIT_REPOSITORY https://github.com/siqad/siqadconn.git
  GIT_TAG ${SIQADCONN_REV}
  SOURCE_SUBDIR do-not-build)
FetchContent_MakeAvailable(siqadconn)

# C++20 requires Layer to be complete when getLayers copies its vector. Generate
# a compatible copy and keep the fetched sources unchanged.
set_property(
  DIRECTORY
  APPEND
  PROPERTY CMAKE_CONFIGURE_DEPENDS "${siqadconn_SOURCE_DIR}/src/siqadconn.h"
           "${siqadconn_SOURCE_DIR}/src/siqadconn.cc")
file(READ "${siqadconn_SOURCE_DIR}/src/siqadconn.h" SIQADCONN_HEADER)
string(FIND "${SIQADCONN_HEADER}"
            "std::vector<Layer> getLayers(void){return layers;}"
            SIQADCONN_GET_LAYERS)
if(SIQADCONN_GET_LAYERS EQUAL -1)
  message(FATAL_ERROR "The siqadconn C++20 compatibility patch needs updating")
endif()
string(REPLACE "std::vector<Layer> getLayers(void){return layers;}"
               "std::vector<Layer> getLayers(void);" SIQADCONN_HEADER
               "${SIQADCONN_HEADER}")
string(
  REGEX
  REPLACE
    "#endif[ \r\n]*$"
    "inline std::vector<phys::Layer> phys::SiQADConnector::getLayers(void) { return layers; }\n\n#endif\n"
    SIQADCONN_HEADER
    "${SIQADCONN_HEADER}")
file(MAKE_DIRECTORY "${siqadconn_BINARY_DIR}")
file(CONFIGURE OUTPUT "${siqadconn_BINARY_DIR}/siqadconn.h" CONTENT
     "${SIQADCONN_HEADER}" @ONLY)
# Export only through write_simulation_results; destruction can follow failure.
file(READ "${siqadconn_SOURCE_DIR}/src/siqadconn.cc" SIQADCONN_SOURCE)
string(
  REGEX
    MATCH
    "  if \\(output_path != \"\"( && !results_written)?\\)[ \r\n]*writeResultsXml\\(\\);"
    SIQADCONN_AUTO_EXPORT
    "${SIQADCONN_SOURCE}")
if(SIQADCONN_AUTO_EXPORT STREQUAL "")
  message(FATAL_ERROR "The siqadconn explicit-export patch needs updating")
endif()
string(REPLACE "${SIQADCONN_AUTO_EXPORT}" "" SIQADCONN_SOURCE
               "${SIQADCONN_SOURCE}")
file(CONFIGURE OUTPUT "${siqadconn_BINARY_DIR}/siqadconn.cc" CONTENT
     "${SIQADCONN_SOURCE}" @ONLY)

# Catch2 (test-only). Pinned to the release commit's own SHA rather than its
# `vX.Y.Z` tag name: an annotated tag is a separate, mutable ref that could in
# principle be repointed at different content without this file changing,
# whereas a commit SHA is self-verifying. The version comment is Renovate
# metadata only (kept in sync with the digest on every bump), matching the same
# sha-plus-version-comment idiom already used to pin GitHub Actions in this
# repo's workflows.
if(MNT_SIQAD_PLUGINS_TEST)
  set(CATCH2_REV 08092139210881f01a34e60c5f2fd6afa0ea4024 # v3.16.1
  )
  FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG ${CATCH2_REV})
  FetchContent_MakeAvailable(Catch2)
endif()
