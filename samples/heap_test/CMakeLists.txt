cmake_minimum_required(VERSION 3.12)

project(heap_test C)

add_library(heaplib SHARED lib.c)
set_target_properties(heaplib PROPERTIES PREFIX "" SUFFIX ".prx")

add_executable(heap_test main.c)
target_link_libraries(heap_test PRIVATE heaplib SceSystemService)

if(ORBIS)
  orbis_add_pkg(heap_test TITLE "Heap test" TITLE_ID HEAP00001
    MODULES ${CMAKE_CURRENT_BINARY_DIR}/heaplib.prx)
elseif(PROSPERO)
  prospero_add_pkg(heap_test TITLE "Heap test" TITLE_ID HEAP50001
    MODULES ${CMAKE_CURRENT_BINARY_DIR}/heaplib.prx)
endif()
