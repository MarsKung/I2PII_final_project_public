OUT := game
CC := g++

CXXFLAGS := -Wall -std=c++17 -O2
SOURCE := $(wildcard *.cpp */*.cpp)
OBJ := $(patsubst %.cpp, %.o, $(notdir $(SOURCE)))
RM_OBJ := 
RM_OUT := 

ifeq ($(OS), Windows_NT) # Windows OS
	ALLEGRO_PATH := ../allegro
	# 用絕對路徑指定專案旁邊的 MinGW，電腦上另外裝了別的 g++（例如 MSYS2）也不會用錯
	MINGW_BIN := $(abspath ../MinGW/bin)
	export Path := $(MINGW_BIN);$(Path)
	CC := $(MINGW_BIN)/g++.exe

	ALLEGRO_FLAGS_RELEASE := -I$(ALLEGRO_PATH)/include -L$(ALLEGRO_PATH)/lib/liballegro_monolith.dll.a
	ALLEGRO_DLL_PATH_RELEASE := $(ALLEGRO_PATH)/lib/liballegro_monolith.dll.a
	ALLEGRO_FLAGS_DEBUG := -I$(ALLEGRO_PATH)/include -L$(ALLEGRO_PATH)/lib/liballegro_monolith-debug.dll.a
	ALLEGRO_DLL_PATH_DEBUG := $(ALLEGRO_PATH)/lib/liballegro_monolith-debug.dll.a

	RM_OBJ := $(foreach name, $(OBJ), del $(name) & )
	RM_ALL_OBJ := del /q *.o 2>nul
	ifeq ($(suffix $(OUT)),)
		RM_OUT := del $(OUT).exe
	else
		RM_OUT := del $(OUT)
	endif
else # Mac OS / Linux
	UNAME_S := $(shell uname -s)
	ALLEGRO_LIB_PATH ?= /usr/local/lib
	ALLEGRO_PKGCONFIG_PATH ?= /usr/local/lib/pkgconfig
	ALLEGRO_INCLUDE_PATH ?= /usr/local/include

	export LD_LIBRARY_PATH := $(ALLEGRO_LIB_PATH):$(LD_LIBRARY_PATH)
	export DYLD_LIBRARY_PATH := $(ALLEGRO_LIB_PATH):$(DYLD_LIBRARY_PATH)
	export PKG_CONFIG_PATH := $(ALLEGRO_PKGCONFIG_PATH):$(PKG_CONFIG_PATH)

	ALLEGRO_LIBRARIES := allegro-5 allegro_image-5 allegro_font-5 allegro_ttf-5 allegro_dialog-5 allegro_primitives-5 allegro_audio-5 allegro_acodec-5
	ALLEGRO_FLAGS_RELEASE := $(shell pkg-config --cflags --libs "$(ALLEGRO_LIBRARIES) <= 5.2.11") -lallegro
	ALLEGRO_DLL_PATH_RELEASE := 
	ALLEGRO_FLAGS_DEBUG := $(ALLEGRO_FLAGS_RELEASE)
	ALLEGRO_DLL_PATH_DEBUG := 

	RM_OBJ := rm $(OBJ)
	RM_ALL_OBJ := rm -f *.o
	RM_OUT := rm $(OUT)
endif

# 一次編譯一個 .cpp，-j8 可以同時跑 8 個，比全部一起編譯快很多。
# 要用 $(MAKE) 再叫一次自己，因為這版 make 在 makefile 裡設定 -j8 不會生效
VPATH := $(sort $(dir $(SOURCE)))

debug:
	$(MAKE) -j8 build_debug

release:
	$(MAKE) -j8 build_release

build_debug: COMPILE_FLAGS := -g $(ALLEGRO_FLAGS_DEBUG) -D DEBUG
build_debug: $(OBJ)
	$(CC) $(CFLAGS) -o $(OUT) $(OBJ) $(ALLEGRO_FLAGS_DEBUG) $(ALLEGRO_DLL_PATH_DEBUG)
	$(RM_OBJ)

build_release: COMPILE_FLAGS := $(ALLEGRO_FLAGS_RELEASE)
build_release: $(OBJ)
	$(CC) $(CFLAGS) -o $(OUT) $(OBJ) $(ALLEGRO_FLAGS_RELEASE) $(ALLEGRO_DLL_PATH_RELEASE)
	$(RM_OBJ)

# 加上 FORCE 表示每次都重新編譯，不會用到舊的 .o
%.o: %.cpp FORCE
	$(CC) -c $(CXXFLAGS) $(COMPILE_FLAGS) $< -o $@

FORCE:

.PHONY: debug release build_debug build_release clean FORCE

clean:
	-$(RM_ALL_OBJ)
	-$(RM_OUT)
