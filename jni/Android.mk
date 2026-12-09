
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

ifeq ($(TARGET_ARCH_ABI),arm64-v8a)
    LOCAL_MODULE := PadMapping64
else ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
    LOCAL_MODULE := PadMapping32
else
    $(error Unsupported ABI: $(TARGET_ARCH_ABI))
endif

LOCAL_SRC_FILES := \
    src/main.cpp \
    src/config.cpp \
    src/menu_api.cpp

LOCAL_C_INCLUDES := \
    $(LOCAL_PATH)/src

LOCAL_CPPFLAGS := \
    -std=c++17 \
    -Wall \
    -Wextra \
    -fexceptions \
    -frtti \
    -fvisibility=hidden

LOCAL_LDLIBS := -llog

LOCAL_CXX_STL := c++_static

include $(BUILD_SHARED_LIBRARY)
