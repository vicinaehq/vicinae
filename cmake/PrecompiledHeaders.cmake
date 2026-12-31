# Builds a compiler launcher that runs ccache with the sloppiness it needs to cache compilations
# using a precompiled header, merged with the sloppiness already configured by the user.
# Clang additionally needs -fno-pch-timestamp, which is set on the targets using a PCH.
function(ccache_pch_launcher ccache out_var)
	execute_process(
		COMMAND ${ccache} --get-config sloppiness
		OUTPUT_VARIABLE _sloppiness
		OUTPUT_STRIP_TRAILING_WHITESPACE
		ERROR_QUIET
	)
	string(REGEX REPLACE "[, ]+" ";" _sloppiness "${_sloppiness}")
	list(APPEND _sloppiness pch_defines time_macros include_file_mtime include_file_ctime)
	list(REMOVE_ITEM _sloppiness "")
	list(REMOVE_DUPLICATES _sloppiness)
	list(JOIN _sloppiness "," _sloppiness)

	execute_process(
		COMMAND ${ccache} --version
		OUTPUT_VARIABLE _version_output
		ERROR_QUIET
	)
	string(REGEX MATCH "version ([0-9]+\\.[0-9]+)" _ "${_version_output}")

	# ccache >= 4.8 takes configuration as KEY=VALUE arguments, which avoids spawning an extra process
	if (CMAKE_MATCH_1 AND CMAKE_MATCH_1 VERSION_GREATER_EQUAL 4.8)
		set(${out_var} ${ccache} "sloppiness=${_sloppiness}" PARENT_SCOPE)
	else()
		set(${out_var} ${CMAKE_COMMAND} -E env "CCACHE_SLOPPINESS=${_sloppiness}" ${ccache} PARENT_SCOPE)
	endif()
	message(STATUS "ccache sloppiness for precompiled headers: ${_sloppiness}")
endfunction()

# Precompiles `header` for the C++ sources of `target`.
function(vicinae_precompile_headers target header)
	target_precompile_headers(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${header}>")
	# -fpch-instantiate-templates (CMake's default with Clang) makes clang 23 crash randomly while
	# reading glaze templates back from the PCH (openrouter-provider.cpp in about 2 builds out of 3)
	set_target_properties(${target} PROPERTIES PCH_INSTANTIATE_TEMPLATES OFF)
	# lets ccache reuse results across rebuilds of the PCH (see ccache_pch_launcher)
	target_compile_options(${target} PRIVATE
		"$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:Clang,AppleClang>>:SHELL:-Xclang -fno-pch-timestamp>")
endfunction()
