# Install script for directory: /home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/libswagger_petstore.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libswagger_petstore.so")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  include("/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/CMakeFiles/swagger_petstore.dir/install-cxx-module-bmi-noconfig.cmake" OPTIONAL)
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/include" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/include/apiClient.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/include" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/include/list.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/include" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/include/binary.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/include" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/include/keyValuePair.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/external" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/external/cJSON.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/object.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/any_type.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/api_response.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/category.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/order.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/pet.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/tag.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/model" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/model/user.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/api" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/api/PetAPI.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/api" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/api/StoreAPI.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/swagger_petstore/api" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/api/UserAPI.h")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore/swagger_petstoreTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore/swagger_petstoreTargets.cmake"
         "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/CMakeFiles/Export/d7af52acd179dd5d818f57de3f24bdde/swagger_petstoreTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore/swagger_petstoreTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore/swagger_petstoreTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/CMakeFiles/Export/d7af52acd179dd5d818f57de3f24bdde/swagger_petstoreTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^()$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore" TYPE FILE FILES "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/CMakeFiles/Export/d7af52acd179dd5d818f57de3f24bdde/swagger_petstoreTargets-noconfig.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/swagger_petstore" TYPE FILE FILES
    "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/swagger_petstore/swagger_petstoreConfig.cmake"
    "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/swagger_petstore/swagger_petstoreConfigVersion.cmake"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/thejerm/Downloads/SoftwareDes/APIServer/APIClient/Software-Design-Exercise-08-27-26/openapi/generated-client/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
