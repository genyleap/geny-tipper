export module cell.utilities.preprocessor;

export namespace Preprocessor {

#if defined(__clang__)
#define CELL_COMPILER "Clang/LLVM"
#define CELL_COMPILER_CLANG_LLVM "Clang/LLVM"
#define CELL_COMPILER_VER __clang_version__
#elif defined(__ICC) || defined(__INTEL_COMPILER)
#define CELL_COMPILER "Intel ICC/ICPC"
#define CELL_COMPILER_INTEL "Intel ICC/ICPC"
#define CELL_COMPILER_VER __INTEL_COMPILER_BUILD_DATE
#elif defined(__MINGW32__) && !defined(__amd64__) && !defined(__amd64) && !defined(__ia64__)
#define CELL_COMPILER "MinGW-w86 (x86) 32 Bit"
#define CELL_COMPILER_MINGW "MinGW-w86 (x86) 32 Bit"
#define CELL_COMPILER_VER __MINGW32_MAJOR_VERSION << "." << __MINGW32_MINOR_VERSION
#elif defined(__MINGW32__)
#define CELL_COMPILER "MinGW-w64 (x86_64) 32-64 Bit"
#define CELL_COMPILER_MINGW64_32 "MinGW-w64 (x86_64) 32-64 Bit"
#define CELL_COMPILER_VER __MINGW32_MAJOR_VERSION << "." << __MINGW32_MINOR_VERSION
#elif defined(__MINGW64__)
#define CELL_COMPILER "MinGW-w64 (x64) 64 Bit"
#define CELL_COMPILER_MINGW_64 "MinGW-w64 (x64) 64 Bit"
#define CELL_COMPILER_VER __MINGW64_MAJOR_VERSION << "." << __MINGW64_MINOR_VERSION
#elif defined(__GNUC__) || defined(__GNUG__) && !defined(__clang__)
#define GCC_VERSION __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__
#define CELL_COMPILER "GNU GCC/G++"
#define CELL_COMPILER_GNU "GNU GCC/G++"
#define CELL_COMPILER_GCC "GNU GCC/G++"
#define CELL_COMPILER_VER GCC_VERSION
#elif defined(__HP_cc) || defined(__HP_aCC)
#define CELL_COMPILER "Hewlett-Packard C/aC++"
#define CELL_COMPILERHEWLETT "Hewlett-Packard C/aC++"
#define CELL_COMPILER_VER __HP_aCC
#elif defined(__IBMC__) || defined(__IBMCPP__)
#define CELL_COMPILER "IBM XL C/C++"
#define CELL_COMPILER_IBM "IBM XL C/C++"
#define CELL_COMPILER_VER __xlC_ver__
#elif defined(_MSC_VER)
#define CELL_COMPILER "MSVC++ "
#define CELL_COMPILER_MSVC "MSVC++ "
#define CELL_COMPILER_VER _MSC_VER
#elif defined(__PGI)
#define CELL_COMPILER "PGCC/PGCPP"
#define CELL_COMPILER_PGCC "PGCC/PGCPP"
#define CELL_COMPILER_VER __VERSION__
#elif defined(__SUNPRO_C) || defined(__SUNPRO_CC)
#define CELL_COMPILER "Oracle Solaris"
#define CELL_COMPILER_ORACLE "Oracle Solaris"
#define CELL_COMPILER_VER __SUNPRO_CC
#endif

#if defined(_MSC_VER) && _MSC_VER == 1400
#define MSVCPP "MSVC++ 8.0"
#elif defined(_MSC_VER) && _MSC_VER == 1500
#define MSVCPP "MSVC++ 9.0"
#elif defined(_MSC_VER) && _MSC_VER == 1600
#define MSVCPP "MSVC++ 10.0"
#elif defined(_MSC_VER) && _MSC_VER == 1700
#define MSVCPP "MSVC++ 11.0"
#elif defined(_MSC_VER) && _MSC_VER == 1800
#define MSVCPP "MSVC++ 12.0"
#elif defined(_MSC_VER) && _MSC_VER == 1900
#define MSVCPP "MSVC++ 14.0"
#elif defined(_MSC_VER) && _MSC_VER == 1910
#define MSVCPP "MSVC++ 15.0"
#elif defined(_MSC_VER) && _MSC_VER == 1911
#define MSVCPP "MSVC++ 15.3"
#elif defined(_MSC_VER) && _MSC_VER == 1912
#define MSVCPP "MSVC++ 15.5"
#elif defined(_MSC_VER) && _MSC_VER == 1913
#define MSVCPP "MSVC++ 15.6"
#elif defined(_MSC_VER) && _MSC_VER == 1914
#define MSVCPP "MSVC++ 15.7"
#elif defined(_MSC_VER) && _MSC_VER == 1915
#define MSVCPP "MSVC++ 15.8"
#elif defined(_MSC_VER) && _MSC_VER == 1916
#define MSVCPP "MSVC++ 15.9"
#elif defined(_MSC_VER) && _MSC_VER == 1920
#define MSVCPP "MSVC++ RTW 16.0"
#elif defined(_MSC_VER) && _MSC_VER == 1921
#define MSVCPP "MSVC++ 16.1"
#elif defined(_MSC_VER) && _MSC_VER == 1922
#define MSVCPP "MSVC++ 16.2"
#elif defined(_MSC_VER) && _MSC_VER == 1923
#define MSVCPP "MSVC++ 16.3"
#elif defined(_MSC_VER) && _MSC_VER == 1924
#define MSVCPP "MSVC++ 16.4"
#elif defined(_MSC_VER) && _MSC_VER == 1925
#define MSVCPP "MSVC++ 16.5"
#elif defined(_MSC_VER) && _MSC_VER == 1926
#define MSVCPP "MSVC++ 16.6"
#elif defined(_MSC_VER) && _MSC_VER == 1927
#define MSVCPP "MSVC++ 16.7"
#elif defined(_MSC_VER) && _MSC_VER == 1928
#define MSVCPP "MSVC++ 16.8, 16.9"
#elif defined(_MSC_VER) && _MSC_VER == 1929
#define MSVCPP "MSVC++ 16.10"
#elif defined(_MSC_VER) && _MSC_VER == 1930
#define MSVCPP "MSVC++ (17.0)"
#elif defined(_MSC_VER) && _MSC_VER == 1931
#define MSVCPP "MSVC++ (17.1)"
#endif

#if __cplusplus == 199711L && !defined(_MSC_VER)
#define CPP_VERSION "C++98"
#define CPP_VALUE "19971L"
#elif __cplusplus == 201103L
#define CPP_VERSION "C++11"
#define CPP_VALUE "201103L"
#elif __cplusplus == 201402L
#define CPP_VERSION "C++14"
#define CPP_VALUE "201402L"
#elif __cplusplus == 201702L || __cplusplus == 201703
#define CPP_VERSION "C++17"
#define CPP_VALUE "201703"
#elif __cplusplus == 201707 || __cplusplus == 202002L || __cplusplus == 201709
#define CPP_VERSION "C++20"
#define CPP_VALUE __cplusplus
#elif __cplusplus == 20120
#define CPP_VERSION "C++23"
#define CPP_VALUE __cplusplus
#elif __embedded_cplusplus
#define CPP_VERSION "Embedded C++"
#define CPP_VALUE "19971L"
#elif defined(__clang__)
#define CPP_VERSION __cplusplus
#define CPP_VALUE __cplusplus
#elif defined(__GNUC__)
#define CPP_VERSION __cplusplus
#define CPP_VALUE __cplusplus
#else
#define CPP_VERSION 0
#define CPP_VALUE "Unknown"
#endif

#if defined(__WINNT) || defined(__WINNT__) || defined(WIN32) || defined(_WIN32) || defined(__WIN32) || defined(__WIN32__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64) || defined(__WIN64__)
#define PROJECT_EXPORT __declspec(dllexport)
#define PROJECT_IMPORT __declspec(dllimport)
#elif defined(__GNUC__)
#define PROJECT_EXPORT __attribute__((visibility("default")))
#define PROJECT_IMPORT __attribute__((visibility("default")))
#define PROJECT_HIDDEN __attribute__((visibility("hidden")))
#else
#define PROJECT_EXPORT
#define PROJECT_IMPORT
#endif

#define PROJECT_DATE __DATE__
#define PROJECT_TIME __TIME__
#define PROJECT_FUNCTION __FUNCTION__
#define PROJECT_LINE __LINE__
#define PROJECT_FILE __FILE__
#define PROJECT_COUNTER __COUNTER__

#if defined(__WINNT) || defined(__WINNT__) || defined(WIN32) || defined(_WIN32) || defined(__WIN32) || defined(__WIN32__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64) || defined(__WIN64__)
#define PROJECT_NOINLINE __declspec(noinline)
#define PROJECT_INLINE inline
#else
#define PROJECT_NOINLINE __attribute__((noinline))
#define PROJECT_INLINE inline
#endif

#if (defined(i386) || defined(__i386) || defined(__i386__) || defined(__IA32__) || defined(_M_IX86) || defined(_X86_)) && !defined(__amd64)
#define X86_64BIT
#define CELL_PROCESSOR "Intel"
#define INTEL
#define CELL_ARCHITECTURE "x86 (32-Bit)"
#elif defined(__x86_64) || defined(__x86_64__) || defined(__amd64) || defined(_M_AMD64) || defined(_M_X64) && !defined(X86_32bit)
#define X64_64BIT
#define CELL_PROCESSOR "Intel"
#define INTEL
#define CELL_ARCHITECTURE "x86_64 (64-Bit)"
#endif

#if defined(__i386__) && !defined(_M_AMD64)
#define INTEL_32BIT
#define CELL_PROCESSOR "Intel"
#define INTEL
#define CELL_ARCHITECTURE_INTEL "x86 (32-Bit)"
#elif defined(__x86_64__) && !defined(_M_AMD64)
#define INTEL_64BIT
#define CELL_PROCESSOR "Intel"
#define INTEL
#define CELL_ARCHITECTURE_INTEL "x86_64 (64-Bit)"
#endif

#if defined(__i386__) && !defined(__x86_64__)
#define AMD_32BIT
#define CELL_PROCESSOR "AMD"
#define AMD
#define CELL_ARCHITECTURE_AMD "x86 (32-Bit)"
#elif (defined(__amd64__) || defined(__amd64) || defined(_M_AMD64)) && !defined(__x86_64__)
#define AMD_64BIT
#define CELL_PROCESSOR "AMD"
#define AMD
#define CELL_ARCHITECTURE_AMD "x86_64 (64-Bit)"
#endif

#if defined(__alpha__) || defined(__alpha) || defined(_M_ALPHA)
#define ALPHA_32BIT
#define CELL_PROCESSOR "Alpha"
#define ALPHA
#define CELL_ARCHITECTURE "Alpha (32-Bit)"
#endif

#if defined(__arm__) || defined(__thumb__) || defined(__TARGET_ARCH_ARM) || defined(__TARGET_ARCH_THUMB) || defined(_ARM) || defined(_M_ARM) || defined(_M_ARMT) || defined(__arm)
#define ARM_32BIT
#define CELL_PROCESSOR "Arm"
#define ARM
#define CELL_ARCHITECTURE "Arm (32-Bit)"
#endif

#if defined(__aarch64__)
#define ARM_64BIT
#define CELL_PROCESSOR "Arm64"
#define ARM
#define CELL_ARCHITECTURE "ARM64/AArch64 (64-Bit)"
#endif

#if defined(__convex__)
#define PA_RISC_32BIT
#define CELL_PROCESSOR "Convex PA-RISC"
#define PA_RISC
#define CELL_ARCHITECTURE "RISC (32-Bit)"
#endif

#if defined(__epiphany__)
#define EP_32BIT
#define CELL_PROCESSOR "Adapteva Epiphany"
#define EPIPHANY
#define CELL_ARCHITECTURE "Epiphany (32-Bit)"
#endif

#if defined(__m68k__) || defined(M68000) || defined(__MC68K__)
#define MOTOROLA_32BIT
#define CELL_PROCESSOR "Motorola 68000"
#define MOTOROLA
#define CELL_ARCHITECTURE "Motorola (32-Bit)"
#endif

#if defined(__powerpc) || defined(__powerpc__) || defined(__POWERPC__) || defined(__ppc__) || defined(_M_PPC) || defined(__PPC) || defined(__PPC__)
#define POWER_PC_32BIT
#define CELL_PROCESSOR "Power PC"
#define CELL_ARCHITECTURE "PowerPC (32-Bit)"
#define POWER_PC
#elif defined(__powerpc64__)
#define POWER_PC_64bit__
#define CELL_PROCESSOR "Power PC"
#define POWER_PC
#define CELL_ARCHITECTURE "PowerPC (64-Bit)"
#endif

#if defined(sparc) || defined(__sparc) || defined(__sparc__) || defined(__sparc64__)
#define SPARC_32BIT
#define CELL_PROCESSOR "Sparc"
#define SPARC
#define CELL_ARCHITECTURE "Sparc (32-Bit)"
#elif defined(__sparc64__)
#define SPARC_64bit__
#define CELL_PROCESSOR "Sparc"
#define SPARC
#define CELL_ARCHITECTURE "Sparc (64-Bit)"
#endif

#if defined(__arm__) || defined(__thumb__) || defined(__TARGET_ARCH_ARM) || defined(__TARGET_ARCH_THUMB) || defined(_ARM) || defined(_M_ARM) || defined(_M_ARMT) || defined(__arm)
#define EMBEDDED
#define CELL_PROCESSOR "Ebedded Unknown!"
#define IS_EMBEDDED 1
#endif

#if defined(X86_32bit) && defined(_AIX) || defined(__TOS_AIX__) || defined(__xlC__)
#define CELL_PLATFORM_OS "AIX"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_AIX "AIX"
#define CELL_PLATFORM_TYPE "UNIX AIX"
#define AIX
#elif defined(X64_64bit) && defined(_AIX) || defined(__TOS_AIX__) || defined(__xlC__)
#define CELL_PLATFORM_OS "AIX"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_AIX "AIX"
#define CELL_PLATFORM_TYPE "UNIX AIX"
#define AIX
#endif

#if defined(X86_32bit) && defined(hpux) || defined(__hpux) || defined(__hpux) || defined(__hpux)
#define CELL_PLATFORM_OS "HP"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_HP "HP"
#define CELL_PLATFORM_TYPE "UNIX HP-UX"
#define HPUX
#elif defined(X64_64bit) && defined(hpux) || defined(__hpux) || defined(__hpux) || defined(__hpux)
#define CELL_PLATFORM_OS "HP"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_HP "HP"
#define CELL_PLATFORM_TYPE "UNIX HP-UX"
#define HPUX
#endif

#if defined(__linux__) && defined(linux) && !defined(ARM64_BIT) && !defined(X64_64bit)
#define CELL_PLATFORM_OS "Linux"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_LINUX "Linux"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_TYPE "Unix (Linux)"
#define CELL_PLATFORM_IS_LINUX
#elif defined(X64_64bit) && defined(__linux) && defined(__linux__) && defined(linux)
#define CELL_PLATFORM_OS "Linux"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_LINUX "Linux"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_TYPE "Unix (Linux)"
#define CELL_PLATFORM_IS_LINUX
#elif defined(ARM64_BIT) && defined(__linux) && defined(__linux__) && !defined(ANDROID)
#define CELL_PLATFORM_OS "Linux"
#define CELL_PLATFORM_ARCH "arm64 (aarch64)"
#define CELL_PLATFORM_LINUX "Linux"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_TYPE "Unix (Linux)"
#define CELL_PLATFORM_IS_LINUX
#endif

#if defined(__APPLE__) && defined(__MACH__)
#define CELL_PLATFORM_DEVELOPER "Apple \u00AE"
#endif

#if defined(X86_32bit) && defined(__FreeBSD__) || defined(__FreeBSD)
#define CELL_PLATFORM_DEVELOPER "The FreeBSD Project \u00AE"
#define CELL_P_FREEBSD
#define CELL_PLATFORM_OS "FreeBSD"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_FREEBSD "Linux (FreeBSD)"
#define CELL_PLATFORM_TYPE "FreeBSD"
#elif defined(X64_64bit) && defined(__FreeBSD__) || defined(__FreeBSD)
#define CELL_PLATFORM_DEVELOPER "The FreeBSD Project \u00AE"
#define CELL_P_FREEBSD
#define CELL_PLATFORM_OS "FreeBSD"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_FREEBSD "Linux (FreeBSD)"
#define CELL_PLATFORM_IS_FREEBSD
#endif

#if defined(X86_32bit) && defined(CELL_P_FREEBSD) && defined(__ORBIS__)
#define CELL_PLATFORM_DEVELOPER "Sony \u00AE"
#define CELL_PLATFORM_OS "Orbis"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_ORBIS "Linux (Orbis)"
#define CELL_PLATFORM_PLAYSTATION "Playstation"
#define CELL_PLATFORM_TYPE "Playstation"
#elif defined(X64_64bit) && defined(CELL_P_FREEBSD) && defined(__ORBIS__)
#define CELL_PLATFORM_DEVELOPER "Sony \u00AE"
#define CELL_PLATFORM_OS "Orbis"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_ORBIS "Linux (Orbis)"
#define CELL_PLATFORM_TYPE "Playstation"
#define CELL_PLATFORM_IS_PLAYSTATION
#endif

#if defined(X86_32bit) && defined(__OpenBSD__) || defined(__OpenBSD)
#define CELL_PLATFORM_DEVELOPER "Theo de Raadt \u00AE"
#define CELL_PLATFORM_OS "Unix-like (BSD)"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_OPENBSD "OpenBSD"
#define CELL_PLATFORM_TYPE "OpenBSD"
#elif defined(X64_64bit) && defined(__OpenBSD__) || defined(__OpenBSD)
#define CELL_PLATFORM_DEVELOPER "Theo de Raadt \u00AE"
#define CELL_PLATFORM_OS "Unix-like (BSD)"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_OPENBSD "OpenBSD"
#define CELL_PLATFORM_TYPE "OpenBSD"
#define CELL_PLATFORM_IS_OPENBSD
#endif

#if defined(_XBOX_ONE) && defined(_TITLE)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Windows 10.x"
#define CELL_PLATFORM_ARCH "AMD64 (x86-64)"
#define CELL_PLATFORM_XBOX "Windows 10 (Xbox)"
#define CELL_PLATFORM_TYPE "Xbox"
#define CELL_PLATFORM_IS_XBOX
#endif

#if defined(X86_32bit) && defined(__NetBSD__) || defined(__NetBSD)
#define CELL_PLATFORM_DEVELOPER "The NetBSD Foundation \u00AE"
#define CELL_PLATFORM_OS "Unix (NetBSD)"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_BLACKBERRY "NetBSD"
#define CELL_PLATFORM_TYPE "NetBSD"
#elif defined(X64_64bit) && defined(__NetBSD__) || defined(__NetBSD)
#define CELL_PLATFORM_DEVELOPER "The NetBSD Foundation \u00AE"
#define CELL_PLATFORM_OS "Unix (NetBSD)"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_BLACKBERRY "NetBSD"
#define CELL_PLATFORM_TYPE "NetBSD"
#define CELL_PLATFORM_IS_NETBSD
#endif

#if defined(X86_32bit) && defined(__QNXNTO__) || defined(__QNX__)
#define CELL_PLATFORM_DEVELOPER "QNX Software System \u00AE"
#define CELL_PLATFORM_OS "Unix (RTOS)"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_BLACKBERRY "QNX"
#define CELL_PLATFORM_TYPE "Blackberry"
#elif defined(X64_64bit) && defined(__QNXNTO__) || defined(__QNX__)
#define CELL_PLATFORM_DEVELOPER "QNX Software System \u00AE"
#define CELL_PLATFORM_OS "Unix (RTOS)"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_BLACKBERRY "QNX"
#define CELL_PLATFORM_TYPE "Blackberry"
#define CELL_PLATFORM_IS_BLACKBERRY
#endif

#if defined(X86_32bit) && defined(VMS) || defined(__VMS)
#define CELL_PLATFORM_DEVELOPER "OpenVMS \u00AE"
#define CELL_PLATFORM_OS "OpenVMS"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_VMS "DEC (OpenVMS)"
#define CELL_PLATFORM_TYPE "DEC"
#elif defined(X64_64bit) && defined(VMS) || defined(__VMS)
#define CELL_PLATFORM_DEVELOPER "OpenVMS \u00AE"
#define CELL_PLATFORM_OS "OpenVMS"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_VMS "DEC (OpenVMS)"
#define CELL_PLATFORM_TYPE "DEC"
#define CELL_PLATFORM_IS_OPENVMS
#endif

#if defined(X86_32bit) && defined(VXWORKS)
#define CELL_PLATFORM_DEVELOPER "Wind River Systems, Siemens EDA \u00AE"
#define CELL_PLATFORM_OS "RTOS"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_VXWORKS "Monolithic"
#define CELL_PLATFORM_TYPE "VXWORKS"
#elif defined(X64_64bit) && defined(VXWORKS)
#define CELL_PLATFORM_DEVELOPER "Wind River Systems, Siemens EDA \u00AE"
#define CELL_PLATFORM_OS "RTOS"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_VXWORKS "Monolithic"
#define CELL_PLATFORM_TYPE "VXWORKS"
#define CELL_PLATFORM_IS_VXWORKS
#endif

#if defined(X86_32bit) && defined(__m68k__) || defined(M68000) || defined(__MC68K__)
#define CELL_PLATFORM_OS "68K"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_MOTOROLA "Motorola (68K)"
#define CELL_PLATFORM_TYPE "Motorola 68K"
#elif defined(X64_64bit) && defined(__m68k__) || defined(M68000) || defined(__MC68K__)
#define CELL_PLATFORM_OS "68K"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_MOTOROLA "Motorola (68K)"
#define CELL_PLATFORM_TYPE "Motorola 68K"
#endif

#if defined(X86_32bit) && defined(ultrix) || defined(__ultrix) || defined(__ultrix__)
#define CELL_PLATFORM_OS "Ultrix Os"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_ULTRIX "Ultrix"
#define CELL_PLATFORM_TYPE "Ultrix"
#elif defined(X86_32bit) && defined(unix) && defined(vax)
#define CELL_PLATFORM_OS "Ultrix Os"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_ULTRIX "Ultrix"
#define CELL_PLATFORM_TYPE "Ultrix"
#elif defined(X64_64bit) && defined(ultrix) || defined(__ultrix) || defined(__ultrix__)
#define CELL_PLATFORM_OS "Ultrix Os"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_ULTRIX "Ultrix"
#define CELL_PLATFORM_TYPE "Ultrix"
#elif defined(X64_64bit) && defined(unix) && defined(vax)
#define CELL_PLATFORM_OS "Ultrix Os"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_ULTRIX "Ultrix"
#define CELL_PLATFORM_TYPE "Ultrix"
#define CELL_PLATFORM_IS_ULTRIX
#endif

#if defined(MSDOS) || defined(__MSDOS__) || defined(_MSDOS) || defined(__DOS__)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Dos"
#define CELL_PLATFORM_DOS "Microsoft-DOS"
#define CELL_PLATFORM_ARCH "16-Bit"
#define CELL_PLATFORM_TYPE "MS-Dos"
#define CELL_PLATFORM_IS_MSDOS
#endif

#if defined(_WIN32) && !defined(_WIN64) && !defined(WINAPI_FAMILY_PHONE_APP) && (WINAPI_FAMILY == WINAPI_FAMILY_DESKTOP_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Windows"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_WINDOWS_X86 "Microsoft Windows (32-Bit)"
#define CELL_PLATFORM_WINDOWS "Microsoft Windows (32-Bit)"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_DESKTOP
#define CELL_PLATFORM_TYPE "PC"
#define CELL_PLATFORM_IS_PC
#elif defined(_WIN64) && defined(_WIN32) && !defined(_M_ARM64) && !defined(WINAPI_FAMILY_PHONE_APP) && (WINAPI_FAMILY == WINAPI_FAMILY_DESKTOP_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Windows"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_WINDOWS_X64 "Microsoft Windows (64-Bit)"
#define CELL_PLATFORM_WINDOWS "Microsoft Windows (64-Bit)"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_DESKTOP
#define CELL_PLATFORM_TYPE "PC"
#define CELL_PLATFORM_IS_PC
#elif defined(_M_ARM64) && defined(_WIN32) && !defined(WINAPI_FAMILY_PHONE_APP) && (WINAPI_FAMILY == WINAPI_FAMILY_DESKTOP_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Windows"
#define CELL_PLATFORM_ARCH "Arm64 (64-Bit)"
#define CELL_PLATFORM_WINDOWS_ARM64 "Microsoft Windows (64-Bit)"
#define CELL_PLATFORM_WINDOWS "Microsoft Windows (64-Bit)"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_DESKTOP
#define CELL_PLATFORM_TYPE "PC"
#define CELL_PLATFORM_IS_PC
#elif defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "Windows"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_WINDOWS_X86 "Microsoft Windows (32-Bit)"
#define CELL_PLATFORM_WINDOWS_UWP "Microsoft Windows UWP (32-Bit)"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_DESKTOP
#define CELL_PLATFORM_TYPE "PC"
#define CELL_PLATFORM_IS_PC
#elif defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_APP) && defined(_WIN64) && !defined(_WIN32) && !defined(_WIN32_WINNT)
#define CELL_PLATFORM_OS "Windows "
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_WINDOWS_X64 "Microsoft Windows x64"
#define CELL_PLATFORM_WINDOWS_UWP "Microsoft Windows UWP"
#define CELL_PLATFORM_DEVICE "Desktop"
#define CELL_PLATFORM_DESKTOP
#define CELL_PLATFORM_WINDOWS "Microsoft Windows"
#define CELL_PLATFORM_TYPE "PC"
#define CELL_PLATFORM_IS_PC
#elif defined(WINAPI_FAMILY) && (WINAPI_FAMILY == WINAPI_FAMILY_PHONE_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "WindowsRT"
#define CELL_PLATFORM_ARCH "x86 (32-Bit)"
#define CELL_PLATFORM_WINDOWS_PHONE "Windows Phone"
#define CELL_PLATFORM_DEVICE "Mobile"
#define CELL_PLATFORM_MOBILE
#define CELL_PLATFORM_TYPE "Mobile (Windows Phone)"
#elif defined(_WIN64) && defined(WINAPI_FAMILY_PHONE_APP)
#define CELL_PLATFORM_DEVELOPER "Microsoft \u00AE"
#define CELL_PLATFORM_OS "WindowsRT"
#define CELL_PLATFORM_ARCH "x64 (64-Bit)"
#define CELL_PLATFORM_DEVICE "Mobile"
#define CELL_PLATFORM_WINDOWS_PHONE "Windows Phone"
#define CELL_PLATFORM_TYPE "Mobile (Windows Phone)"
#define CELL_PLATFORM_IS_WINDOWS_PHPNE
#endif

#ifdef _MSC_VER
    #if _MSC_VER < 1920
        #if __cplusplus == 199711L
        #define CXX_STANDARD_98 199711L
        #elif __cplusplus == 201103L || __cplusplus == 201100
        #define CXX_STANDARD_11 201100
        #elif __cplusplus == 201402L
        #define CXX_STANDARD_14
        #elif __cplusplus == 201703L || __cplusplus == 201704L
        #define CXX_STANDARD_17 201703L
        #elif __cplusplus == 202002L
        #define CXX_STANDARD_20 202002L
        #endif
    #else
        #define CXX_STANDARD_20 202002L
    #endif
#else
    #if __cplusplus == 199711L
    #define CXX_STANDARD_98 199711L
    #elif __cplusplus == 201103L || __cplusplus == 201100
    #define CXX_STANDARD_11 201100
    #elif __cplusplus == 201402L
    #define CXX_STANDARD_14 201402L
    #elif __cplusplus == 201703L || __cplusplus == 201704L
    #define CXX_STANDARD_17 201703L
    #elif __cplusplus == 202002L
    #define CXX_STANDARD_20 202002L
    #endif
#endif

} // namespace Preprocessor