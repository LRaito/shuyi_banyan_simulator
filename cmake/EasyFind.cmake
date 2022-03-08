function(easy_find LIB HEADER_FILE LIB_NAMES)
    set(NAME ${LIB})

    # Find include path and library
    find_path(${NAME}_INCLUDE_DIR ${HEADER_FILE})
    find_library(${NAME}_LIBRARIES NAMES ${LIB_NAMES})

    # Give output, should this be wished (this handles also QUIET and REQUIRED)
    include(FindPackageHandleStandardArgs)
    find_package_handle_standard_args(${LIB} DEFAULT_MSG
        ${NAME}_LIBRARIES ${NAME}_INCLUDE_DIR)

    foreach(ARG IN LISTS ARGN)
        find_library(${ARG}_LIBRARIES NAMES ${ARG})
        find_package_handle_standard_args(${NAME} DEFAULT_MSG ${ARG}_LIBRARIES)
        list(APPEND ${NAME}_LIBRARIES ${${ARG}_LIBRARIES})
    endforeach(ARG)
    
    mark_as_advanced(${NAME}_INCLUDE_DIR ${NAME}_LIBRARIES)

    message("--   ${LIB} INCLUDE_DIR: ${${NAME}_INCLUDE_DIR}")
    message("--   ${LIB} LIBRARIES: ${${NAME}_LIBRARIES}")

    # create import target
    if(${NAME}_FOUND AND NOT TARGET ${LIB}::${LIB})
        add_library(${LIB}::${LIB} INTERFACE IMPORTED)
        set_target_properties(${LIB}::${LIB} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${${NAME}_INCLUDE_DIR}"
            INTERFACE_LINK_LIBRARIES "${${NAME}_LIBRARIES}")
    endif()
endfunction()

function(easy_find_pkg LIB PKG_NAME)
    # the `pkg_check_modules` function is created with this call
    find_package(PkgConfig REQUIRED)

    # these calls create special `PkgConfig::<MODULE>` variables
    pkg_check_modules(${LIB} REQUIRED ${PKG_NAME})

    # create import target
    if(${LIB}_FOUND AND NOT TARGET ${LIB}::${LIB})
        add_library(${LIB}::${LIB} INTERFACE IMPORTED)
        set_target_properties(${LIB}::${LIB} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${${LIB}_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${${LIB}_LIBRARIES}"
            INTERFACE_LINK_DIRECTORIES "${${LIB}_LIBRARY_DIRS}"
            INTERFACE_LINK_OPTIONS "${${LIB}_LDFLAGS}"
            INTERFACE_COMPILE_OPTIONS "${${LIB}_CFLAGS}")
    endif()
endfunction()

function(easy_find_static_pkg LIB PKG_NAME)
    # the `pkg_check_modules` function is created with this call
    find_package(PkgConfig REQUIRED)

    # these calls create special `PkgConfig::<MODULE>` variables
    pkg_check_modules(${LIB} REQUIRED ${PKG_NAME})

    # create import target
    if(${LIB}_FOUND AND NOT TARGET ${LIB}::${LIB})
        add_library(${LIB}::${LIB} INTERFACE IMPORTED)
        set_target_properties(${LIB}::${LIB} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${${LIB}_STATIC_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${${LIB}_STATIC_LIBRARIES}"
            INTERFACE_LINK_DIRECTORIES "${${LIB}_STATIC_LIBRARY_DIRS}"
            INTERFACE_LINK_OPTIONS "${${LIB}_STATIC_LDFLAGS}"
            INTERFACE_COMPILE_OPTIONS "${${LIB}_STATIC_CFLAGS}")
    endif()
endfunction()