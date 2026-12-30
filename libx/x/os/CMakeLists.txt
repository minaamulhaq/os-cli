add_library(xos STATIC
    os_proc.c
    os_thread.c
    os_mem.c
    os_fs.c
    os_sched.c
    os_ipc.c
    os_sysmon.c
)

target_include_directories(xos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(xos PUBLIC pthread rt)
