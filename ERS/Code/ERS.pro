QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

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
    Ch10FileTab.cpp \
    ChannelDataExtraction.cpp \
    ChannelExtraction.cpp \
    Decode.cpp \
    Decode_StanagInfo.cpp \
    GlobalData.cpp \
    IRIG_106/i106_decode_1553f1.c \
    IRIG_106/i106_decode_arinc429.c \
    IRIG_106/i106_decode_discrete.c \
    IRIG_106/i106_decode_ethernet.c \
    IRIG_106/i106_decode_index.c \
    IRIG_106/i106_decode_message.c \
    IRIG_106/i106_decode_pcmf1.c \
    IRIG_106/i106_decode_spatial.cpp \
    IRIG_106/i106_decode_time.c \
    IRIG_106/i106_decode_tmats.c \
    IRIG_106/i106_decode_tmats_b.c \
    IRIG_106/i106_decode_tmats_c.c \
    IRIG_106/i106_decode_tmats_d.c \
    IRIG_106/i106_decode_tmats_g.c \
    IRIG_106/i106_decode_tmats_m.c \
    IRIG_106/i106_decode_tmats_p.c \
    IRIG_106/i106_decode_tmats_r.c \
    IRIG_106/i106_decode_uart.c \
    IRIG_106/i106_decode_video.c \
    IRIG_106/i106_decode_videof12.c \
    IRIG_106/i106_time.c \
    IRIG_106/irig106ch10.c \
    StatusTab.cpp \
    TaskTab.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Ch10FileTab.h \
    ChannelDataExtraction.h \
    ChannelExtraction.h \
    Decode.h \
    Decode_StanagInfo.h \
    Global.h \
    GlobalData.h \
    Global_Types.h \
    IRIG.h \
    IRIG_106/config.h \
    IRIG_106/i106_decode_1553f1.h \
    IRIG_106/i106_decode_arinc429.h \
    IRIG_106/i106_decode_discrete.h \
    IRIG_106/i106_decode_ethernet.h \
    IRIG_106/i106_decode_index.h \
    IRIG_106/i106_decode_message.h \
    IRIG_106/i106_decode_pcmf1.h \
    IRIG_106/i106_decode_spatial.h \
    IRIG_106/i106_decode_time.h \
    IRIG_106/i106_decode_tmats.h \
    IRIG_106/i106_decode_tmats_b.h \
    IRIG_106/i106_decode_tmats_c.h \
    IRIG_106/i106_decode_tmats_common.h \
    IRIG_106/i106_decode_tmats_d.h \
    IRIG_106/i106_decode_tmats_g.h \
    IRIG_106/i106_decode_tmats_m.h \
    IRIG_106/i106_decode_tmats_p.h \
    IRIG_106/i106_decode_tmats_r.h \
    IRIG_106/i106_decode_uart.h \
    IRIG_106/i106_decode_video.h \
    IRIG_106/i106_decode_videof12.h \
    IRIG_106/i106_stdint.h \
    IRIG_106/i106_time.h \
    IRIG_106/irig106ch10.h \
    StatusTab.h \
    TaskTab.h \
    mainwindow.h

FORMS += \
    Ch10FileTab.ui \
    StatusTab.ui \
    TaskTab.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    Resource.qrc

