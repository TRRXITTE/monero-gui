add_subdirectory(QR-Code-scanner)
# openpgp disabled - requires Monero epee library not available in TRAAITT
# add_subdirectory(openpgp)
add_subdirectory(zxcvbn-c)

qt5_add_resources(RESOURCES ../qml.qrc)

# Compile source files (.h/.cpp)
file(GLOB SOURCE_FILES
	"*.h"
	"*.cpp"
    "main/*.h"
    "main/*.cpp"
    "libwalletqt/WalletManager.cpp"
    "libwalletqt/WalletListenerImpl.cpp"
    "libwalletqt/Wallet.cpp"
    "libwalletqt/PassphraseHelper.cpp"
    "libwalletqt/PendingTransaction.cpp"
    "libwalletqt/TransactionHistory.cpp"
    "libwalletqt/TransactionInfo.cpp"
    "libwalletqt/QRCodeImageProvider.cpp"
    "libwalletqt/AddressBook.cpp"
    "libwalletqt/Subaddress.cpp"
    "libwalletqt/SubaddressAccount.cpp"
    "libwalletqt/UnsignedTransaction.cpp"
    "libwalletqt/WalletManager.h"
    "libwalletqt/Wallet.h"
    "libwalletqt/PassphraseHelper.h"
    "libwalletqt/PendingTransaction.h"
    "libwalletqt/TransactionHistory.h"
    "libwalletqt/TransactionInfo.h"
    "libwalletqt/QRCodeImageProvider.h"
    "libwalletqt/Transfer.h"
    "libwalletqt/AddressBook.h"
    "libwalletqt/Subaddress.h"
    "libwalletqt/SubaddressAccount.h"
    "libwalletqt/UnsignedTransaction.h"
    "daemon/*.h"
    "daemon/*.cpp"
    "p2pool/*.h"
    "p2pool/*.cpp"
    "model/*.h"
    "model/*.cpp"
    "qt/*.h"
    "qt/*.cpp"
)
if(APPLE)
    list(APPEND SOURCE_FILES "qt/macoshelper.mm")
endif()

# Remove updater and downloader (require OpenPGP library not available in TRAAITT)
list(FILTER SOURCE_FILES EXCLUDE REGEX "qt/updater\\.(cpp|h)")
list(FILTER SOURCE_FILES EXCLUDE REGEX "qt/downloader\\.(cpp|h)")

set(EXECUTABLE_FLAG)
if(MINGW)
    set(EXECUTABLE_FLAG WIN32)

    set(ICON ${PROJECT_SOURCE_DIR}/images/appicon.ico)
    set(ICON_RC ${CMAKE_CURRENT_BINARY_DIR}/icon.rc)
    set(ICON_RES ${CMAKE_CURRENT_BINARY_DIR}/icon.o)
    file(WRITE ${ICON_RC} "IDI_ICON1 ICON DISCARDABLE \"${ICON}\"")
    find_program(Qt5_WINDRES_EXECUTABLE NAMES windres x86_64-w64-mingw32-windres REQUIRED CMAKE_FIND_ROOT_PATH_BOTH)
    add_custom_command(OUTPUT ${ICON_RES} COMMAND ${Qt5_WINDRES_EXECUTABLE} ${ICON_RC} ${ICON_RES} MAIN_DEPENDENCY ${ICON_RC})
    list(APPEND RESOURCES ${ICON_RES})
endif()

if(APPLE)
    set(ICON ${PROJECT_SOURCE_DIR}/images/appicon.icns)
    set_source_files_properties(${ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
    list(APPEND RESOURCES ${ICON})
endif()

set(traaitt_wallet_gui_sources
    ${SOURCE_FILES}
    ${RESOURCES}
)

if(NOT ANDROID)
    add_executable(traaittwallet++ ${EXECUTABLE_FLAG} ${traaitt_wallet_gui_sources})
else()
    add_library(traaittwallet++ SHARED ${traaitt_wallet_gui_sources})
    set_target_properties(traaittwallet++ PROPERTIES COMPILE_DEFINITIONS "ANDROID")
endif()

set_target_properties(traaittwallet++ PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/share/Info.plist"
)

# OpenGL
target_include_directories(traaittwallet++ PUBLIC ${OPENGL_INCLUDE_DIR})
message(STATUS "OpenGL: include dir at ${OPENGL_INCLUDE_DIR}")
message(STATUS "OpenGL: libraries at ${OPENGL_LIBRARIES}")

target_include_directories(traaittwallet++ PUBLIC ${Qt5Gui_PRIVATE_INCLUDE_DIRS})

target_include_directories(traaittwallet++ PUBLIC
	${CMAKE_SOURCE_DIR}
	${CMAKE_SOURCE_DIR}/traaitt/include
    ${CMAKE_SOURCE_DIR}/traaitt/src
    ${CMAKE_SOURCE_DIR}/traaitt/external/easylogging++
    ${CMAKE_SOURCE_DIR}/traaitt/contrib/epee/include
    ${CMAKE_SOURCE_DIR}/traaitt/external/qrcodegen
	${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/daemon
    ${CMAKE_CURRENT_SOURCE_DIR}/p2pool
	${CMAKE_CURRENT_SOURCE_DIR}/libwalletqt
	${CMAKE_CURRENT_SOURCE_DIR}/model
	${CMAKE_CURRENT_SOURCE_DIR}/QR-Code-scanner
	${CMAKE_CURRENT_SOURCE_DIR}/zxcvbn-c
    ${X11_INCLUDE_DIR}
)

target_compile_definitions(traaittwallet++
	PUBLIC
	${Qt5Widgets_DEFINITIONS}
    ${Qt5Qml_DEFINITIONS}
)

if(APPLE)
    if(NOT ICU_ROOT)
        execute_process(COMMAND brew --prefix icu4c OUTPUT_VARIABLE ICU_ROOT OUTPUT_STRIP_TRAILING_WHITESPACE)
    endif()
    find_package(ICU REQUIRED COMPONENTS data i18n uc)
    target_link_directories(traaittwallet++ PRIVATE ${ICU_ROOT}/lib)
endif()

find_package(Qt5 COMPONENTS Core Widgets Concurrent Network REQUIRED)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")

target_link_libraries(traaittwallet++
    # epee  # Disabled - using header-only stubs instead
    # common  # Disabled - using header-only stubs instead
    # net  # Disabled - using header-only stubs instead
    # wallet_api  # Disabled - using header-only stubs instead
    WalletBackend
    Wallet
    qrcodegen
    # easylogging  # Disabled - using header-only stubs instead
    Qt5::Core
    Qt5::Widgets
    Qt5::Concurrent
    Qt5::Network
    ${QT5_LIBRARIES}
    ${EXTRA_LIBRARIES}
    # openpgp  # Disabled - requires Monero epee library
    qrdecoder
    translations
    zxcvbn
)

if(X11_FOUND)
    target_link_libraries(traaittwallet++ ${X11_LIBRARIES})
endif()

if(WITH_SCANNER)
    target_link_libraries(traaittwallet++ qrscanner)
    if(LINUX AND NOT ANDROID)
        target_link_libraries(traaittwallet++
            jpeg
            v4l2
            v4lconvert
            rt
        )
    endif()
endif()

add_custom_command(TARGET traaittwallet++ POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:TurtleCoind> $<TARGET_FILE_DIR:traaittwallet++>)

include(Deploy)

install(TARGETS traaittwallet++
    DESTINATION bin
)
