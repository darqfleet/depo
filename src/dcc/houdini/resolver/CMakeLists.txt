# Locate Houdini's libraries and header files.
# Registers an imported library target named 'Houdini'.
set( library_name USD_DepoArResolver )

# Add a library and its source files.
add_library( ${library_name} SHARED
		USD_DepoArResolver.C
		USD_DepoArResolver.h
)

if( CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" )
    target_compile_options( ${library_name} PRIVATE "/Zc:inline-" )
endif()

# Link against the Houdini libraries, and add required include directories and
# compile definitions.
target_link_libraries( ${library_name} Houdini HoudiniThirdParty )

# Include ${CMAKE_CURRENT_BINARY_DIR} for the generated header.
target_include_directories( ${library_name}
    PRIVATE ${CMAKE_CURRENT_BINARY_DIR}
)

# Sets several common target properties, such as the library's output directory.
houdini_get_default_install_dir(instdir)
string( APPEND instdir "/dso/usd" )
houdini_configure_target( ${library_name} INSTDIR ${instdir} )

houdini_get_default_install_dir(pluginsdir)
string( APPEND pluginsdir "/dso/usd_plugins" )
add_custom_command(
    OUTPUT ${pluginsdir}/plugInfo.json
    DEPENDS usd_plugins/plugInfo.json
    COMMAND ${CMAKE_COMMAND} -E make_directory ${pluginsdir}
    COMMAND ${CMAKE_COMMAND} -E copy plugInfo.json ${pluginsdir}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/usd_plugins
)

houdini_get_default_install_dir(resourcesdir)
string( APPEND resourcesdir "/dso/usd_plugins/arDepo/resources" )
add_custom_command(
    OUTPUT ${resourcesdir}/plugInfo.json
    DEPENDS usd_plugins/arDepo/resources/plugInfo.json
    COMMAND ${CMAKE_COMMAND} -E make_directory ${resourcesdir}
    COMMAND ${CMAKE_COMMAND} -E copy plugInfo.json ${resourcesdir}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/usd_plugins/arDepo/resources
)

add_custom_target( ${library_name}_pluginfo
    ALL
    DEPENDS
	${pluginsdir}/plugInfo.json
	${resourcesdir}/plugInfo.json
)

