cmake_minimum_required(VERSION 3.25)
project(FdtChatClient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.9 COMPONENTS Quick Qml Network Sql REQUIRED)

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    src/main.cpp
    src/AppController.h src/AppController.cpp
    src/LmClient.h src/LmClient.cpp
    src/Db.h src/Db.cpp
    src/models/ProjectModel.h src/models/ProjectModel.cpp
    src/models/ThreadModel.h src/models/ThreadModel.cpp
    src/models/MessageModel.h src/models/MessageModel.cpp
)

qt_add_qml_module(${PROJECT_NAME}
    URI FdtChatClient
    VERSION 1.0
    QML_FILES
        src/qml/Main.qml
        src/qml/components/ChatView.qml
        src/qml/components/MessageBubble.qml
        src/qml/components/Sidebar.qml
        src/qml/components/SettingsDialog.qml
        src/qml/components/ProjectTree.qml
        src/qml/styles/Theme.qml
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE Qt6::Quick Qt6::Qml Qt6::Network Qt6::Sql
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION .)