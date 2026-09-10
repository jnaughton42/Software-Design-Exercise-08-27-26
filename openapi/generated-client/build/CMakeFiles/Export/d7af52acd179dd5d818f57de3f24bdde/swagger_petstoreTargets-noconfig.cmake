#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "swagger_petstore::swagger_petstore" for configuration ""
set_property(TARGET swagger_petstore::swagger_petstore APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(swagger_petstore::swagger_petstore PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib/libswagger_petstore.so"
  IMPORTED_SONAME_NOCONFIG "libswagger_petstore.so"
  )

list(APPEND _cmake_import_check_targets swagger_petstore::swagger_petstore )
list(APPEND _cmake_import_check_files_for_swagger_petstore::swagger_petstore "${_IMPORT_PREFIX}/lib/libswagger_petstore.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
