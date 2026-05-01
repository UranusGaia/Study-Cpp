add_all_cpp_tests(20)

# Concurrency targets require the platform threads library.
file(GLOB CONC_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
foreach(CONC_SOURCE ${CONC_SOURCES})
    get_study_target_name(${CONC_SOURCE} CONC_TARGET)
    target_link_libraries(${CONC_TARGET} PRIVATE Threads::Threads)
endforeach()
