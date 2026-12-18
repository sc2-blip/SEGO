cmake_minimum_required(VERSION 3.20)
project(SEGO LANGUAGES CXX)
find_package(OpenAL CONFIG REQUIRED)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(engine
	"src/core/Com_Console.cpp"
	"src/core/Cmd_System.cpp"
	"src/core/Cmd_Buffer.cpp"
	"src/core/CVar_System.cpp"
	"src/core/Common.cpp"
	"src/core/Shared.cpp"
	"src/core/Math.cpp"

	"src/platform/S_Main.cpp"
	"src/platform/S_System.cpp"
	"src/platform/S_Memory.cpp"
	"src/platform/S_Library.cpp"

	"src/filesystem/FS_Main.cpp"

	"src/audio/Snd_Main.cpp"
	"src/audio/Snd_Decode.cpp"
	"src/audio/Snd_Cache.cpp"
	"src/audio/Snd_Local.h"

	"src/extern/dr_wav.h" 
	"src/extern/dr_mp3.h" 

	"src/client/CL_Local.h"
	"src/client/CL_Main.cpp"
	"src/client/CL_Input.cpp"
	"src/client/CL_Keys.cpp"
	"src/client/CL_Screen.cpp"
	"src/client/CL_UI.cpp"
	
	"api/R_Public.h"
	"src/rend/R_Local.h"
	"src/rend/R_Main.cpp"
	"src/rend/R_Texture.cpp"
	"src/rend/R_Shader.cpp"
	"src/rend/R_Draw.cpp"
)

target_include_directories(engine PRIVATE
	${CMAKE_SOURCE_DIR}/src/core
	${CMAKE_SOURCE_DIR}/api
)

target_link_libraries(engine PRIVATE OpenAL::OpenAL ${CMAKE_DL_LIBS})

add_library(ui SHARED 
	"src/ui/UI_Main.cpp"
	"src/ui/UI_Draw.cpp"
	"src/ui/UI_Local.h"

	"api/UI_Public.h"
	"api/Keycodes.h"
	"api/SG_Shared.h"
)

target_include_directories(ui PRIVATE
	${CMAKE_SOURCE_DIR}/api
)

set_target_properties(ui PROPERTIES
	PREFIX ""
	CXX_VISIBILITY_PRESET hidden
	VISIBILITY_INLINES_HIDDEN ON
)

add_dependencies(engine ui)

if(WIN32)
	target_compile_definitions(engine PRIVATE
		WIN32_LEAN_AND_MEAN
		NOMINMAX
	)
endif()

if(MSVC)
	target_compile_options(engine PRIVATE /W4)
	target_compile_options(ui PRIVATE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
	target_compile_options(engine PRIVATE -Wall -Wextra)
	target_compile_options(ui PRIVATE -Wall -Wextra)
endif()