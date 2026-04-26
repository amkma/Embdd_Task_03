set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(ARM_GNU_TOOLCHAIN_ROOT
    "C:/Users/amkma/Downloads/Programs/arm-gnu-toolchain-15.2.rel1-mingw-w64-x86_64-arm-none-eabi"
    CACHE PATH "ARM GNU toolchain root")

set(ARM_GNU_TOOLCHAIN_BIN "${ARM_GNU_TOOLCHAIN_ROOT}/bin")

set(CMAKE_C_COMPILER "${ARM_GNU_TOOLCHAIN_BIN}/arm-none-eabi-gcc.exe" CACHE FILEPATH "")
set(CMAKE_ASM_COMPILER "${ARM_GNU_TOOLCHAIN_BIN}/arm-none-eabi-gcc.exe" CACHE FILEPATH "")
set(CMAKE_OBJCOPY "${ARM_GNU_TOOLCHAIN_BIN}/arm-none-eabi-objcopy.exe" CACHE FILEPATH "")
set(CMAKE_SIZE "${ARM_GNU_TOOLCHAIN_BIN}/arm-none-eabi-size.exe" CACHE FILEPATH "")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
