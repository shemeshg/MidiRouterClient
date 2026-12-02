find_package(Qt6 REQUIRED COMPONENTS Concurrent Gui)
add_subdirectory(RtMidiRouterLib)


qt6_add_qml_module(Bal
    URI "Bal"
    VERSION 1.0
    STATIC
    RESOURCE_PREFIX "/qt/qml"
    SOURCES
      BalData.h
      BalData.cpp
      BalDataPrivate.h
      BalDataPrivate.cpp  
      BalDataStorePrivate.h
      BalDataStorePrivate.cpp      
      ${CMAKE_BINARY_DIR}/config.h
      quithelper.cpp ParsedArguments.cpp
)



target_link_libraries(Bal PUBLIC Qt6::Concurrent Qt6::Gui RtMidiRouterLib)
target_include_directories(Bal PUBLIC
${CMAKE_BINARY_DIR}
    )
