UINCLUDE = ./include
SRC = ./src
BUILD = ./build
CXXFLAGS = /I $(UINCLUDE) /std:c++14 /O2 /EHsc

all: $(BUILD)/main.exe $(BUILD)/api.dll

$(BUILD)/main.exe: $(BUILD)/main.obj
	cl $(BUILD)/main.obj /Fe"$(BUILD)/main.exe"

$(BUILD)/main.obj: $(SRC)/main.cpp 
	@if not exist $(BUILD) mkdir $(BUILD)
	cl $(CXXFLAGS) /c $(SRC)/main.cpp /Fo"$(BUILD)/main.obj"

$(BUILD)/proc.lib: $(BUILD)/aes_constant.obj $(BUILD)/aes256.obj $(BUILD)/crypt.obj $(BUILD)/inv_round_function.obj $(BUILD)/key_expansion.obj $(BUILD)/round_function.obj
	lib /out:$(BUILD)/proc.lib $(BUILD)/aes_constant.obj $(BUILD)/aes256.obj $(BUILD)/crypt.obj $(BUILD)/inv_round_function.obj $(BUILD)/key_expansion.obj $(BUILD)/round_function.obj

$(BUILD)/aes_constant.obj: $(SRC)/aes_constant.cpp
	cl $(CXXFLAGS) /c $(SRC)/aes_constant.cpp /Fo"$(BUILD)/aes_constant.obj"

$(BUILD)/aes256.obj: $(SRC)/aes256.cpp
	cl $(CXXFLAGS) /c $(SRC)/aes256.cpp /Fo"$(BUILD)/aes256.obj"

$(BUILD)/crypt.obj: $(SRC)/crypt.cpp
	cl $(CXXFLAGS) /c $(SRC)/crypt.cpp /Fo"$(BUILD)/crypt.obj"

$(BUILD)/inv_round_function.obj: $(SRC)/inv_round_function.cpp
	cl $(CXXFLAGS) /c $(SRC)/inv_round_function.cpp /Fo"$(BUILD)/inv_round_function.obj"

$(BUILD)/key_expansion.obj: $(SRC)/key_expansion.cpp
	cl $(CXXFLAGS) /c $(SRC)/key_expansion.cpp /Fo"$(BUILD)/key_expansion.obj"

$(BUILD)/round_function.obj: $(SRC)/round_function.cpp
	cl $(CXXFLAGS) /c $(SRC)/round_function.cpp /Fo"$(BUILD)/round_function.obj"

$(BUILD)/core.lib $(BUILD)/core.dll: $(BUILD)/core.obj $(SRC)/core.def $(BUILD)/proc.lib
	cl $(BUILD)/core.obj $(BUILD)/proc.lib /link /dll /out:$(BUILD)/core.dll /def:$(SRC)/core.def /implib:$(BUILD)/core.lib

$(BUILD)/core.obj: $(SRC)/core.cpp
	cl $(CXXFLAGS) /c $(SRC)/core.cpp /Fo"$(BUILD)/core.obj"

$(BUILD)/api.lib $(BUILD)/api.dll: $(BUILD)/core.lib $(BUILD)/api.obj $(SRC)/api.def
	cl $(BUILD)/api.obj $(BUILD)/core.lib /link /dll /out:$(BUILD)/api.dll /def:$(SRC)/api.def /implib:$(BUILD)/api.lib

$(BUILD)/api.obj: $(SRC)/api.cpp
	cl $(CXXFLAGS) /c $(SRC)/api.cpp /Fo"$(BUILD)/api.obj"

clean:
	del /q build\*.obj build\*.dll build\*.lib build\*.exp build\*.ilk build\*.pdb build\*.exe
