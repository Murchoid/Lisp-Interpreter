cmake_minimum_required(VERSION 3.16)

project(tiny-lisp VERSION 0.1 LANGUAGES C)

# Sources
set(SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/main.c
	${CMAKE_CURRENT_SOURCE_DIR}/gc/gc.c
	${CMAKE_CURRENT_SOURCE_DIR}/lispObjs/object.c
	${CMAKE_CURRENT_SOURCE_DIR}/parser/parser.c
	${CMAKE_CURRENT_SOURCE_DIR}/eval/eval.c
)

add_executable(tiny-lisp ${SOURCES})

target_include_directories(tiny-lisp PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/gc
	${CMAKE_CURRENT_SOURCE_DIR}/lispObjs
	${CMAKE_CURRENT_SOURCE_DIR}/parser
	${CMAKE_CURRENT_SOURCE_DIR}/eval
)
