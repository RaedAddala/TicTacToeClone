# Puts the files where each system expects them, and makes its usual kind of package.
set(PACKAGE_SYSTEM "${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}" CACHE STRING "End of the package's file name")
set(CPACK_PACKAGE_FILE_NAME "TicTacToe-${PROJECT_VERSION}-${PACKAGE_SYSTEM}")

if(WIN32)
    set(CPACK_GENERATOR ZIP)
    set(programs .)
    set(documents .)
    set(licenses licenses)
elseif(APPLE)
    set(CPACK_GENERATOR DragNDrop)
    set(CPACK_DMG_VOLUME_NAME TicTacToe)
    set(documents TicTacToe.app/Contents/Resources)
    set(licenses ${documents}/licenses)
    configure_file(packaging/Info.plist.in Info.plist @ONLY)
    set_target_properties(TicTacToe PROPERTIES MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_BINARY_DIR}/Info.plist)
else()
    set(CPACK_GENERATOR TGZ)
    set(CPACK_STRIP_FILES ON)
    set(programs bin)
    set(documents share/doc/TicTacToe)
    set(licenses share/licenses/TicTacToe)
    configure_file(packaging/linux.desktop.in ${APP_ID}.desktop @ONLY)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${APP_ID}.desktop DESTINATION share/applications)
    install(FILES assets/icon.png DESTINATION share/icons/hicolor/256x256/apps RENAME ${APP_ID}.png)
endif()

install(TARGETS TicTacToe RUNTIME DESTINATION ${programs} BUNDLE DESTINATION .)
install(FILES README.md DESTINATION ${documents}) # holds the credit FreeType asks for
install(FILES LICENSE DESTINATION ${licenses})
install(FILES assets/OFL.txt DESTINATION ${licenses} RENAME Oxanium-OFL.txt)
install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION ${licenses} RENAME SDL3.txt)
install(FILES ${sdl3_ttf_SOURCE_DIR}/external/freetype/docs/FTL.TXT DESTINATION ${licenses} RENAME FreeType-FTL.txt)
if(APPLE)
    install(FILES assets/icon.icns DESTINATION ${documents})
    # Last, because it seals every file above. Without it macOS calls a downloaded copy damaged.
    install(CODE [[
        execute_process(COMMAND codesign --force --sign - "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/TicTacToe.app"
            COMMAND_ERROR_IS_FATAL ANY)]])
endif()

include(CPack)
