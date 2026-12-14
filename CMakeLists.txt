file(READ "${CMAKE_CURRENT_LIST_DIR}/pack.json" PACK_JSON)
string(JSON PACK_NAME GET "${PACK_JSON}" name)

foreach(_dep IN ITEMS rigPlotComponent)
	if(NOT TARGET ${_dep})
		if(DEFINED RIGKIT_ROOT AND NOT RIGKIT_ROOT STREQUAL "")
			set(_dir "${RIGKIT_ROOT}/packs/${_dep}")
		else()
			set(_dir "${CMAKE_SOURCE_DIR}/packs/${_dep}")
		endif()
		if(EXISTS "${_dir}/CMakeLists.txt")
			add_subdirectory("${_dir}" "${CMAKE_BINARY_DIR}/packs/${_dep}")
		endif()
	endif()
endforeach()

set(_POTRACE_DIR "${CMAKE_CURRENT_LIST_DIR}/third_party/potrace")
add_library(${PACK_NAME} STATIC
	src/rigPotrace.cpp
	src/rigPotrace.h
	src/Potrace.cpp
	src/Potrace.h
	${_POTRACE_DIR}/potracelib.c
	${_POTRACE_DIR}/curve.c
	${_POTRACE_DIR}/trace.c
	${_POTRACE_DIR}/decompose.c
)
target_link_libraries(${PACK_NAME} PUBLIC rigkit)
if(TARGET rigPlotComponent)
	target_link_libraries(${PACK_NAME} PUBLIC rigPlotComponent)
endif()
if(UNIX AND NOT APPLE)
	target_link_libraries(${PACK_NAME} PRIVATE m)
endif()
target_include_directories(${PACK_NAME} PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
)
target_compile_definitions(${PACK_NAME} PUBLIC RIGKIT_HAS_RIGPOTRACE=1)
target_include_directories(${PACK_NAME} PRIVATE
	${_POTRACE_DIR}
)
target_compile_definitions(${PACK_NAME} PRIVATE HAVE_CONFIG_H=1)

# Potrace C sources are third-party - keep warnings quiet on MSVC / GCC.
if(MSVC)
	set_source_files_properties(
		${_POTRACE_DIR}/potracelib.c
		${_POTRACE_DIR}/curve.c
		${_POTRACE_DIR}/trace.c
		${_POTRACE_DIR}/decompose.c
		PROPERTIES COMPILE_OPTIONS "/W0"
	)
else()
	set_source_files_properties(
		${_POTRACE_DIR}/potracelib.c
		${_POTRACE_DIR}/curve.c
		${_POTRACE_DIR}/trace.c
		${_POTRACE_DIR}/decompose.c
		PROPERTIES COMPILE_OPTIONS "-w"
	)
endif()

if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/tools/potrace_smoke.cpp")
	add_executable(potrace_smoke "${CMAKE_CURRENT_LIST_DIR}/tools/potrace_smoke.cpp")
	target_link_libraries(potrace_smoke PRIVATE ${PACK_NAME})
endif()

message(STATUS "Configured pack: ${PACK_NAME} (Potrace leaf, GPL-2.0-or-later)")
