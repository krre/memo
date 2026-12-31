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
    core/Exception.h
    core/Exporter.h core/Exporter.cpp
    core/Id.h core/Id.cpp
    core/MessageHandler.h
    core/Model.h
    core/SafeString.h core/SafeString.cpp
    database/Database.h database/Database.cpp
    database/DatabaseException.h database/DatabaseException.cpp
    database/Migrator.h database/Migrator.cpp
    server/HttpServerManager.h server/HttpServerManager.cpp
    server/handler/Handler.h server/handler/Handler.cpp
    server/handler/NameHandler.h server/handler/NameHandler.cpp
    server/handler/NotesHandler.h server/handler/NotesHandler.cpp
    settings/FileSettings.h settings/FileSettings.cpp
    settings/Settings.cpp
    settings/Settings.h
    ui/FindText.h ui/FindText.cpp
    ui/MainWindow.h ui/MainWindow.cpp
    ui/RecentFilesMenu.h ui/RecentFilesMenu.cpp
    ui/TrayIcon.h ui/TrayIcon.cpp
    ui/widget/BrowseLayout.cpp ui/widget/BrowseLayout.h
    ui/dialog/FindAllNotes.h ui/dialog/FindAllNotes.cpp
    ui/dialog/Preferences.h ui/dialog/Preferences.cpp
    ui/dialog/StandardDialog.h ui/dialog/StandardDialog.cpp
    ui/editor/Editor.h ui/editor/Editor.cpp
    ui/editor/EditorToolBar.h ui/editor/EditorToolBar.cpp
    ui/editor/Navigation.h ui/editor/Navigation.cpp
    ui/hotkey/GlobalHotkey.h ui/hotkey/GlobalHotkey.cpp
    ui/hotkey/NativeEventFilter.h
    ui/outliner/NoteProperties.h ui/outliner/NoteProperties.cpp
    ui/outliner/Outliner.h ui/outliner/Outliner.cpp
    ui/outliner/TreeItem.h ui/outliner/TreeItem.cpp
    ui/outliner/TreeModel.h ui/outliner/TreeModel.cpp
    ui/window/birthdays/BirthdayTable.h ui/window/birthdays/BirthdayTable.cpp
    ui/window/StandardWindow.h ui/window/StandardWindow.cpp
    ui/window/reminders/ReminderEditor.h ui/window/reminders/ReminderEditor.cpp
    ui/window/reminders/ReminderTable.h ui/window/reminders/ReminderTable.cpp
    ui/window/tasks/TaskTable.h ui/window/tasks/TaskTable.cpp
    ui/widget/TableWidget.h ui/widget/TableWidget.cpp
    ui/window/tasks/TaskEditor.h ui/window/tasks/TaskEditor.cpp
    ui/window/tasks/TaskGroupTable.h ui/window/tasks/TaskGroupTable.cpp
    ui/window/tasks/TaskInitiatorTable.h ui/window/tasks/TaskInitiatorTable.cpp
    ui/window/tasks/TaskInitiatorEditor.h ui/window/tasks/TaskInitiatorEditor.cpp
    ui/window/tasks/TaskDetailList.h ui/window/tasks/TaskDetailList.cpp
    ui/window/tasks/TaskTypes.h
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
