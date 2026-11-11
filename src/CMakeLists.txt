set (SOURCES
  color.cpp
  console.cpp
  language.cpp
  control.cpp
  clipboard.cpp
  command.cpp
  parameter.cpp
  preset.cpp
  program.cpp
)

add_library(${PROJECT_NAME} STATIC ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE mini-tools)
