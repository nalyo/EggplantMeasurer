QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++14

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Core/eline.cpp \
    Image/image.cpp \
    Image/imagemanager.cpp \
    Thread/analysisthread.cpp \
    Widget/infolabel.cpp \
    Widget/infowidget.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Core/eline.h \
    Image/image.h \
    Image/imagemanager.h \
    Utils/model.h \
    Utils/opencv.h \
    Utils/utils.h \
    Thread/analysisthread.h \
    Widget/infolabel.h \
    Widget/infowidget.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target



INCLUDEPATH += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/include \
    $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113\libtorch\include\torch\csrc\api\include\torch \
    $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113\libtorch\include\torch\csrc\api\include
DEPENDPATH += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/include

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lc10_cuda

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/c10_cuda.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libc10_cuda.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lcaffe2_nvrtc

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/caffe2_nvrtc.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libcaffe2_nvrtc.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lclog

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/clog.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libclog.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lcpuinfo

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/cpuinfo.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libcpuinfo.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ldnnl

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/dnnl.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libdnnl.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lfbgemm

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/fbgemm.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libfbgemm.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lkineto

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/kineto.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libkineto.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ltorch

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/torch.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libtorch.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ltorch_cpu

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/torch_cpu.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libtorch_cpu.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ltorch_cuda

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/torch_cuda.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libtorch_cuda.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ltorch_cuda_cpp

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/torch_cuda_cpp.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libtorch_cuda_cpp.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -ltorch_cuda_cu

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/torch_cuda_cu.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libtorch_cuda_cu.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -llibprotobuf

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libprotobuf.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/liblibprotobuf.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -llibprotobuf-lite

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libprotobuf-lite.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/liblibprotobuf-lite.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -llibprotoc

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libprotoc.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/liblibprotoc.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lpthreadpool

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/pthreadpool.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libpthreadpool.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lXNNPACK

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/XNNPACK.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libXNNPACK.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lc10

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/c10.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libc10.a

win32: LIBS += -L$$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/ -lasmjit

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/asmjit.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../libtorch-win-shared-with-deps-1.12.0+cu113/libtorch/lib/libasmjit.a




INCLUDEPATH += $$PWD/../../opencv440/opencv/build/include
DEPENDPATH += $$PWD/../../opencv440/opencv/build/include

CONFIG(debug, debug|release): {
LIBS += -L$$PWD/../../opencv440/opencv/build/x64/vc14/lib \
-lopencv_world440
-lopencv_world440d
}else:CONFIG(release, debug|release): {
LIBS += -L$$PWD/../../opencv440/opencv/build/x64/vc14/lib \
-lopencv_world440
-lopencv_world440d
}

