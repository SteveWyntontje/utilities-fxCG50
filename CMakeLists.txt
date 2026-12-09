# Configure with [fxsdk build-fx] or [fxsdk build-cg], which provide the
# toolchain file and module path of the fxSDK

cmake_minimum_required(VERSION 3.15)
project(Utilities)

include(GenerateG3A)
include(Fxconv)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
  src/main.cpp
  src/graphicsProvider.cpp
  src/settingsProvider.cpp
  src/hardwareProvider.cpp
  src/chronoProvider.cpp
  src/timeProvider.cpp
  src/stringsProvider.cpp
  src/homeStub.cpp
  src/menuGUI.cpp
  src/keyboardProvider.cpp
  src/settingsGUI.cpp
  src/selectorGUI.cpp
  src/inputGUI.cpp
  src/timeGUI.cpp
)


fxconv_declare_assets(${ASSETS} WITH_METADATA)

add_executable(utilities ${SOURCES} ${ASSETS} ${ASSETS_${FXSDK_PLATFORM}})
target_include_directories(utilities PRIVATE src)
target_compile_options(utilities PRIVATE -Wall -Wextra -Os -g -flto)
target_link_libraries(utilities Gint::Gint)

generate_g3a(TARGET utilities OUTPUT "Utilities.g3a"
  NAME "Utilities" ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png)

