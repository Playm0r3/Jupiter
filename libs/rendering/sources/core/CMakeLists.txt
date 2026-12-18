add_library(SOLE_CORE STATIC

        tmp.cpp

)

target_include_directories(SOLE_CORE PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../../include)
target_compile_features(SOLE_CORE PUBLIC cxx_std_20)