configure_file(config.h.in config.h @ONLY)

if(WIN32)
    set(PLATFORM_SRC ui/hotkey/NativeEventFilterWin.cpp)
endif()

if(UNIX AND NOT APPLE)
    set(PLATFORM_SRC ui/hotkey/NativeEventFilterX11.cpp)
    find_package(X11 REQUIRED)
    set(PLATFORM_LIBS ${X11_LIBRARIES})
endif()

if(APPLE)
    set(PLATFORM_SRC ui/hotkey/NativeEventFilterMac.cpp)
endif()

qt_add_library(common STATIC
    ${PLATFORM_SRC}
    core/Application.h core/Application.cpp
    core/Exception.h core/Exception.cpp
    core/Exporter.h core/Exporter.cpp
    core/Id.h core/Id.cpp
    core/MessageHandler.h
    core/Model.h
    core/SafeString.h core/SafeString.cpp
    database/Database.h database/Database.cpp
    database/DatabaseException.h database/DatabaseException.cpp
    database/Migrater.h database/Migrater.cpp
    server/HttpServerManager.h server/HttpServerManager.cpp
    server/handler/Handler.h server/handler/Handler.cpp
    server/handler/NameHandler.h server/handler/NameHandler.cpp
    server/handler/NotesHandler.h server/handler/NotesHandler.cpp
    settings/FileSettings.h settings/FileSettings.cpp
    settings/Settings.cpp
    settings/Settings.h
    ui/window/Birthdays.h ui/window/Birthdays.cpp
    ui/editor/Editor.h ui/editor/Editor.cpp
    ui/MainWindow.h ui/MainWindow.cpp
    ui/editor/Navigation.h ui/editor/Navigation.cpp
    ui/RecentFilesMenu.h ui/RecentFilesMenu.cpp
    ui/TrayIcon.h ui/TrayIcon.cpp
    ui/dialog/BrowseLayout.cpp ui/dialog/BrowseLayout.h
    ui/dialog/FindAllNotes.h ui/dialog/FindAllNotes.cpp
    ui/dialog/Preferences.h ui/dialog/Preferences.cpp
    ui/dialog/StandardDialog.h ui/dialog/StandardDialog.cpp
    ui/hotkey/GlobalHotkey.h ui/hotkey/GlobalHotkey.cpp
    ui/hotkey/NativeEventFilter.h
    ui/outliner/NoteProperties.h ui/outliner/NoteProperties.cpp
    ui/outliner/Outliner.h ui/outliner/Outliner.cpp
    ui/outliner/TreeItem.h ui/outliner/TreeItem.cpp
    ui/outliner/TreeModel.h ui/outliner/TreeModel.cpp
    ui/editor/EditorToolBar.h ui/editor/EditorToolBar.cpp
    ui/FindText.h ui/FindText.cpp
    ui/window/tasks/Tasks.h ui/window/tasks/Tasks.cpp
    ui/window/StandardWindow.h ui/window/StandardWindow.cpp
    ui/window/reminders/Reminders.h ui/window/reminders/Reminders.cpp
    ui/window/reminders/ReminderEditor.h ui/window/reminders/ReminderEditor.cpp
    ui/window/reminders/ReminderTypes.h
)

# For visibility in IDE (e.g., Qt Creator)
add_custom_target(custom
    SOURCES
    config.h.in
)

target_link_libraries(common
    PUBLIC Qt6::Widgets Qt6::Sql Qt6::HttpServer ${PLATFORM_LIBS}
    PRIVATE Qt6::CorePrivate
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${Qt6Gui_PRIVATE_INCLUDE_DIRS})
