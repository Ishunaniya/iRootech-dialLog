# Compile the upstream modem code directly; only external devices use stubs.
M       ?= /home/tronlong/lyp/code/rtms_sdk/apps/modem_mng
SDK     ?= /home/tronlong/lyp/SDK/EC200A/ql-ol-extsdk-ec200acntar03a02m2g_ocpu/ql-sysroots/usr/include
TP      ?= /home/tronlong/lyp/code/rtms_sdk/3rdparty
SK      ?= /home/tronlong/lyp/code/skes/build/install
CJSON_C ?= /home/tronlong/lyp/code/skes/skes-3rd-party/cjson-git/cJSON.c

CXX := g++
CC  := gcc
AG35 ?= 0
PLATFORM := $(if $(filter 1,$(AG35)),ag35,ec200a)
P := $(M)/$(PLATFORM)
# Separate dependency files and objects when switching platforms.
OBJ_DIR := build/$(PLATFORM)

INC := -I$(M) -I$(P) $(addprefix -I$(P)/,dial at misc diag sim apn data_call nw test_utils) \
       -I$(M)/fault_report -I$(M)/traffic_sql -I$(M)/cc_deque -I$(M)/status \
       -I$(TP)/ledctl -I$(TP)/libappmng -I$(TP)/tbox-common/src \
       -I$(SK)/cjson-1.7.15/include -I$(SK)/nanomsg-1.1.5/include \
       -I$(SDK) -I$(SDK)/ql-sdk
DEF := -DUSE_EC200A_DIAL -DQL_MODULE_PLATFORM_EC200A
ifeq ($(AG35),1)
INC += -I$(P)/slot -I$(P)/oper
DEF += -DQL_MODULE_PLATFORM_AG35
endif
CXXFLAGS := -std=c++17 -g -O0 -MMD -MP $(DEF) $(INC)
CFLAGS   := -std=gnu99 -g -O0 -MMD -MP $(DEF) $(INC)

REAL_CXX := $(P)/dial/dial.cpp $(M)/quectel_sim_identity.cpp \
            $(M)/fault_report/NetworkMonitor.cpp
REAL_C := $(M)/logging/logger_sd.c $(addprefix $(P)/,at/at.c misc/misc.c diag/diag.c \
          sim/sim.c apn/apn.c data_call/data_call.c nw/nw.c)
ifeq ($(AG35),1)
REAL_CXX += $(P)/oper/oper.cpp
REAL_C += $(P)/slot/slot_mgr.c
endif
REAL_OBJ := $(patsubst $(M)/%.cpp,$(OBJ_DIR)/real/%.o,$(REAL_CXX)) \
            $(patsubst $(M)/%.c,$(OBJ_DIR)/real/%.o,$(REAL_C))
OWN_OBJ := $(addprefix $(OBJ_DIR)/,driver.o stubs.o sdk_stubs.o cJSON.o)

all: driver fastclock.so

# Always select the requested platform, even when the other platform's driver
# was linked later. Compilation is incremental within each platform directory.
driver: $(OBJ_DIR)/driver
	cp $< $@

$(OBJ_DIR)/driver: $(OWN_OBJ) $(REAL_OBJ)
	$(CXX) -o $@ $^ -lpthread

$(OBJ_DIR)/real/%.o: $(M)/%.cpp
	mkdir -p $(@D)
	$(CXX) -c $(CXXFLAGS) $< -o $@

$(OBJ_DIR)/real/%.o: $(M)/%.c
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $< -o $@

$(OBJ_DIR)/%.o: %.cpp
	mkdir -p $(@D)
	$(CXX) -c $(CXXFLAGS) $< -o $@

$(OBJ_DIR)/cJSON.o: $(CJSON_C)
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $< -o $@

fastclock.so: fastclock.c
	$(CC) -shared -fPIC -o $@ $< -ldl

clean:
	rm -rf build
	rm -f driver fastclock.so

-include $(OWN_OBJ:.o=.d) $(REAL_OBJ:.o=.d)
.PHONY: all driver clean
