LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := mcpelauncher_tinysubstrate
LOCAL_SRC_FILES := stub.c
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := furniture081
LOCAL_SRC_FILES := main.cpp
LOCAL_LDLIBS := -llog -ldl
LOCAL_SHARED_LIBRARIES := mcpelauncher_tinysubstrate
include $(BUILD_SHARED_LIBRARY)
