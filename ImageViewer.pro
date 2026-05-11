QT += core gui widgets

CONFIG += c++17
CONFIG -= app_bundle
TEMPLATE = app
TARGET = QtImageViewer

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp

HEADERS += \
    src/mainwindow.h

OPENCV_DIR = $$(OPENCV_DIR)
isEmpty(OPENCV_DIR) {
    OPENCV_DIR = C:/opencv/build
}

OPENCV_INCLUDE_DIR = $$OPENCV_DIR/include
OPENCV_LIB_DIR = $$OPENCV_DIR/x64/vc16/lib
OPENCV_BIN_DIR = $$OPENCV_DIR/x64/vc16/bin

INCLUDEPATH += $$OPENCV_INCLUDE_DIR

win32 {
    LIBS += -L$$OPENCV_LIB_DIR -lopencv_world480

    CONFIG(debug, debug|release) {
        message(This project is intended to be built as release.)
    }

    CONFIG(release, debug|release) {
        OPENCV_DLL = $$OPENCV_BIN_DIR/opencv_world480.dll
        exists($$OPENCV_DLL) {
            QMAKE_POST_LINK += $$quote(cmd /c copy /Y "$$shell_path($$OPENCV_DLL)" "$$shell_path($$OUT_PWD/release)" $$escape_expand(\n\t))
        }
    }
}

unix:!macx {
    CONFIG += link_pkgconfig
    PKGCONFIG += opencv4
}
