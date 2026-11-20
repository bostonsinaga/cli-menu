set (SOURCES
  color.cpp
  console.cpp
  language.cpp
  clipboard.cpp
  control.cpp
  bool-addon.cpp
  command.cpp
  preset.cpp
  program.cpp
)

add_library(${PROJECT_NAME} STATIC ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE mini-tools)
