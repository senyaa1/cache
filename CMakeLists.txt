cmake_minimum_required(VERSION 3.30)

project(LIRSCache)

set(SOURCE_CODE
	src/main.cpp
)

add_executable(
	lirscache
	${SOURCE_CODE}
)

