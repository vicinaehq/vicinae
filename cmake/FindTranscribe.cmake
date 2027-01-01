# transcribe.cpp installs no CMake package, only its headers and libraries. A static build would also
# need every ggml library it was built with, so only shared ones are accepted. Windows always fetches it.
find_path(TRANSCRIBE_INCLUDE_DIR transcribe.h)
if (NOT WIN32)
	find_library(TRANSCRIBE_LIBRARY "${CMAKE_SHARED_LIBRARY_PREFIX}transcribe${CMAKE_SHARED_LIBRARY_SUFFIX}")
endif()
mark_as_advanced(TRANSCRIBE_INCLUDE_DIR TRANSCRIBE_LIBRARY)

if (TRANSCRIBE_INCLUDE_DIR)
	file(STRINGS "${TRANSCRIBE_INCLUDE_DIR}/transcribe.h" _version_lines
	     REGEX "^#define TRANSCRIBE_VERSION_(MAJOR|MINOR|PATCH) +[0-9]+")
	list(TRANSFORM _version_lines REPLACE "^.* ([0-9]+).*$" "\\1")
	list(JOIN _version_lines "." Transcribe_VERSION)
endif()

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Transcribe
	REQUIRED_VARS TRANSCRIBE_LIBRARY TRANSCRIBE_INCLUDE_DIR
	VERSION_VAR Transcribe_VERSION
)

if (Transcribe_FOUND AND NOT TARGET transcribe::transcribe)
	add_library(transcribe::transcribe UNKNOWN IMPORTED)
	set_target_properties(transcribe::transcribe PROPERTIES
		IMPORTED_LOCATION "${TRANSCRIBE_LIBRARY}"
		INTERFACE_INCLUDE_DIRECTORIES "${TRANSCRIBE_INCLUDE_DIR}"
	)
endif()
