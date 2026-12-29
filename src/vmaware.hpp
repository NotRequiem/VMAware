/**
 * ██╗   ██╗███╗   ███╗ █████╗ ██╗    ██╗ █████╗ ██████╗ ███████╗
 * ██║   ██║████╗ ████║██╔══██╗██║    ██║██╔══██╗██╔══██╗██╔════╝
 * ██║   ██║██╔████╔██║███████║██║ █╗ ██║███████║██████╔╝█████╗
 * ╚██╗ ██╔╝██║╚██╔╝██║██╔══██║██║███╗██║██╔══██║██╔══██╗██╔══╝
 *  ╚████╔╝ ██║ ╚═╝ ██║██║  ██║╚███╔███╔╝██║  ██║██║  ██║███████╗
 *   ╚═══╝  ╚═╝     ╚═╝╚═╝  ╚═╝ ╚══╝╚══╝ ╚═╝  ╚═╝╚═╝  ╚═╝╚══════╝ 2.8.2 (November 2026)
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Requiem and contributors.
 *
 * Repository:    https://github.com/NotRequiem/VMAware
 * Documentation: https://github.com/NotRequiem/VMAware/tree/main/docs
 * Architecture:  https://github.com/NotRequiem/VMAware/blob/main/docs/ARCHITECTURE.md
 */

#ifndef VMAWARE_HEADER
#define VMAWARE_HEADER

#ifndef VMAWARE_PLATFORM_MACROS_H
#define VMAWARE_PLATFORM_MACROS_H

/* =========================================================================
 * DEBUG DETECTION
 * ========================================================================= */
#ifndef VMAWARE_DEBUG
    #if (defined(_DEBUG) && _DEBUG) || (defined(DEBUG) && DEBUG) || (!defined(NDEBUG) && !defined(_DEBUG) && !defined(DEBUG))
        #define VMAWARE_DEBUG 1
    #else
        #define VMAWARE_DEBUG 0
    #endif
#endif

/* =========================================================================
 * OPERATING SYSTEM DETECTION
 * ========================================================================= */
#if defined(_WIN32) || defined(_WIN64)
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    
    #define VMAWARE_WINDOWS 1
    #define VMAWARE_LINUX 0
    #define VMAWARE_APPLE 0
#elif (defined(__linux__))
    #define VMAWARE_WINDOWS 0
    #define VMAWARE_LINUX 1
    #define VMAWARE_APPLE 0
#elif (defined(__APPLE__) || defined(__APPLE_CPP__) || defined(__MACH__) || defined(__DARWIN))
    #define VMAWARE_WINDOWS 0
    #define VMAWARE_LINUX 0
    #define VMAWARE_APPLE 1
#else
    #define VMAWARE_WINDOWS 0
    #define VMAWARE_LINUX 0
    #define VMAWARE_APPLE 0
#endif

#if !(VMAWARE_WINDOWS || VMAWARE_LINUX || VMAWARE_APPLE)
    #if defined(_MSC_VER)
        #pragma message("Warning: Unknown OS detected, tests will be severely limited")
    #else
        #warning "Unknown OS detected, tests will be severely limited"
    #endif
#endif

/* =========================================================================
 * COMPILER DETECTION 
 * ========================================================================= */
#if defined(__clang__)
    #define VMAWARE_CLANG 1
#else
    #define VMAWARE_CLANG 0
#endif

#if defined(_MSC_VER)
    #define VMAWARE_MSVC 1
#else
    #define VMAWARE_MSVC 0
#endif

#if (defined(__GNUC__) || defined(__GNUG__)) && !defined(__clang__)
    #define VMAWARE_GCC 1
#else
    #define VMAWARE_GCC 0
#endif

/* =========================================================================
 * C++ STANDARD DETECTION
 * ========================================================================= */
#if defined(_MSVC_LANG)
    #define VMAWARE_CPLUSPLUS _MSVC_LANG
#else
    #define VMAWARE_CPLUSPLUS __cplusplus
#endif

#if VMAWARE_CPLUSPLUS >= 202302L
    #define VMAWARE_CPP 23
#elif VMAWARE_CPLUSPLUS >= 202002L
    #define VMAWARE_CPP 20
#elif VMAWARE_CPLUSPLUS >= 201703L
    #define VMAWARE_CPP 17
#elif VMAWARE_CPLUSPLUS >= 201402L
    #define VMAWARE_CPP 14
#elif VMAWARE_CPLUSPLUS >= 201103L
    #define VMAWARE_CPP 11
#elif VMAWARE_CPLUSPLUS >= 199711L
    #define VMAWARE_CPP 98 /* C++98 or C++03 */
#else
    #error "Unsupported C++ standard (pre-C++98 or unknown)."
#endif
    
#if (VMAWARE_CPP < 11)
    #error "VMAware only supports C++11 or above, set your compiler flag to '-std=c++20' for gcc/clang, or '/std:c++20' for MSVC"
#endif
      
/* =========================================================================
 * ARCHITECTURE DETECTION
 * ========================================================================= */
#if defined(_M_ARM64EC) || defined(__arm64ec__)
    #define VMAWARE_ARM64EC 1
#else
    #define VMAWARE_ARM64EC 0
#endif

#if (defined(__x86_64__) || defined(_M_X64)) && !VMAWARE_ARM64EC
    #define VMAWARE_X86_64 1
#else
    #define VMAWARE_X86_64 0
#endif

#if defined(__i386__) || defined(_M_IX86)
    #define VMAWARE_X86_32 1
#else
    #define VMAWARE_X86_32 0
#endif

#if VMAWARE_X86_32 || VMAWARE_X86_64
    #define VMAWARE_X86 1
#else
    #define VMAWARE_X86 0
#endif
    
#if (defined(__aarch64__) || defined(_M_ARM64) || defined(__ARM_LINUX_COMPILER__) || defined(__arm64__)) && !VMAWARE_ARM64EC
    #define VMAWARE_ARM64 1
#else
    #define VMAWARE_ARM64 0
#endif

#if (defined(__arm__) || defined(_M_ARM)) && !VMAWARE_ARM64
    #define VMAWARE_ARM32 1
#else
    #define VMAWARE_ARM32 0
#endif
    
#if VMAWARE_ARM32 || VMAWARE_ARM64
    #define VMAWARE_ARM 1
#else
    #define VMAWARE_ARM 0
#endif

/* =========================================================================
 * FEATURE TEST MACROS 
 * ========================================================================= */
#if (VMAWARE_CPP >= 20) && defined(__has_include)
    #if __has_include(<source_location>)
        #include <source_location>
    #if defined(__cpp_lib_source_location) && (__cpp_lib_source_location >= 201907L)
        #define VMAWARE_SOURCE_LOCATION_SUPPORTED 1
    #else
        #define VMAWARE_SOURCE_LOCATION_SUPPORTED 0
    #endif
    #else
        #define VMAWARE_SOURCE_LOCATION_SUPPORTED 0
    #endif
#else
    #define VMAWARE_SOURCE_LOCATION_SUPPORTED 0
#endif

/* =========================================================================
 * ATTRIBUTES & SYMBOL VISIBILITY
 * ========================================================================= */
#if (VMAWARE_CPP >= 14)
    #define VMAWARE_DEPRECATED(msg) [[deprecated(msg)]]
#elif VMAWARE_MSVC
    #define VMAWARE_DEPRECATED(msg) __declspec(deprecated(msg))
#elif VMAWARE_GCC || VMAWARE_CLANG
    #define VMAWARE_DEPRECATED(msg) __attribute__((deprecated(msg)))
#else
    #define VMAWARE_DEPRECATED(msg)
#endif

#if defined(VMAWARE_SHARED)
    #if (VMAWARE_WINDOWS)
        #if defined(VMAWARE_DLL_EXPORT)
            #define VMAWARE_API __declspec(dllexport)
        #else
            #define VMAWARE_API __declspec(dllimport)
        #endif
    #elif (VMAWARE_GCC || VMAWARE_CLANG)
        #define VMAWARE_API __attribute__((visibility("default")))
    #else
        #define VMAWARE_API
    #endif
#else
    #define VMAWARE_API
#endif

/* =========================================================================
 * CONSTEXPR HELPERS
 * ========================================================================= */
#if (VMAWARE_CPP >= 17) /* Instead of 11 or 14 on purpose */
    #define VMAWARE_CONSTEXPR constexpr
#else
    #define VMAWARE_CONSTEXPR
#endif

#if (VMAWARE_CPP >= 20)
    #define VMAWARE_CONSTEXPR_20 constexpr
#else
    #define VMAWARE_CONSTEXPR_20
#endif

/* =========================================================================
 * INLINING & RESTRICT
 * ========================================================================= */
#if (VMAWARE_MSVC)
    #define VMAWARE_NOINLINE __declspec(noinline)
#elif (VMAWARE_CLANG || VMAWARE_GCC)
    #define VMAWARE_NOINLINE __attribute__((noinline))
#else
    #define VMAWARE_NOINLINE
#endif

#if (VMAWARE_MSVC)
    #define VMAWARE_FORCE_INLINE __forceinline
#elif (VMAWARE_CLANG || VMAWARE_GCC)
    #define VMAWARE_FORCE_INLINE inline __attribute__((always_inline))
#else
    #define VMAWARE_FORCE_INLINE inline
#endif

#if (VMAWARE_MSVC)
    #define VMAWARE_RESTRICT __restrict
#elif (VMAWARE_CLANG || VMAWARE_GCC)
    #define VMAWARE_RESTRICT __restrict__
#else
    #define VMAWARE_RESTRICT
#endif

/* =========================================================================
 * BRANCH PREDICTION & ASSUMPTIONS
 * ========================================================================= */
#if defined(__cpp_attribute_assume) && (__cpp_attribute_assume >= 202207L)
    #define VMAWARE_ASSUME(cond) [[assume(cond)]]
#elif VMAWARE_CLANG
    #define VMAWARE_ASSUME(cond) __builtin_assume(cond)
#elif VMAWARE_MSVC
    #define VMAWARE_ASSUME(cond) __assume(cond)
#elif VMAWARE_GCC && (__GNUC__ >= 13)
    #define VMAWARE_ASSUME(cond) __attribute__((assume(cond)))
#elif VMAWARE_GCC
    #define VMAWARE_ASSUME(cond) do { if (!(cond)) __builtin_unreachable(); } while(0)
#else
    #define VMAWARE_ASSUME(cond) do { (void)sizeof(cond); } while(0) /* Expressions inside VMAWARE_ASSUME must be side-effect-free */
#endif

#if (VMAWARE_GCC || VMAWARE_CLANG)
    #define VMAWARE_LIKELY(x)   (__builtin_expect(!!(x), 1))
    #define VMAWARE_UNLIKELY(x) (__builtin_expect(!!(x), 0))
#else
    #define VMAWARE_LIKELY(x)   (x)
    #define VMAWARE_UNLIKELY(x) (x)
#endif

/* =========================================================================
 * INTRINSIC HEADERS
 * ========================================================================= */
#if defined(_MSC_VER)
    #include <intrin.h>
#elif (VMAWARE_GCC || VMAWARE_CLANG)
    #if (VMAWARE_X86)
        #include <x86intrin.h>
        #include <immintrin.h>
    #endif
#endif

/* =========================================================================
 * PREFETCH CONSTANTS
 * ========================================================================= */
#ifndef _MM_HINT_NTA
    #define _MM_HINT_NTA 0
#endif
    #ifndef _MM_HINT_T0
    #define _MM_HINT_T0 1
#endif
    #ifndef _MM_HINT_T1
    #define _MM_HINT_T1 2
#endif
    #ifndef _MM_HINT_T2
    #define _MM_HINT_T2 3
#endif

/* =========================================================================
 * MEMORY PREFETCH
 * ========================================================================= */
#if (VMAWARE_GCC || VMAWARE_CLANG)
     /* Should work for both x86 and ARM without an x86 guard */
    #define VMAWARE_PREFETCH(ptr, hint) \
                __builtin_prefetch( \
                    const_cast<const void*>(static_cast<const volatile void*>(ptr)), \
                    0, \
                    (hint) \
                )
#elif defined(_MSC_VER)
    #if (VMAWARE_X86)
        #define VMAWARE_PREFETCH(ptr, hint) \
                        _mm_prefetch( \
                            const_cast<const char*>(reinterpret_cast<const volatile char*>(ptr)), \
                            (hint) \
                        )
    #else
        #define VMAWARE_PREFETCH(ptr, hint) ((void)(ptr), (void)(hint))
    #endif
#else
    #define VMAWARE_PREFETCH(ptr, hint) ((void)(ptr), (void)(hint))
#endif

/* =========================================================================
 * ARCHITECTURE-SPECIFIC INTRINSICS
 * ========================================================================= */
#if (VMAWARE_X86)
    #if (VMAWARE_MSVC) || defined(__vectorcall)
        #define VMAWARE_VECTORCALL __vectorcall
    #elif (VMAWARE_CLANG)
        #define VMAWARE_VECTORCALL __attribute__((vectorcall))
    #else
        #define VMAWARE_VECTORCALL
    #endif

    #if (VMAWARE_GCC || VMAWARE_CLANG)
        #define VMAWARE_TARGET_AVX    __attribute__((target("avx")))
        #define VMAWARE_TARGET_AVX2   __attribute__((target("avx2")))
        #define VMAWARE_TARGET_AVX512 __attribute__((target("avx512f")))
    #else
        #define VMAWARE_TARGET_AVX
        #define VMAWARE_TARGET_AVX2
        #define VMAWARE_TARGET_AVX512
    #endif

    #if (VMAWARE_GCC || VMAWARE_CLANG)
        #define VMAWARE_SERIALIZE __attribute__((__target__("serialize")))
    #else
        #define VMAWARE_SERIALIZE
    #endif
#else 
    #define VMAWARE_VECTORCALL
    #define VMAWARE_TARGET_AVX
    #define VMAWARE_TARGET_AVX2
    #define VMAWARE_TARGET_AVX512
    #define VMAWARE_SERIALIZE
#endif

#define VMAWARE_UNUSED(x) ((void)(x))

#if (VMAWARE_CLANG)
    /* This happens because Windows API structures or aliases are typedef'd inside a local scope (like inside a function) but never actually used */
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wunused-local-typedef"
#endif

#endif /* VMAWARE_PLATFORM_MACROS_H */

#if (VMAWARE_CPP >= 20)
    #include <bit>
#endif
#if (VMAWARE_CPP >= 17)
    #include <filesystem>
#endif
#ifdef VMAWARE_DEBUG
    #include <iomanip>
    #include <ios>
    #include <locale>
    #include <codecvt>
#endif
#include <limits>
#include <cstddef>
#include <system_error>
#include <cstdio>
#include <functional>
#include <cstring>
#include <string>
#include <fstream>
#include <thread>
#include <cstdint>
#include <unordered_set>
#include <unordered_map>
#include <array>
#include <algorithm>
#include <iostream>
#include <cassert>
#include <cmath>
#include <sstream>
#include <bitset>
#include <type_traits>
#include <stdexcept>
#include <numeric>
#include <atomic>
#include <random>

#if (VMAWARE_WINDOWS)
    #include <windows.h>
    #include <winioctl.h>
    #include <winternl.h>
    #include <powerbase.h>
    #include <setupapi.h>
    #include <initguid.h>
    #include <devpkey.h>
    #include <devguid.h>
    #include <bcrypt.h>

    #pragma comment(lib, "setupapi.lib")
    #pragma comment(lib, "powrprof.lib")
    #pragma comment(lib, "advapi32.lib")
    #pragma comment(lib, "gdi32.lib")
    #pragma comment(lib, "user32.lib")
#elif (VMAWARE_LINUX)
    #if (VMAWARE_X86)
        #include <cpuid.h>
        #include <x86intrin.h>
        #include <immintrin.h>
    #endif
    #include <sys/stat.h>
    #include <sys/statvfs.h>
    #include <sys/ioctl.h>
    #include <sys/syscall.h>
    #include <sys/sysinfo.h>
    #include <net/if.h> 
    #include <netinet/in.h>
    #include <unistd.h>
    #include <dirent.h>
    #include <memory>
    #include <cctype>
    #include <fcntl.h>
    #include <climits>
    #include <csignal>      
    #include <csetjmp>      
    #include <pthread.h>     
    #include <sched.h>      
    #include <sys/mman.h>
    #include <cerrno>   
#elif (VMAWARE_APPLE)
    #if (VMAWARE_X86)
        #include <cpuid.h>
        #include <x86intrin.h>
        #include <immintrin.h>
    #endif
    #include <sys/types.h>
    #include <sys/sysctl.h>
    #include <sys/user.h>
    #include <unistd.h>
    #include <time.h>
    #include <errno.h>
    #include <chrono>
#endif

#if defined(VMAWARE_DEBUG) && VMAWARE_DEBUG == 1 
    #define vma_debug(...) VM::util::debug_msg(__VA_ARGS__)
#else
    #define vma_debug(...)
#endif

#if (VMAWARE_WINDOWS)
    #if (VMAWARE_CLANG || VMAWARE_GCC)
        #define VMAWARE_SECTION __attribute__((section(".text")))
    #else
        #define VMAWARE_SECTION
    #endif

    #if (VMAWARE_MSVC)
        #pragma const_seg(".text")
    #endif

    #if (VMAWARE_X86)
        static const unsigned char vmload_stub[] VMAWARE_SECTION = { 0x0F, 0x01, 0xDA, 0xC3 };
        static const unsigned char vmcall_stub[] VMAWARE_SECTION = { 0x0F, 0x01, 0xC1, 0xC3 };
        static const unsigned char vmmcall_stub[] VMAWARE_SECTION = { 0x0F, 0x01, 0xD9, 0xC3 };
        static const unsigned char ud_stub[] VMAWARE_SECTION = { 0x0F, 0x0B, 0xC3 }; /* ud2; ret */
        static const unsigned char cpuid_blockstep_stub[] VMAWARE_SECTION = {
            0x53,                                      /* 0:  push rbx/ebx (preserve non-volatile register) */
            0x31, 0xC0,                                /* 1:  xor eax, eax */
            0x8C, 0xD0,                                /* 3:  mov ax, ss */
            0x9C,                                      /* 5:  pushfq/pushfd */
            0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00,  /* 6:  or dword ptr [rsp/esp], 0x100 */
            0x9D,                                      /* 13: popfq/popfd */
            0x8E, 0xD0,                                /* 14: mov ss, ax  <- shadow starts here */
            0x0F, 0xA2,                                /* 16: cpuid       <- buggy hypervisor traps here */
            0x5B,                                      /* 18: pop rbx/ebx <- bare metal traps here */
            0x90,                                      /* 19: nop */
            0x9C,                                      /* 20: pushfq/pushfd */
            0x81, 0x24, 0x24, 0xFF, 0xFE, 0xFF, 0xFF,  /* 21: and dword ptr [rsp/esp], 0xFFFFFEFF */
            0x9D,                                      /* 28: popfq/popfd */
            0xC3                                       /* 29: ret */
        };
        static const unsigned char rdpru_blockstep_stub[] VMAWARE_SECTION = {
            0x53,                                      /* 0:  push rbx/ebx */
            0x31, 0xC9,                                /* 1:  xor ecx, ecx (set to MPERF to prevent #GP on bare metal) */
            0x31, 0xC0,                                /* 3:  xor eax, eax */
            0x8C, 0xD0,                                /* 5:  mov ax, ss */
            0x9C,                                      /* 7:  pushfq/pushfd */
            0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00,  /* 8:  or dword ptr [rsp/esp], 0x100 */
            0x9D,                                      /* 15: popfq/popfd */
            0x8E, 0xD0,                                /* 16: mov ss, ax  <- shadow starts here */
            0x0F, 0x01, 0xFD,                          /* 18: rdpru       <- buggy hypervisor traps here */
            0x5B,                                      /* 21: pop rbx/ebx <- bare metal traps here (offset 21) */
            0x90,                                      /* 22: nop */
            0x9C,                                      /* 23: pushfq/pushfd */
            0x81, 0x24, 0x24, 0xFF, 0xFE, 0xFF, 0xFF,  /* 24: and dword ptr [rsp/esp], 0xFFFFFEFF */
            0x9D,                                      /* 31: popfq/popfd */
            0xC3                                       /* 32: ret */
        };
        /* 15-byte boundary enforcement (15 prefixes + 1 byte NOP = 16-byte instruction) */
        static const unsigned char limit_15_stub[] VMAWARE_SECTION = {
            0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66,
            0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x90,
            0xC3
        };
        static const unsigned char int3_stub[] VMAWARE_SECTION = {
            0xCD, 0x03,  /* Two-byte software interrupt 3 (0xCD 0x03) */
        };
        /* Lazy condition code evaluation via INC (AF=1, PF=0) */
        static const unsigned char alu_flags_stub[] VMAWARE_SECTION = {
            0xB0, 0x0F, /* mov al, 0x0F */
            0xFE, 0xC0, /* inc al -> AL = 0x10. AF = 1 (bit 4), PF = 0 (bit 2) */
            0x9C,       /* pushf / pushfd / pushfq */
            0x58,       /* pop eax / pop rax */
            0xC3        /* ret */
        };
        /* x87 80-bit extended-precision storage integrity */
        static const unsigned char x87_precision_stub[] VMAWARE_SECTION = {
            0xE8, 0x0A, 0x00, 0x00, 0x00,                               /* call +10 forward */
            0xFF, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xFF, 0x3F, /* 80-bit float data (exp=0x3FFF, mantissa=0x80000000000007FF) */
            0x58,                                                       /* pop rax / pop eax (pointer to float data) */
            0xDB, 0xE3,                                                 /* fninit */
            0xDB, 0x28,                                                 /* fld tbyte ptr [rax/eax] */
            0xD9, 0xE8,                                                 /* fld1 */
            0xDE, 0xE9,                                                 /* fsubp st(1), st(0) -> diff = val - 1.0 */
            0xD9, 0xE4,                                                 /* ftst (compare diff with 0.0) */
            0xDF, 0xE0,                                                 /* fnstsw ax */
            0xDB, 0xE3,                                                 /* fninit */
            0xC3                                                        /* ret */
        };
        /* FPU Status Word stack fault (SF) and overflow condition (C1) */
        static const unsigned char fpu_overflow_stub[] VMAWARE_SECTION = {
            0xDB, 0xE3, /* fninit */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 */
            0xD9, 0xE8, /* fld1 (9th push causes stack overflow) */
            0xDF, 0xE0, /* fnstsw ax */
            0xDB, 0xE3, /* fninit */
            0xC3        /* ret */
        };

        #if (VMAWARE_X86_64)
            static const unsigned char cpuid_singlestep_stub[] VMAWARE_SECTION = {
                0x49, 0x89, 0xD8,                         /* mov r8, rbx */
                0x9C,                                     /* pushfq */
                0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* or dword ptr [rsp], 0x100 (sets TF) */
                0x9D,                                     /* popfq */
                0x0F, 0xA2,                               /* cpuid */
                0xC7, 0xB2,                               /* db 0xC7, 0xB2 (invalid opcode) */
                0xC3                                      /* ret */
            };
            static const unsigned char rdpru_singlestep_stub[] VMAWARE_SECTION = {
                0x49, 0x89, 0xD8,                         /* 0:  mov r8, rbx */
                0x31, 0xC9,                               /* 3:  xor ecx, ecx (set to MPERF register index 0 to avoid GP) */
                0x9C,                                     /* 5:  pushfq */
                0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* 6:  or dword ptr [rsp], 0x100 (sets TF) */
                0x9D,                                     /* 13: popfq */
                0x0F, 0x01, 0xFD,                         /* 14: rdpru */
                0xC7, 0xB2,                               /* 17: db 0xC7, 0xB2 (invalid opcode) */
                0xC3                                      /* 19: ret */
            };
            static const unsigned char trampoline_stub[] VMAWARE_SECTION = {
                0x49, 0x89, 0xD8,                         /* mov r8, rbx (save rbx to volatile register r8) */
                0x9C,                                     /* pushfq */
                0x81, 0x04, 0x24, 0x00, 0x01, 0x01, 0x00, /* or dword ptr [rsp], 0x10100 (set TF) */
                0x9D,                                     /* popfq */
                0x0F, 0xA2,                               /* cpuid */
                0x4C, 0x89, 0xC3,                         /* mov rbx, r8  (restore rbx from r8) - trap happens here */
                0xC3                                      /* ret */
            };
            static const unsigned char switch_stub[] VMAWARE_SECTION = {
                0x53, 0x55, 0x57, 0x56, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, /* push rbx, rbp, rdi, rsi, r12-r15 */
                0x49, 0x89, 0x20,                                                       /* qword ptr [r8], rsp */
                0x66, 0x8C, 0xD0,                                                       /* mov ax, ss */
                0x50,                                                                   /* push rax */
                0x52,                                                                   /* push rdx */
                0x9C,                                                                   /* pushfq */
                0x48, 0x8B, 0x41, 0x08,                                                 /* mov rax, qword ptr [rcx + 8] */
                0x50,                                                                   /* push rax */
                0x48, 0x8B, 0x01,                                                       /* mov rax, qword ptr [rcx] */
                0x50,                                                                   /* push rax */
                0x48, 0xCF                                                              /* iretq */
            };
            static const unsigned char dbvm_intel_stub[] VMAWARE_SECTION = {
                0x49, 0x89, 0xD2,                                           /* mov r10, rdx */
                0x48, 0x89, 0xC8,                                           /* mov rax, rcx */
                0x48, 0xBA, 0x10, 0x32, 0x54, 0x76, 0x00, 0x00, 0x00, 0x00, /* mov rdx, 0x76543210 */
                0x48, 0xB9, 0x90, 0x90, 0x90, 0x90, 0x00, 0x00, 0x00, 0x00, /* mov rcx, 0x90909090 */
                0x0F, 0x01, 0xC1,                                           /* vmcall */
                0x49, 0x89, 0x02,                                           /* mov [r10], rax */
                0xC3                                                        /* ret */
            };
            static const unsigned char dbvm_amd_stub[] VMAWARE_SECTION = {
                0x49, 0x89, 0xD2,                                           /* mov r10, rdx */
                0x48, 0x89, 0xC8,                                           /* mov rax, rcx */
                0x48, 0xBA, 0x10, 0x32, 0x54, 0x76, 0x00, 0x00, 0x00, 0x00, /* mov rdx, 0x76543210 */
                0x48, 0xB9, 0x90, 0x90, 0x90, 0x90, 0x00, 0x00, 0x00, 0x00, /* mov rcx, 0x90909090 */
                0x0F, 0x01, 0xD9,                                           /* vmmcall */
                0x49, 0x89, 0x02,                                           /* mov [r10], rax */
                0xC3                                                        /* ret */
            };
            static const unsigned char icebp_stub[] VMAWARE_SECTION = {
                            0xF1,                                           /* icebp */
                            0xC3                                            /* ret */
            };
            static const unsigned char icebp_tf_stub[] VMAWARE_SECTION = {
                0x9C,                                           /* pushfq */
                0x48, 0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* or qword ptr [rsp], 0x100 (sets TF) */
                0x9D,                                           /* popfq */
                0xF1,                                           /* icebp */
                0x90,                                           /* nop */
                0xC3                                            /* ret */
            };
        #elif (VMAWARE_X86_32)
            static const unsigned char cpuid_singlestep_stub[] VMAWARE_SECTION = {
                0x89, 0xDF,                               /* mov edi, ebx */
                0x9C,                                     /* pushfd */
                0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* or dword ptr [esp], 0x100 (sets TF) */
                0x9D,                                     /* popfd */
                0x0F, 0xA2,                               /* cpuid */
                0xC7, 0xB2,                               /* db 0xC7, 0xB2 (invalid opcode) */
                0xC3                                      /* ret */
            };
            static const unsigned char rdpru_singlestep_stub[] VMAWARE_SECTION = {
                0x89, 0xDF,                               /* 0:  mov edi, ebx */
                0x31, 0xC9,                               /* 2:  xor ecx, ecx (set to MPERF register index 0 to avoid GP) */
                0x9C,                                     /* 4:  pushfd */
                0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, /* 5:  or dword ptr [esp], 0x100 (sets TF) */
                0x9D,                                     /* 12: popfd */
                0x0F, 0x01, 0xFD,                         /* 13: rdpru */
                0xC7, 0xB2,                               /* 16: db 0xC7, 0xB2 (invalid opcode) */
                0xC3                                      /* 18: ret */
            };
            /* Undocumented arbitrary radix division via AAM imm8 */
            static const unsigned char aam_radix_stub[] VMAWARE_SECTION = {
                0xB8, 0x10, 0x00, 0x00, 0x00, /* mov eax, 0x0010 (AL = 16) */
                0xD4, 0x05,                   /* aam 5 -> AH = 16 / 5 = 3, AL = 16 % 5 = 1 -> AX = 0x0301 */
                0xC3                          /* ret */
            };
        #endif
    #elif (VMAWARE_ARM32)
        /* udf #0; bx lr, little-endian for 0xE7F000F0 and 0xE12FFF1E */
        static const unsigned char ud_stub[] VMAWARE_SECTION = { 0xF0, 0x00, 0xF0, 0xE7, 0x1E, 0xFF, 0x2F, 0xE1 };
    #elif (VMAWARE_ARM64)
        /* hlt #0; ret, little-endian for 0xD4400000 and 0xD65F03C0 */
        static const unsigned char ud_stub[] VMAWARE_SECTION = { 0x00, 0x00, 0x40, 0xD4, 0xC0, 0x03, 0x5F, 0xD6 };
    #endif

    #if (VMAWARE_MSVC)
        #pragma const_seg()
    #endif

    #if (VMAWARE_CLANG && !VMAWARE_MSVC)
        #if __has_declspec_attribute(guard)
            #define VMAWARE_NO_CFG __declspec(guard(nocf)) __attribute__((noinline))
        #elif __has_attribute(nocf_check)
            #define VMAWARE_NO_CFG __attribute__((nocf_check)) __attribute__((noinline))
        #else
            #define VMAWARE_NO_CFG __attribute__((noinline))
        #endif
    #elif (VMAWARE_GCC)
        #if defined(__has_attribute) && __has_attribute(nocf_check)
            #define VMAWARE_NO_CFG __attribute__((nocf_check)) __attribute__((noinline))
        #else
            #define VMAWARE_NO_CFG __attribute__((noinline))
        #endif
    #elif (VMAWARE_MSVC)
        #define VMAWARE_NO_CFG __declspec(guard(nocf)) __declspec(noinline)
    #else
        #define VMAWARE_NO_CFG
    #endif
#endif

struct VM {
private:
    using u8  = std::uint8_t;
    using u16 = std::uint16_t;
    using u32 = std::uint32_t;
    using u64 = std::uint64_t;
    using i8  = std::int8_t;
    using i16 = std::int16_t;
    using i32 = std::int32_t;
    using i64 = std::int64_t;

public:
    enum enum_flags : u8 {
        /* Windows */
        GPU_CAPABILITIES = 0,
        ACPI_SIGNATURE,
        POWER_CAPABILITIES,
        DRIVERS,
        HANDLES,
        VIRTUAL_PROCESSORS,
        DISPLAY,
        DLL,
        WINE,
        VIRTUAL_REGISTRY,
        MUTEX,
        VPC_INVALID,
        VMWARE_STR,
        GAMARUE,
        CUCKOO,
        TRAP,
        UD,
        INTERRUPT_SHADOW,
        DBVM,
        KERNEL_OBJECTS,
        NVRAM,
        CPU_HEURISTIC,
        MSR,
        KVM_INTERCEPTION,
        SINGLE_STEP,
        EIP_OVERFLOW,
        SVM_EXCEPTIONS,
        MEASURED_BOOT,
        TPM, 
        VCPU_SCHEDULING,
        EMULATION,
        ICEBP,
        SMC,

        /* Linux and Windows */
        SYSTEM_REGISTERS,
        FIRMWARE,
        DEVICES,
        AZURE,
        BOOT_LOGO,
        DISK,

        /* Linux */
        SMBIOS_VM_BIT,
        KMSG,
        CVENDOR,
        QEMU_FW_CFG,
        SYSTEMD,
        CTYPE,
        DOCKERENV,
        DMIDECODE,
        DMESG,
        HWMON,
        LINUX_USER_HOST,
        QEMU_VIRTUAL_DMI,
        QEMU_USB,
        HYPERVISOR_DIR,
        UML_CPU,
        VBOX_MODULE,
        SYSINFO_PROC,
        DMI_SCAN,
        PODMAN_FILE,
        WSL_PROC,
        MAC,
        CONTAINER_PID,
        BLUESTACKS_FOLDERS,
        AMD_SEV_MSR,
        TEMPERATURE,
        CGROUP,
        PROCESSES,
        MMIO,

        /* Linux and MacOS */
        THREAD_COUNT,

        /* MacOS */
        MAC_MEMSIZE,
        MAC_IOKIT,
        MAC_SIP,
        IOREG_GREP,
        HWMODEL,
        MAC_SYS,

        /* Cross-platform */
        HYPERVISOR_BIT,
        VMID,
        TIMER,
        CPU_BRAND,
        HYPERVISOR_STR,
        CPUID_SIGNATURE,
        BOCHS_CPU,
        KGT_SIGNATURE,
        /*
         * ADD NEW TECHNIQUE ENUM NAME HERE
         *
         * special flags, different to settings
         */
        DEFAULT,
        ALL,
        NULL_ARG, /* Does nothing, just a placeholder flag mainly for the CLI */

        /* Start of settings technique flags (THE ORDERING IS VERY SPECIFIC HERE AND MIGHT BREAK SOMETHING IF RE-ORDERED) */
        HIGH_THRESHOLD,
        EXPERIMENTAL,
        DYNAMIC,
        MULTIPLE
    };

    enum class brand_enum : u8 {
        VBOX,
        VMWARE,
        VMWARE_EXPRESS,
        VMWARE_ESX,
        VMWARE_GSX,
        VMWARE_WORKSTATION,
        VMWARE_FUSION,
        VMWARE_HARD,
        BHYVE,
        KVM,
        QEMU,
        QEMU_KVM,
        KVM_HYPERV,
        QEMU_KVM_HYPERV,
        HYPERV,
        HYPERV_VPC,
        PARALLELS,
        XEN,
        ACRN,
        QNX,
        HYBRID,
        SANDBOXIE,
        DOCKER,
        WINE,
        VPC,
        ANUBIS,
        JOEBOX,
        THREATEXPERT,
        CWSANDBOX,
        COMODO,
        BOCHS,
        NVMM,
        BSD_VMM,
        INTEL_HAXM,
        UNISYS,
        LMHS,
        CUCKOO,
        BLUESTACKS,
        JAILHOUSE,
        APPLE_VZ,
        INTEL_KGT,
        AZURE_HYPERV,
        SIMPLEVISOR,
        HYPERV_ROOT,
        UML,
        POWERVM,
        GCE,
        OPENSTACK,
        KUBEVIRT,
        AWS_NITRO,
        PODMAN,
        WSL,
        OPENVZ,
        BAREVISOR,
        HYPERPLATFORM,
        MINIVISOR,
        INTEL_TDX,
        LKVM,
        AMD_SEV,
        AMD_SEV_ES,
        AMD_SEV_SNP,
        NEKO_PROJECT,
        NOIRVISOR,
        QIHOO,
        DBVM,
        UTM,
        COMPAQ,
        INSIGNIA,
        CONNECTIX,
        CONTAINERD,
        NULL_BRAND /* do not modify the placement for this, as it's used to count the number of brands here */
    };

    static constexpr u8 enum_size = MULTIPLE; /* Get enum size through value of last element */
    static constexpr u8 settings_count = static_cast<u8>(MULTIPLE - HIGH_THRESHOLD + 1); /* Get number of settings technique flags */
    static constexpr u16 base_technique_count = HIGH_THRESHOLD; /* Original technique count, constant on purpose (can also be used as a base count value if custom techniques are added) */
    static constexpr u16 threshold_score = 150; /* Standard threshold score */
    static constexpr u16 high_threshold_score = 300; /* New threshold score from 150 to 300 if VM::HIGH_THRESHOLD flag is enabled */
    static constexpr bool SHORTCUT = true; /* Macro for whether VM::core::run_all() should take a shortcut by skipping the rest of the techniques if the threshold score is already met */
    static constexpr size_t MAX_CUSTOM_TECHNIQUES = 256; /* Specific to VM::add_custom(), where custom techniques will be stored here */
    static constexpr size_t MAX_BRANDS = static_cast<size_t>(brand_enum::NULL_BRAND) + 1; /* VM scoreboard table specifically for VM::brand() */

    /* Intended for loop indexes */
    static constexpr u8 enum_begin = 0;
    static constexpr u8 enum_end = enum_size + 1;
    static constexpr u8 technique_begin = enum_begin;
    static constexpr u8 technique_end = DEFAULT;
    static constexpr u8 settings_begin = DEFAULT;
    static constexpr u8 settings_end = enum_end;

    /* For platform compatibility ranges */
    static constexpr u8 WINDOWS_START = VM::GPU_CAPABILITIES;
    static constexpr u8 WINDOWS_END = VM::DISK;
    static constexpr u8 LINUX_START = VM::SYSTEM_REGISTERS;
    static constexpr u8 LINUX_END = VM::THREAD_COUNT;
    static constexpr u8 MACOS_START = VM::THREAD_COUNT;
    static constexpr u8 MACOS_END = VM::MAC_SYS;

    /*
     * This is specifically meant for VM::detected_count() to
     * get the total number of techniques that detected a VM
     */
    static std::vector<enum_flags>& get_disabled_techniques() noexcept {
        static std::vector<enum_flags> d;
        return d;
    }

    static constexpr std::array<enum_flags, 2> experimental_techniques{ { VCPU_SCHEDULING, EMULATION } };

    using brand_score_t = i32;

    /* For the flag bitset structure */
    using flagset = std::bitset<enum_size + 1>;

    /* Specific to brands */
    using brand_element_t = std::pair<brand_enum, brand_score_t>;
    using brand_list_t = std::vector<brand_element_t>;
    using brand_array_t = std::array<brand_element_t, MAX_BRANDS>;

    static constexpr u32 version_major = 2;
    static constexpr u32 version_minor = 8;
    static constexpr u32 version_patch = 2;

    /* Packed integer for comparisons (Format: MMmmpp -> 2.8.2 becomes 20802) */
    static constexpr u32 version_code = (version_major * 10000) + (version_minor * 100) + (version_patch);
    static constexpr const char* version = "2.8.2";
    static constexpr const char* date = "November 2026";

    /* Constructor stuff */
    VM() = delete;
    VM(const VM&) = delete;
    VM(VM&&) = delete;

    /* Compile-time checks */
    static_assert(std::is_integral<brand_score_t>::value, "VMAware: brand_score_t must map to an integral type.");
    static_assert(enum_size == MULTIPLE, "VMAware: enum_size must match the terminal element of the enum_flags.");
    static_assert(MAX_BRANDS == static_cast<size_t>(brand_enum::NULL_BRAND) + 1, "VMAware: MAX_BRANDS must account for all elements including NULL_BRAND.");
    static_assert(enum_begin == 0, "VMAware: enum_begin must start at 0.");
    static_assert(enum_end == enum_size + 1, "VMAware: enum_end boundary calculation mismatch.");
    static_assert(technique_end == DEFAULT, "VMAware: technique_end must match the transition point to settings flags.");
    static_assert(settings_begin == DEFAULT, "VMAware: settings_begin must align with the transition point.");
    static_assert(settings_end == enum_end, "VMAware: settings_end must align with the end of the flags.");

    static_assert(static_cast<u8>(brand_enum::NULL_BRAND) > 0, "VMAware: brand_enum must contain at least one element.");
    static_assert(threshold_score > 0, "VMAware: threshold_score must be a positive non-zero value.");
    static_assert(high_threshold_score >= threshold_score, "VMAware: high_threshold_score cannot be less than base threshold.");
    static_assert(MAX_CUSTOM_TECHNIQUES > 0, "VMAware: MAX_CUSTOM_TECHNIQUES must allow storage for at least one routine.");
    static_assert(WINDOWS_START < WINDOWS_END, "VMAware: WINDOWS range bounds are logically inverted.");
    static_assert(LINUX_START < LINUX_END, "VMAware: LINUX range bounds are logically inverted.");
    static_assert(MACOS_START < MACOS_END, "VMAware: MACOS range bounds are logically inverted.");

    static_assert(version_minor < 100, "VMAware: version_minor must be < 100 to fit in version_code");
    static_assert(version_patch < 100, "VMAware: version_patch must be < 100 to fit in version_code");
    static_assert(version != nullptr && version[0] != '\0', "VMAware: version string cannot be empty");
    static_assert(version[0] >= '0' && version[0] <= '9', "VMAware: version string must start with a digit (use '2.8.2', do not include 'v')");
    static_assert(version_major >= 10 || version[0] == static_cast<char>('0' + version_major), "VMAware: The first character of version string does not match version_major");

    #define VMAWARE_TECHNIQUE [[nodiscard]] static vmaware_technique

    struct vmaware_technique {
        bool detected;
        brand_enum brand;
        brand_enum extra_brand;
        u8 score;

        constexpr vmaware_technique() noexcept
            : detected(false), brand(brand_enum::NULL_BRAND), extra_brand(brand_enum::NULL_BRAND), score(0) {
        }

        /* Implicit conversion from bool: allows return true; and return false; */
        constexpr vmaware_technique(const bool d) noexcept
            : detected(d), brand(brand_enum::NULL_BRAND), extra_brand(brand_enum::NULL_BRAND), score(0) {
        }

        /* Direct constructors used by core::add */
        constexpr vmaware_technique(const bool d, const brand_enum b, u8 s = 0) noexcept
            : detected(d), brand(b), extra_brand(brand_enum::NULL_BRAND), score(s) {
        }

        constexpr vmaware_technique(const bool d, const brand_enum b, const brand_enum e, const u8 s) noexcept
            : detected(d), brand(b), extra_brand(e), score(s) {
        }

        /* Implicit conversion to bool */
        constexpr operator bool() const noexcept {
            return detected;
        }

        /* Chain operator: handles stuff like vmid_template(1) || vmid_template(2) */
        friend constexpr vmaware_technique operator||(const vmaware_technique& a, const vmaware_technique& b) noexcept {
            return a.detected ? a : b;
        }
    };

    /* Specifically for util::hyper_x() and memo::hyperv */
    enum hyperx_state : u8 {
        HYPERV_UNKNOWN = 0,
        HYPERV_HOST,
        HYPERV_REAL_VM,
        HYPERV_NESTED_VM,
        HYPERV_ENLIGHTENMENT,
        HYPERV_SPOOFED
    };

    /* Various cpu operation stuff */
    struct cpu {
        /* cpuid leaf values */
        struct leaf {
            static constexpr u32
                basic_info = 0x00000000,
                features = 0x00000001,
                ext_features = 0x00000007,
                ext_topology = 0x0000000B,
                v2_ext_topology = 0x0000001F,
                hypervisor = 0x40000000,
                hv_interface = 0x40000001,
                hv_privileges = 0x40000003,
                hv_processors = 0x40000005,
                hv_nested = 0x40000006,
                hv_enlightenment = 0x40000100,
                func_ext = 0x80000000,
                proc_ext = 0x80000001,
                brand1 = 0x80000002,
                brand2 = 0x80000003,
                brand3 = 0x80000004,
                ext_limits = 0x80000008,
                encrypted_mem = 0x8000001F,
                amd_easter_egg = 0x8fffffff;
        };

        /* Internal helper using C++ references */
        static void cpuid_count(
            const u32 leaf,
            const u32 subleaf,
            u32& a,
            u32& b,
            u32& c,
            u32& d
        ) noexcept {
        #if (VMAWARE_X86)
            #if (VMAWARE_MSVC)
                int regs[4] = { 0 };
                __cpuidex(regs, static_cast<int>(leaf), static_cast<int>(subleaf));
                a = static_cast<u32>(regs[0]);
                b = static_cast<u32>(regs[1]);
                c = static_cast<u32>(regs[2]);
                d = static_cast<u32>(regs[3]);
            #else
                __cpuid_count(leaf, subleaf, a, b, c, d);
            #endif  
        #else
            VMAWARE_UNUSED(leaf);
            VMAWARE_UNUSED(subleaf);
            VMAWARE_UNUSED(a);
            VMAWARE_UNUSED(b);
            VMAWARE_UNUSED(c);
            VMAWARE_UNUSED(d);
        #endif
        }

        /* Cross-platform wrapper for linux and MSVC cpuid */
        static void cpuid(u32& a, u32& b, u32& c, u32& d, const u32 a_leaf, const u32 c_leaf = 0xFF) noexcept {
        #if (VMAWARE_X86)
            /* May be unmodified for older 32-bit processors, clearing just in case */
            a = 0;
            b = 0;
            c = 0;
            d = 0;

            cpuid_count(a_leaf, c_leaf, a, b, c, d);
        #else
            VMAWARE_UNUSED(a);
            VMAWARE_UNUSED(b);
            VMAWARE_UNUSED(c);
            VMAWARE_UNUSED(d);
            VMAWARE_UNUSED(a_leaf);
            VMAWARE_UNUSED(c_leaf);
        #endif
        }

        /* Same as above but for array type parameters (MSVC specific) */
        static void cpuid(i32 x[4], const u32 a_leaf, const u32 c_leaf = 0xFF) noexcept {
        #if (VMAWARE_X86)
            /* May be unmodified for older 32-bit processors, clearing just in case */
            x[0] = 0;
            x[1] = 0;
            x[2] = 0;
            x[3] = 0;

            u32 a = 0u, b = 0u, c = 0u, d = 0u;
            cpuid_count(a_leaf, c_leaf, a, b, c, d);

            x[0] = static_cast<i32>(a);
            x[1] = static_cast<i32>(b);
            x[2] = static_cast<i32>(c);
            x[3] = static_cast<i32>(d);
        #else
            VMAWARE_UNUSED(x);
            VMAWARE_UNUSED(a_leaf);
            VMAWARE_UNUSED(c_leaf);
        #endif
        }

        [[nodiscard]] static bool is_leaf_supported(const u32 p_leaf) {
        #if (VMAWARE_APPLE || !VMAWARE_X86)
            return false;
        #else
            u32 eax = 0, unused = 0;
            if (p_leaf < cpu::leaf::hypervisor) {
                cpu::cpuid(eax, unused, unused, unused, cpu::leaf::basic_info);
                return p_leaf <= eax;
            }
            else if (p_leaf < cpu::leaf::func_ext) {
                cpu::cpuid(eax, unused, unused, unused, cpu::leaf::hypervisor);
                return p_leaf <= eax;
            }
            else if (p_leaf < 0xC0000000) {
                cpu::cpuid(eax, unused, unused, unused, cpu::leaf::func_ext);
                return p_leaf <= eax;
            }
            return false;
        #endif
        }

        [[nodiscard]] static bool is_amd() noexcept {
            constexpr u32 authentic_amd_ecx = 0x444d4163; /* "cAMD" */
            constexpr u32 amdisbetter_ecx = 0x21726574; /* "ter!" */

            u32 unused = 0;
            u32 ecx = 0;
            cpuid(unused, unused, ecx, unused, cpu::leaf::basic_info);

            return ecx == authentic_amd_ecx || ecx == amdisbetter_ecx;
        }

        [[nodiscard]] static bool is_intel() noexcept {
            constexpr u32 intel_ecx1 = 0x6c65746e; /* "ntel" */
            constexpr u32 intel_ecx2 = 0x6c65746f; /* "otel", this is because some Intel CPUs have a rare manufacturer string of "GenuineIotel" */

            u32 unused = 0;
            u32 ecx = 0;
            cpuid(unused, unused, ecx, unused, cpu::leaf::basic_info);

            return ((ecx == intel_ecx1) || (ecx == intel_ecx2));
        }

        [[nodiscard]] static const char* get_brand() {
        #if (!VMAWARE_X86 || VMAWARE_APPLE)
            return "Unknown";
        #else
            static char brand_cache[49] = { 0 };
            if (brand_cache[0] != '\0') {
                return brand_cache;
            }

            if (!cpu::is_leaf_supported(cpu::leaf::brand3)) {
                return "Unknown";
            }

            u32 regs[12] = { 0 };
            cpu::cpuid(regs[0], regs[1], regs[2], regs[3], cpu::leaf::brand1);
            cpu::cpuid(regs[4], regs[5], regs[6], regs[7], cpu::leaf::brand2);
            cpu::cpuid(regs[8], regs[9], regs[10], regs[11], cpu::leaf::brand3);

            char buffer[49];
            std::memcpy(buffer, regs, sizeof(regs));
            buffer[48] = '\0';

            const char* start_ptr = string::ltrim(buffer);
            str_copy(brand_cache, start_ptr);
            vma_debug("CPU: ", brand_cache);

            return brand_cache;
        #endif
        }

        [[nodiscard]] static const char* cpu_manufacturer(const u32 leaf_id) noexcept {
            static char leaf_40000000[13] = { '\0' };
            static char leaf_40000100[13] = { '\0' };
            static bool init_40000000 = false;
            static bool init_40000100 = false;

            char* target = nullptr;
            bool* is_cached = nullptr;

            switch (leaf_id) {
            case cpu::leaf::hypervisor:
                target = leaf_40000000;
                is_cached = &init_40000000;
                break;
            case cpu::leaf::hv_enlightenment:
                target = leaf_40000100;
                is_cached = &init_40000100;
                break;
            default:
                /* VMAWARE_ASSUME(0); */
                return "";
            }

            if (target == nullptr || is_cached == nullptr) {
                return "";
            }

            if (*is_cached) {
                return target;
            }

            u32 eax = 0, ebx = 0, ecx = 0, edx = 0;
            cpu::cpuid(eax, ebx, ecx, edx, leaf_id);

            *is_cached = true;

            if (ebx == 0 && ecx == 0 && edx == 0) {
                target[0] = '\0';
                return target;
            }

            /* Hypervisor vendor leaves return ASCII characters sequentially in EBX, ECX, EDX */
            const u32 regs[3] = { ebx, ecx, edx };

            std::memcpy(target, regs, sizeof(regs));
            target[12] = '\0';

            return target;
        }

        struct stepping_struct {
            u8 model;
            u8 family;
            u8 extmodel;
        };

        static stepping_struct fetch_steppings() noexcept {
            struct stepping_struct steps {};

            u32 unused = 0;
            u32 eax = 0;

            cpu::cpuid(eax, unused, unused, unused, cpu::leaf::features);
            VMAWARE_UNUSED(unused);

            steps.model = ((eax >> 4) & 0b1111);
            steps.family = ((eax >> 8) & 0b1111);
            steps.extmodel = ((eax >> 16) & 0b1111);

            return steps;
        }

        /* Check if the CPU is an intel celeron */
        static bool is_celeron(const stepping_struct steps) noexcept {
            if (!cpu::is_intel()) {
                return false;
            }

            constexpr u8 celeron_model = 0xA;
            constexpr u8 celeron_family = 0x6;
            constexpr u8 celeron_extmodel = 0x2;

            return (
                steps.model == celeron_model &&
                steps.family == celeron_family &&
                steps.extmodel == celeron_extmodel
            );
        }

        struct model_struct {
            bool found;
            bool is_xeon;
            bool is_i_series;
            bool is_ryzen;
            const char* string;
        };

        [[nodiscard]] static model_struct get_model() {
            const char* brand = get_brand();

            model_struct result { false, false, false, false, {} };

            if (!brand) {
                return result;
            }

            if (cpu::is_intel()) {
                /* Ultra */
                if (string::find(brand, "Ultra") &&
                    strpbrk(brand, "0123456789")) {
                    result.found = true;
                    result.string = brand;
                    return result;
                }

                /* I-series */
                if (strchr(brand, 'i') &&
                    strchr(brand, '-') &&
                    strpbrk(brand, "0123456789")) {
                    result.found = true;
                    result.is_i_series = true;
                    result.string = brand;
                    return result;
                }

                /* Xeon */
                if (strpbrk(brand, "DEW") &&
                    strchr(brand, '-') &&
                    strpbrk(brand, "0123456789")) {
                    result.found = true;
                    result.is_xeon = true;
                    result.string = brand;
                    return result;
                }
            }
            else if (cpu::is_amd()) {
                if (string::find(brand, "AMD Ryzen")) {
                    result.found = true;
                    result.is_ryzen = true;
                    result.string = brand;
                    return result;
                }
            }

            return result;
        }

        [[nodiscard]] static bool vmid_template(const u32 p_leaf) {
            const char* brand = cpu_manufacturer(p_leaf);

            if (!brand || brand[0] == '\0') {
                return false;
            }

            if (std::memcmp(brand, "Microsoft Hv", 12) == 0) {
                /*
                 * A Hyper-V host (root partition) is not itself a guest VM, and a QEMU/KVM guest
                 * running with Hyper-V enlightenments is already attributed to QEMU_KVM_HYPERV by
                 * hyper_x(). In neither case should the "Microsoft Hv" vendor string be taken to
                 * mean the guest is genuine Microsoft Hyper-V.
                 */
                if (util::hyper_x() == HYPERV_HOST) {
                    return false;
                }
                return core::add(brand_enum::HYPERV);
            }

            if (util::find(brand, 12, "KVM")) {
                return core::add(brand_enum::KVM);
            }

            struct brand_entry {
                char sig[13];
                brand_enum id;
            };

            static const brand_entry brand_table[] = {
                {"VMwareVMware",   brand_enum::VMWARE},
                {"VBoxVBoxVBox",   brand_enum::VBOX},
                {"TCGTCGTCGTCG",   brand_enum::QEMU},
                {"XenVMMXenVMM",   brand_enum::XEN},
                {"Linux KVM Hv",   brand_enum::KVM_HYPERV},
                {" prl hyperv ",   brand_enum::PARALLELS},
                {" lrpepyh  vr",   brand_enum::PARALLELS},
                {"bhyve bhyve ",   brand_enum::BHYVE},
                {"BHyVE BHyVE ",   brand_enum::BHYVE},
                {"ACRNACRNACRN",   brand_enum::ACRN},
                {" QNXQVMBSQG ",   brand_enum::QNX},
                {"___ NVMM ___",   brand_enum::NVMM},
                {"OpenBSDVMM58",   brand_enum::BSD_VMM},
                {"HAXMHAXMHAXM",   brand_enum::INTEL_HAXM},
                {"UnisysSpar64",   brand_enum::UNISYS},
                {"SRESRESRESRE",   brand_enum::LMHS},
                {"Jailhouse\0\0\0", brand_enum::JAILHOUSE},
                {"EVMMEVMMEVMM",   brand_enum::INTEL_KGT},
                {"Barevisor!\0\0", brand_enum::BAREVISOR},
                {"MiniVisor\0\0\0", brand_enum::MINIVISOR},
                {"IntelTDX    ",   brand_enum::INTEL_TDX},
                {"LKVMLKVMLKVM",   brand_enum::LKVM},
                {"Neko Project",   brand_enum::NEKO_PROJECT},
                {"NoirVisor ZT",   brand_enum::NOIRVISOR},
                {"Compaq FX!32",   brand_enum::COMPAQ},
                {"Insignia 586",   brand_enum::INSIGNIA},
                {"ConnectixCPU",   brand_enum::CONNECTIX}
            };

            for (const auto& entry : brand_table) {
                if (std::memcmp(brand, entry.sig, 12) == 0) {
                    return core::add(entry.id);
                }
            }

            if (util::find(brand, 12, "QXNQSBMV")) {
                return core::add(brand_enum::QNX);
            }

            if (util::find(brand, 12, "Apple VZ")) {
                return core::add(brand_enum::APPLE_VZ);
            }

            if (util::find(brand, 12, "PpyH")) {
                return core::add(brand_enum::HYPERPLATFORM);
            }

            return false;
        } 
    };

    template <std::size_t N>
    static inline void str_copy(char(&dest)[N], const char* VMAWARE_RESTRICT src) noexcept {
        static_assert(N > 0, "VMAware: Destination buffer must have non-zero size");

        if (!src) {
            dest[0] = '\0';
            return;
        }

        std::size_t copy_len = 0;
        while (copy_len < (N - 1) && src[copy_len] != '\0') {
            dest[copy_len] = src[copy_len];
            ++copy_len;
        }
        dest[copy_len] = '\0';
    }

#if (VMAWARE_WINDOWS)
    /* Timing attacks helper functionalities */
    #if (VMAWARE_X86)
    struct timer {
    #if (VMAWARE_X86_64)
        using timer_tick_t = u64;
    #else
        using timer_tick_t = u32;
    #endif

    #if (VMAWARE_MSVC)
        #pragma warning(push)
        #pragma warning(disable: 4324) 
    #endif
        /* Align to prevent false sharing when triggering hypervisor exits with the intentional data race condition */
        struct alignas(64) cache_state {
            alignas(64) volatile timer_tick_t counter { 0 };
            alignas(64) std::atomic<bool> start_test{ false };
            alignas(64) std::atomic<bool> test_done{ false };
        };
    #if (VMAWARE_MSVC)
        #pragma warning(pop)
    #endif

        #define VMAWARE_STR2(x) #x
        #define VMAWARE_STR(x) VMAWARE_STR2(x)

        struct config {
            enum class serialize_mode : u8 {
                serialize_insn = 0,
                lfence = 1,
                mfence = 2
            };

            struct serialize_insn_tag {};
            struct lfence_tag {};
            struct mfence_tag {};

            static VMAWARE_FORCE_INLINE void emit_barrier(serialize_insn_tag) noexcept {
                engine::cpu_serialize_insn();
            }

            static VMAWARE_FORCE_INLINE void emit_barrier(lfence_tag) noexcept {
                _mm_lfence(); _mm_lfence(); _mm_lfence(); _mm_lfence();
                _mm_lfence(); _mm_lfence(); _mm_lfence(); _mm_lfence();
            }

            static VMAWARE_FORCE_INLINE void emit_barrier(mfence_tag) noexcept {
                _mm_mfence();
                _mm_mfence();
            }

            [[nodiscard]] static inline serialize_mode detect_serialize_mode(bool& has_sse2) noexcept {
                /* Note that should be instructions that DO NOT VMEXIT */
                u32 eax = 0, ebx = 0, ecx = 0, edx = 0;

                cpu::cpuid(eax, ebx, ecx, edx, 0x00000000, 0);
                const u32 max_basic_leaf = eax;

                has_sse2 = false;
                if (max_basic_leaf >= 0x00000001) {
                    cpu::cpuid(eax, ebx, ecx, edx, 0x00000001, 0);
                    has_sse2 = (edx & (1u << 26)) != 0;
                }

                /* SERIALIZE requires Intel Alder Lake / Sapphire Rapids+ (CPUID.07H.0:EDX[14]) */
                if (cpu::is_intel() && max_basic_leaf >= 0x00000007) {
                    cpu::cpuid(eax, ebx, ecx, edx, 0x00000007, 0);
                    if (edx & (1u << 14)) {
                        return serialize_mode::serialize_insn;
                    }
                }

                /* Intel without SERIALIZE: LFENCE is always execution-serializing in hardware */
                if (cpu::is_intel()) {
                    return serialize_mode::lfence;
                }

                /* AMD: LFENCE is guaranteed dispatch-serializing only if LFenceAlwaysSerializing (Fn8000_0021_EAX[2]) is set (Zen 3+) */
                if (cpu::is_amd()) {
                    cpu::cpuid(eax, ebx, ecx, edx, 0x80000000, 0);
                    if (eax >= 0x80000021) {
                        cpu::cpuid(eax, ebx, ecx, edx, 0x80000021, 0);
                        if (eax & (1u << 2)) {
                            return serialize_mode::lfence;
                        }
                    }
                }

                /* Fallback for older AMD (FX/Family 15h, Zen 1/2) & unknown vendors: MFENCE is unconditionally serializing */
                return serialize_mode::mfence;
            }

            [[nodiscard]] static VMAWARE_CONSTEXPR u32 get_seed() noexcept {
                constexpr char s[] = __DATE__ " " __TIME__ " " __FILE__ " " VMAWARE_STR(__LINE__);
                u32 h = 2166136261u;
                for (const char c : s) {
                    if (!c) {
                        break;
                    }
                    h ^= static_cast<unsigned char>(c);
                    h *= 16777619u;
                }
                return h;
            }

            [[nodiscard]] static constexpr std::size_t clamp_c11(const size_t val, const size_t min_val, const size_t max_val) noexcept {
                return (val < min_val) ? min_val : ((val > max_val) ? max_val : val);
            }

            [[nodiscard]] static std::size_t generate_batch_size(const u32 ct_seed) {
                /*
                 * Important so that hypervisor can't predict how many samples we will collect
                 * stack-only / ASLR-derived component (no APIs, no interceptable instructions by hypervisors)
                 */
                u64 seed = 0;
                seed ^= static_cast<u64>(ct_seed);

                u64 local1 = 0;
                u64 local2 = 0;
                u64 local3 = 0;

                seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&seed));
                seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&local1)) << 1;
                seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&local2)) << 2;
                seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&local3)) << 3;

                /* SplitMix64 / MurmurHash3 avalanche mixer */
                seed ^= seed >> 33;
                seed *= 0xff51afd7ed558ccdULL;
                seed ^= seed >> 33;
                seed *= 0xc4ceb9fe1a85ec53ULL;
                seed ^= seed >> 33;

                std::seed_seq seq{
                    static_cast<u32>(seed),
                    static_cast<u32>(seed >> 32),
                    static_cast<u32>((seed ^ (seed >> 32)) ^ 0x9e3779b9u),
                    ct_seed
                };

                std::mt19937 gen(seq);
                return static_cast<std::size_t>(std::uniform_int_distribution<u32>(500, 1000)(gen));
            }
        };

        struct scheduler {         
            /*
              - Golden Rules (must happen ALWAYS; if they don't happen the check should be aborted):
              - 1. The check needs AT LEAST two different physical cores, so if one single core is detected, returns {}
              - 2. The counter thread should always be in the middle available physical CPU when there's more than 2 cores, and in core 2 (1-indexed) when there's 2 cores
              - 3. The counter thread and the measurement thread can NEVER be in the same physical core (SMT siblings strictly excluded).

              - Silver Rules (in order of priority):
              - 1. Same NUMA Node (+1000) & Same L3 Cache / CCD domain (+500) to ensure minimal interconnect & MESI invalidation latency.
              - 2. Prioritize higher-performance pipelines (P-cores) over efficiency-oriented pipelines (E-cores) (+800) for dedicated L2 cache pipelines.
              - 3. Reject (or heavily penalize) candidate cores that share an L2 cache cluster with the counter thread (targeting Intel E-core cluster bottlenecks).
              - 4. Prioritize cores with matching efficiency classes (+100) to align DVFS frequency scaling domains.
              - 5. Prefer Primary SMT thread (+20) over secondary hyperthread siblings.
              - 6. Apply a minor index-distance penalty (-1 per logical distance) to select the closest neighbor on the ring bus.
              - 7. Penalize edge logical cores and Physical Core 0 (-50) to avoid OS interrupt and DPC scheduler noise.
            */
            [[nodiscard]] static GROUP_AFFINITY get_mask(const bool measurement) {
                const HANDLE current_process = reinterpret_cast<HANDLE>(-1LL);
                const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);

                GROUP_AFFINITY active_group_aff{};

                if (GetThreadGroupAffinity(current_thread, &active_group_aff) && active_group_aff.Mask) {}
                else {
                    DWORD_PTR proc_mask = 0;
                    DWORD_PTR sys_mask = 0;
                    if (GetProcessAffinityMask(current_process, &proc_mask, &sys_mask) && proc_mask) {
                        active_group_aff.Mask = static_cast<KAFFINITY>(proc_mask);
                        active_group_aff.Group = 0;
                    }
                    else {
                        return {};
                    }
                }

                /* Ensure target group has at least 2 active CPUs */
                if (util::popcount(static_cast<u64>(active_group_aff.Mask)) < 2) {
                    const WORD group_count = GetActiveProcessorCount(0) ? GetActiveProcessorGroupCount() : 0;
                    for (WORD g = 0; g < group_count; ++g) {
                        const DWORD c = GetActiveProcessorCount(g);
                        if (c >= 2) {
                            active_group_aff.Group = g;

                            constexpr u32 mask_bits = static_cast<u32>(sizeof(KAFFINITY) * 8);
                            if (c >= mask_bits) {
                                active_group_aff.Mask = ~static_cast<KAFFINITY>(0);
                            }
                            else {
                                active_group_aff.Mask = (static_cast<KAFFINITY>(1) << c) - static_cast<KAFFINITY>(1);
                            }
                            break;
                        }
                    }
                }

                const WORD target_group = active_group_aff.Group;
                const KAFFINITY target_mask = active_group_aff.Mask;

                DWORD len = 0;
                std::ignore = GetLogicalProcessorInformationEx(RelationAll, nullptr, &len);
                if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || len == 0) {
                    return {};
                }

                u8* raw_topo_buffer = static_cast<u8*>(malloc(len));
                if (raw_topo_buffer == nullptr) {
                    return {};
                }

                PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX topo_ptr =
                    reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(raw_topo_buffer);

                if (!GetLogicalProcessorInformationEx(RelationAll, topo_ptr, &len)) {
                    free(raw_topo_buffer);
                    return {};
                }

                struct group_cpu {
                    DWORD logical_id = 0xFFFFFFFFu;
                    DWORD core_id = 0xFFFFFFFFu;
                    DWORD numa_node = 0xFFFFFFFFu;
                    DWORD l2_cache_id = 0xFFFFFFFFu;
                    DWORD l3_cache_id = 0xFFFFFFFFu;
                    BYTE  efficiency_class = 0;
                    bool  is_primary_smt = false;
                    bool  is_p_core = true;
                };

                group_cpu group_cpus[64]{};
                DWORD idxs[64]{};
                DWORD active_cpu_count = 0;

                for (DWORD i = 0; i < 64; ++i) {
                    if (target_mask & (1ull << i)) {
                        group_cpus[i].logical_id = i;
                        idxs[active_cpu_count++] = i;
                    }
                }

                if (active_cpu_count < 2) {
                    free(raw_topo_buffer);
                    return {};
                }

                DWORD core_count = 0;
                DWORD cache_count = 0;
                size_t offset = 0;

                while (offset + sizeof(LOGICAL_PROCESSOR_RELATIONSHIP) + sizeof(DWORD) <= len) {
                    auto* ptr = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(
                        raw_topo_buffer + offset
                        );

                    if (ptr->Size == 0 || offset + ptr->Size > len) {
                        break;
                    }

                    switch (ptr->Relationship) {
                    case RelationProcessorCore: {
                        const DWORD core_id = core_count++;
                        const BYTE efficiency = ptr->Processor.EfficiencyClass;
                        const WORD g_count = (ptr->Processor.GroupCount > 0) ? ptr->Processor.GroupCount : 1;

                        for (DWORD g = 0; g < g_count; ++g) {
                            if (ptr->Processor.GroupMask[g].Group == target_group) {
                                const KAFFINITY mask = ptr->Processor.GroupMask[g].Mask;
                                bool first_smt = true;
                                for (DWORD bit = 0; bit < 64; ++bit) {
                                    if (mask & (1ull << bit)) {
                                        if (group_cpus[bit].logical_id != 0xFFFFFFFFu) {
                                            group_cpus[bit].core_id = core_id;
                                            group_cpus[bit].efficiency_class = efficiency;
                                            group_cpus[bit].is_primary_smt = first_smt;
                                            first_smt = false;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }

                    case RelationNumaNode: {
                        const DWORD node_id = ptr->NumaNode.NodeNumber;
                        const WORD g_count = (ptr->NumaNode.GroupCount > 0) ? ptr->NumaNode.GroupCount : 1;
                        for (WORD g = 0; g < g_count; ++g) {
                            const GROUP_AFFINITY& g_aff = (ptr->NumaNode.GroupCount > 1)
                                ? ptr->NumaNode.GroupMasks[g]
                                : ptr->NumaNode.GroupMask;

                            if (g_aff.Group == target_group) {
                                const KAFFINITY mask = g_aff.Mask;
                                for (DWORD bit = 0; bit < 64; ++bit) {
                                    if (mask & (1ull << bit)) {
                                        if (group_cpus[bit].logical_id != 0xFFFFFFFFu) {
                                            group_cpus[bit].numa_node = node_id;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }

                    case RelationCache: {
                        const WORD group_count_cache = (ptr->Cache.GroupCount > 0) ? ptr->Cache.GroupCount : 1;
                        const DWORD cache_id = cache_count++;

                        for (WORD g = 0; g < group_count_cache; ++g) {
                            const GROUP_AFFINITY& g_aff = (ptr->Cache.GroupCount > 1)
                                ? ptr->Cache.GroupMasks[g]
                                : ptr->Cache.GroupMask;

                            if (g_aff.Group == target_group) {
                                const KAFFINITY mask = g_aff.Mask;
                                for (DWORD bit = 0; bit < 64; ++bit) {
                                    if (mask & (1ull << bit)) {
                                        if (group_cpus[bit].logical_id != 0xFFFFFFFFu) {
                                            if (ptr->Cache.Level == 2 &&
                                                (ptr->Cache.Type == CacheUnified || ptr->Cache.Type == CacheData)) {
                                                group_cpus[bit].l2_cache_id = cache_id;
                                            }
                                            else if (ptr->Cache.Level == 3 &&
                                                (ptr->Cache.Type == CacheUnified || ptr->Cache.Type == CacheData)) {
                                                group_cpus[bit].l3_cache_id = cache_id;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    }

                    default:
                        break;
                    }

                    offset += ptr->Size;
                }

                free(raw_topo_buffer);
                raw_topo_buffer = nullptr;

                /* Golden Rule 1: At least two physical cores must exist */
                DWORD unique_cores[64]{};
                DWORD core_to_primary_logical[64]{};
                DWORD unique_cores_count = 0;

                for (DWORD i = 0; i < active_cpu_count; ++i) {
                    const DWORD log = idxs[i];
                    const DWORD core = group_cpus[log].core_id;

                    if (core == 0xFFFFFFFFu) {
                        return {};
                    }

                    bool already_seen = false;
                    for (DWORD u = 0; u < unique_cores_count; ++u) {
                        if (unique_cores[u] == core) {
                            already_seen = true;
                            break;
                        }
                    }

                    if (!already_seen) {
                        unique_cores[unique_cores_count] = core;

                        DWORD rep_log = log;
                        for (DWORD j = 0; j < active_cpu_count; ++j) {
                            const DWORD cand_log = idxs[j];
                            if (group_cpus[cand_log].core_id == core && group_cpus[cand_log].is_primary_smt) {
                                rep_log = cand_log;
                                break;
                            }
                        }

                        core_to_primary_logical[unique_cores_count] = rep_log;
                        unique_cores_count++;
                    }
                }

                if (unique_cores_count < 2) {
                    return {};
                }

                /* Stack-based core-thread and L2 sharing tracking */
                u8 core_thread_count[64]{};
                for (DWORD i = 0; i < active_cpu_count; ++i) {
                    const DWORD core = group_cpus[idxs[i]].core_id;
                    for (DWORD u = 0; u < unique_cores_count; ++u) {
                        if (unique_cores[u] == core) {
                            core_thread_count[u]++;
                            break;
                        }
                    }
                }

                u8 l2_sharing[64]{};
                for (DWORD u = 0; u < unique_cores_count; ++u) {
                    const DWORD l2_u = group_cpus[core_to_primary_logical[u]].l2_cache_id;
                    if (l2_u == 0xFFFFFFFFu) continue;
                    for (DWORD v = 0; v < unique_cores_count; ++v) {
                        if (group_cpus[core_to_primary_logical[v]].l2_cache_id == l2_u) {
                            l2_sharing[u]++;
                        }
                    }
                }

                BYTE min_eff = 0xFF;
                BYTE max_eff = 0;
                for (DWORD i = 0; i < active_cpu_count; ++i) {
                    const BYTE eff = group_cpus[idxs[i]].efficiency_class;
                    if (eff < min_eff) min_eff = eff;
                    if (eff > max_eff) max_eff = eff;
                }
                const bool has_eff_diff = (max_eff > min_eff);

                bool has_l2_cluster_diff = false;
                for (DWORD u = 0; u < unique_cores_count; ++u) {
                    if (l2_sharing[u] > 1) {
                        has_l2_cluster_diff = true;
                        break;
                    }
                }

                bool has_smt_diff = false;
                for (DWORD u = 1; u < unique_cores_count; ++u) {
                    if (core_thread_count[u] != core_thread_count[0]) {
                        has_smt_diff = true;
                        break;
                    }
                }

                const bool has_heterogeneous_cores = has_eff_diff || has_l2_cluster_diff || has_smt_diff;

                /* to be immune to inverted EfficiencyClass and cluster sharing */
                if (has_heterogeneous_cores) {
                    int eff_votes[256]{};
                    for (DWORD u = 0; u < unique_cores_count; ++u) {
                        const DWORD rep_log = core_to_primary_logical[u];
                        const BYTE eff = group_cpus[rep_log].efficiency_class;

                        if (group_cpus[rep_log].l2_cache_id != 0xFFFFFFFFu && l2_sharing[u] == 1) {
                            eff_votes[eff] += 10;
                        }
                        if (core_thread_count[u] > 1) {
                            eff_votes[eff] += 10;
                        }
                    }

                    BYTE best_eff = max_eff;
                    int max_vote = -1;
                    if (has_eff_diff) {
                        for (DWORD u = 0; u < unique_cores_count; ++u) {
                            const BYTE eff = group_cpus[core_to_primary_logical[u]].efficiency_class;
                            if (eff_votes[eff] > max_vote) {
                                max_vote = eff_votes[eff];
                                best_eff = eff;
                            }
                        }
                    }

                    for (DWORD u = 0; u < unique_cores_count; ++u) {
                        const DWORD rep_log = core_to_primary_logical[u];
                        const DWORD core = unique_cores[u];
                        bool is_p = true;

                        if (has_eff_diff && max_vote > 0) {
                            is_p = (group_cpus[rep_log].efficiency_class == best_eff);
                        }
                        else if (has_l2_cluster_diff && group_cpus[rep_log].l2_cache_id != 0xFFFFFFFFu) {
                            is_p = (l2_sharing[u] == 1);
                        }
                        else if (has_smt_diff) {
                            is_p = (core_thread_count[u] > 1);
                        }

                        for (DWORD i = 0; i < active_cpu_count; ++i) {
                            if (group_cpus[idxs[i]].core_id == core) {
                                group_cpus[idxs[i]].is_p_core = is_p;
                            }
                        }
                    }
                }

                /* Filter cores belonging to performance tier */
                DWORD perf_core_to_primary_logical[64]{};
                DWORD perf_cores_count = 0;

                for (DWORD u = 0; u < unique_cores_count; ++u) {
                    const DWORD log = core_to_primary_logical[u];
                    if (!has_heterogeneous_cores || group_cpus[log].is_p_core) {
                        perf_core_to_primary_logical[perf_cores_count++] = log;
                    }
                }

                /* Golden Rule 2: Counter thread in middle physical core when > 2 cores, core 2 when 2 cores */
                const bool use_perf_pool = (perf_cores_count >= 2);
                const DWORD pool_count = use_perf_pool ? perf_cores_count : unique_cores_count;
                const DWORD* pool_to_logical = use_perf_pool ? perf_core_to_primary_logical : core_to_primary_logical;

                const DWORD counter_pos = (pool_count == 2) ? 1u : (pool_count / 2u);
                const DWORD counter_logical = pool_to_logical[counter_pos];
                const auto& counter_cpu = group_cpus[counter_logical];

                if (counter_cpu.core_id == 0xFFFFFFFFu) {
                    return {};
                }

                if (!measurement) {
                    GROUP_AFFINITY aff{};
                    aff.Group = target_group;
                    aff.Mask = static_cast<KAFFINITY>(1ull << counter_logical);
                    return aff;
                }

                const DWORD core0_id = unique_cores[0];
                const DWORD first_idx = idxs[0];
                const DWORD last_idx = idxs[active_cpu_count - 1];

                /* Check if candidate cores exist outside the counter thread's L2 cache cluster */
                bool has_distinct_l2_candidates = false;
                if (counter_cpu.l2_cache_id != 0xFFFFFFFFu) {
                    for (DWORD i = 0; i < active_cpu_count; ++i) {
                        const DWORD log = idxs[i];
                        if (log == counter_logical) continue;
                        const auto& cand = group_cpus[log];
                        if (cand.core_id == counter_cpu.core_id) continue;
                        if (cand.l2_cache_id == 0xFFFFFFFFu || cand.l2_cache_id != counter_cpu.l2_cache_id) {
                            has_distinct_l2_candidates = true;
                            break;
                        }
                    }
                }

                struct candidate_entry {
                    DWORD logical = 0xFFFFFFFFu;
                    int score = 0;
                };

                candidate_entry candidates[64]{};
                DWORD candidate_count = 0;

                for (DWORD i = 0; i < active_cpu_count; ++i) {
                    const DWORD logical = idxs[i];
                    if (logical == counter_logical) {
                        continue;
                    }

                    const auto& cand_cpu = group_cpus[logical];

                    /* Golden Rule 3: Never share physical core with counter thread */
                    if (cand_cpu.core_id == counter_cpu.core_id) {
                        continue;
                    }

                    /* Silver Rule 3: Reject candidate cores sharing an L2 cache cluster when distinct L2s exist */
                    if (has_distinct_l2_candidates && cand_cpu.l2_cache_id != 0xFFFFFFFFu && cand_cpu.l2_cache_id == counter_cpu.l2_cache_id) {
                        continue;
                    }

                    int score = 0;

                    /* Silver Rule 1: Same NUMA Node alignment (+1000) */
                    if (cand_cpu.numa_node != 0xFFFFFFFFu && cand_cpu.numa_node == counter_cpu.numa_node) {
                        score += 1000;
                    }

                    /* Silver Rule 1: Same L3 Cache Slice / CCD Domain (+500) */
                    if (cand_cpu.l3_cache_id != 0xFFFFFFFFu && cand_cpu.l3_cache_id == counter_cpu.l3_cache_id) {
                        score += 500;
                    }

                    /* Silver Rule 2: Performance Core priority over Efficiency Core (+800) */
                    if (has_heterogeneous_cores && cand_cpu.is_p_core) {
                        score += 800;
                    }

                    /* Silver Rule 3: Deduct points (-800) if shared L2 could not be rejected (fallback systems) */
                    if (cand_cpu.l2_cache_id != 0xFFFFFFFFu && cand_cpu.l2_cache_id == counter_cpu.l2_cache_id) {
                        score -= 800;
                    }

                    /* Silver Rule 4: Matching Efficiency Class / DVFS Domain alignment (+100) */
                    if (cand_cpu.efficiency_class == counter_cpu.efficiency_class) {
                        score += 100;
                    }

                    /* Silver Rule 5: Primary SMT Thread Bonus (+20) */
                    if (cand_cpu.is_primary_smt) {
                        score += 20;
                    }

                    /* Silver Rule 6: Ring Bus logical distance penalty (-1 per distance) */
                    const int dist = static_cast<int>(logical) - static_cast<int>(counter_logical);
                    score -= (dist < 0 ? -dist : dist);

                    /* Silver Rule 7: Edge logical cores & Physical Core 0 Interrupt/DPC noise penalty (-50) */
                    if (logical == first_idx || logical == last_idx || cand_cpu.core_id == core0_id) {
                        score -= 50;
                    }

                    candidates[candidate_count].logical = logical;
                    candidates[candidate_count].score = score;
                    candidate_count++;
                }

                if (candidate_count == 0) {
                    return {};
                }

                for (DWORD i = 0; i < candidate_count - 1; ++i) {
                    for (DWORD j = i + 1; j < candidate_count; ++j) {
                        if (candidates[j].score > candidates[i].score) {
                            const auto tmp = candidates[i];
                            candidates[i] = candidates[j];
                            candidates[j] = tmp;
                        }
                    }
                }

                DWORD best_logical = candidates[0].logical;

                if (candidate_count > 1) {
                    const DWORD probe_count = (candidate_count < 4) ? candidate_count : 4;

                    alignas(64) struct {
                        volatile u64 counter{ 0 };
                        std::atomic<bool> start{ false };
                        std::atomic<bool> done{ false };
                    } calibration_state;

                    GROUP_AFFINITY calib_counter_aff{};
                    calib_counter_aff.Group = target_group;
                    calib_counter_aff.Mask = static_cast<KAFFINITY>(1ull << counter_logical);

                    std::thread calibration_thread([&]() noexcept {
                        SetThreadGroupAffinity(current_thread, &calib_counter_aff, nullptr);
                        SetThreadPriority(current_thread, THREAD_PRIORITY_HIGHEST);
                        SetThreadPriorityBoost(current_thread, TRUE);

                        while (!calibration_state.start.load(std::memory_order_acquire)) {}

                        u64 local_c = 0;
                        while (!calibration_state.done.load(std::memory_order_relaxed)) {
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                            local_c++; calibration_state.counter = local_c;
                        }
                    });

                    calibration_state.start.store(true, std::memory_order_release);

                    GROUP_AFFINITY orig_thread_aff{};
                    GetThreadGroupAffinity(current_thread, &orig_thread_aff);
                    if (!orig_thread_aff.Mask) {
                        orig_thread_aff = active_group_aff;
                    }

                    u64 best_metric = (std::numeric_limits<u64>::max)();
                    volatile const u64* const c_ptr = &calibration_state.counter;

                    for (DWORD c = 0; c < probe_count; ++c) {
                        const DWORD cand_logical = candidates[c].logical;
                        GROUP_AFFINITY cand_aff{};
                        cand_aff.Group = target_group;
                        cand_aff.Mask = static_cast<KAFFINITY>(1ull << cand_logical);
                        SetThreadGroupAffinity(current_thread, &cand_aff, nullptr);

                        u64 min_d = (std::numeric_limits<u64>::max)();
                        u64 max_d = 0;
                        size_t samples = 0;

                        for (int p = 0; p < 32; ++p) {
                            u64 sync = *c_ptr;
                            size_t spins = 0;
                            while (*c_ptr == sync && ++spins < 1000000);
                            sync = *c_ptr;
                            spins = 0;
                            while (*c_ptr == sync && ++spins < 1000000);

                            u64 t0 = *c_ptr;
                            std::atomic_signal_fence(std::memory_order_acq_rel);
                            _mm_lfence();
                            std::atomic_signal_fence(std::memory_order_acq_rel);
                            u64 t1 = *c_ptr;

                            if (t1 > t0) {
                                const u64 d = t1 - t0;
                                if (d < min_d) min_d = d;
                                if (d > max_d) max_d = d;
                                samples++;
                            }
                        }

                        if (samples >= 16) {
                            const u64 jitter = max_d - min_d;
                            const u64 metric = jitter + min_d;
                            if (metric < best_metric) {
                                best_metric = metric;
                                best_logical = cand_logical;
                            }
                        }
                    }

                    calibration_state.done.store(true, std::memory_order_release);
                    calibration_thread.join();

                    SetThreadGroupAffinity(current_thread, &orig_thread_aff, nullptr);
                }

                vma_debug("TIMER: Measurement thread -> CPU ", best_logical, " | Counter thread -> CPU ", counter_logical);

                GROUP_AFFINITY aff{};
                aff.Group = target_group;
                aff.Mask = static_cast<KAFFINITY>(1ull << best_logical);
                return aff;
            }
        };

        struct engine {
            static VMAWARE_FORCE_INLINE void cpu_serialize_insn() noexcept {
            #if (VMAWARE_GCC || VMAWARE_CLANG)
                __asm__ __volatile__(".byte 0x0f, 0x01, 0xe8" ::: "memory");
            #else
                _serialize();
            #endif
            }

            static void warmup_cpu(const timer::config::serialize_mode mode) noexcept {
                /* Signal Intel Speed Shift/AMD CPPC to force maximum non-AVX Turbo/P-state frequency transition */
                u64 val = 0x5a5a5a5a5a5a5a5aULL;
                for (u32 i = 0; i < 2000000; ++i) {
                    val = (val ^ i) * 6364136223846793005ULL + 1442695040888963407ULL;
                }
                const volatile u64 compiler_sink = val;
                VMAWARE_UNUSED(compiler_sink);

                /* Warm up the decoded i-cache (DSB), BTB, and microcode sequencer */
                if (mode == timer::config::serialize_mode::serialize_insn) {
                    for (int i = 0; i < 5000; ++i) {
                        cpu_serialize_insn();
                        std::atomic_signal_fence(std::memory_order_seq_cst);
                    }
                }
                else if (mode == timer::config::serialize_mode::lfence) {
                    for (int i = 0; i < 5000; ++i) {
                        _mm_lfence();
                        std::atomic_signal_fence(std::memory_order_seq_cst);
                    }
                }
                else {
                    for (int i = 0; i < 5000; ++i) {
                        _mm_mfence();
                        std::atomic_signal_fence(std::memory_order_seq_cst);
                    }
                }
            }

             static VMAWARE_FORCE_INLINE void burn_random_cycles(const u32 ct_seed, const timer_tick_t v_post, const timer_tick_t r_post) noexcept {
                 /*
                  * The internal pseudo-random number generator (PRNG) variables like u64 seed and volatile u64 x can be kept as u64
                  * because they are simple register-only PRNG arithmetic and benefit from the extra 64-bit entropy space even on 32-bit platforms
                  */
                 u64 seed = ct_seed;
                 seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&seed));
                 seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&v_post)) << 1;
                 seed ^= static_cast<u64>(reinterpret_cast<std::uintptr_t>(&r_post)) << 2;
                 seed ^= seed >> 33;
                 seed *= 0xff51afd7ed558ccdULL;
                 seed ^= seed >> 33;
                 seed *= 0xc4ceb9fe1a85ec53ULL;
                 seed ^= seed >> 33;

                 /* 64u is the minimum amount of work every time, 0x1FFu controls how much the count varies */
                 const u32 rounds = 64u + static_cast<u32>(seed & 0x7FFu);
                 volatile u64 x = seed | 1ULL;

                 for (u32 i = 0; i < rounds; ++i) {
                     x = x * 6364136223846793005ULL + 1ULL;
                     x ^= x >> 17;
                 }

                 std::atomic_signal_fence(std::memory_order_acq_rel);
             }

             /* 
              * Notice passing vm_samples.data()/ref_samples.data() as raw pointers instead of std::vector& 
              * also prevents the compiler from reloading vector base pointers after std::atomic_signal_fence/cpuid 
              */
             template <typename barrier_tag>
             static inline void execute_timer(
                 const volatile timer::timer_tick_t* counter_ptr,
                 timer::timer_tick_t* vm_buf,
                 timer::timer_tick_t* ref_buf,
                 size_t batch_size,
                 size_t local_max_attempts,
                 u32 ct_seed,
                 size_t& valid,
                 size_t& invalid
             ) noexcept {
                 while (valid < batch_size && invalid < local_max_attempts) {
                     timer::timer_tick_t r_pre = 0, r_post = 0, v_pre = 0, v_post = 0, sync = 0;

                     sync = *counter_ptr;
                     while (*counter_ptr == sync);
                     sync = *counter_ptr;
                     while (*counter_ptr == sync);

                     r_pre = *counter_ptr;
                     std::atomic_signal_fence(std::memory_order_acq_rel);
                     timer::config::emit_barrier(barrier_tag());
                     std::atomic_signal_fence(std::memory_order_acq_rel);
                     r_post = *counter_ptr;

                     sync = *counter_ptr;
                     while (*counter_ptr == sync);
                     sync = *counter_ptr;
                     while (*counter_ptr == sync);

                     v_pre = *counter_ptr;
                     std::atomic_signal_fence(std::memory_order_seq_cst);
                #if (VMAWARE_GCC || VMAWARE_CLANG)  
                     size_t a = 0;
                     size_t b = 0, c = 0, d = 0;
                     __asm__ volatile (
                         "cpuid"
                         : "+a"(a), "=b"(b), "=c"(c), "=d"(d)
                     );
                #else
                     int dummy[4];
                     __cpuid(dummy, 0);
                #endif
                     std::atomic_signal_fence(std::memory_order_seq_cst);
                     v_post = *counter_ptr;

                     if (v_post > v_pre && r_post > r_pre) {
                         vm_buf[valid] = v_post - v_pre;
                         ref_buf[valid] = r_post - r_pre;
                         valid++;
                     }
                     else {
                         invalid++;
                     }

                     timer::engine::burn_random_cycles(ct_seed, v_post, r_post);
                 }
             }

            [[nodiscard]] static timer_tick_t calculate_latency(const std::vector<timer_tick_t>& samples_in) {
                if (samples_in.empty()) {
                    return 0;
                }
                const size_t N = samples_in.size();
                if (N == 1) {
                    return samples_in[0];
                }

                /* Create a local copy to sort */
                std::vector<timer_tick_t> s = samples_in;
                std::sort(s.begin(), s.end());

                /* Discard the lower 25% and upper 25%, leaving the middle 50% */
                const size_t low_idx = N / 4;
                const size_t high_idx = (3 * N) / 4;

                double sum = 0;
                size_t count = 0;
                for (size_t i = low_idx; i < high_idx; ++i) {
                    sum += s[i];
                    count++;
                }

                /* Fallback to the median if the dataset is too small */
                if (count == 0) {
                    return s[N / 2];
                }

                /* Compute the average of the middle 50% and round to the nearest integer */
                return static_cast<timer_tick_t>((sum / count) + 0.5);
            }
        };
    };
    #endif

    /* Memory related functions */
    struct memory {
        struct fault_info {
            DWORD code = 0;
            DWORD num_params = 0;
            ULONG_PTR access_type = 0; /* ExceptionInformation[0]: 0=read, 1=write, 8=DEP */
            ULONG_PTR fault_addr = 0;  /* ExceptionInformation[1]: faulting address (CR2) */
            ULONG_PTR insn_addr = 0;   /* ExceptionAddress: faulting RIP/EIP */
        };

        /* Uninstrumented indirect-call invokers */
        VMAWARE_NO_CFG static void execute(const void* pointer) noexcept {
            if (pointer == nullptr) {
                return;
            }

            using func_t = void(*)();
            func_t func = nullptr;
            std::memcpy(&func, &pointer, sizeof(func));
            func();
        }

        VMAWARE_NO_CFG static void execute(const void* pointer, void* frame, uintptr_t stack32_ptr, u64* saved_rsp) noexcept {
            if (pointer == nullptr) {
                return;
            }

            using func_t = void(*)(void*, uintptr_t, u64*);
            func_t func = nullptr;
            std::memcpy(&func, &pointer, sizeof(func));
            func(frame, stack32_ptr, saved_rsp);
        }

        VMAWARE_NO_CFG static void execute(const void* pointer, void* vmcall_info, void* vmcall_result) noexcept {
            if (pointer == nullptr) {
                return;
            }

            using func_t = void(*)(void*, void*);
            func_t func = nullptr;
            std::memcpy(&func, &pointer, sizeof(func));
            func(vmcall_info, vmcall_result);
        }

        VMAWARE_NO_CFG static u32 execute_ret(const void* pointer) noexcept {
            if (pointer == nullptr) {
                return 0;
            }

            using func_t = u32(*)();
            func_t func = nullptr;
            std::memcpy(&func, &pointer, sizeof(func));
            return func();
        }

        inline static DWORD execute_ret_handler(const void* pointer, u32& result) noexcept {
            DWORD exception_status = 0;
            __try {
                result = execute_ret(pointer);
            }
            __except (exception_status = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {}
            return exception_status;
        }

        static LONG record_fault(const EXCEPTION_POINTERS* ep, fault_info* out_info) noexcept {
            if (out_info && ep && ep->ExceptionRecord) {
                const EXCEPTION_RECORD* rec = ep->ExceptionRecord;
                out_info->code = rec->ExceptionCode;
                out_info->num_params = rec->NumberParameters;
                out_info->insn_addr = reinterpret_cast<ULONG_PTR>(rec->ExceptionAddress);
                if (rec->NumberParameters >= 2) {
                    out_info->access_type = rec->ExceptionInformation[0];
                    out_info->fault_addr = rec->ExceptionInformation[1];
                }
            }
            return EXCEPTION_EXECUTE_HANDLER;
        }

        inline static DWORD execute_handler(const void* pointer, fault_info* out_info = nullptr) noexcept {
            if (out_info) {
                *out_info = {};
            }
            DWORD exception_status = 0;
            __try {
                execute(pointer);
            }
            __except (
                exception_status = GetExceptionCode(),
                record_fault(GetExceptionInformation(), out_info)
                ) {
            }
            return exception_status;
        }

        static inline void get_function(
            const HMODULE module,
            const char* const VMAWARE_RESTRICT names[],
            void** const VMAWARE_RESTRICT functions,
            const size_t count
        ) {
            if (!module || !names || !functions || count == 0) {
                return;
            }

            /* hash key -> function pointer */
            static std::unordered_map<u64, void*> cache;

            for (size_t i = 0; i < count; ++i) {
                const char* name = names[i];
                if (!name) {
                    functions[i] = nullptr;
                    continue;
                }

                /*
                 * 64-bit FNV-1a hash combining the module pointer and string characters
                 * This is done because function names like NtAllocateVirtualMemory (23 chars) exceed C++'s 15-character SSO limit
                 * forcing std::string to call malloc and free on every lookup, this is why we hash to eliminate heap allocations entirely
                 */
                u64 key = reinterpret_cast<uintptr_t>(module) ^ 14695981039346656037ULL;
                const char* p = name;
                while (*p) {
                    key = (key ^ static_cast<unsigned char>(*p++)) * 1099511628211ULL;
                }

                const auto it = cache.find(key);
                if (it != cache.end()) {
                    functions[i] = it->second;
                }
                else {
                    void* addr = reinterpret_cast<void*>(GetProcAddress(module, name));
                    cache[key] = addr;
                    functions[i] = addr;
                }
            }
        }

        [[nodiscard]] static HMODULE get_module(const bool get_ntdll) noexcept {
            static HMODULE s_ntdll = nullptr;
            static HMODULE s_k32 = nullptr;

            if (get_ntdll && s_ntdll != nullptr) {
                return s_ntdll;
            }
            if (!get_ntdll && s_k32 != nullptr) {
                return s_k32;
            }

            struct custom_unicode_string {
                unsigned short length;
                unsigned short max_length;
                wchar_t* buffer;
            };

            struct custom_ldr_entry {
                void* reserved1[2];
                LIST_ENTRY in_memory_links;
                void* reserved2[2];
                void* dll_base;
                void* reserved3[2];
                custom_unicode_string full_name;
                custom_unicode_string base_name;
            };

            struct custom_peb {
                unsigned char reserved1[2];
                unsigned char being_debugged;
                unsigned char reserved2[1];
                void* mutant;
                void* image_base_address;
                struct {
                    unsigned char reserved3[8];
                    void* reserved4[3];
                    LIST_ENTRY in_memory_list;
                }*ldr;
            };

            custom_peb* peb = nullptr;

        #if (VMAWARE_X86_64)
            #if (VMAWARE_MSVC && !VMAWARE_CLANG)
                peb = reinterpret_cast<custom_peb*>(__readgsqword(0x60));
            #else
                asm("movq %%gs:0x60, %0" : "=r"(peb));
            #endif
        #elif (VMAWARE_X86_32)
            #if (VMAWARE_MSVC && !VMAWARE_CLANG)
                peb = reinterpret_cast<custom_peb*>(__readfsdword(0x30));
            #else
                asm("movl %%fs:0x30, %0" : "=r"(peb));
            #endif
        #endif

            if (!peb || !peb->ldr) {
                HMODULE fallback = GetModuleHandleW(get_ntdll ? L"ntdll.dll" : L"kernel32.dll");
                if (get_ntdll) {
                    s_ntdll = fallback;
                }
                else {
                    s_k32 = fallback;
                }
                return fallback;
            }

            auto to_lower_ascii = [](const wchar_t c) noexcept -> wchar_t {
                return (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c + (L'a' - L'A')) : c;
            };

            auto matches = [&to_lower_ascii](const wchar_t* s1, const wchar_t* s2, const unsigned short len) noexcept -> bool {
                for (unsigned short i = 0; i < len; ++i) {
                    if (to_lower_ascii(s1[i]) != to_lower_ascii(s2[i])) {
                        return false;
                    }
                }
                return true;
            };

            HMODULE res_ntdll = nullptr;
            HMODULE res_k32 = nullptr;

            LIST_ENTRY* head = &peb->ldr->in_memory_list;
            for (LIST_ENTRY* cur = head->Flink; cur != nullptr && cur != head; cur = cur->Flink) {
                auto* ent = reinterpret_cast<custom_ldr_entry*>(
                    reinterpret_cast<char*>(cur) - offsetof(custom_ldr_entry, in_memory_links)
                );

                if (!ent->base_name.buffer || ent->base_name.length == 0) {
                    continue;
                }

                const unsigned short len_chars = ent->base_name.length / sizeof(wchar_t);
                const wchar_t* buf = ent->base_name.buffer;

                if (!res_ntdll && !s_ntdll && ((len_chars == 9 && matches(buf, L"ntdll.dll", 9)) || (len_chars == 5 && matches(buf, L"ntdll", 5)))) {
                    res_ntdll = reinterpret_cast<HMODULE>(ent->dll_base);
                }
                else if (!res_k32 && !s_k32 && ((len_chars == 12 && matches(buf, L"kernel32.dll", 12)) || (len_chars == 8 && matches(buf, L"kernel32", 8)))) {
                    res_k32 = reinterpret_cast<HMODULE>(ent->dll_base);
                }

                const bool ntdll_done = (res_ntdll != nullptr || s_ntdll != nullptr);
                const bool k32_done = (res_k32 != nullptr || s_k32 != nullptr);
                if (get_ntdll ? (res_ntdll != nullptr && k32_done) : (res_k32 != nullptr && ntdll_done)) {
                    break;
                }
            }

            if (res_ntdll) {
                s_ntdll = res_ntdll;
            }
            if (res_k32) {
                s_k32 = res_k32;
            }

            if (get_ntdll) {
                if (!s_ntdll) {
                    s_ntdll = GetModuleHandleW(L"ntdll.dll");
                }
                return s_ntdll;
            }

            if (!s_k32) {
                s_k32 = GetModuleHandleW(L"kernel32.dll");
            }
            return s_k32;
        }
    };
#endif

    /* String utilities */
    struct string {
        static constexpr char to_lower(char c) noexcept {
            return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 32) : c;
        }

        static constexpr char to_upper(char c) noexcept {
            return (c >= 'a' && c <= 'z') ? static_cast<char>(c - 32) : c;
        }

        static constexpr bool is_space(char c) noexcept {
            return c == ' ' || (c >= '\t' && c <= '\r');
        }

        static constexpr bool is_digit(char c) noexcept {
            return c >= '0' && c <= '9';
        }

        static constexpr bool is_hex(char c) noexcept {
            return is_digit(c) || (to_lower(c) >= 'a' && to_lower(c) <= 'f');
        }

        static constexpr bool is_alnum(char c) noexcept {
            return is_digit(c) || (to_lower(c) >= 'a' && to_lower(c) <= 'z');
        }

        static VMAWARE_CONSTEXPR bool starts_with(const char* str, const char* prefix) noexcept {
            if (!str || !prefix) {
                return false;
            }
            while (*prefix) {
                if (!*str || *str != *prefix) {
                    return false;
                }
                ++str;
                ++prefix;
            }
            return true;
        }

        static VMAWARE_CONSTEXPR const char* find(const char* haystack, const char* needle) noexcept {
            if (!haystack || !needle) {
                return nullptr;
            }
            if (!*needle) {
                return haystack;
            }
            for (; *haystack; ++haystack) {
                if (*haystack == *needle) {
                    const char* h = haystack;
                    const char* n = needle;
                    while (*h && *n && *h == *n) {
                        ++h;
                        ++n;
                    }
                    if (!*n) {
                        return haystack;
                    }
                }
            }
            return nullptr;
        }

        static VMAWARE_CONSTEXPR const char* find_ci(const char* haystack, const char* needle) noexcept {
            if (!haystack || !needle) {
                return nullptr;
            }
            if (!*needle) {
                return haystack;
            }
            for (; *haystack; ++haystack) {
                if (to_lower(*haystack) == to_lower(*needle)) {
                    const char* h = haystack;
                    const char* n = needle;
                    while (*h && *n && to_lower(*h) == to_lower(*n)) {
                        ++h;
                        ++n;
                    }
                    if (!*n) {
                        return haystack;
                    }
                }
            }
            return nullptr;
        }

        static bool contains(const std::string& base_str, const char* keyword) noexcept {
            if (!keyword) {
                return false;
            }
            return base_str.find(keyword) != std::string::npos;
        }

        static VMAWARE_CONSTEXPR bool contains_ci(const char* haystack, const char* needle) noexcept {
            return find_ci(haystack, needle) != nullptr;
        }

        static VMAWARE_CONSTEXPR bool equals_ci(const char* s1, const char* s2) noexcept {
            if (!s1 || !s2) {
                return s1 == s2;
            }
            while (*s1 && *s2) {
                if (to_lower(*s1) != to_lower(*s2)) {
                    return false;
                }
                ++s1;
                ++s2;
            }
            return *s1 == *s2;
        }

        static void to_lower_inplace(std::string& str) noexcept {
            for (char& c : str) {
                c = to_lower(c);
            }
        }

        static void trim_inplace(std::string& s) noexcept {
            size_t start = 0;
            while (start < s.size() && is_space(s[start])) {
                ++start;
            }
            size_t end = s.size();
            while (end > start && is_space(s[end - 1])) {
                --end;
            }
            s = s.substr(start, end - start);
        }

        static VMAWARE_CONSTEXPR const char* ltrim(const char* str) noexcept {
            if (!str) {
                return nullptr;
            }
            while (*str && is_space(*str)) {
                ++str;
            }
            return str;
        }

        static bool is_numeric(const std::string& s) noexcept {
            if (s.empty()) {
                return false;
            }
            for (char c : s) {
                if (!is_digit(c)) {
                    return false;
                }
            }
            return true;
        }
    };

    /* Miscellaneous functionalities */
    struct util {
        [[nodiscard]] static constexpr bool is_unsupported(const VM::enum_flags flag) noexcept {
            return (flag >= VM::HYPERVISOR_BIT && flag <= VM::KGT_SIGNATURE) ? false :
            #if (VMAWARE_LINUX)
                !(flag >= LINUX_START && flag <= LINUX_END);
            #elif (VMAWARE_WINDOWS)
                !(flag >= WINDOWS_START && flag <= WINDOWS_END);
            #elif (VMAWARE_APPLE) 
                !(flag >= MACOS_START && flag <= MACOS_END);
            #else
                false;
            #endif
        }

    #if (VMAWARE_LINUX)
        /* Fetch file data */
        [[nodiscard]] static std::string read_file(const char* raw_path) {
            VMAWARE_ASSUME(raw_path != nullptr);
            std::string path;
            const std::string raw_path_str = raw_path;

            /* Replace the "~" part with the home directory */
            if (raw_path[0] == '~') {
                const char* home = std::getenv("HOME");
                if (home) {
                    path = std::string(home) + raw_path_str.substr(1);
                }
            } else {
                path = raw_path;
            }

            if (!exists(path.c_str())) {
                return "";
            }

            std::ifstream file{};
            std::string data{};
            std::string line{};

            file.open(path);

            if (file.is_open()) {
                while (std::getline(file, line)) {
                    data += line + "\n";
                }
            }

            file.close();
            return data;
        }

        [[nodiscard]] static bool exists(const char* path) {
        #if (VMAWARE_CPP >= 17)
            return std::filesystem::exists(path);
        #elif (VMAWARE_CPP >= 11)
            struct stat buffer;
            return (stat(path, &buffer) == 0);
        #endif
        }

        [[nodiscard]] static bool is_directory(const char* path) {
            VMAWARE_ASSUME(path != nullptr);
            struct stat info{};
            if (stat(path, &info) != 0) {
                return false;
            }
            return (info.st_mode & S_IFDIR); /* check if directory */
        }
    #endif

        /* Fetch the file but in binary form */
        [[nodiscard]] static std::vector<u8> read_file_binary(const char* file_path) {
            if (!file_path) {
                return {};
            }

            std::ifstream file(file_path, std::ios::binary);
            if (!file.is_open()) {
                return {};
            }

            std::vector<u8> buffer;
            constexpr size_t chunk_size = 4096;
            constexpr size_t max_safe_size = 16 * 1024 * 1024;
            char chunk[chunk_size];

            while (file.read(chunk, sizeof(chunk))) {
                const std::streamsize count = file.gcount();
                if (count <= 0) {
                    break;
                }
                if (buffer.size() + static_cast<size_t>(count) > max_safe_size) {
                    file.close();
                    return {};
                }
                const u8* src = reinterpret_cast<const u8*>(chunk);
                buffer.insert(buffer.end(), src, src + count);
            }

            const std::streamsize remaining = file.gcount();
            if (remaining > 0) {
                if (buffer.size() + static_cast<size_t>(remaining) <= max_safe_size) {
                    const u8* src = reinterpret_cast<const u8*>(chunk);
                    buffer.insert(buffer.end(), src, src + remaining);
                }
                else {
                    file.close();
                    return {};
                }
            }

            file.close();
            return buffer;
        }

        /* Wrapper for std::make_unique because it's not available for C++11 */
        template<typename T, typename... Args>
        [[nodiscard]] static std::unique_ptr<T> make_unique(Args&&... args) {
        #if (VMAWARE_CPP < 14)
            return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
        #else
            return std::make_unique<T>(std::forward<Args>(args)...);
        #endif
        }

        [[nodiscard]] static bool is_admin() noexcept {
        #if (VMAWARE_LINUX || VMAWARE_APPLE)
            return (geteuid() == 0);
        #elif (VMAWARE_WINDOWS)
            bool is_admin = false;
            HANDLE token_handle = nullptr;
            const HANDLE current_process = reinterpret_cast<HANDLE>(-1);
            if (OpenProcessToken(current_process, TOKEN_QUERY, &token_handle)) {
                TOKEN_ELEVATION elevation{};
                DWORD size = sizeof(elevation);
                if (GetTokenInformation(token_handle, TokenElevation, &elevation, sizeof(elevation), &size)) {
                    if (elevation.TokenIsElevated != 0) {
                        is_admin = true;
                    }
                }
                CloseHandle(token_handle);
            }
            return is_admin;
        #else
            return false;
        #endif
        }

        [[nodiscard]] static bool find(const char* base, const size_t base_len, const char* keyword) noexcept {
            VMAWARE_ASSUME(base != nullptr);
            VMAWARE_ASSUME(keyword != nullptr);

            const size_t kw_len = std::strlen(keyword);
            if (kw_len == 0) {
                return true;
            }
            if (base_len < kw_len) {
                return false;
            }

            const char first = keyword[0];
            const size_t max_offset = base_len - kw_len;

            for (size_t i = 0; i <= max_offset; ++i) {
                const char* match = static_cast<const char*>(std::memchr(base + i, first, max_offset - i + 1));
                if (!match) {
                    return false;
                }
                i = static_cast<size_t>(match - base);
                if (std::memcmp(match, keyword, kw_len) == 0) {
                    return true;
                }
            }

            return false;
        }

        [[nodiscard]] static bool find(const std::string& base_str, const char* keyword) noexcept {
            VMAWARE_ASSUME(keyword != nullptr);
            return string::contains(base_str, keyword);
        };

        /* Not with hardware intrinsics on purpose, to support CPUs like Intel Core 2 Duo T6400 without a complex cpuid-then-popc matrix */
        [[nodiscard]] static i32 popcount(u64 v) noexcept {
        #if (VMAWARE_X86_32)
            u32 lo = static_cast<u32>(v);
            u32 hi = static_cast<u32>(v >> 32);

            lo -= (lo >> 1) & 0x55555555U;
            lo = (lo & 0x33333333U) + ((lo >> 2) & 0x33333333U);
            lo = (lo + (lo >> 4)) & 0x0F0F0F0FU;

            hi -= (hi >> 1) & 0x55555555U;
            hi = (hi & 0x33333333U) + ((hi >> 2) & 0x33333333U);
            hi = (hi + (hi >> 4)) & 0x0F0F0F0FU;

            return static_cast<i32>(((lo * 0x01010101U) >> 24) + ((hi * 0x01010101U) >> 24));
        #else
            v -= (v >> 1) & 0x5555555555555555ULL;
            v = (v & 0x3333333333333333ULL) + ((v >> 2) & 0x3333333333333333ULL);
            v = (v + (v >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
            return static_cast<i32>((v * 0x0101010101010101ULL) >> 56);
        #endif
        }

        static std::string narrow_wide(const wchar_t* wstr) {
            if (VMAWARE_UNLIKELY(!wstr)) {
                return {};
            }
            VMAWARE_ASSUME(wstr != nullptr);

            std::string result;
            const wchar_t* p = wstr;

            while (*p) {
                result.push_back(
                    (static_cast<u32>(*p) < 128)
                    ? static_cast<char>(*p)
                    : '?'
                );
                ++p;
            }

            return result;
        }

        inline static void to_stream(std::ostream& os, const wchar_t* s) {
            if (!s) {
                return;
            }
            while (*s) {
                os.put(*s < 128 ? static_cast<char>(*s) : '?'); 
                ++s;
            }
        }
        inline static void to_stream(std::ostream& os, wchar_t* s) {
            to_stream(os, static_cast<const wchar_t*>(s));
        }
        template <std::size_t N>
        inline static void to_stream(std::ostream& os, const wchar_t(&s)[N]) {
            to_stream(os, static_cast<const wchar_t*>(s));
        }
        inline static void to_stream(std::ostream& os, const std::wstring& s) {
            to_stream(os, s.c_str());
        }
        inline static void to_stream(std::ostream& os, wchar_t c) {
            os.put(c < 128 ? static_cast<char>(c) : '?');
        }
        template <typename T>
        inline static void to_stream(std::ostream& os, const T& val) {
            os << val;
        }

        /* Compact, C++11 variadic debug logger */
        template <typename... Args>
        static void debug_msg(Args&&... args) {
        #if defined(VMAWARE_DEBUG) && VMAWARE_DEBUG == 1
            static std::unordered_set<std::string> seen;
            std::ostringstream oss;
            oss << std::boolalpha;
            const int dummy[] = { 0, (to_stream(oss, args), 0)... };
            VMAWARE_UNUSED(dummy);

            const std::string s = oss.str();
            if (seen.insert(s).second) {
                std::cerr << "[DEBUG] " << s << "\n";
            }
        #else
            (void)sizeof...(args);
        #endif
        }

        [[nodiscard]] static std::unique_ptr<std::string> sys_result(const char* cmd) {
        #if (VMAWARE_CPP < 14)
            VMAWARE_UNUSED(cmd);
            return util::make_unique<std::string>();
        #else
            #if (VMAWARE_LINUX || VMAWARE_APPLE)
                VMAWARE_ASSUME(cmd != nullptr);
                struct file_deleter {
                    void operator()(FILE* f) const noexcept {
                        if (f) {
                            pclose(f);
                        };
                    }
                };

                std::unique_ptr<FILE, file_deleter> const pipe(popen(cmd, "r"), file_deleter()); /* NOLINT(bugprone-command-processor) */
                if (VMAWARE_UNLIKELY(!pipe)) {
                    return util::make_unique<std::string>();
                }

                std::string result;
                char buf[4096];
                while (std::fgets(buf, sizeof(buf), pipe.get()) != nullptr) {
                    result.append(buf);
                }

                if (!result.empty() && result.back() == '\n') {
                    result.pop_back();
                }

                return util::make_unique<std::string>(std::move(result));
            #else
                VMAWARE_UNUSED(cmd);
                return std::make_unique<std::string>();
            #endif
        #endif
        }


        [[nodiscard]] static bool is_proc_running(const char* executable) noexcept {
        #if (VMAWARE_LINUX)
            VMAWARE_ASSUME(executable != nullptr);
            #if (VMAWARE_CPP >= 17)
            std::error_code ec;
            auto dir_iter = std::filesystem::directory_iterator("/proc", ec);
            if (ec) {
                return false;
            }

            try {
                for (const auto& entry : dir_iter) {
                    std::error_code file_ec;
                    if (!entry.is_directory(file_ec)) {
                        continue;
                    }

                    const std::string filename = entry.path().filename().string();
            #else
                std::unique_ptr<DIR, decltype(&closedir)> dir(opendir("/proc"), closedir);
                if (!dir) {
                    vma_debug("util::is_proc_running: ", "failed to open /proc directory");
                    return false;
                }

                struct dirent* entry;
                while ((entry = readdir(dir.get())) != nullptr) {
                    std::string filename(entry->d_name);
                    if (filename == "." || filename == "..") {
                        continue;
                    }
            #endif
                if (!string::is_numeric(filename)) {
                    continue;
                }

                const std::string cmdline_file = "/proc/" + filename + "/cmdline";

                /* Read raw bytes (binary) to preserve embedded NULs */
                std::ifstream ifs(cmdline_file, std::ios::in | std::ios::binary);
                if (!ifs.is_open()) {
                    continue;
                }

                /* Read entire file into vector<char> */
                std::vector<char> buf((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
                ifs.close();

                if (buf.empty()) {
                    continue;
                }

                /* Cmdline is argv0\0argv1\0..., so argv0 is bytes up to first NUL */
                const auto it_nul = std::find(buf.begin(), buf.end(), '\0');
                if (it_nul == buf.begin()) {
                    continue;
                }

                std::string const argv0(buf.begin(), it_nul);
                if (argv0.empty()) {
                    continue;
                }

                /* Extract basename of argv0 */
                const std::size_t slash_index = argv0.find_last_of('/');
                std::string const basename = (slash_index == std::string::npos) ? argv0 : argv0.substr(slash_index + 1);

                if (basename != executable) {
                    continue;
                }

                return true;
            }

        #if (VMAWARE_CPP >= 17)
            } catch (...) {}
        #endif

            return false;
        #else
            VMAWARE_UNUSED(executable);
            return false;
        #endif  
        }


        [[nodiscard]] static bool is_x86_process_on_arm() {
            static const bool cached = []() -> bool {
            #if (VMAWARE_WINDOWS)
                const char* brand = cpu::get_brand();
                if (brand && string::find(brand, "Virtual CPU")) {
                    return true;
                }

                #if (_WIN32_WINNT >= _WIN32_WINNT_WIN10)
                    const HANDLE current_process = reinterpret_cast<HANDLE>(-1);

                    USHORT proc_machine = 0;
                    USHORT native_machine = 0;

                    const HMODULE kernel32 = memory::get_module(false);
                    if (kernel32) {
                        using is_wow_64_process_2_fn = BOOL(__stdcall*)(HANDLE, USHORT*, USHORT*);
                        is_wow_64_process_2_fn is_wow_64_process_2 = reinterpret_cast<is_wow_64_process_2_fn>(GetProcAddress(kernel32, "IsWow64Process2"));

                        if (is_wow_64_process_2) {
                            if (is_wow_64_process_2(current_process, &proc_machine, &native_machine)) {
                                if ((native_machine == IMAGE_FILE_MACHINE_ARM64 || native_machine == IMAGE_FILE_MACHINE_ARMNT) &&
                                    (proc_machine == IMAGE_FILE_MACHINE_I386 || proc_machine == IMAGE_FILE_MACHINE_AMD64)) {
                                    return true;
                                }
                            }
                        }
                    }

                    if (native_machine == IMAGE_FILE_MACHINE_ARM64 || native_machine == IMAGE_FILE_MACHINE_ARMNT) {
                        if (HMODULE ntdll = memory::get_module(true)) {
                            constexpr const char* function_names[] = { "NtQueryInformationProcess" };
                            void* functions[ARRAYSIZE(function_names)] = {};
                            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

                            using nt_query_information_process_fn = NTSTATUS(__stdcall*)(HANDLE, ULONG, PVOID, ULONG, PULONG);
                            auto nt_query_information_process = reinterpret_cast<nt_query_information_process_fn>(functions[0]);

                            if (nt_query_information_process) {
                                struct PROCESS_MACHINE_INFORMATION {
                                    USHORT ProcessMachine;
                                    USHORT Res0;
                                    DWORD MachineAttributes;
                                } pmInfo{};

                                ULONG returned_len = 0;
                                const NTSTATUS status = nt_query_information_process(
                                    current_process,
                                    90, /* ProcessMachineInternalInformation */
                                    &pmInfo,
                                    sizeof(pmInfo),
                                    &returned_len
                                );

                                if (status >= 0) {
                                    if (pmInfo.ProcessMachine == IMAGE_FILE_MACHINE_I386 ||
                                        pmInfo.ProcessMachine == IMAGE_FILE_MACHINE_AMD64) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                #endif
            #endif  

                if (cpu::is_leaf_supported(cpu::leaf::hypervisor)) {
                    const std::string vendor = cpu::cpu_manufacturer(cpu::leaf::hypervisor);
                    return vendor == "VirtualApple" || vendor == "PowerVM Lx86";
                }

                return false;
            }();

            return cached;
        }


        /**
         * @brief Check what kind of Hyper-V hypervisor is running on the system
         * @note Hyper-V's presence on a host system can set certain hypervisor-related CPU flags that may appear similar to those in a virtualized environment, which can make it challenging to differentiate between an actual Hyper-V virtual machine (VM) and a host system with Hyper-V enabled.
         *       This can lead to false conclusions, where the system might mistakenly be identified as running in a Hyper-V VM, when in reality, it's simply the host system with Hyper-V features active.
         *       This check aims to distinguish between these two cases by identifying specific CPU flags and hypervisor-related artifacts that are indicative of a Hyper-V VM rather than a host system with Hyper-V enabled.
         * @returns hyperx_state enum indicating the detected state:
         *          - HYPERV_HOST for host with Hyper-V enabled
         *          - HYPERV_REAL_VM for real Hyper-V VM
         *          - HYPERV_ENLIGHTENMENT for QEMU with Hyper-V enlightenments
         *          - HYPERV_NESTED_VM for a hypervisor nested within a Hyper-V partition
         *          - HYPERV_SPOOFED for a hypervisor spoofing itself as Hyper-V
         *          - HYPERV_UNKNOWN for unknown/undetected state
         */
        [[nodiscard]] static hyperx_state hyper_x() {
        #if (!VMAWARE_WINDOWS)
            return HYPERV_UNKNOWN;
        #else
            static hyperx_state cached_state = HYPERV_UNKNOWN;
            static bool is_cached = false;

            if (is_cached) {
                return cached_state;
            }

            /* Check if hypervisor feature bit in CPUID Leaf 1, ECX bit 31 is enabled */
            auto is_hyperv_present = []() noexcept -> bool {
                u32 unused = 0, ecx = 0;
                cpu::cpuid(unused, unused, ecx, unused, cpu::leaf::features);

                return (ecx >> 31) & 1;
            };

            /*
             * 0x40000003 on EBX indicates the flags that a parent partition specified to create a child partition (https://learn.microsoft.com/en-us/virtualization/hyper-v-on-windows/tlfs/datatypes/hv_partition_privilege_mask)
             * some CPU models like N4200 expose 0x40000003 leaves without exposing the hypervisor bit
             */
            auto is_root_partition = []() noexcept -> bool {
                u32 ebx = 0, unused = 0;
                cpu::cpuid(unused, ebx, unused, unused, cpu::leaf::hv_privileges);

                return (ebx & 1);
            };

            /*
             * on Hyper-V virtual machines, the cpuid function reports an EAX value of 11
             * this value is tied to the Hyper-V partition model, where each virtual machine runs as a child partition
             * essentially, it indicates that the hypervisor is managing the VM and that the VM is not running directly on hardware but rather in a virtualized environment
             */
            auto eax = []() noexcept -> u32 {
                u32 eax_reg = 0, unused = 0;
                cpu::cpuid(eax_reg, unused, unused, unused, cpu::leaf::hypervisor);

                return eax_reg & 0xFF; /* Truncation is intentional */
            };

            /* Check whether a hypervisor is nested within a Hyper-V partition */
            auto is_hyperv_nested = []() noexcept -> bool {
                u32 eax = 0, ebx = 0, ecx = 0, edx = 0;

                cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::hv_interface);
                if (eax != 0x31237648) { /* Hv#1 interface */
                    return false;
                }

                cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::hv_nested); /* Hypervisor level of the current guest */
                const u32 guest_level = (eax >> 10) & 0xF;

                return guest_level != 0;
            };

            /* Check if the HAL path HalpInitializeErrSrc->HalpInitializeMce->HalpMceInit->HalpHvInitMcaPcrContext is initializing machine-check/WHEA state in a hypervisor-aware context */
            auto is_halh_present = []() -> bool {
                const HMODULE ntdll = memory::get_module(true);
                if (!ntdll) {
                    return true;
                }

                constexpr const char* function_names[] = {
                    "NtQuerySystemInformation"
                };
                void* functions[ARRAYSIZE(function_names)] = {};
                memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

                using nt_query_sysinfo_fn = NTSTATUS(__stdcall*)(ULONG, PVOID, ULONG, PULONG);
                nt_query_sysinfo_fn nt_query_system_information = reinterpret_cast<nt_query_sysinfo_fn>(functions[0]);
                if (!nt_query_system_information) {
                    return true;
                }

                struct entry_struct { ULONG Tag; ULONG PA; ULONG PF; SIZE_T PU; ULONG NPA; ULONG NPF; SIZE_T NPU; };
                struct info_struct { ULONG Count; entry_struct TagInfo[1]; };

                ULONG size = 1024 * 1024;
                HANDLE heap = GetProcessHeap();
                PVOID buffer = HeapAlloc(heap, HEAP_ZERO_MEMORY, size);
                if (!buffer) {
                    return true;
                }

                ULONG needed = 0;
                NTSTATUS status;
                while ((status = nt_query_system_information(0x16, buffer, size, &needed)) == static_cast<NTSTATUS>(0xC0000004L)) {
                    size = needed + 4096;
                    if (PVOID new_buffer = HeapReAlloc(heap, 0, buffer, size)) {
                        buffer = new_buffer;
                    }
                    else {
                        HeapFree(heap, 0, buffer);
                        return true;
                    }
                }

                if (!NT_SUCCESS(status)) {
                    HeapFree(heap, 0, buffer);
                    return true;
                }

                constexpr size_t header_offset = offsetof(info_struct, TagInfo);
                if (needed < header_offset) {
                    HeapFree(heap, 0, buffer);
                    return true;
                }

                bool found = false;
                const auto* info = static_cast<info_struct*>(buffer);
                if (info) {
                    const size_t bytes_available = needed - header_offset;
                    const size_t max_possible_count = bytes_available / sizeof(entry_struct);

                    const ULONG count = (info->Count < max_possible_count) ? info->Count : static_cast<ULONG>(max_possible_count);

                    const auto* entries = reinterpret_cast<const entry_struct*>(reinterpret_cast<const char*>(info) + header_offset);
                    for (ULONG i = 0; i < count; ++i) {
                        ULONG tag = 0;
                        std::memcpy(&tag, &entries[i].Tag, sizeof(ULONG));
                        if (tag == 0x486C6148) { /* HalH */
                            found = true;
                            break;
                        }
                    }
                }

                HeapFree(heap, 0, buffer);
                return found;
            };

            auto is_log_present = []() -> bool {
            #pragma pack(push, 1)
                struct tcg_pcr_event_header {
                    u8 pad[28];
                    u32 event_data_size;
                    u8 event_data[1];
                };
                struct tcg_efi_spec_id_event_struct_header {
                    u8 pad[24];
                    u32 number_of_algorithms;
                };
                struct tbs_context_params {
                    u32 version;
                };
            #pragma pack(pop)

                using pfn_tbsi_get_tcg_log_ex = int(__stdcall*)(u32, u8*, u32*);
                using pfn_tbsi_context_create = int(__stdcall*)(void*, void**);
                using pfn_tbsi_get_tcg_log = int(__stdcall*)(void*, u8*, u32*);
                using pfn_tbsip_context_close = int(__stdcall*)(void*);

                const HMODULE tbs = LoadLibraryExW(L"tbs.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (!tbs) {
                    return true;
                }

                constexpr const char* function_names[] = {
                    "Tbsi_Get_TCG_Log_Ex",
                    "Tbsi_Context_Create",
                    "Tbsi_Get_TCG_Log",
                    "Tbsip_Context_Close"
                };
                void* functions[ARRAYSIZE(function_names)] = {};
                memory::get_function(tbs, function_names, functions, ARRAYSIZE(function_names));

                const pfn_tbsi_get_tcg_log_ex get_tcg_log_ex = reinterpret_cast<pfn_tbsi_get_tcg_log_ex>(functions[0]);
                const pfn_tbsi_context_create context_create = reinterpret_cast<pfn_tbsi_context_create>(functions[1]);
                const pfn_tbsi_get_tcg_log get_tcg_log = reinterpret_cast<pfn_tbsi_get_tcg_log>(functions[2]);
                const pfn_tbsip_context_close context_close = reinterpret_cast<pfn_tbsip_context_close>(functions[3]);

                if (!get_tcg_log_ex && !(context_create && get_tcg_log && context_close)) {
                    FreeLibrary(tbs);
                    return true;
                }

                u32 log_size = 0;
                u8* log_buffer = nullptr;
                int hr = -1;

                if (get_tcg_log_ex) {
                    hr = get_tcg_log_ex(0, nullptr, &log_size);
                    if ((hr == 0 || hr == static_cast<decltype(hr)>(0x80284005)) && log_size > 0) {
                        log_buffer = new (std::nothrow) u8[log_size];
                        if (log_buffer) {
                            hr = get_tcg_log_ex(0, log_buffer, &log_size);
                            if (hr == static_cast<decltype(hr)>(0x80284005) && log_size > 0) {
                                delete[] log_buffer;
                                log_buffer = new (std::nothrow) u8[log_size];
                                if (log_buffer) {
                                    hr = get_tcg_log_ex(0, log_buffer, &log_size);
                                }
                            }
                        }
                    }
                }
                else if (context_create && get_tcg_log && context_close) {
                    void* context = nullptr;
                    tbs_context_params params{};
                    params.version = 1;
                    hr = context_create(&params, &context);
                    if (hr == 0 && context) {
                        hr = get_tcg_log(context, nullptr, &log_size);
                        if ((hr == 0 || hr == static_cast<decltype(hr)>(0x80284005)) && log_size > 0) {
                            log_buffer = new (std::nothrow) u8[log_size];
                            if (log_buffer) {
                                hr = get_tcg_log(context, log_buffer, &log_size);
                                if (hr == static_cast<decltype(hr)>(0x80284005) && log_size > 0) {
                                    delete[] log_buffer;
                                    log_buffer = new (std::nothrow) u8[log_size];
                                    if (log_buffer) {
                                        hr = get_tcg_log(context, log_buffer, &log_size);
                                    }
                                }
                            }
                        }
                        context_close(context);
                    }
                }

                FreeLibrary(tbs);

                /* True here is intentional, on any error when obtaining TPM data */
                if (hr != 0 || !log_buffer) {
                    delete[] log_buffer;
                    return true;
                }

                bool found_hyperv = false;
                bool parse_error = false;

                do {
                    if (log_size < 32) {
                        parse_error = true;
                        break;
                    }

                    const auto* const first_event = reinterpret_cast<const tcg_pcr_event_header*>(log_buffer);

                    u32 event_data_size = 0;
                    std::memcpy(&event_data_size, &first_event->event_data_size, sizeof(u32));

                    if (event_data_size > log_size - 32) {
                        parse_error = true;
                        break;
                    }

                    const size_t first_event_size = static_cast<size_t>(32) + event_data_size;
                    const bool crypto_agile = (event_data_size >= 16 && std::memcmp(first_event->event_data, "Spec ID Event03", 15) == 0);

                    struct alg_size_pair {
                        u16 alg_id;
                        u16 digest_size;
                    };

                    alg_size_pair alg_sizes[32] = {
                        {0x0004, 20}, /* SHA1 */
                        {0x000B, 32}, /* SHA256 */
                        {0x000C, 48}, /* SHA384 */
                        {0x000D, 64}, /* SHA512 */
                        {0x0012, 32}, /* SM3 */
                        {0x0013, 32}, /* SHA3-256 */
                        {0x0014, 48}, /* SHA3-384 */
                        {0x0015, 64}  /* SHA3-512 */
                    };
                    size_t alg_count = 8;

                    if (crypto_agile) {
                        if (event_data_size >= sizeof(tcg_efi_spec_id_event_struct_header)) {
                            const auto* const spec_id = reinterpret_cast<const tcg_efi_spec_id_event_struct_header*>(first_event->event_data);
                            const u8* p_alg = first_event->event_data + sizeof(*spec_id);

                            u32 num_algorithms = 0;
                            std::memcpy(&num_algorithms, &spec_id->number_of_algorithms, sizeof(u32));

                            if (event_data_size - sizeof(*spec_id) >= static_cast<unsigned long long>(num_algorithms) * 4) {
                                for (u32 i = 0; i < num_algorithms; ++i, p_alg += 4) {
                                    u16 alg_id = 0;
                                    u16 digest_size = 0;
                                    std::memcpy(&alg_id, p_alg, sizeof(u16));
                                    std::memcpy(&digest_size, p_alg + 2, sizeof(u16));

                                    bool updated = false;
                                    for (size_t j = 0; j < alg_count; ++j) {
                                        if (alg_sizes[j].alg_id == alg_id) {
                                            alg_sizes[j].digest_size = digest_size;
                                            updated = true;
                                            break;
                                        }
                                    }
                                    if (!updated && alg_count < 32) {
                                        alg_sizes[alg_count++] = { alg_id, digest_size };
                                    }
                                }
                            }
                            else {
                                parse_error = true;
                                break;
                            }
                        }
                        else {
                            parse_error = true;
                            break;
                        }
                    }

                    size_t offset = first_event_size;

                    static constexpr const wchar_t* wide_targets[] = {
                        L"hvix64.exe",      /* Intel x64 Hypervisor */
                        L"hvax64.exe",      /* AMD x64 Hypervisor */
                        L"hvaa64.exe",      /* ARM64 Hypervisor */
                        L"hvam64.exe",      /* ARM64 Hypervisor (legacy/alt) */
                        L"hvloader.dll",    /* Hyper-V OS Loader Library */
                        L"hvloader.efi",    /* Hyper-V UEFI Loader */
                        L"securekernel.exe",/* VBS Secure Kernel */
                        L"skci.dll",        /* Secure Kernel Code Integrity */
                        L"tcblaunch.exe",   /* System Guard Secure Launch */
                        L"vmbus.sys",       /* Root Partition Hyper-V Bus Driver */
                        L"winresume.efi",   /* Windows Resume Application (PCR 11/13) */
                        L"hiberresume.exe", /* Hibernation Resume */
                        L"hiberrsm.exe"     /* Hibernation Resume */
                    };

                    static constexpr const char* narrow_targets[] = {
                        "hvix64.exe",
                        "hvax64.exe",
                        "hvaa64.exe",
                        "hvam64.exe",
                        "hvloader.dll",
                        "hvloader.efi",
                        "securekernel.exe",
                        "skci.dll",
                        "tcblaunch.exe",
                        "vmbus.sys",
                        "winresume.efi",
                        "hiberresume.exe",
                        "hiberrsm.exe"
                    };

                    const auto scan_targets = [&](const u32 pcr, const u32 event_size, const u8* const event_data) -> bool {
                        if (pcr != 11 && pcr != 13) {
                            return false;
                        }

                        constexpr size_t num_targets = sizeof(wide_targets) / sizeof(wide_targets[0]);

                        for (size_t t = 0; t < num_targets; ++t) {
                            const wchar_t* const wtarget = wide_targets[t];
                            size_t target_len = 0;
                            while (wtarget[target_len] != L'\0') {
                                target_len++;
                            }

                            /* UTF-16LE encoding */
                            const size_t wide_len = target_len * 2;
                            if (event_size >= wide_len) {
                                for (size_t i = 0; i <= event_size - wide_len; ++i) {
                                    bool match = true;
                                    for (size_t j = 0; j < target_len; ++j) {
                                        const unsigned char low_byte = event_data[i + (j * 2)];
                                        const unsigned char high_byte = event_data[i + (j * 2) + 1];

                                        wchar_t log_char = static_cast<wchar_t>(low_byte | (high_byte << 8));
                                        wchar_t target_char = wtarget[j];

                                        if (log_char >= L'A' && log_char <= L'Z') {
                                            log_char = log_char - L'A' + L'a';
                                        }
                                        if (target_char >= L'A' && target_char <= L'Z') {
                                            target_char = target_char - L'A' + L'a';
                                        }

                                        if (log_char != target_char) {
                                            match = false;
                                            break;
                                        }
                                    }
                                    if (match) {
                                        return true;
                                    }
                                }
                            }

                            /* narrow ASCII encoding */
                            const char* const ntarget = narrow_targets[t];
                            if (event_size >= target_len) {
                                for (size_t i = 0; i <= event_size - target_len; ++i) {
                                    bool match = true;
                                    for (size_t j = 0; j < target_len; ++j) {
                                        char log_char = static_cast<char>(event_data[i + j]);
                                        char target_char = ntarget[j];

                                        if (log_char >= 'A' && log_char <= 'Z') {
                                            log_char = log_char - 'A' + 'a';
                                        }
                                        if (target_char >= 'A' && target_char <= 'Z') {
                                            target_char = target_char - 'A' + 'a';
                                        }

                                        if (log_char != target_char) {
                                            match = false;
                                            break;
                                        }
                                    }
                                    if (match) {
                                        return true;
                                    }
                                }
                            }
                        }
                        return false;
                    };

                    while (offset < log_size) {
                        if (crypto_agile) {
                            if (offset + 12 > log_size) {
                                parse_error = true;
                                break;
                            }

                            u32 pcr = 0;
                            u32 digest_count = 0;
                            std::memcpy(&pcr, log_buffer + offset, sizeof(u32));
                            std::memcpy(&digest_count, log_buffer + offset + 8, sizeof(u32));

                            size_t temp = offset + 12;
                            bool alg_error = false;
                            for (u32 i = 0; i < digest_count; ++i) {
                                if (log_size - temp < 2) {
                                    alg_error = true;
                                    break;
                                }

                                u16 alg_id = 0;
                                std::memcpy(&alg_id, log_buffer + temp, sizeof(u16));

                                u16 digest_size = 0;
                                bool alg_found = false;
                                for (size_t j = 0; j < alg_count; ++j) {
                                    if (alg_sizes[j].alg_id == alg_id) {
                                        digest_size = alg_sizes[j].digest_size;
                                        alg_found = true;
                                        break;
                                    }
                                }
                                if (!alg_found || digest_size == 0) {
                                    alg_error = true;
                                    break;
                                }
                                if (log_size - temp - 2 < digest_size) {
                                    alg_error = true;
                                    break;
                                }
                                temp += static_cast<unsigned long long>(2) + digest_size;
                            }

                            if (alg_error || temp + 4 > log_size) {
                                parse_error = true;
                                break;
                            }

                            u32 event_size = 0;
                            std::memcpy(&event_size, log_buffer + temp, sizeof(u32));

                            if (event_size > log_size - temp - 4) {
                                parse_error = true;
                                break;
                            }
                            const u8* const event_data = log_buffer + temp + 4;
                            offset = temp + 4 + event_size;

                            if (scan_targets(pcr, event_size, event_data)) {
                                found_hyperv = true;
                                break;
                            }
                        }
                        else {
                            if (offset + 32 > log_size) {
                                parse_error = true;
                                break;
                            }

                            u32 pcr = 0;
                            u32 event_size = 0;
                            std::memcpy(&pcr, log_buffer + offset, sizeof(u32));
                            std::memcpy(&event_size, log_buffer + offset + 28, sizeof(u32));

                            if (event_size > log_size - offset - 32) {
                                parse_error = true;
                                break;
                            }
                            const u8* const event_data = log_buffer + offset + 32;
                            offset += 32 + static_cast<unsigned long long>(event_size);

                            if (scan_targets(pcr, event_size, event_data)) {
                                found_hyperv = true;
                                break;
                            }
                        }
                    }
                } while (false);

                delete[] log_buffer;

                if (parse_error) {
                    return true;
                }

                /* Returns true if Hyper-V logs were found, false if parsed cleanly with none found */
                return found_hyperv;
            };

            const char* enlightenment_str = cpu::cpu_manufacturer(cpu::leaf::hv_enlightenment);
            if (enlightenment_str && string::find(enlightenment_str, "KVM")) {
                vma_debug("HYPER-X: Detected Hyper-V enlightenments");
                core::add(brand_enum::QEMU_KVM_HYPERV);
                cached_state = HYPERV_ENLIGHTENMENT;
                is_cached = true;
                return HYPERV_ENLIGHTENMENT;
            }

            hyperx_state state = HYPERV_UNKNOWN;

            if (is_hyperv_nested()) {
                vma_debug("HYPER-X: Detected Hyper-V in nested state");
                state = HYPERV_NESTED_VM;
            }
            else {
                if (!is_root_partition()) {
                    if (eax() == 11 && is_hyperv_present()) {
                        vma_debug("HYPER-X: Detected Hyper-V guest VM or Windows Sandbox");
                        core::add(brand_enum::HYPERV);
                        state = HYPERV_REAL_VM;
                    }
                    else {
                        vma_debug("HYPER-X: Hyper-V is not active");
                        state = HYPERV_UNKNOWN;
                    }
                }
                else {
                    /* If we reach here, we do some sanity checks to ensure a hypervisor is not trying to spoof itself as Hyper-V, attempting to bypass some detections */
                    const char* brand_str = cpu::cpu_manufacturer(cpu::leaf::hypervisor);
                    bool is_hyper_v_host = (enlightenment_str && brand_str && strcmp(brand_str, "Microsoft Hv") == 0);

                    if (is_admin() && is_windows_11()) {
                        const bool hal = is_halh_present();
                        vma_debug("HYPER-X: Hypervisor Hardware Abstraction Layer: ", hal);
                        is_hyper_v_host &= hal;
                    }

                    const bool tpml = is_log_present();
                    vma_debug("HYPER-X: Hypervisor Measured Boot Log: ", tpml);
                    is_hyper_v_host &= tpml;

                    if (is_hyper_v_host) {
                        vma_debug("HYPER-X: Detected Hyper-V host machine");
                        core::add(brand_enum::HYPERV_ROOT);
                        state = HYPERV_HOST;
                    }
                    else {
                        vma_debug("HYPER-X: Detected hypervisor trying to spoof itself as Hyper-V");
                        core::add(brand_enum::NULL_BRAND, 150);
                        state = HYPERV_SPOOFED;
                    }
                }
            }

            cached_state = state;
            is_cached = true;
            return cached_state;
        #endif
        }

    #if (VMAWARE_WINDOWS)
        [[nodiscard]] static bool is_windows_11() {
            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                return false;
            }

            constexpr const char* function_names[] = { "RtlGetVersion" };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            using rtl_get_version_fn = NTSTATUS(__stdcall*)(PRTL_OSVERSIONINFOW);
            const auto rtl_get_version = reinterpret_cast<rtl_get_version_fn>(functions[0]);
            if (!rtl_get_version) {
                return false;
            }

            RTL_OSVERSIONINFOW vi{};
            vi.dwOSVersionInfoSize = sizeof(vi);

            return rtl_get_version(&vi) == 0 && vi.dwBuildNumber >= 22000;
        }

        [[nodiscard]] static bool is_windows_8_or_newer() {
            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                return false;
            }

            constexpr const char* function_names[] = { "RtlGetVersion" };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            using rtl_get_version_fn = NTSTATUS(__stdcall*)(PRTL_OSVERSIONINFOW);
            const auto rtl_get_version = reinterpret_cast<rtl_get_version_fn>(functions[0]);
            if (!rtl_get_version) {
                return false;
            }

            RTL_OSVERSIONINFOW vi{};
            vi.dwOSVersionInfoSize = sizeof(vi);

            return (rtl_get_version(&vi) == 0 && (vi.dwMajorVersion > 6 || (vi.dwMajorVersion == 6 && vi.dwMinorVersion >= 2)));
        }

        [[nodiscard]] static bool is_32bit_execution_disabled() noexcept {
        #if (VMAWARE_X86_64)
            wchar_t wow64_dir[MAX_PATH] = { 0 };
            const UINT ret = GetSystemWow64DirectoryW(wow64_dir, MAX_PATH);
            if (ret == 0) {
                const DWORD err = GetLastError();
                if (err == ERROR_CALL_NOT_IMPLEMENTED || err == ERROR_PATH_NOT_FOUND) {
                    return true; 
                }
                return true;
            }
            return false;
        #else
            return false;
        #endif
        }

        [[nodiscard]] static bool get_manufacturer_and_model(const char** out_manufacturer, const char** out_model) noexcept {
            if (out_manufacturer) {
                *out_manufacturer = "";
            }
            if (out_model) {
                *out_model = "";
            }

            static char s_manufacturer[256] = { 0 };
            static char s_model[256] = { 0 };
            static bool s_cached = false;

            if (s_cached) {
                if (out_manufacturer) {
                    *out_manufacturer = s_manufacturer;
                }
                if (out_model) {
                    *out_model = s_model;
                }
                return (s_manufacturer[0] != '\0' || s_model[0] != '\0');
            }

            auto is_placeholder = [](const char* s) noexcept -> bool {
                if (!s || !*s) {
                    return true;
                }

                return
                    string::equals_ci(s, "System Product Name") ||
                    string::equals_ci(s, "To Be Filled By O.E.M.") ||
                    string::equals_ci(s, "Default string") ||
                    string::equals_ci(s, "Not Specified") ||
                    string::equals_ci(s, "None");
            };

            auto read_reg_utf8 = [](const wchar_t* value_name, char* out, size_t out_size) noexcept -> bool {
                if (!out || out_size == 0) {
                    return false;
                }

                out[0] = '\0';

                WCHAR wbuf[256]{};
                DWORD cb = sizeof(wbuf);

                const LSTATUS st = RegGetValueW(
                    HKEY_LOCAL_MACHINE,
                    L"HARDWARE\\DESCRIPTION\\System\\BIOS",
                    value_name,
                    RRF_RT_REG_SZ,
                    nullptr,
                    wbuf,
                    &cb
                );

                if (st != ERROR_SUCCESS || wbuf[0] == L'\0') {
                    return false;
                }

                wbuf[(sizeof(wbuf) / sizeof(WCHAR)) - 1] = L'\0'; /* RegGetValueW with RRF_RT_REG_SZ typically ensures a null terminator but just to be safe */

                const int conv = WideCharToMultiByte(
                    CP_UTF8,
                    0,
                    wbuf,
                    -1,
                    out,
                    static_cast<int>(out_size),
                    nullptr,
                    nullptr
                );

                if (conv <= 0) {
                    out[0] = '\0';
                    return false;
                }

                out[out_size - 1] = '\0';
                return true;
            };

            char man_tmp[256] = { 0 };
            char model_tmp[256] = { 0 };
            bool got_any = false;

            /*
             * Manufacturer priority:
             * 1) SystemManufacturer
             * 2) BaseBoardManufacturer
             * 3) BIOS vendor string if needed later
             */
            if (read_reg_utf8(L"SystemManufacturer", man_tmp, sizeof(man_tmp)) &&
                !is_placeholder(man_tmp)) {
                str_copy(s_manufacturer, man_tmp);
                got_any = true;
            }
            else if (read_reg_utf8(L"BaseBoardManufacturer", man_tmp, sizeof(man_tmp)) &&
                !is_placeholder(man_tmp)) {
                str_copy(s_manufacturer, man_tmp);
                got_any = true;
            }
            else {
                str_copy(s_manufacturer, man_tmp);
            }

            /*
             * Model priority:
             * 1) SystemProductName
             * 2) BaseBoardProduct
             * 3) SystemSKU
             * 4) BaseBoardVersion
             */
            if (read_reg_utf8(L"SystemProductName", model_tmp, sizeof(model_tmp)) &&
                !is_placeholder(model_tmp)) {
                str_copy(s_model, model_tmp);
                got_any = true;
            }
            else if (read_reg_utf8(L"BaseBoardProduct", model_tmp, sizeof(model_tmp)) &&
                !is_placeholder(model_tmp)) {
                str_copy(s_model, model_tmp);
                got_any = true;
            }
            else if (read_reg_utf8(L"SystemSKU", model_tmp, sizeof(model_tmp)) &&
                !is_placeholder(model_tmp)) {
                str_copy(s_model, model_tmp);
                got_any = true;
            }
            else if (read_reg_utf8(L"BaseBoardVersion", model_tmp, sizeof(model_tmp)) &&
                !is_placeholder(model_tmp)) {
                str_copy(s_model, model_tmp);
                got_any = true;
            }
            else {
                str_copy(s_model, model_tmp);
            }

            s_cached = true;
            if (out_manufacturer) {
                *out_manufacturer = s_manufacturer;
            }
            if (out_model) {
                *out_model = s_model;
            }
            return got_any;
        }

        /* Added Windows 10 20H1, functions depending on this running on older SDKs are intentionally running anyways */
        [[nodiscard]] static bool is_user_shadow_stack_enabled() noexcept {
        #if defined(ProcessUserShadowStackPolicy)
            PROCESS_MITIGATION_USER_SHADOW_STACK_POLICY policy{};
            if (GetProcessMitigationPolicy(
                GetCurrentProcess(),
                ProcessUserShadowStackPolicy,
                &policy,
                sizeof(policy))) {
                /* Compatibility mode is still fatal for /CETCOMPAT host modules,
                   so do not filter on EnableUserShadowStackStrictMode */
                return policy.EnableUserShadowStack != 0 &&
                    policy.AuditUserShadowStack == 0;
            }
        #endif
            return false;
        }
    #endif

        struct hash {
            static bool has_sse42() noexcept {
                static const bool supported = []() noexcept -> bool {
                #if (VMAWARE_X86)
                    i32 regs[4];
                    cpu::cpuid(regs, cpu::leaf::features);
                    return (regs[2] & (1 << 20)) != 0;
                #else
                    return false;
                #endif
                }();

                return supported;
            }

            /* Table generator for CRC32-C */
            struct crc32c_table {
                u32 table[256];
                crc32c_table() noexcept {
                    for (u32 i = 0; i < 256; ++i) {
                        u32 c = i;
                        for (int j = 0; j < 8; ++j) {
                            c = (c >> 1) ^ ((c & 1) ? 0x82F63B78u : 0);
                        }
                        table[i] = c;
                    }
                }
            };

            /* Software fallback CRC32-C (Castagnoli) of a block of memory */
            static u32 crc32c_sw(u32 crc, const void* VMAWARE_RESTRICT data, const size_t len) noexcept {
                if (VMAWARE_UNLIKELY(!data || len == 0)) {
                    return crc;
                }

                static const crc32c_table instance;
                const u32* const table = instance.table;
                const u8* const ptr = static_cast<const u8*>(data);

                size_t i = 0;

                while (i + 4 <= len) {
                    crc = (crc >> 8) ^ table[(crc ^ ptr[i]) & 0xFF];
                    crc = (crc >> 8) ^ table[(crc ^ ptr[i + 1]) & 0xFF];
                    crc = (crc >> 8) ^ table[(crc ^ ptr[i + 2]) & 0xFF];
                    crc = (crc >> 8) ^ table[(crc ^ ptr[i + 3]) & 0xFF];
                    i += 4;
                }

                while (i < len) {
                    crc = (crc >> 8) ^ table[(crc ^ ptr[i]) & 0xFF];
                    ++i;
                }

                return crc;
            }

            static constexpr u32 crc32c_bit_step(u32 crc) noexcept {
                return (crc >> 1) ^ ((crc & 1) ? 0x82F63B78u : 0u);
            }

            /* 8 unrolled to make it C++11 constexpr, single-byte CRC32-C calculation */
            static constexpr u32 crc32c_byte_sw(u32 crc, const char data) noexcept {
                return crc32c_bit_step(
                    crc32c_bit_step(
                        crc32c_bit_step(
                            crc32c_bit_step(
                                crc32c_bit_step(
                                    crc32c_bit_step(
                                        crc32c_bit_step(
                                            crc32c_bit_step(crc ^ static_cast<u8>(data)))))))));
            }

            /* Native/SSE4.2 hardware assisted or software CRC32C of a single byte */
       #if (VMAWARE_X86 && (VMAWARE_GCC || VMAWARE_CLANG))
            __attribute__((__target__("sse4.2")))
        #endif
            static u32 crc32c_byte(u32 crc, const char data) noexcept {
                #if (VMAWARE_X86)
                    if (has_sse42()) {
                        return _mm_crc32_u8(crc, static_cast<u8>(data));
                    }
                #endif
                return crc32c_byte_sw(crc, data);
            }

        #if (VMAWARE_X86 && (VMAWARE_GCC || VMAWARE_CLANG))
            __attribute__((__target__("sse4.2")))
        #endif
            static u32 crc32c(u32 crc, const void* data, const size_t len) noexcept {
                if (VMAWARE_UNLIKELY(!data || len == 0)) {
                    return crc;
                }

            #if (VMAWARE_X86)
                if (!has_sse42()) {
                    return crc32c_sw(crc, data, len);
                }

                const u8* ptr = static_cast<const u8*>(data);
                size_t i = 0;

            #if (VMAWARE_X86_64)
                const size_t qwords = len >> 3;
                u64 crc64 = crc;

                for (; i < qwords; ++i) {
                    if (i + 8 < qwords) {
                        VMAWARE_PREFETCH(ptr + ((i + 8) * sizeof(u64)), _MM_HINT_T0); /* Hardware-level prefetch instructions on CPUs ignore invalid addresses without generating page faults */
                    }
                    u64 val;
                    std::memcpy(&val, ptr + (i * sizeof(u64)), sizeof(val));
                    crc64 = _mm_crc32_u64(crc64, val);
                }
                crc = static_cast<u32>(crc64);
                i <<= 3; /* Convert QWord count to bytes */
            #else
                const size_t dwords = len >> 2;

                for (; i < dwords; ++i) {
                    u32 val;
                    std::memcpy(&val, ptr + (i * sizeof(u32)), sizeof(val));
                    crc = _mm_crc32_u32(crc, val);
                }
                i <<= 2; /* Convert DWord count to bytes */
            #endif

                /* Hash any remaining trailing bytes */
                for (; i < len; ++i) {
                    crc = _mm_crc32_u8(crc, ptr[i]);
                }

                return crc;
            #else
                return crc32c_sw(crc, data, len);
            #endif
            }
        };
    };


    struct brands {
        static constexpr const char* NULL_BRAND = "Unknown";
        static constexpr const char* VBOX = "VirtualBox";
        static constexpr const char* VMWARE = "VMware";
        static constexpr const char* VMWARE_EXPRESS = "VMware Express";
        static constexpr const char* VMWARE_ESX = "VMware ESX";
        static constexpr const char* VMWARE_GSX = "VMware GSX";
        static constexpr const char* VMWARE_WORKSTATION = "VMware Workstation";
        static constexpr const char* VMWARE_FUSION = "VMware Fusion";
        static constexpr const char* VMWARE_HARD = "VMware (with VmwareHardenedLoader)";
        static constexpr const char* BHYVE = "bhyve";
        static constexpr const char* KVM = "KVM";
        static constexpr const char* QEMU = "QEMU";
        static constexpr const char* QEMU_KVM = "QEMU+KVM";
        static constexpr const char* KVM_HYPERV = "KVM Hyper-V Enlightenment";
        static constexpr const char* QEMU_KVM_HYPERV = "QEMU+KVM Hyper-V Enlightenment";
        static constexpr const char* HYPERV = "Microsoft Hyper-V";
        static constexpr const char* HYPERV_VPC = "Microsoft Virtual PC/Hyper-V";
        static constexpr const char* PARALLELS = "Parallels";
        static constexpr const char* XEN = "Xen HVM";
        static constexpr const char* ACRN = "ACRN";
        static constexpr const char* QNX = "QNX hypervisor";
        static constexpr const char* HYBRID = "Hybrid Analysis";
        static constexpr const char* SANDBOXIE = "Sandboxie";
        static constexpr const char* DOCKER = "Docker";
        static constexpr const char* WINE = "Wine";
        static constexpr const char* VPC = "Virtual PC";
        static constexpr const char* ANUBIS = "Anubis";
        static constexpr const char* JOEBOX = "JoeBox";
        static constexpr const char* THREATEXPERT = "ThreatExpert";
        static constexpr const char* CWSANDBOX = "CWSandbox";
        static constexpr const char* COMODO = "Comodo";
        static constexpr const char* BOCHS = "Bochs";
        static constexpr const char* NVMM = "NetBSD NVMM";
        static constexpr const char* BSD_VMM = "OpenBSD VMM";
        static constexpr const char* INTEL_HAXM = "Intel HAXM";
        static constexpr const char* UNISYS = "Unisys s-Par";
        static constexpr const char* LMHS = "Lockheed Martin LMHS";
        static constexpr const char* CUCKOO = "Cuckoo";
        static constexpr const char* BLUESTACKS = "BlueStacks";
        static constexpr const char* JAILHOUSE = "Jailhouse";
        static constexpr const char* APPLE_VZ = "Apple VZ";
        static constexpr const char* INTEL_KGT = "Intel KGT (Trusty)";
        static constexpr const char* AZURE_HYPERV = "Microsoft Azure Hyper-V";
        static constexpr const char* SIMPLEVISOR = "SimpleVisor";
        static constexpr const char* HYPERV_ROOT = "Hyper-V root partition (host system)";
        static constexpr const char* UML = "User-mode Linux";
        static constexpr const char* POWERVM = "IBM PowerVM";
        static constexpr const char* GCE = "Google Compute Engine (KVM)";
        static constexpr const char* OPENSTACK = "OpenStack (KVM)";
        static constexpr const char* KUBEVIRT = "KubeVirt (KVM)";
        static constexpr const char* AWS_NITRO = "AWS Nitro System EC2 (KVM-based)";
        static constexpr const char* PODMAN = "Podman";
        static constexpr const char* WSL = "WSL";
        static constexpr const char* OPENVZ = "OpenVZ";
        static constexpr const char* BAREVISOR = "Barevisor";
        static constexpr const char* HYPERPLATFORM = "HyperPlatform";
        static constexpr const char* MINIVISOR = "MiniVisor";
        static constexpr const char* INTEL_TDX = "Intel TDX";
        static constexpr const char* LKVM = "LKVM";
        static constexpr const char* AMD_SEV = "AMD SEV";
        static constexpr const char* AMD_SEV_ES = "AMD SEV-ES";
        static constexpr const char* AMD_SEV_SNP = "AMD SEV-SNP";
        static constexpr const char* NEKO_PROJECT = "Neko Project II";
        static constexpr const char* NOIRVISOR = "NoirVisor";
        static constexpr const char* QIHOO = "Qihoo 360 Sandbox";
        static constexpr const char* DBVM = "Dark Byte's VM";
        static constexpr const char* UTM = "UTM";
        static constexpr const char* COMPAQ = "Compaq FX!32";
        static constexpr const char* INSIGNIA = "Insignia RealPC";
        static constexpr const char* CONNECTIX = "Connectix Virtual PC";
        static constexpr const char* CONTAINERD = "Containerd";

        static brand_list_t brand_list(const flagset& flags) {
            /* Run all the techniques */
            const core::run_result res = core::run_all(flags);
            const u16 score = res.points;

            brand_list_t active_brands = {};
            active_brands.reserve(MAX_BRANDS);

            for (size_t i = 0; i < MAX_BRANDS; ++i) {
                if (res.brand_scores[i] > 0) {
                    active_brands.emplace_back(std::make_pair(static_cast<brand_enum>(i), res.brand_scores[i]));
                }
            }

            /* Simple helper lambda for early filtering */
            auto remove = [&](const enum brand_enum brand) noexcept {
                for (auto it = active_brands.begin(); it != active_brands.end(); ++it) {
                    if (it->first == brand) {
                        active_brands.erase(it);
                        return;
                    }
                }
            };

            /* If all brands have a point of 0, return "Unknown" */
            if (active_brands.empty()) {
                active_brands.emplace_back(brand_enum::NULL_BRAND, 0);
                return active_brands;
            }

            /* If there's only a single brand, return it immediately */
            if (active_brands.size() == 1) {
                const enum brand_enum brand = active_brands.front().first;

                if (brand == brand_enum::HYPERV_ROOT && score > 0) {
                    active_brands.emplace_back(brand_enum::NULL_BRAND, 0);
                    remove(brand_enum::HYPERV_ROOT);
                }

                return active_brands;
            }

            /* Remove Hyper-V artifacts and Unknown if found alongside other brands */
            if (active_brands.size() > 1) {
                remove(brand_enum::HYPERV_ROOT);
                remove(brand_enum::NULL_BRAND);
            }

            /* If filtering emptied the vector, fall back to NULL_BRAND */
            if (active_brands.empty()) {
                active_brands.emplace_back(brand_enum::NULL_BRAND, 0);
            }

            /* Capture initial hit presence */
            std::bitset<MAX_BRANDS> brand_hits = {};
            for (const auto& brand : active_brands) {
                brand_hits.set(static_cast<u8>(brand.first));
            }

            struct rule {
                brand_enum a;
                brand_enum b;
                brand_enum c; /* brand_enum::NULL_BRAND if unused (double merge) */
                brand_enum result;
            };

            static constexpr rule merge_rules[] = {
                /* Double merges */
                { brand_enum::VPC, brand_enum::HYPERV, brand_enum::NULL_BRAND, brand_enum::HYPERV_VPC },

                { brand_enum::AZURE_HYPERV, brand_enum::HYPERV, brand_enum::NULL_BRAND, brand_enum::AZURE_HYPERV },
                { brand_enum::AZURE_HYPERV, brand_enum::VPC, brand_enum::NULL_BRAND, brand_enum::AZURE_HYPERV },
                { brand_enum::AZURE_HYPERV, brand_enum::HYPERV_VPC, brand_enum::NULL_BRAND, brand_enum::AZURE_HYPERV },

                { brand_enum::QEMU, brand_enum::KVM, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM },
                { brand_enum::KVM, brand_enum::HYPERV, brand_enum::NULL_BRAND, brand_enum::KVM_HYPERV },
                { brand_enum::QEMU, brand_enum::HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },
                { brand_enum::QEMU_KVM, brand_enum::HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },

                { brand_enum::KVM, brand_enum::HYPERV_VPC, brand_enum::NULL_BRAND, brand_enum::KVM_HYPERV },
                { brand_enum::QEMU, brand_enum::HYPERV_VPC, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },
                { brand_enum::QEMU_KVM, brand_enum::HYPERV_VPC, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },

                { brand_enum::KVM, brand_enum::KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::KVM_HYPERV },
                { brand_enum::QEMU, brand_enum::KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },
                { brand_enum::QEMU_KVM, brand_enum::KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },

                { brand_enum::HYPERV_VPC, brand_enum::KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::KVM_HYPERV },
                { brand_enum::HYPERV, brand_enum::KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::KVM_HYPERV },
                { brand_enum::HYPERV_VPC, brand_enum::QEMU_KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },
                { brand_enum::HYPERV, brand_enum::QEMU_KVM_HYPERV, brand_enum::NULL_BRAND, brand_enum::QEMU_KVM_HYPERV },

                /* Triple merge (retains third brand) */
                { brand_enum::QEMU, brand_enum::KVM, brand_enum::KVM_HYPERV, brand_enum::QEMU_KVM_HYPERV },

                /* VMware merges */
                { brand_enum::VMWARE, brand_enum::VMWARE_FUSION, brand_enum::NULL_BRAND, brand_enum::VMWARE_FUSION },
                { brand_enum::VMWARE, brand_enum::VMWARE_EXPRESS, brand_enum::NULL_BRAND, brand_enum::VMWARE_EXPRESS },
                { brand_enum::VMWARE, brand_enum::VMWARE_ESX, brand_enum::NULL_BRAND, brand_enum::VMWARE_ESX },
                { brand_enum::VMWARE, brand_enum::VMWARE_GSX, brand_enum::NULL_BRAND, brand_enum::VMWARE_GSX },
                { brand_enum::VMWARE, brand_enum::VMWARE_WORKSTATION, brand_enum::NULL_BRAND, brand_enum::VMWARE_WORKSTATION },

                { brand_enum::VMWARE_HARD, brand_enum::VMWARE, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD },
                { brand_enum::VMWARE_HARD, brand_enum::VMWARE_FUSION, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD },
                { brand_enum::VMWARE_HARD, brand_enum::VMWARE_EXPRESS, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD },
                { brand_enum::VMWARE_HARD, brand_enum::VMWARE_ESX, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD },
                { brand_enum::VMWARE_HARD, brand_enum::VMWARE_GSX, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD },
                { brand_enum::VMWARE_HARD, brand_enum::VMWARE_WORKSTATION, brand_enum::NULL_BRAND, brand_enum::VMWARE_HARD }
            };

            std::bitset<MAX_BRANDS> current_active = brand_hits;
            std::array<brand_score_t, MAX_BRANDS> active_scores{};

            for (const auto& brand : active_brands) {
                active_scores[static_cast<u8>(brand.first)] = brand.second;
            }

            /* Evaluate merge rules */
            for (const auto& rule : merge_rules) {
                const u8 a_idx = static_cast<u8>(rule.a);
                const u8 b_idx = static_cast<u8>(rule.b);
                const u8 c_idx = static_cast<u8>(rule.c);
                const u8 res_idx = static_cast<u8>(rule.result);

                const bool a_hit = brand_hits.test(a_idx);
                const bool b_hit = brand_hits.test(b_idx);

                const bool c_hit = (rule.c == brand_enum::NULL_BRAND) || brand_hits.test(c_idx);

                if (a_hit && b_hit && c_hit) {
                    current_active.reset(a_idx);
                    current_active.reset(b_idx);
                    if (rule.c != brand_enum::NULL_BRAND) {
                        current_active.reset(c_idx);
                    }
                    current_active.set(res_idx);
                    active_scores[res_idx] = 2; /* default merged score assignment */
                }
            }

            /* Reconstruct active list */
            active_brands.clear();
            for (size_t i = 0; i < MAX_BRANDS; ++i) {
                if (current_active.test(i)) {
                    active_brands.emplace_back(static_cast<brand_enum>(i), active_scores[i]);
                }
            }

            if (active_brands.size() > 1) {
                std::sort(active_brands.begin(), active_brands.begin() + static_cast<std::ptrdiff_t>(active_brands.size()), [](
                    const brand_element_t& a,
                    const brand_element_t& b
                ) {
                    return a.second > b.second; /* .second is brand score */  
                } );
            }

            return active_brands;
        }

        static VMAWARE_CONSTEXPR const char* brand_enum_to_string(const brand_enum brand) noexcept {
            switch (brand) {
                case brand_enum::VBOX:                  return VM::brands::VBOX;
                case brand_enum::VMWARE:                return VM::brands::VMWARE;
                case brand_enum::VMWARE_EXPRESS:        return VM::brands::VMWARE_EXPRESS;
                case brand_enum::VMWARE_ESX:            return VM::brands::VMWARE_ESX;
                case brand_enum::VMWARE_GSX:            return VM::brands::VMWARE_GSX;
                case brand_enum::VMWARE_WORKSTATION:    return VM::brands::VMWARE_WORKSTATION;
                case brand_enum::VMWARE_FUSION:         return VM::brands::VMWARE_FUSION;
                case brand_enum::VMWARE_HARD:           return VM::brands::VMWARE_HARD;
                case brand_enum::BHYVE:                 return VM::brands::BHYVE;
                case brand_enum::KVM:                   return VM::brands::KVM;
                case brand_enum::QEMU:                  return VM::brands::QEMU;
                case brand_enum::QEMU_KVM:              return VM::brands::QEMU_KVM;
                case brand_enum::KVM_HYPERV:            return VM::brands::KVM_HYPERV;
                case brand_enum::QEMU_KVM_HYPERV:       return VM::brands::QEMU_KVM_HYPERV;
                case brand_enum::HYPERV:                return VM::brands::HYPERV;
                case brand_enum::HYPERV_VPC:            return VM::brands::HYPERV_VPC;
                case brand_enum::PARALLELS:             return VM::brands::PARALLELS;
                case brand_enum::XEN:                   return VM::brands::XEN;
                case brand_enum::ACRN:                  return VM::brands::ACRN;
                case brand_enum::QNX:                   return VM::brands::QNX;
                case brand_enum::HYBRID:                return VM::brands::HYBRID;
                case brand_enum::SANDBOXIE:             return VM::brands::SANDBOXIE;
                case brand_enum::DOCKER:                return VM::brands::DOCKER;
                case brand_enum::WINE:                  return VM::brands::WINE;
                case brand_enum::VPC:                   return VM::brands::VPC;
                case brand_enum::ANUBIS:                return VM::brands::ANUBIS;
                case brand_enum::JOEBOX:                return VM::brands::JOEBOX;
                case brand_enum::THREATEXPERT:          return VM::brands::THREATEXPERT;
                case brand_enum::CWSANDBOX:             return VM::brands::CWSANDBOX;
                case brand_enum::COMODO:                return VM::brands::COMODO;
                case brand_enum::BOCHS:                 return VM::brands::BOCHS;
                case brand_enum::NVMM:                  return VM::brands::NVMM;
                case brand_enum::BSD_VMM:               return VM::brands::BSD_VMM;
                case brand_enum::INTEL_HAXM:            return VM::brands::INTEL_HAXM;
                case brand_enum::UNISYS:                return VM::brands::UNISYS;
                case brand_enum::LMHS:                  return VM::brands::LMHS;
                case brand_enum::CUCKOO:                return VM::brands::CUCKOO;
                case brand_enum::BLUESTACKS:            return VM::brands::BLUESTACKS;
                case brand_enum::JAILHOUSE:             return VM::brands::JAILHOUSE;
                case brand_enum::APPLE_VZ:              return VM::brands::APPLE_VZ;
                case brand_enum::INTEL_KGT:             return VM::brands::INTEL_KGT;
                case brand_enum::AZURE_HYPERV:          return VM::brands::AZURE_HYPERV;
                case brand_enum::SIMPLEVISOR:           return VM::brands::SIMPLEVISOR;
                case brand_enum::HYPERV_ROOT:           return VM::brands::HYPERV_ROOT;
                case brand_enum::UML:                   return VM::brands::UML;
                case brand_enum::POWERVM:               return VM::brands::POWERVM;
                case brand_enum::GCE:                   return VM::brands::GCE;
                case brand_enum::OPENSTACK:             return VM::brands::OPENSTACK;
                case brand_enum::KUBEVIRT:              return VM::brands::KUBEVIRT;
                case brand_enum::AWS_NITRO:             return VM::brands::AWS_NITRO;
                case brand_enum::PODMAN:                return VM::brands::PODMAN;
                case brand_enum::WSL:                   return VM::brands::WSL;
                case brand_enum::OPENVZ:                return VM::brands::OPENVZ;
                case brand_enum::BAREVISOR:             return VM::brands::BAREVISOR;
                case brand_enum::HYPERPLATFORM:         return VM::brands::HYPERPLATFORM;
                case brand_enum::MINIVISOR:             return VM::brands::MINIVISOR;
                case brand_enum::INTEL_TDX:             return VM::brands::INTEL_TDX;
                case brand_enum::LKVM:                  return VM::brands::LKVM;
                case brand_enum::AMD_SEV:               return VM::brands::AMD_SEV;
                case brand_enum::AMD_SEV_ES:            return VM::brands::AMD_SEV_ES;
                case brand_enum::AMD_SEV_SNP:           return VM::brands::AMD_SEV_SNP;
                case brand_enum::NEKO_PROJECT:          return VM::brands::NEKO_PROJECT;
                case brand_enum::NOIRVISOR:             return VM::brands::NOIRVISOR;
                case brand_enum::QIHOO:                 return VM::brands::QIHOO;
                case brand_enum::DBVM:                  return VM::brands::DBVM;
                case brand_enum::UTM:                   return VM::brands::UTM;
                case brand_enum::COMPAQ:                return VM::brands::COMPAQ;
                case brand_enum::INSIGNIA:              return VM::brands::INSIGNIA;
                case brand_enum::CONNECTIX:             return VM::brands::CONNECTIX;
                case brand_enum::CONTAINERD:            return VM::brands::CONTAINERD;
                /* do not modify placement of NULL_BRAND, it's used as an anchor point to count the number of brands */
                case brand_enum::NULL_BRAND:            return VM::brands::NULL_BRAND;
            }

            return "Invalid";
        }
        
        static std::string brand_multiple(const brand_list_t& list) {
            std::string buffer = {};
            buffer += brands::brand_enum_to_string(list[0].first);

            for (size_t i = 1; i < list.size(); i++) {
                buffer += " or ";
                buffer += brands::brand_enum_to_string(list[i].first);
            }

            return buffer;
        }

        static std::string brand_multiple(const flagset& flags = core::generate_default()) {
            const brand_list_t& list = brands::brand_list(flags);
            const std::string& buffer = brand_multiple(list);

            return buffer;
        }

        static enum brand_enum brand_single(const brand_list_t& list) noexcept {
            const brand_element_t brand = list.front();
            return brand.first;
        }

        static brand_enum brand_single(const flagset& flags = core::generate_default()) {
            const brand_list_t list = brands::brand_list(flags);
            return brand_single(list);
        }
    };

// START OF PRIVATE VM DETECTION TECHNIQUE DEFINITIONS

#if (VMAWARE_MSVC)
    #pragma region "x86"
#endif

#if 1 /* meant for closing this whole section in the IDE */
    /**
     * @brief Check CPUID output of manufacturer ID for known VMs/hypervisors at leaf 0 and 0x40000000-0x40000100
     * @category x86
     * @implements VM::VMID
     */
     VMAWARE_TECHNIQUE vmid() {
    #if (!VMAWARE_X86)
        return false;
    #else
         return (
             cpu::vmid_template(cpu::leaf::basic_info) ||
             cpu::vmid_template(cpu::leaf::hypervisor) ||
             cpu::vmid_template(cpu::leaf::hv_enlightenment)
         );
    #endif
    }


    /**
     * @brief Check if CPU brand model contains any VM-specific string snippets
     * @category x86
     * @implements VM::CPU_BRAND
     */
     VMAWARE_TECHNIQUE cpu_brand() {
     #if (!VMAWARE_X86)
         return false;
     #else
         const char* brand = cpu::get_brand();

         if (!brand) {
             return false;
         }

         if (string::starts_with(brand, "QEMU Virtual CPU version")) {
             return core::add(brand_enum::QEMU);
         }

         struct check_t {
             const char* text;
             brand_enum brand;
         };

         static constexpr check_t checks[] = {
             { "qemu",       brand_enum::QEMU },
             { "kvm",        brand_enum::KVM },
             { "vbox",       brand_enum::VBOX },
             { "virtualbox", brand_enum::VBOX },
             { "bhyve",      brand_enum::BHYVE },
             { "parallels",  brand_enum::PARALLELS }
         };

         for (const auto& c : checks) {
             if (string::find(brand, c.text)) {
                 vma_debug("CPU_BRAND: match = ", c.text);
                 return core::add(c.brand);
             }
         }

         if (
             string::find(brand, "monitor")    ||
             string::find(brand, "hypervisor") ||
             string::find(brand, "hvisor")
            )
         {
             vma_debug("CPU_BRAND: generic virtualization match");
             return true;
         }

         return false;
     #endif
     }


    /**
     * @brief Check if hypervisor feature bit in CPUID ECX bit 31 is enabled
     * @category x86
     * @implements VM::HYPERVISOR_BIT
     */
    VMAWARE_TECHNIQUE hypervisor_bit() {
    #if (!VMAWARE_X86)
        return false;
    #else
        u32 eax = 0;
        u32 ebx = 0; 
        u32 ecx = 0; 
        u32 edx = 0;

        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::features);
        constexpr u32 HYPERVISOR_MASK = (1u << 31);
        const hyperx_state state = util::hyper_x();

        if (ecx & HYPERVISOR_MASK) {
            /* If hypervisor bit is enabled, but we're in a root partition, prevent it from flagging */
            if (state == HYPERV_HOST) {
                return false;
            }

            return true;
        }

        /* If hypervisor bit is disabled, but VMAware detects Hyper-V signals, we're in an impossible situation (patching) */
        if (state == HYPERV_HOST) {
            return true;
        }

        return false;
    #endif
    }


    /**
     * @brief Check for hypervisor brand string length
     * @category x86
     * @implements VM::HYPERVISOR_STR
     */
    VMAWARE_TECHNIQUE hypervisor_str() {
    #if (!VMAWARE_X86)
        return false;
    #else
        if (util::hyper_x() == HYPERV_HOST) {
            return false;
        }

        alignas(int) char out[sizeof(i32) * 4 + 1] = { 0 }; /* e*x size + number of e*x registers + null terminator */
        int regs[4] = { 0 };

        cpu::cpuid(regs, cpu::leaf::hypervisor);
        std::memcpy(out, regs, sizeof(regs));

        vma_debug("HYPERVISOR_STR: eax: ", static_cast<u32>(regs[0]),
            ", ebx: ", static_cast<u32>(regs[1]),
            ", ecx: ", static_cast<u32>(regs[2]),
            ", edx: ", static_cast<u32>(regs[3])
        );

        return (strlen(out + 4) >= 4);
    #endif  
    }
    

    /**
     * @brief Check for various Bochs-related emulation oversights through CPU checks
     * @category x86
     * @author Discovered by Peter Ferrie, Senior Principal Researcher, Symantec Advanced Threat Research peter_ferrie@symantec.com
     * @implements VM::BOCHS_CPU
     */
    VMAWARE_TECHNIQUE bochs_cpu() {
    #if (!VMAWARE_X86)
        return false;
    #else
        const bool intel = cpu::is_intel();
        const bool amd = cpu::is_amd();

        if (!(intel || amd)) {
            vma_debug("BOCHS_CPU: neither AMD or Intel detected, returned false");
            return false;
        }

        const char* brand = cpu::get_brand();

        if (intel) {
            /* Bochs hardcodes 8 trailing spaces with no CPU clock frequency */
            if (brand && (strcmp(brand, "              Intel(R) Pentium(R) 4 CPU        ") == 0 ||
                strcmp(brand, "Intel(R) Pentium(R) 4 CPU") == 0)) {
                vma_debug("BOCHS_CPU: technique 1 found");
                return core::add(brand_enum::BOCHS);
            }
        }
        else if (amd) {
            /* "processor" should have a capital P */
            if (brand && (strcmp(brand, "AMD Athlon(tm) processor") == 0 ||
                strstr(brand, "AMD Athlon(tm) processor") != nullptr)) {
                vma_debug("BOCHS_CPU: technique 2 found");
                return core::add(brand_enum::BOCHS);
            }

            /* Check for absence of AMD easter egg ("IT'S HAMMER TIME") */
            if (!cpu::is_leaf_supported(cpu::leaf::features)) {
                return false;
            }

            /* To not false flag Microsoft's x64-on-ARM emulator */
            if (brand && (strstr(brand, "Virtual CPU") != nullptr || strstr(brand, "AMD") == nullptr)) {
                return false;
            }

            u32 unused = 0;
            u32 eax = 0;
            cpu::cpuid(eax, unused, unused, unused, cpu::leaf::features);

            auto is_k8 = [](const u32 eax) noexcept -> bool {
                const u32 base_family = (eax >> 8) & 0xF;
                const u32 extended_family = (eax >> 20) & 0xFF;

                return (base_family == 0xF && extended_family == 0);
            };

            if (!is_k8(eax)) {
                return false;
            }

            u32 ecx_bochs = 0;
            cpu::cpuid(unused, unused, ecx_bochs, unused, cpu::leaf::amd_easter_egg);

            /* Real K8 returns 0x2052454D on ECX ("MER "). Bochs returns 0 */
            if (ecx_bochs == 0) {
                vma_debug("BOCHS_CPU: technique 3 found");
                return core::add(brand_enum::BOCHS);
            }
        }

        return false;
    #endif
    }
      

    /**
     * @brief Check for CPUID signatures that reveal the presence of a hypervisor
     * @category x86
     * @implements VM::CPUID_SIGNATURE
     */
    VMAWARE_TECHNIQUE cpuid_signature() {
    #if (!VMAWARE_X86)
        return false;
    #else
        u32 eax = 0;
        u32 ebx = 0;
        u32 ecx = 0;
        u32 edx = 0;
        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::hv_interface);

        constexpr u32 simplevisor = 0x00766853; /* " vhS" */

        vma_debug("CPUID_SIGNATURE: eax = 0x", std::hex, eax);

        if (eax == simplevisor) {
            return core::add(brand_enum::SIMPLEVISOR);
        }

        if (util::hyper_x() == HYPERV_HOST) {
            return false;
        }

        if (cpu::is_intel()) {
            const bool has_leaf_b = cpu::is_leaf_supported(cpu::leaf::ext_topology);
            const bool has_leaf_1f = cpu::is_leaf_supported(cpu::leaf::v2_ext_topology);

            /* If neither extended topology leaf is supported, we can't perform the check */
            if (!has_leaf_b && !has_leaf_1f) {
                return false;
            }

            u32 l1_eax = 0;
            u32 l1_ebx = 0;
            u32 l1_ecx = 0;
            u32 l1_edx = 0;

            u32 vb_eax = 0;
            u32 vb_ebx = 0;
            u32 vb_ecx = 0;
            u32 vb_edx = 0;

            u32 v1f_eax = 0;
            u32 v1f_ebx = 0;
            u32 v1f_ecx = 0;
            u32 v1f_edx = 0;

            u32 initial_apic_id = 0;

        #if (VMAWARE_WINDOWS)
            constexpr KAFFINITY one = 1;
            const HANDLE current_thread = reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-2));

            GROUP_AFFINITY prev{};
            if (!GetThreadGroupAffinity(current_thread, &prev)) {
                return false;
            }
            GROUP_AFFINITY aff{ prev.Mask & (~prev.Mask + one), prev.Group,{} };
            if (!SetThreadGroupAffinity(current_thread, &aff, nullptr)) {
                return false;
            }

            cpu::cpuid(l1_eax, l1_ebx, l1_ecx, l1_edx, cpu::leaf::features, 0);

            if (has_leaf_b) {
                cpu::cpuid(vb_eax, vb_ebx, vb_ecx, vb_edx, cpu::leaf::ext_topology, 0);
            }

            if (has_leaf_1f) {
                cpu::cpuid(v1f_eax, v1f_ebx, v1f_ecx, v1f_edx, cpu::leaf::v2_ext_topology, 0);
            }

            SetThreadGroupAffinity(current_thread, &prev, nullptr);

            initial_apic_id = (l1_ebx >> 24) & 0xFF; /* Initial APIC ID */
        #elif (VMAWARE_LINUX)
            const pthread_t self = pthread_self();
            cpu_set_t prev{}, aff{};
            if (pthread_getaffinity_np(self, sizeof(prev), &prev) != 0) {
                return false;
            }
            CPU_ZERO(&aff);
            for (int i = 0; i < CPU_SETSIZE; ++i) {
                if (CPU_ISSET(i, &prev)) {
                    CPU_SET(i, &aff);
                    break;
                }
            }
            if (pthread_setaffinity_np(self, sizeof(aff), &aff) != 0) {
                return false;
            }

            cpu::cpuid(l1_eax, l1_ebx, l1_ecx, l1_edx, cpu::leaf::features, 0);

            if (has_leaf_b) {
                cpu::cpuid(vb_eax, vb_ebx, vb_ecx, vb_edx, cpu::leaf::ext_topology, 0);
            }

            if (has_leaf_1f) {
                cpu::cpuid(v1f_eax, v1f_ebx, v1f_ecx, v1f_edx, cpu::leaf::v2_ext_topology, 0);
            }

            pthread_setaffinity_np(self, sizeof(prev), &prev);

            initial_apic_id = (l1_ebx >> 24) & 0xFF; /* Initial APIC ID */
        #else
            u32 aba_start = 0;
            u32 aba_end = 0;

            u32 unused = 0;
            int retries = 0;

            /*
             * Triple-read ABA pattern to detect thread migration and bounded to 8 retries
             * leaf 1's Initial APIC ID is the ABA guard
             */
            for (;;) {
                cpu::cpuid(l1_eax, l1_ebx, l1_ecx, l1_edx, cpu::leaf::features, 0);
                aba_start = (l1_ebx >> 24) & 0xFF; /* Initial APIC ID */

                if (has_leaf_b) {
                    cpu::cpuid(vb_eax, vb_ebx, vb_ecx, vb_edx, cpu::leaf::ext_topology, 0);
                }

                if (has_leaf_1f) {
                    cpu::cpuid(v1f_eax, v1f_ebx, v1f_ecx, v1f_edx, cpu::leaf::v2_ext_topology, 0);
                }

                cpu::cpuid(unused, l1_ebx, unused, unused, cpu::leaf::features, 0);
                aba_end = (l1_ebx >> 24) & 0xFF;

                if (aba_start == aba_end || ++retries >= 8) {
                    break;
                }
            }

            /*
             * If we hit the retry limit and the thread is still migrating,
             * abort the check to prevent false positives
             */
            if (aba_start != aba_end) {
                return false;
            }

            initial_apic_id = aba_start;
        #endif

            /* Check Leaf 0x0B against Leaf 1 */
            if (has_leaf_b) {
                const u32 vb_level = (vb_ecx >> 8) & 0xFF;

                if (vb_level != 0) {
                    /* If x2APIC ID is < 255, Initial APIC ID must match exactly */
                    if (vb_edx < 255 && (vb_edx & 0xFF) != initial_apic_id) {
                        return true;
                    }
                }
            }

            /* Check Leaf 0x1F against Leaf 1, and cross-check with 0x0B */
            if (has_leaf_1f) {
                const u32 v1f_level = (v1f_ecx >> 8) & 0xFF;

                if (v1f_level != 0) {
                    /* If x2APIC ID is < 255, Initial APIC ID must match exactly */
                    if (v1f_edx < 255 && (v1f_edx & 0xFF) != initial_apic_id) {
                        return true;
                    }

                    /* Cross-check 0x0B vs 0x1F if both are supported and valid */
                    if (has_leaf_b) {
                        const u32 vb_level = (vb_ecx >> 8) & 0xFF;
                        if (vb_level != 0 && vb_edx != v1f_edx) {
                            return true;
                        }
                    }
                }
            }
        }
        else if (cpu::is_amd()) {
            const bool has_leaf_7 = cpu::is_leaf_supported(cpu::leaf::ext_features);

            if (!has_leaf_7) {
                return false;
            }

            u32 l7_eax = 0;
            u32 l7_ebx = 0;
            u32 l7_ecx = 0;
            u32 l7_edx = 0;
            cpu::cpuid(l7_eax, l7_ebx, l7_ecx, l7_edx, cpu::leaf::ext_features, 0);

            /*
             * Intel enumerates hardware mitigations in Leaf 7.0.EDX:
             * Bit 26: IBRS and IBPB
             * Bit 27: STIBP
             * Bit 31: SSBD
             *
             * AMD processors strictly reserve these bits (force them to 0)
             * and instead enumerate their mitigations in Leaf 0x80000008.EBX
             */
            const bool has_intel_ibrs = (l7_edx & (1 << 26)) != 0;
            const bool has_intel_stibp = (l7_edx & (1 << 27)) != 0;
            const bool has_intel_ssbd = (l7_edx & (1 << 31)) != 0;

            if (has_intel_ibrs || has_intel_stibp || has_intel_ssbd) {
                return true;
            }
        }

        constexpr u32 invalid_leaf = 0x04201337u;
        constexpr u32 hv_leaf = 0x40000000u;
        constexpr u32 subleaf = 0u;
        std::array<i32, 4> inv{}, hv{};

        #if (VMAWARE_WINDOWS)
            constexpr KAFFINITY one = 1;
            const HANDLE current_thread = reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-2));

            GROUP_AFFINITY prev{};
            if (!GetThreadGroupAffinity(current_thread, &prev)) {
                return false;
            }
            GROUP_AFFINITY aff{ prev.Mask & (~prev.Mask + one), prev.Group,{} };
            if (!SetThreadGroupAffinity(current_thread, &aff, nullptr)) {
                return false;
            }

            cpu::cpuid(inv.data(), invalid_leaf, subleaf);
            cpu::cpuid(hv.data(), hv_leaf, subleaf);

            SetThreadGroupAffinity(current_thread, &prev, nullptr);
            return inv != hv;
        #elif (VMAWARE_LINUX)
            const pthread_t self = pthread_self();
            cpu_set_t prev{}, aff{};
            if (pthread_getaffinity_np(self, sizeof(prev), &prev) != 0) {
                return false;
            }
            CPU_ZERO(&aff);
            for (int i = 0; i < CPU_SETSIZE; ++i) {
                if (CPU_ISSET(i, &prev)) {
                    CPU_SET(i, &aff);
                    break;
                }
            }
            if (pthread_setaffinity_np(self, sizeof(aff), &aff) != 0) {
                return false;
            }

            cpu::cpuid(inv.data(), invalid_leaf, subleaf);
            cpu::cpuid(hv.data(), hv_leaf, subleaf);

            pthread_setaffinity_np(self, sizeof(prev), &prev);
            return inv != hv;
        #elif (VMAWARE_APPLE)
            auto apic_id = []() noexcept -> u32 {
                u32 a = 0u, b = 0u, c = 0u, d = 0u;
                cpu::cpuid(a, b, c, d, 0u, 0u);
                if (a >= 0x0Bu) {
                    cpu::cpuid(a, b, c, d, 0x0Bu, 0u);
                    return d;
                }
                cpu::cpuid(a, b, c, d, 1u, 0u);
                return b >> 24;
            };

            for (u32 i = 0u; i < 4u; ++i) {
                const u32 before = apic_id();
                cpu::cpuid(inv.data(), invalid_leaf, subleaf);
                cpu::cpuid(hv.data(), hv_leaf, subleaf);
                if (before == apic_id()) {
                    return inv != hv;
                }
            }
        #endif
    #endif
    }
                
                
    /**
     * @brief Check for Intel KGT (Trusty branch) hypervisor signature in CPUID
     * @link https://github.com/intel/ikgt-core/blob/7dfd4d1614d788ec43b02602cce7a272ef8d5931/vmm/vmexit/vmexit_cpuid.c
     * @category x86
     * @implements VM::KGT_SIGNATURE
     */
    VMAWARE_TECHNIQUE intel_kgt_signature() {
    #if (!VMAWARE_X86)
        return false;
    #else
        u32 unused = 0;
        u32 ecx = 0; 
        u32 edx = 0;
        cpu::cpuid(unused, unused, ecx, edx, cpu::leaf::hv_privileges);

        constexpr u32 ECX_SIG = 0x4D4D5645u; /* 'EVMM' */
        constexpr u32 EDX_SIG = 0x43544E49u; /* 'INTC' */

        if (ecx == ECX_SIG && edx == EDX_SIG) {
            return core::add(brand_enum::INTEL_KGT);
        }

        return false;
    #endif
    }


    /**
     * @brief Check for hypervisor overhead by measuring instruction and exception latency
     * @category Windows, x86
     * @implements VM::TIMER
     */
    VMAWARE_TECHNIQUE timer() VMAWARE_SERIALIZE {
    #if (VMAWARE_X86 && VMAWARE_WINDOWS)
        static const vmaware_technique timer_result = []() -> vmaware_technique {
            if (util::is_x86_process_on_arm()) {
                vma_debug("TIMER: Running inside a binary translation layer");
                return false;
            }

            bool has_sse2 = false;
            const timer::config::serialize_mode barrier_mode = timer::config::detect_serialize_mode(has_sse2);
            if (!has_sse2 && barrier_mode != timer::config::serialize_mode::serialize_insn) {
                vma_debug("TIMER: CPU lacks SSE2 support for fence-based timing");
                return false;
            }
            vma_debug("TIMER: Barrier mode (0=SERIALIZE, 1=LFENCE, 2=MFENCE): ", static_cast<int>(barrier_mode));

            const GROUP_AFFINITY trigger_affinity = timer::scheduler::get_mask(true);
            static GROUP_AFFINITY counter_affinity{};
            counter_affinity = timer::scheduler::get_mask(false);

            if (!trigger_affinity.Mask || !counter_affinity.Mask) {
                return false;
            }

            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                return false;
            }

            constexpr const char* function_names[] = {
                "ZwRaiseException"
            };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            using zw_raise_exception_fn = NTSTATUS(__stdcall*)(PEXCEPTION_RECORD, PCONTEXT, BOOLEAN);
            zw_raise_exception_fn zw_raise_exception = reinterpret_cast<zw_raise_exception_fn>(functions[0]);
            if (!zw_raise_exception) {
                return false;
            }

            /* Calculation of minimum threshold for instrution latency */
            double threshold = 2.75;
            if (util::hyper_x() == HYPERV_HOST) {
                vma_debug("TIMER: Hyper-V detected, running nested checks");
                threshold = 200.0;
            }

            VMAWARE_CONSTEXPR const u32 ct_seed = timer::config::get_seed();
            const size_t batch_size = timer::config::generate_batch_size(ct_seed);

            std::vector<timer::timer_tick_t> vm_samples(batch_size), ref_samples(batch_size); /* pre page-fault MMU, we won't warm-up cpuid samples for the P-states intentionally */
            std::vector<timer::timer_tick_t> api_samples(batch_size), db_samples(batch_size);

            /* Pre-reserve active sample vectors to eliminate ANY dynamic heap allocations inside the trial loop */
            std::vector<timer::timer_tick_t> active_vm_samples, active_ref_samples;
            std::vector<timer::timer_tick_t> active_api_samples, active_db_samples;

            active_vm_samples.reserve(batch_size);
            active_ref_samples.reserve(batch_size);          
            active_api_samples.reserve(batch_size);
            active_db_samples.reserve(batch_size);

            /* Lock the memory for the samples to prevent soft #PF during timing if permissions are enough */
            const bool vm_samples_locked = VirtualLock(vm_samples.data(), batch_size * sizeof(timer::timer_tick_t));
            const bool ref_samples_locked = VirtualLock(ref_samples.data(), batch_size * sizeof(timer::timer_tick_t));
            const bool api_samples_locked = VirtualLock(api_samples.data(), batch_size * sizeof(timer::timer_tick_t));
            const bool db_samples_locked = VirtualLock(db_samples.data(), batch_size * sizeof(timer::timer_tick_t));

            static const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);
            const HANDLE current_process = reinterpret_cast<HANDLE>(-1LL);

            GROUP_AFFINITY old_affinity{};
            const DWORD old_process_priority = GetPriorityClass(current_process);
            const int old_thread_priority = GetThreadPriority(current_thread);

            auto cleanup = [&]() noexcept {
                SetThreadPriorityBoost(current_thread, FALSE);
                SetThreadPriority(current_thread, old_thread_priority);
                SetPriorityClass(current_process, old_process_priority);
                SetThreadGroupAffinity(current_thread, &old_affinity, nullptr);
                if (vm_samples_locked) {
                    VirtualUnlock(vm_samples.data(), batch_size * sizeof(timer::timer_tick_t));
                }
                if (ref_samples_locked) {
                    VirtualUnlock(ref_samples.data(), batch_size * sizeof(timer::timer_tick_t));
                }
                if (api_samples_locked) {
                    VirtualUnlock(api_samples.data(), batch_size * sizeof(timer::timer_tick_t));
                }
                if (db_samples_locked) {
                    VirtualUnlock(db_samples.data(), batch_size * sizeof(timer::timer_tick_t));
                }
            };

            /* Prepare threads for check */
            SetThreadGroupAffinity(current_thread, &trigger_affinity, &old_affinity);
            SetPriorityClass(current_process, ABOVE_NORMAL_PRIORITY_CLASS); /* ABOVE_NORMAL_PRIORITY_CLASS + THREAD_PRIORITY_HIGHEST = 12 base priority */
            SetThreadPriority(current_thread, THREAD_PRIORITY_HIGHEST);
            SetThreadPriorityBoost(current_thread, TRUE); /* Disable dynamic thread priority adjustments by Windows, not turbo boosts by the hardware itself */

            static timer::cache_state state;
            static_assert(alignof(timer::cache_state) >= 64, "VMAware: timer::cache_state must be aligned to 64 bytes to prevent cache-line thrashing (false sharing).");
            static_assert(std::is_standard_layout<timer::cache_state>::value, "VMAware: timer::cache_state must be standard layout for predictable memory offsets.");

            state.counter = 0;
            state.start_test.store(false, std::memory_order_relaxed);
            state.test_done.store(false, std::memory_order_relaxed);

            /* Our software clock */
            auto counter_thread = []() noexcept -> void {
                SetThreadGroupAffinity(current_thread, &counter_affinity, nullptr);
                SetThreadPriority(current_thread, THREAD_PRIORITY_HIGHEST); /* Decrease chance of being rescheduled */
                SetThreadPriorityBoost(current_thread, TRUE); /* Disable dynamic boosts */

                timer::timer_tick_t local_counter = state.counter;

                /* Better than calling incq in inline asm, as this forces standard increment cache behavior */
                #define TICK8() \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter; \
                    local_counter++; state.counter = local_counter;

                #define TICK64() \
                    TICK8(); TICK8(); TICK8(); TICK8(); \
                    TICK8(); TICK8(); TICK8(); TICK8();

                #define TICK512() \
                    TICK64(); TICK64(); TICK64(); TICK64(); \
                    TICK64(); TICK64(); TICK64(); TICK64();

                while (!state.start_test.load(std::memory_order_acquire)) {}

                while (!state.test_done.load(std::memory_order_relaxed)) {
                    TICK512(); TICK512(); TICK512(); TICK512();
                    TICK512(); TICK512(); TICK512(); TICK512();
                }
                #undef TICK512
                #undef TICK64
                #undef TICK8
            };

            /* To isolate the SEH frame from C++ unwinding scopes */
            struct exception_handler {
                /* Fix buggy drivers leaving BTF = 1; https://github.com/huanyuejue/OpenSteamTool/issues/17 */
                static VMAWARE_NOINLINE void db_branch_sink(volatile u8* guard) noexcept {
                    *guard = 1;
                }

                static VMAWARE_NOINLINE void execute_db() noexcept {
                    volatile u8 trap_guard = 0;

                    __try {
                    #if (VMAWARE_MSVC)
                        const auto orig_eflags = __readeflags();
                        __writeeflags(orig_eflags | 0x100U);
                        __nop();
                        db_branch_sink(&trap_guard); /* Guaranteed taken branch for IA32_DEBUGCTL.BTF = 1 */
                        __writeeflags(orig_eflags);   /* Never leak TF = 1 if #DB did not fire */
                    #elif (VMAWARE_X86_64)
                        __asm__ volatile (
                            "pushfq \n\t"
                            "pushfq \n\t"
                            "orq $0x100, (%%rsp) \n\t"
                            "popfq \n\t"
                            "nop \n\t"
                            "jmp 1f \n\t"             /* Taken branch inside __try (to handle BTF=1) */
                            "1: \n\t"
                            "nop \n\t"
                            "popfq \n\t"
                            :
                        :
                            : "cc", "memory"
                        );
                        trap_guard = 1;
                    #else
                        __asm__ volatile (
                            "pushfl \n\t"
                            "pushfl \n\t"
                            "orl $0x100, (%%esp) \n\t"
                            "popfl \n\t"
                            "nop \n\t"
                            "jmp 1f \n\t"              /* Taken branch inside __try (to handle BTF=1) */
                            "1: \n\t"
                            "nop \n\t"
                            "popfl \n\t"
                            :
                        :
                            : "cc", "memory"
                        );
                        trap_guard = 1;
                    #endif
                    }
                    __except (
                        GetExceptionCode() == EXCEPTION_SINGLE_STEP
                        ? (GetExceptionInformation()->ContextRecord->EFlags &= ~0x100U, EXCEPTION_CONTINUE_EXECUTION)
                        : EXCEPTION_CONTINUE_SEARCH
                    ) {}

                    VMAWARE_UNUSED(trap_guard);
                }

                /* decltype to resolve the local function pointer type without template keywords */
                static VMAWARE_NO_CFG void nt_raise_exception(
                    decltype(zw_raise_exception) zw_raise,
                    EXCEPTION_RECORD* er,
                    CONTEXT* ctx,
                    volatile bool* flag
                ) noexcept {
                    __try {
                    #if (VMAWARE_X86_64)
                        RtlCaptureContext(ctx);
                    #else
                        /* On x86_32, RtlCaptureContext is unreliable under clang-cl with FPO */
                        ctx->ContextFlags = CONTEXT_CONTROL;
                        uintptr_t current_esp = 0;
                        uintptr_t current_ebp = 0;
                        uintptr_t current_eip = 0;
                        u32 current_cs = 0;
                        u32 current_ss = 0;
                        u32 current_eflags = 0;

                        #if (VMAWARE_MSVC) /* This matches clang-cl on purpose */
                            __asm {
                                mov current_esp, esp
                                mov current_ebp, ebp

                                xor eax, eax
                                mov ax, cs
                                mov current_cs, eax

                                xor eax, eax
                                mov ax, ss
                                mov current_ss, eax

                                call get_eip
                                get_eip :
                                pop eax
                                    mov current_eip, eax
                            }
                            current_eflags = static_cast<u32>(__readeflags());
                        #else
                            __asm__ volatile(
                                "movl %%esp, %0 \n\t"
                                "movl %%ebp, %1 \n\t"
                                "mov %%cs, %2 \n\t"
                                "mov %%ss, %3 \n\t"
                                "pushfl \n\t"
                                "popl %4 \n\t"
                                "call 1f \n\t"
                                "1: \n\t"
                                "popl %5 \n\t"
                                : "=r"(current_esp), "=r"(current_ebp), "=r"(current_cs), "=r"(current_ss), "=r"(current_eflags), "=r"(current_eip)
                             );
                        #endif

                        ctx->Esp = current_esp;
                        ctx->Ebp = current_ebp;
                        ctx->Eip = current_eip;
                        ctx->SegCs = current_cs;
                        ctx->SegSs = current_ss;
                        ctx->EFlags = current_eflags;
                    #endif
                        * flag = true;
                        zw_raise(er, ctx, 1);
                    }
                    __except (
                        GetExceptionCode() == EXCEPTION_SINGLE_STEP
                        ? EXCEPTION_EXECUTE_HANDLER
                        : EXCEPTION_CONTINUE_SEARCH
                        ) {
                    }
                }
            };

            /* Independent multi-trial state initialization */
            constexpr int trials = 5;
            constexpr size_t local_max_attempts = 1000 * trials;
            timer::timer_tick_t best_cpuid_l = (std::numeric_limits<timer::timer_tick_t>::max)();
            timer::timer_tick_t best_ref_l = (std::numeric_limits<timer::timer_tick_t>::max)();
            timer::timer_tick_t best_api_l = (std::numeric_limits<timer::timer_tick_t>::max)();
            timer::timer_tick_t best_db_l = (std::numeric_limits<timer::timer_tick_t>::max)();

            std::thread t1(counter_thread);
            state.start_test.store(true, std::memory_order_release);

            /* Cache and CPU scheduler warm-up won't affect anything in the measurement loop, so ramp up frequency/P-states to a high non-AVX Turbo/P-state without vmexits */
            timer::engine::warmup_cpu(barrier_mode);

            /*
             * state is a static local variable, so accessing state.counter directly requires the compiler to resolve its address using RIP-relative addressing or base-plus-displacement addressing on every single iteration
             * depending on the compiler's O level and the presence of PIC/PIE, this can introduce small addressing calculations inside the loop, so by assigning the address to a local pointer outside the loop,
             * we encourage the compiler to load this absolute pointer into a CPU register BEFORE the loop starts so at the end it translates to a simple mov
            */
            const volatile timer::timer_tick_t* const counter_ptr = &state.counter;

            for (int trial = 0; trial < trials; ++trial) {
                size_t valid = 0;
                size_t invalid = 0;

                /* Inside the timing windows, there must be zero memory output (no stack arrays can be written to), zero conditional branches and zero stack spilling (no register push/pops) */
                switch (barrier_mode) {
                case timer::config::serialize_mode::serialize_insn:
                    timer::engine::execute_timer<timer::config::serialize_insn_tag>(
                        counter_ptr, vm_samples.data(), ref_samples.data(),
                        batch_size, local_max_attempts, ct_seed, valid, invalid
                    );
                    break;
                case timer::config::serialize_mode::lfence:
                    timer::engine::execute_timer<timer::config::lfence_tag>(
                        counter_ptr, vm_samples.data(), ref_samples.data(),
                        batch_size, local_max_attempts, ct_seed, valid, invalid
                    );
                    break;
                case timer::config::serialize_mode::mfence:
                    timer::engine::execute_timer<timer::config::mfence_tag>(
                        counter_ptr, vm_samples.data(), ref_samples.data(),
                        batch_size, local_max_attempts, ct_seed, valid, invalid
                    );
                    break;
                }

                if (valid > 0) {
                    active_vm_samples.assign(vm_samples.begin(), vm_samples.begin() + valid);
                    active_ref_samples.assign(ref_samples.begin(), ref_samples.begin() + valid);

                    const timer::timer_tick_t cpuid_l = timer::engine::calculate_latency(active_vm_samples);
                    const timer::timer_tick_t ref_l = timer::engine::calculate_latency(active_ref_samples);

                    if (cpuid_l < best_cpuid_l) {
                        best_cpuid_l = cpuid_l;
                    }
                    if (ref_l < best_ref_l) {
                        best_ref_l = ref_l;
                    }
                }               

                valid = 0;
                invalid = 0;

                /*
                 * I choose #DB because it forces a L0 to L1 nested vmexit when Hyper-V is running
                 * L0 must sync the exception bitmap with L1 in order for this to receive pending events, as the CPU always jumps to the hv running on the metal
                 * VMCB/VMCS public dumps shows Hyper-V intercepts #DB, #AC and #MC
                 */
                volatile bool flag = false;
                alignas(16) CONTEXT ctx {};
                EXCEPTION_RECORD er{};

                while (valid < batch_size && invalid < local_max_attempts) {
                    timer::timer_tick_t db_pre = 0, db_post = 0, api_pre = 0, api_post = 0, sync = 0;

                    sync = *counter_ptr;
                    while (*counter_ptr == sync);
                    sync = *counter_ptr;
                    while (*counter_ptr == sync);

                    db_pre = *counter_ptr;
                    std::atomic_signal_fence(std::memory_order_acq_rel);
                    exception_handler::execute_db();
                    std::atomic_signal_fence(std::memory_order_acq_rel);
                    db_post = *counter_ptr;

                    sync = *counter_ptr;
                    while (*counter_ptr == sync);
                    sync = *counter_ptr;
                    while (*counter_ptr == sync);

                    ctx.ContextFlags = CONTEXT_FULL;
                    er.ExceptionCode = EXCEPTION_SINGLE_STEP;
                    er.ExceptionFlags = 0;

                    api_pre = *counter_ptr;
                    std::atomic_signal_fence(std::memory_order_acq_rel);
                    exception_handler::nt_raise_exception(zw_raise_exception, &er, &ctx, &flag);
                    std::atomic_signal_fence(std::memory_order_acq_rel);
                    api_post = *counter_ptr;

                    if (api_post > api_pre && db_post > db_pre) {
                        api_samples[valid] = api_post - api_pre;
                        db_samples[valid] = db_post - db_pre;
                        valid++;
                    }
                    else {
                        invalid++;
                    }

                    timer::engine::burn_random_cycles(ct_seed, api_post, db_post);
                }

                if (valid > 0) {
                    active_api_samples.assign(api_samples.begin(), api_samples.begin() + valid);
                    active_db_samples.assign(db_samples.begin(), db_samples.begin() + valid);

                    const timer::timer_tick_t api_l = timer::engine::calculate_latency(active_api_samples);
                    const timer::timer_tick_t db_l = timer::engine::calculate_latency(active_db_samples);

                    if (api_l < best_api_l) {
                        best_api_l = api_l;
                    }
                    if (db_l < best_db_l) {
                        best_db_l = db_l;
                    }
                }
            }

            state.test_done.store(true, std::memory_order_release);
            t1.join();

            cleanup();

            constexpr auto uninitialized_tick = (std::numeric_limits<timer::timer_tick_t>::max)();
            const bool invalid_measurement = (best_ref_l == uninitialized_tick && best_cpuid_l == uninitialized_tick) || (best_db_l == uninitialized_tick && best_api_l == uninitialized_tick);
            bool hypervisor_detected = false;

            /* Analyze latency and report exactly what VMAware found */
            if (!invalid_measurement) {
                /* VMM = Time spent in hypervisor and bare metal; nVMM = Time spent in bare metal */
                const double latency_ratio = best_ref_l ? (double)best_cpuid_l / (double)best_ref_l : 0;
                vma_debug("TIMER: Instruction > VMM -> ", best_cpuid_l, " | nVMM -> ", best_ref_l, " | Ratio -> ", latency_ratio);

                /* High latency can occur even with CPUID interception disabled if vCPU pinning is not 1:1, thus detecting the hypervisor, as this is a cache-based counter */
                if (latency_ratio >= threshold) {
                    vma_debug("TIMER: Detected #VMEXIT latency");
                    hypervisor_detected = true;
                }
                else if (best_cpuid_l >= 12000 || best_ref_l >= 12000) { /* If latency is abnormally high, it means something was spamming interrupts */
                    vma_debug("TIMER: Detected artificial IPI delivery to timing threads");
                    hypervisor_detected = true;
                }
                
                const double exception_ratio = best_db_l ? (double)best_db_l / (double)best_api_l : 0.0;
                vma_debug("TIMER: Exception > VMM -> ", best_db_l, " | nVMM -> ", best_api_l, " | Ratio -> ", exception_ratio);

                if (exception_ratio >= 2.5) {
                    vma_debug("TIMER: Detected #DB interception latency OR L0 hypervisor disabling #DB while running Hyper-V");
                    hypervisor_detected = true;
                }
                else if (best_db_l >= 100000 || best_api_l >= 100000) { /* If latency is abnormally high, it means a hypervisor was actively intercepting */
                    vma_debug("TIMER: Detected high hypervisor contention when measuring exception latency");
                    hypervisor_detected = true;
                }
            }

            if (hypervisor_detected) {
                return true;
            }
            return false;
        }();

        return timer_result;
    #else
        return false;
    #endif
    }
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
    #pragma region "Linux"
#endif

#if (VMAWARE_LINUX)
    /**
     * @brief Check result from systemd-detect-virt tool
     * @category Linux
     * @implements VM::SYSTEMD
     */
    VMAWARE_TECHNIQUE systemd_virt() {
        if (!(util::exists("/usr/bin/systemd-detect-virt") || util::exists("/bin/systemd-detect-virt"))) {
            vma_debug("SYSTEMD: ", "binary doesn't exist");
            return false;
        }

        const std::unique_ptr<std::string> result = util::sys_result("systemd-detect-virt");

        if (result == nullptr) {
            vma_debug("SYSTEMD: ", "invalid stdout output from systemd-detect-virt");
            return false;
        }

        vma_debug("SYSTEMD: ", "output = ", *result);

        return (*result != "none");
    }


    /**
     * @brief Check if the chassis vendor is a VM vendor
     * @category Linux
     * @implements VM::CVENDOR
     */
    VMAWARE_TECHNIQUE chassis_vendor() {
        const char* vendor_file = "/sys/devices/virtual/dmi/id/chassis_vendor";

        if (!util::exists(vendor_file)) {
            vma_debug("CVENDOR: ", "file doesn't exist");
            return false;
        }

        const std::string vendor = util::read_file(vendor_file);

        /* TODO: More can definitely be added, only QEMU and VBox were tested so far */
        if (util::find(vendor, "QEMU")) { return core::add(brand_enum::QEMU); }
        if (util::find(vendor, "Oracle Corporation")) { return core::add(brand_enum::VBOX); }

        vma_debug("CVENDOR: vendor = ", vendor);

        return false;
    }


    /**
     * @brief Check if the chassis type is valid
     * @category Linux
     * @implements VM::CTYPE
     */
    VMAWARE_TECHNIQUE chassis_type() {
        const char* chassis = "/sys/devices/virtual/dmi/id/chassis_type";

        if (util::exists(chassis)) {
            try {
                return (std::stoi(util::read_file(chassis)) == 1);
            }
            catch (...) {
                return false;
            }
        }

        vma_debug("CTYPE: ", "file doesn't exist");

        return false;
    }


    /**
     * @brief Check if /.dockerenv or /.dockerinit file is present
     * @category Linux
     * @implements VM::DOCKERENV
     */
    VMAWARE_TECHNIQUE dockerenv() {
        if (util::exists("/.dockerenv") || util::exists("/.dockerinit")) {
            return core::add(brand_enum::DOCKER);
        }

        return false;
    }


    /**
     * @brief Check if dmidecode output matches a VM brand
     * @category Linux
     * @warning Permissions required
     * @implements VM::DMIDECODE
     */
    VMAWARE_TECHNIQUE dmidecode() {
        auto is_admin = []() -> bool {
            return geteuid() == 0;
        };

        if (!is_admin()) {
            return false;
        }

        /* We must locate binary across standard paths (including sbin) */
        auto find_binary = [](std::initializer_list<const char*> paths) -> const char* {
            for (const char* path : paths) {
                if (access(path, X_OK) == 0) {
                    return path;
                }
            }
            return nullptr;
        };

        const char* dmi_bin = find_binary({
            "/usr/sbin/dmidecode",
            "/sbin/dmidecode",
            "/usr/bin/dmidecode",
            "/bin/dmidecode"
        });

        if (!dmi_bin) {
            return false;
        }

        auto run_cmd = [](const std::string& cmd) -> std::string {
            FILE* pipe = popen(cmd.c_str(), "r");
            if (!pipe) {
                return std::string();
            }
            char buffer[512];
            std::string output;
            while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
                output += buffer;
            }
            pclose(pipe);
            return output;
        };

        auto contains_ci = [](const std::string& haystack, const std::string& needle) -> bool {
            if (needle.empty()) {
                return false;
            }
            std::string::const_iterator it = std::search(
                haystack.begin(), haystack.end(),
                needle.begin(), needle.end(),
                [](char a, char b) -> bool {
                    return std::tolower(static_cast<unsigned char>(a)) ==
                        std::tolower(static_cast<unsigned char>(b));
                }
            );
            return it != haystack.end();
        };

        /* SMBIOS Type 1 */
        const std::string output = run_cmd(std::string(dmi_bin) + " -t system 2>/dev/null");
        if (output.empty()) {
            return false;
        }

        if (contains_ci(output, "QEMU")) {
            return core::add(brand_enum::QEMU);
        }

        if (contains_ci(output, "VirtualBox") || contains_ci(output, "innotek")) {
            return core::add(brand_enum::VBOX);
        }

        if (contains_ci(output, "KVM") || contains_ci(output, "Bochs")) {
            return core::add(brand_enum::KVM);
        }

        if (contains_ci(output, "VMware") ||
            contains_ci(output, "Hyper-V") ||
            contains_ci(output, "Virtual Machine") ||
            contains_ci(output, "Parallels")) {
            return true;
        }

        return false;
    }


    /**
     * @brief Check if mac address starts with certain VM designated values
     * @category Linux
     * @implements VM::MAC
     */
    VMAWARE_TECHNIQUE mac_address_check() {
        struct fdguard {
            int fd;
            explicit fdguard(int fd = -1) : fd(fd) {}
            ~fdguard() { 
                if (fd != -1) { 
                    ::close(fd); 
                } 
            }
            int get() const { 
                return fd; 
            }
            int release() { 
                const int tmp = fd; 
                fd = -1; 
                return tmp; 
            }
        };

        u8 mac[6] = { 0 };
        struct ifreq ifr{};
        struct ifconf ifc{};
        char buf[1024];
        int success = 0;

        int const sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
        if (sock == -1) {
            return false;
        }
        const fdguard sock_guard(sock); /* will close on function exit */

        ifc.ifc_len = sizeof(buf);
        ifc.ifc_buf = buf;

        if (ioctl(sock_guard.get(), SIOCGIFCONF, &ifc) == -1) {
            return false;
        }

        struct ifreq* it = ifc.ifc_req;
        const struct ifreq* end = it + (ifc.ifc_len / sizeof(struct ifreq));

        for (; it != end; ++it) {
            std::size_t const name_len = std::min<std::size_t>(sizeof(ifr.ifr_name) - 1, strnlen(it->ifr_name, sizeof(it->ifr_name)));
            std::memcpy(ifr.ifr_name, it->ifr_name, name_len);
            *(ifr.ifr_name + name_len) = '\0';

            if (ioctl(sock_guard.get(), SIOCGIFFLAGS, &ifr) != 0) {
                return false;
            }

            if (!(ifr.ifr_flags & IFF_LOOPBACK)) {
                if (ioctl(sock_guard.get(), SIOCGIFHWADDR, &ifr) == 0) {
                    success = 1;
                    break;
                }
            }
        }

        if (success) {
            std::memcpy(mac, ifr.ifr_hwaddr.sa_data, 6);
        }
        else {
            vma_debug("MAC: ", "not successful");
        }

    #ifdef VMAWARE_DEBUG
        {
            std::stringstream ss;
            ss << std::hex << std::setw(2) << std::setfill('0')
                << static_cast<int>(mac[0]) << ":"
                << static_cast<int>(mac[1]) << ":"
                << static_cast<int>(mac[2]) << ":XX:XX:XX";
            vma_debug("MAC: ", ss.str());
        }
    #endif

        if ((mac[0] | mac[1] | mac[2]) == 0) {
            return false;
        }

        const u32 prefix = static_cast<u32>(mac[0]) | (static_cast<u32>(mac[1]) << 8) | (static_cast<u32>(mac[2]) << 16);

        constexpr u32 VBOX = 0x270008;  /* 08:00:27 */
        constexpr u32 VMW1 = 0x29000C;  /* 00:0C:29 */
        constexpr u32 VMW2 = 0x141C00;  /* 00:1C:14 */
        constexpr u32 VMW3 = 0x565000;  /* 00:50:56 */
        constexpr u32 VMW4 = 0x690500;  /* 00:05:69 */
        constexpr u32 XEN = 0xE31600;   /* 00:16:E3 */
        constexpr u32 PAR = 0x421C00;   /* 00:1C:42 */

        if (prefix == VBOX) {
            return core::add(brand_enum::VBOX);
        }
        
        if (prefix == VMW1 || prefix == VMW2
            || prefix == VMW3 || prefix == VMW4) {
            return core::add(brand_enum::VMWARE);
        }
        
        if (prefix == XEN) {
            return core::add(brand_enum::XEN);
        }
        
        if (prefix == PAR) {
            return core::add(brand_enum::PARALLELS);
        }

        return false;
    }


    /**
     * @brief Check if dmesg output matches a VM brand
     * @category Linux
     * @warning Permissions required
     * @implements VM::DMESG
     */
    VMAWARE_TECHNIQUE dmesg() {
        auto is_admin = []() -> bool {
            return geteuid() == 0;
        };

        if (!is_admin()) {
            return false;
        }

        auto find_binary = [](std::initializer_list<const char*> paths) -> const char* {
            for (const char* path : paths) {
                if (access(path, X_OK) == 0) {
                    return path;
                }
            }
            return nullptr;
        };

        const char* dmesg_bin = find_binary({
            "/bin/dmesg",
            "/usr/bin/dmesg",
            "/sbin/dmesg",
            "/usr/sbin/dmesg"
        });

        if (!dmesg_bin) {
            return false;
        }

        auto run_cmd = [](const std::string& cmd) -> std::string {
            FILE* pipe = popen(cmd.c_str(), "r");
            if (!pipe) {
                return std::string();
            }
            char buffer[4096];
            std::string output;
            while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
                output += buffer;
            }
            pclose(pipe);
            return output;
        };

        auto contains_ci = [](const std::string& haystack, const std::string& needle) -> bool {
            if (needle.empty()) {
                return false;
            }
            std::string::const_iterator it = std::search(
                haystack.begin(), haystack.end(),
                needle.begin(), needle.end(),
                [](char a, char b) -> bool {
                    return std::tolower(static_cast<unsigned char>(a)) ==
                        std::tolower(static_cast<unsigned char>(b));
                }
            );
            return it != haystack.end();
        };

        const std::string output = run_cmd(std::string(dmesg_bin) + " 2>/dev/null");
        if (output.empty()) {
            return false;
        }

        if (contains_ci(output, "Hypervisor detected: KVM") ||
            contains_ci(output, "Booting paravirtualized kernel on KVM") ||
            contains_ci(output, "kvm-clock") ||
            contains_ci(output, "kvm-guest")) {
            return core::add(brand_enum::KVM);
        }

        if (contains_ci(output, "QEMU Virtual CPU") || contains_ci(output, "DMI: QEMU")) {
            return core::add(brand_enum::QEMU);
        }

        if (contains_ci(output, "VirtualBox") || contains_ci(output, "vboxguest")) {
            return core::add(brand_enum::VBOX);
        }

        const bool is_pv_guest = contains_ci(output, "paravirtualized kernel") &&
            !contains_ci(output, "bare hardware");

        const bool is_hypervisor_detected = contains_ci(output, "Hypervisor detected:") &&
            !contains_ci(output, "No hypervisor detected");

        if (is_hypervisor_detected || is_pv_guest) {
            return true;
        }

        return false;
    }


    /**
     * @brief Check if /sys/class/hwmon/ directory is present. If not, likely a VM
     * @category Linux
     * @implements VM::HWMON
     */
    VMAWARE_TECHNIQUE hwmon() {
        return (!util::exists("/sys/class/hwmon/"));
    }


    /**
     * @brief Check for default VM username and hostname for linux
     * @category Linux
     * @implements VM::LINUX_USER_HOST
     */
    VMAWARE_TECHNIQUE linux_user_host() {
        if (util::is_admin()) {
            return false;
        }

        const char* username = std::getenv("USER");
        const char* hostname = std::getenv("HOSTNAME");

        if (!username || !hostname) {
            vma_debug("VM::LINUX_USER_HOST: environment variables not found");
            return false;
        }

        vma_debug("LINUX_USER_HOST: user = ", username);
        vma_debug("LINUX_USER_HOST: host = ", hostname);

        return (
            (strcmp(username, "liveuser") == 0) &&
            (strcmp(hostname, "localhost-live") == 0)
        );
    }


    /**
     * @brief Check for the presence of BlueStacks-specific folders
     * @category ARM, Linux
     * @implements VM::BLUESTACKS_FOLDERS
     */
    VMAWARE_TECHNIQUE bluestacks() {
    #if (!VMAWARE_ARM)
        return false;
    #else
        if (
            util::exists("/mnt/windows/BstSharedFolder") ||
            util::exists("/sdcard/windows/BstSharedFolder")
        ) {
            return core::add(brand_enum::BLUESTACKS);
        }

        return false;
    #endif
    }


    /**
	 * @brief Check for AMD-SEV MSR running on the system
	 * @category x86, Linux, MacOS
     * @warning Permissions required
     * @implements VM::AMD_SEV_MSR
	 */
	VMAWARE_TECHNIQUE amd_sev_msr() {
    #if (VMAWARE_X86 && (VMAWARE_LINUX || VMAWARE_APPLE))
        if (!cpu::is_amd()) {
            return false;
        }

        if (!util::is_admin()) {
            return false;
        }

        constexpr u32 msr_index = 0xc0010131;

        if (!cpu::is_leaf_supported(cpu::leaf::encrypted_mem)) {
            return false;
        }

        u32 eax = 0;
        u32 unused = 0;

        cpu::cpuid(eax, unused, unused, unused, cpu::leaf::encrypted_mem);

        if (!(eax & (1 << 1))) {
            return false;
        }

        u64 result = 0;

        const std::string msr_device = "/dev/cpu/0/msr";
        std::ifstream msr_file(msr_device, std::ios::binary);

        if (!msr_file.is_open()) {
            vma_debug("AMD_SEV: unable to open MSR file");
            return false;
        }

        msr_file.seekg(msr_index);
        msr_file.read(reinterpret_cast<char*>(&result), sizeof(result));

        if (!msr_file) {
            vma_debug("AMD_SEV: unable to open MSR file");
            return false;
        }

        if (result & (static_cast<u64>(1) << 2)) { 
            return core::add(brand_enum::AMD_SEV_SNP); 
        }
        if (result & (static_cast<u64>(1) << 1)) { 
            return core::add(brand_enum::AMD_SEV_ES); 
        }
        if (result & 1) { 
            return core::add(brand_enum::AMD_SEV);
        }

        return false;
    #else
        return false;
    #endif
    }


    /**
     * @brief Check for presence of QEMU in the /sys/devices/virtual/dmi/id directory
     * @category Linux
     * @implements VM::QEMU_VIRTUAL_DMI
     */
    VMAWARE_TECHNIQUE qemu_virtual_dmi() {
        const char* sys_vendor = "/sys/devices/virtual/dmi/id/sys_vendor";
        const char* modalias = "/sys/devices/virtual/dmi/id/modalias";

        if (util::exists(sys_vendor) && util::exists(modalias)) {
            const std::string sys_vendor_str = util::read_file(sys_vendor);
            const std::string modalias_str = util::read_file(modalias);

            if (util::find(sys_vendor_str, "QEMU") && util::find(modalias_str, "QEMU")) {
                return core::add(brand_enum::QEMU);
            }
        }

        return false;
    }


    /**
     * @brief Check for presence of QEMU in the /sys/kernel/debug/usb/devices directory
     * @category Linux
     * @warning Permissions required
     * @implements VM::QEMU_USB
     */
    VMAWARE_TECHNIQUE qemu_usb() {
        if (!util::is_admin()) {
            return false;
        }

        constexpr const char* usb_path = "/sys/kernel/debug/usb/devices";

        std::ifstream file(usb_path);
        if (!file) {
            return false;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (line.find("QEMU") != std::string::npos) {
                return core::add(brand_enum::QEMU);
            }
        }

        return false;
    }


    /**
     * @brief Check for presence of any files in /sys/hypervisor directory
     * @category Linux
     * @implements VM::HYPERVISOR_DIR
     */
    VMAWARE_TECHNIQUE hypervisor_dir() {
        struct dir_deleter {
            void operator()(DIR* d) const {
                if (d != nullptr) {
                    closedir(d);
                }
            }
        };

        std::unique_ptr<DIR, dir_deleter> dir(opendir("/sys/hypervisor"));

        if (dir == nullptr) {
            return false;
        }

        const struct dirent* entry{};
        int count = 0;

        while ((entry = readdir(dir.get())) != nullptr) {
            if (
                (entry->d_name[0] == '.' && entry->d_name[1] == '\0') ||
                (entry->d_name[1] == '.' && entry->d_name[2] == '\0')
               ) 
            {
                continue;
            }

            count++;
            break;
        }

        dir.reset();

        bool type = false;

        if (util::exists("/sys/hypervisor/type")) {
            type = true;
        }

        if (type) {
            const std::string content = util::read_file("/sys/hypervisor/type");
            if (util::find(content, "xen")) {
                return core::add(brand_enum::XEN);
            }
        }

        /* Check if there's a few files in that directory */
        return ((count != 0) && type);
    }


    /**
     * @brief Check for the "UML" string in the CPU brand
     * @author idea from https://github.com/ShellCode33/VM-Detection/blob/master/vmdetect/linux.go
     * @category Linux
     * @implements VM::UML_CPU
     */
    VMAWARE_TECHNIQUE uml_cpu() {
        /* Method 1, get the CPU brand model */
        const std::string brand = cpu::get_brand();

        if (brand == "UML") {
            return core::add(brand_enum::UML);
        }

        /* Method 2, match for the "User Mode Linux" string in /proc/cpuinfo */
        const char* file = "/proc/cpuinfo";

        if (util::exists(file)) {
            const std::string file_content = util::read_file(file);

            if (util::find(file_content, "User Mode Linux")) {
                return core::add(brand_enum::UML);
            }
        }

        return false;
    } 


    /**
     * @brief Check for any indications of hypervisors in the kernel message logs
     * @author idea from https://github.com/ShellCode33/VM-Detection/blob/master/vmdetect/linux.go
     * @category Linux
     * @warning Permissions required
     * @implements VM::KMSG
     */
    VMAWARE_TECHNIQUE kmsg() {
        if (!util::is_admin()) {
            return false;
        }

        const int fd = open("/dev/kmsg", O_RDONLY | O_NONBLOCK);
        if (fd < 0) {
            vma_debug("KMSG: Failed to open /dev/kmsg");
            return false;
        }

        char buffer[1024] = {};
        std::stringstream ss;
        int empty_reads = 0;
        constexpr int MAX_EMPTY_READS = 10;

        while (true) {
            const ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);

            if (bytes_read > 0) {
                *(buffer + bytes_read) = '\0';
                ss << buffer;
                empty_reads = 0; 
            }
            else if (bytes_read == 0) {
                if (++empty_reads >= MAX_EMPTY_READS) {
                    vma_debug("KMSG: Reached maximum empty reads (EOF), breaking.");
                    break;
                }
                usleep(10000); /* Sleep for 10 milliseconds */
            }
            else {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    if (++empty_reads >= MAX_EMPTY_READS) {
                        vma_debug("KMSG: Reached maximum EAGAIN retries, breaking.");
                        break;
                    }
                    usleep(10000);
                }
                else {
                    vma_debug("KMSG: Error reading /dev/kmsg, errno = ", errno);
                    break;
                }
            }
        }

        close(fd);

        const std::string content = ss.str();

        if (content.empty()) {
            return false;
        }

        return (util::find(content, "Hypervisor detected"));
    }


    /**
     * @brief Check for a VBox kernel module
     * @author idea from https://github.com/ShellCode33/VM-Detection/blob/master/vmdetect/linux.go
     * @category Linux
     * @implements VM::VBOX_MODULE
     */
    VMAWARE_TECHNIQUE vbox_module() {
        const char* file = "/proc/modules";

        if (!util::exists(file)) {
            return false;
        }

        const std::string content = util::read_file(file);

        if (util::find(content, "vboxguest")) {
            return core::add(brand_enum::VBOX);
        }

        return false;
    }


    /**
     * @brief Check for potential VM info in /proc/sysinfo
     * @author idea from https://github.com/ShellCode33/VM-Detection/blob/master/vmdetect/linux.go
     * @category Linux
     * @implements VM::SYSINFO_PROC
     */
    VMAWARE_TECHNIQUE sysinfo_proc() {
        const char* file = "/proc/sysinfo";

        if (!util::exists(file)) {
            return false;
        }

        const std::string content = util::read_file(file);

        if (util::find(content, "VM00")) {
            return true;
        }

        return false;
    } 


    /**
     * @brief Check for string matches of VM brands in the linux DMI
     * @category Linux
     * @implements VM::DMI_SCAN
     */
    VMAWARE_TECHNIQUE dmi_scan() {
        /*
         *  cat: /sys/class/dmi/id/board_serial:   Permission denied
         *  cat: /sys/class/dmi/id/chassis_serial: Permission denied
         *  cat: /sys/class/dmi/id/product_serial: Permission denied
         *  cat: /sys/class/dmi/id/product_uuid:   Permission denied
         */

        constexpr std::array<const char*, 7> dmi_array{
            "/sys/class/dmi/id/bios_vendor",
            "/sys/class/dmi/id/board_name",
            "/sys/class/dmi/id/board_vendor",
            "/sys/class/dmi/id/chassis_asset_tag",
            "/sys/class/dmi/id/product_family",
            "/sys/class/dmi/id/product_sku",
            "/sys/class/dmi/id/sys_vendor"
        };

        constexpr std::array<std::pair<const char*, enum brand_enum>, 15> vm_table{ {
            { "kvm", brand_enum::KVM },
            { "openstack", brand_enum::OPENSTACK },
            { "kubevirt", brand_enum::KUBEVIRT },
            { "amazon ec2", brand_enum::AWS_NITRO },
            { "qemu", brand_enum::QEMU },
            { "vmware", brand_enum::VMWARE },
            { "innotek gmbh", brand_enum::VBOX },
            { "virtualbox", brand_enum::VBOX },
            { "oracle corporation", brand_enum::VBOX },
            { "bochs", brand_enum::BOCHS },
            { "parallels", brand_enum::PARALLELS },
            { "bhyve", brand_enum::BHYVE },
            { "hyper-v", brand_enum::HYPERV },
            { "apple virtualization", brand_enum::APPLE_VZ },
            { "google compute engine", brand_enum::GCE }
        } };


        for (const auto file : dmi_array) {
            if (!util::exists(file)) {
                continue;
            }

            std::string content = util::read_file(file);
            if (content.empty()) {
                continue;
            }

            string::to_lower_inplace(content);

            for (const auto& vm_string : vm_table) {
                if (string::contains(content, vm_string.first)) {
                    vma_debug("DMI_SCAN: content = ", content);

                    if (vm_string.second == brand_enum::AWS_NITRO) {
                        if (smbios_vm_bit()) {
                            return core::add(brand_enum::AWS_NITRO);
                        }
                    }
                    else {
                        return core::add(vm_string.second);
                    }
                }
            }
        }

        return false;
    }


    /**
     * @brief Check for the VM bit in the SMBIOS data
     * @category Linux
     * @warning Permissions required
     * @implements VM::SMBIOS_VM_BIT
     */
    VMAWARE_TECHNIQUE smbios_vm_bit() {
        if (!util::is_admin()) {
            return false;
        }

        const char* file = "/sys/firmware/dmi/entries/0-0/raw";

        if (!util::exists(file)) {
            return false;
        }

        const std::vector<u8> content = util::read_file_binary(file);

        if (content.size() < 20 || content.at(1) < 20) {
            vma_debug("SMBIOS_VM_BIT: ", "only read ", content.size(), " bytes, expected 20");
            return false;
        }

        vma_debug("SMBIOS_VM_BIT: ", "content.at(19) = ", static_cast<int>(content.at(19)));

        return (content.at(19) & (1 << 4));
    } 


    /**
     * @brief Check for podman file in /run/
     * @category Linux
     * @implements VM::PODMAN_FILE
     */
    VMAWARE_TECHNIQUE podman_file() {
        if (util::exists("/run/.containerenv")) {
            return core::add(brand_enum::PODMAN);
        }

        return false;
    }


    /**
     * @brief Check for WSL or microsoft indications in /proc/ subdirectories
     * @category Linux
     * @implements VM::WSL_PROC
     */
    VMAWARE_TECHNIQUE wsl_proc_subdir() {
        auto read_proc_nonblock = [](const char* path) -> std::string {
            const int fd = open(path, O_RDONLY | O_NONBLOCK);

            if (fd < 0) {
                return "";
            }

            char buf[512] = {};
            const ssize_t n = read(fd, buf, sizeof(buf) - 1);

            close(fd);

            if (n <= 0) {
                return "";
            }

            return { buf, static_cast<size_t>(n) };
        };

        const std::string osrelease = read_proc_nonblock("/proc/sys/kernel/osrelease");
        const std::string version = read_proc_nonblock("/proc/version");

        if (osrelease.empty() || version.empty()) {
            return false;
        }

        if (
            (util::find(osrelease, "WSL") || util::find(osrelease, "Microsoft")) &&
            (util::find(version,   "WSL") || util::find(version,   "Microsoft"))
           ) 
        {
            return core::add(brand_enum::WSL);
        }

        return false;
    }


    /**
     * @brief Check QEMU fw_cfg interface
     * @category Linux
     * @implements VM::QEMU_FW_CFG
     */
     VMAWARE_TECHNIQUE qemu_fw_cfg() {
        /*
         * Linux DT method: inspired by https://github.com/ShellCode33/VM-Detection
         * Linux sysfs method: looks for /sys/module/qemu_fw_cfg/ & /sys/firmware/qemu_fw_cfg/
         *
         * 1) Device Tree-based detection
         */
        if (util::exists("/proc/device-tree/fw-cfg")) {
            return core::add(brand_enum::QEMU);
        }
        if (util::exists("/proc/device-tree/hypervisor/compatible")) {
            return core::add(brand_enum::QEMU);
        }

        /* 2) sysfs-based detection */
        const char* module_path = "/sys/module/qemu_fw_cfg/";
        const char* firmware_path = "/sys/firmware/qemu_fw_cfg/";

        if (util::is_directory(module_path) && util::exists(module_path) &&
            util::is_directory(firmware_path) && util::exists(firmware_path)) {
            return core::add(brand_enum::QEMU);
        }

        return false;
    }


    /**
     * @brief Check if process status matches with container patterns with PID anomalies
     * @category Linux
     * @implements VM::CONTAINER_PID
     */
    VMAWARE_TECHNIQUE container_proc_id() {
        std::ifstream status_file("/proc/self/status");
        if (!status_file.is_open()) {
            return false;
        }

        std::string line;
        bool pid_match = false;
        bool ppid_match = false;

        auto parse_number = [&](const std::string& prefix) noexcept -> int {
            if (line.rfind(prefix, 0) != 0) {
                return -1;
            }

            int num = 0;
            for (size_t i = prefix.size(); i < line.size(); ++i) {
                const u8 ch = static_cast<u8>(line.at(i));
                if (std::isdigit(ch)) {
                    num = (num * 10) + (ch - '0');
                }
                else if (num > 0) {
                    break;
                }
            }
            return num;
        };

        while (std::getline(status_file, line)) {
            const int pid = parse_number("Pid:");
            if (pid == 1) {
                pid_match = true;
            }

            const int ppid = parse_number("PPid:");
            if (ppid == 0) {
                ppid_match = true;
            }

            if (pid_match && ppid_match) {
                return true;
            }
        }

        return false;
    }


    /**
     * @brief Check for device's temperature
     * @category Linux
     * @implements VM::TEMPERATURE
     */
    VMAWARE_TECHNIQUE temperature() {
        if (util::exists("/sys/class/thermal/cooling_device0")) {
            return false;
        }
        return (!util::exists("/sys/class/thermal/thermal_zone0/"));
    }


    /**
     * @brief Check for cgroup paths in /proc/self/cgroup
     * @category Linux
     * @implements VM::CGROUP
     */
    VMAWARE_TECHNIQUE cgroup() {
        const std::string contents = util::read_file("/proc/self/cgroup");
        
        if (contents.empty()) {
            return false;
        }

        if (contents.find("docker") != std::string::npos) {
            return core::add(brand_enum::DOCKER);
        }

        if (contents.find("containerd") != std::string::npos) {
            return core::add(brand_enum::CONTAINERD);
        }

        /* Look for a 64-char lowercase hex segment in any path component (cgroup v1) */
        for (size_t i = 0; i + 64 <= contents.size(); i++) {
            bool hex_run = true;

            for (size_t j = i; j < i + 64; j++) {
                const char c = contents.at(j);

                if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
                    hex_run = false;
                    break;
                }
            }

            if (hex_run) {
                char after = '\0';

                if (i + 64 < contents.size()) {
                    after = contents.at(i + 64);
                }

                if (after == '\n' || after == '/' || after == '\0') {
                    return core::add(brand_enum::DOCKER);
                }
            }
        }

        /*
         * Cgroup v2 with cgroup namespace isolation: Docker isolates the cgroup namespace
         * so the unified hierarchy line appears as "0::/" (container sees itself as root)
         */
        size_t pos = 0;

        while (pos < contents.size()) {
            const size_t end = contents.find('\n', pos);
            std::string line = contents.substr(pos, end == std::string::npos ? end : end - pos);
            pos = (end == std::string::npos) ? contents.size() : end + 1;

            while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
                line.pop_back();
            }

            if (line == "0::/") {
                return true;
            }
        }

        return false;
    }


    /**
     * @brief Check for any VM processes that are active
     * @category Linux
     * @implements VM::PROCESSES
     */
    VMAWARE_TECHNIQUE processes() {
        if (util::is_proc_running("qemu_ga")) {
            vma_debug("PROCESSES: Detected QEMU guest agent process.");
            return core::add(brand_enum::QEMU);
        }

        if (util::exists("/proc/xen")) {
            return core::add(brand_enum::XEN);
        }

        if (util::exists("/proc/vz")) {
            return core::add(brand_enum::OPENVZ);
        }

        return false;
    }


    /**
     * @brief Check for KVM x86 emulator #UD on EVEX (0x62) MMIO access
     * @category Linux, x86_64
     * @author @virtfunc (https://github.com/virtfunc)
     * @implements VM::MMIO
     */
    VMAWARE_TECHNIQUE mmio() {
    #if (VMAWARE_X86_64)
        /* Verify CPUID and OS XCR0 advertise AVX-512 EVEX + VL before issuing 0x62 instructions */
        u32 eax = 0, ebx = 0, ecx = 0, edx = 0;
        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::basic_info);
        if (eax < 7) {
            return false; /* 7 = highest basic leaf we need, the extended feature flags leaf */
        }

        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::features);
        if ((ecx & ((1u << 27) | (1u << 28))) != ((1u << 27) | (1u << 28))) {
            return false; /* CPUID.1:ECX[27] OSXSAVE, [28] AVX */
        }

        u32 xlo = 0, xhi = 0;
        __asm__ __volatile__("xgetbv" : "=a"(xlo), "=d"(xhi) : "c"(0));
        (void)xhi;
        if ((xlo & 0xE6u) != 0xE6u) {
            return false; /* XCR0: 0xE6 = SSE(1) | AVX(2) | opmask(5) | ZMM_Hi256(6) | Hi16_ZMM(7) */
        }

        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::ext_features, 0u);
        if ((ebx & ((1u << 16) | (1u << 31))) != ((1u << 16) | (1u << 31))) {
            return false; /* CPUID.7:EBX[16] AVX512F, [31] AVX512VL */
        }

        /* Locate segment 0 ECAM physical base from ACPI MCFG */
        std::ifstream mcfg("/sys/firmware/acpi/tables/MCFG", std::ios::binary);
        if (!mcfg.is_open()) {
            return false;
        }

        std::vector<u8> tbl((std::istreambuf_iterator<char>(mcfg)), std::istreambuf_iterator<char>());
        if (tbl.size() < 60 || std::memcmp(tbl.data(), "MCFG", 4) != 0) {
            return false; /* 60 = 44 byte header + one 16 byte entry */
        }

        u32 sdt_len = 0;
        std::memcpy(&sdt_len, tbl.data() + 4, sizeof(sdt_len));
        if (sdt_len < 60 || static_cast<size_t>(sdt_len) > tbl.size()) {
            return false;
        }

        u64 ecam_phys = 0;
        /* 44 = 36 byte ACPI SDT header + 8 reserved bytes, 16 = base(8) + segment(2) + start bus(1) + end bus(1) + reserved(4) */
        for (size_t off = 44; off + 16 <= static_cast<size_t>(sdt_len); off += 16) {
            u16 seg = 0;
            std::memcpy(&seg, tbl.data() + off + 8, sizeof(seg)); /* +8 = PCI segment group */
            const u8 start_bus = tbl[off + 10];
            const u8 end_bus = tbl[off + 11];
            if (seg == 0 && start_bus <= end_bus) {
                u64 base = 0;
                std::memcpy(&base, tbl.data() + off, sizeof(base)); /* +0 = ECAM base address */
                if (base != 0) {
                    ecam_phys = base + (static_cast<u64>(start_bus) << 20);
                    break;
                }
            }
        }

        if (ecam_phys < 0x100000ULL ||
            (ecam_phys & 0xFFFULL) != 0ULL ||
            ecam_phys > static_cast<u64>(std::numeric_limits<off_t>::max())) {
            return false;
        }

        /* Map ECAM strictly read-only so access behavior matches hardware config space reads */
        const int fd = open("/dev/mem", O_RDONLY | O_SYNC | O_CLOEXEC);
        if (fd < 0) {
            return false;
        }

        constexpr size_t page_sz = 4096;
        void* const va = mmap(nullptr, page_sz, PROT_READ, MAP_SHARED, fd, static_cast<off_t>(ecam_phys)); /* 4096 = one page */
        close(fd);
        if (va == MAP_FAILED) {
            return false;
        }

        /* Run probe under SIGILL/SIGSEGV/SIGBUS recovery; KVM emulates MMIO and #UDs on 0x62 */
        auto run_probe = [](const void* addr, bool use_evex) noexcept -> int {
            const volatile uintptr_t ptr_val = reinterpret_cast<uintptr_t>(addr);
            const volatile bool evex_flag = use_evex;
            static sigjmp_buf env{};
            struct sigaction sa {}, old_ill{}, old_segv{}, old_bus{};

            sa.sa_handler = [](int sig_num) { siglongjmp(env, sig_num != 0 ? sig_num : 1); };
            sigemptyset(&sa.sa_mask);

            if (sigaction(SIGILL, &sa, &old_ill) != 0) {
                return -1;
            }
            if (sigaction(SIGSEGV, &sa, &old_segv) != 0) {
                sigaction(SIGILL, &old_ill, nullptr);
                return -1;
            }
            if (sigaction(SIGBUS, &sa, &old_bus) != 0) {
                sigaction(SIGILL, &old_ill, nullptr);
                sigaction(SIGSEGV, &old_segv, nullptr);
                return -1;
            }

            const int sig = sigsetjmp(env, 1);
            if (sig == 0) {
                const void* const p = reinterpret_cast<const void*>(ptr_val);
                if (evex_flag) {
                    __asm__ __volatile__(
                        /* 62 F1 7E 08 6F 00 = vmovdqu32 (%rax), %xmm0 */
                        ".byte 0x62, 0xf1, 0x7e, 0x08, 0x6f, 0x00"
                        : : "a"(p) : "xmm0", "memory"
                    );
                }
                else {
                    u32 tmp = 0;
                    __asm__ __volatile__(
                        "movl (%1), %0"
                        : "=r"(tmp) : "r"(p) : "memory"
                    );
                    VMAWARE_UNUSED(tmp);
                }
            }

            sigaction(SIGILL, &old_ill, nullptr);
            sigaction(SIGSEGV, &old_segv, nullptr);
            sigaction(SIGBUS, &old_bus, nullptr);
            return sig;
        };

        /* 
         * 1. Confirm EVEX 0x62 executes cleanly on normal RAM
         * 2. Confirm a standard 32-bit scalar ECAM read succeeds without faulting
         * 3. Probe EVEX 0x62 on the exact same ECAM page 
         */
        alignas(16) static constexpr u8 ram[16]{};
        const int ram_sig = run_probe(ram, true);
        const int scalar_sig = (ram_sig == 0) ? run_probe(va, false) : -1;
        const int mmio_sig = (scalar_sig == 0) ? run_probe(va, true) : 0;

        munmap(va, page_sz);

        if (mmio_sig == SIGILL) {
            vma_debug("MMIO: #UD (SIGILL) on EVEX ECAM read");
            return core::add(brand_enum::KVM);
        }
        return false;
    #else
        return false;
    #endif
    }
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
    #pragma region "Linux and Windows"
#endif

#if (VMAWARE_LINUX || VMAWARE_WINDOWS)
    /**
     * @brief Check for Task Segment and Descriptor Table instructions (SGDT, SLDT, SMSW, SIDT)
     * @category Windows, Linux, x86, x86_32
     * @implements VM::SYSTEM_REGISTERS
     * 
     * --- SGDT ---
     * @note code documentation paper in /papers/www.offensivecomputing.net_vm.pdf (top-most byte signature)
     *
     * --- SLDT ---
     * @author Danny Quist (chamuco@gmail.com), ldtr_buf signature
     * @author Val Smith (mvalsmith@metasploit.com), ldtr_buf signature
     * @author code documentation paper in /papers/www.offensivecomputing.net_vm.pdf for ldtr_buf signature and in https://www.aldeid.com/wiki/X86-assembly/Instructions/sldt for ldt signature
     *
     * --- SMSW ---
     * @author Danny Quist from Offensive Computing
     *
     * --- SIDT ---
     * @author Matteo Malvica
     * @author Idea to check VPC's range from Tom Liston and Ed Skoudis' paper "On the Cutting Edge: Thwarting Virtual Machine Detection" (Windows)
     * 
     */
    VMAWARE_TECHNIQUE system_registers() {
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        /*
         * Even though SMSW queries a status register (CR0), it is historically grouped with descriptor table checks in virtualization detection
         * (often called "Red Pill" techniques)
         */
        volatile bool found = false;

        /* Linux - SIDT only */
    #if (VMAWARE_LINUX && (VMAWARE_GCC || VMAWARE_CLANG) && VMAWARE_X86)
        u8 values[10] = { 0 }; /* NOLINT(misc-const-correctness) */

        fflush(stdout);

        /* Local static jump buffer scoped entirely inside this function */
        static sigjmp_buf s_vma_jmp_buf;

        /*
         * In C++11, a captureless lambda converts to a function pointer (void(*)(int))
         * It accesses s_vma_jmp_buf ok because the buffer has static storage duration
         */
        struct sigaction sa {}, old_segv{}, old_ill{};
        sa.sa_handler = [](int) {
            siglongjmp(s_vma_jmp_buf, 1);
        };
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;

        sigaction(SIGSEGV, &sa, &old_segv);
        sigaction(SIGILL, &sa, &old_ill);

        if (sigsetjmp(s_vma_jmp_buf, 1) == 0) {
        #if (VMAWARE_X86_64)
            /* 64-bit Linux: IDT descriptor is 10 bytes (2-byte limit + 8-byte base) */
            __asm__ __volatile__("sidt %0" : "=m"(values));

            #ifdef VMAWARE_DEBUG
                vma_debug("SIDT: values = ");
                for (u8 i = 0; i < 10; ++i) {
                    vma_debug(std::hex, std::setw(2), std::setfill('0'), static_cast<u32>(values[i]));
                    if (i < 9) {
                        vma_debug(" ");
                    }
                }
            #endif

            if (values[9] == 0x00) {
                found = true; /* 10th byte in x64 mode */
            }
        #elif (VMAWARE_X86_32)
            /* 32-bit Linux: IDT descriptor is 6 bytes (2-byte limit + 4-byte base) */
            __asm__ __volatile__("sidt %0" : "=m"(values));

            #ifdef VMAWARE_DEBUG
                vma_debug("SIDT: values = ");
                for (u8 i = 0; i < 6; ++i) {
                    vma_debug(std::hex, std::setw(2), std::setfill('0'), static_cast<u32>(values[i]));
                    if (i < 5) {
                        vma_debug(" ");
                    }
                }
            #endif

            if (values[5] == 0x00) {
                found = true; /* 6th byte in x86 mode */
            }
        #endif
        }

        /* Restore original signal handlers manually without RAII */
        sigaction(SIGSEGV, &old_segv, nullptr);
        sigaction(SIGILL, &old_ill, nullptr);

        /* Windows - SGDT, SLDT, SIDT, SMSW */
    #elif (VMAWARE_WINDOWS && VMAWARE_X86)
        const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);

        /* Iterating processors for SGDT, SLDT, and SIDT */
        GROUP_AFFINITY original_group_aff{};
        if (GetThreadGroupAffinity(current_thread, &original_group_aff)) {
            constexpr DWORD max_affinity_bits = static_cast<DWORD>(sizeof(ULONG_PTR) * 8);
            for (DWORD i = 0; i < max_affinity_bits; ++i) {
                if (original_group_aff.Mask & (static_cast<ULONG_PTR>(1) << i)) {
                    GROUP_AFFINITY target_aff = original_group_aff;
                    target_aff.Mask = static_cast<ULONG_PTR>(1) << i;

                    if (SetThreadGroupAffinity(current_thread, &target_aff, nullptr)) {
                        /* Technique 1: SGDT (x86 & x64) */
                        {
                        #if (VMAWARE_X86_64)
                            u8 gdtr[10] = { 0 };
                        #else
                            u8 gdtr[6] = { 0 };
                        #endif
                            bool sgdt_executed = false;

                            __try {
                            #if (VMAWARE_CLANG || VMAWARE_GCC)
                                __asm__ volatile("sgdt %0" : "=m"(gdtr));
                            #elif (VMAWARE_MSVC && VMAWARE_X86_32)
                                __asm { sgdt gdtr }
                            #else
                                #pragma pack(push,1)
                                    struct {
                                        u16 limit;
                                        u64 base;
                                    } _gdtr = {};
                                #pragma pack(pop)
                                _sgdt(&_gdtr);
                                std::memcpy(gdtr, &_gdtr, sizeof(_gdtr));
                            #endif
                                sgdt_executed = true;
                            }
                            __except (EXCEPTION_EXECUTE_HANDLER) {}

                            if (sgdt_executed) {
                                ULONG_PTR gdt_base = 0;
                                std::memcpy(&gdt_base, &gdtr[2], sizeof(gdt_base));

                                if ((gdt_base >> 24) == 0xFF) {
                                    vma_debug("SGDT: 0xFF signature detected on core ", i);
                                    found = true;
                                }
                            }
                        }

                        /* Technique 2: SLDT (x86_32 only) */
                    #if (VMAWARE_X86_32)
                        if (!found) {
                            u8 ldtr_buf[4] = { 0xEF, 0xBE, 0xAD, 0xDE };
                            u32 ldt_val = 0;
                            bool sldt_executed = false;

                            __try {
                            #if (VMAWARE_CLANG || VMAWARE_GCC)
                                __asm__ volatile("sldt %0" : "=m"(*(u16*)ldtr_buf));
                            #else
                                __asm {
                                    sldt ax
                                    mov  word ptr[ldtr_buf], ax
                                }
                            #endif
                                sldt_executed = true;
                            }
                            __except ((GetExceptionCode() == EXCEPTION_PRIV_INSTRUCTION ||
                                GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION)
                                ? EXCEPTION_EXECUTE_HANDLER
                                : EXCEPTION_CONTINUE_SEARCH) {
                                sldt_executed = false;
                            }

                            if (sldt_executed) {
                                std::memcpy(&ldt_val, ldtr_buf, sizeof(ldt_val));
                                if (ldtr_buf[0] != 0x00 || ldtr_buf[1] != 0x00) {
                                    vma_debug("SLDT: ldtr_buf signature detected");
                                    found = true;
                                }
                                if (ldt_val != 0xDEAD0000) {
                                    vma_debug("SLDT: 0xDEAD0000 signature detected");
                                    found = true;
                                }
                            }
                        }
                    #endif

                        /* Technique 3: SIDT(x86 & x64) */
                        if (!found) {
                        #if (VMAWARE_X86_64)        
                            u8 idtr_buffer[10] = { 0 };
                        #else
                            u8 idtr_buffer[6] = { 0 };
                        #endif
                            bool sidt_executed = false;

                            __try {
                            #if (VMAWARE_CLANG || VMAWARE_GCC)
                                __asm__ volatile("sidt %0" : "=m"(idtr_buffer));
                            #elif (VMAWARE_MSVC) && (VMAWARE_X86_32)
                                __asm { sidt idtr_buffer }
                            #elif (VMAWARE_MSVC) && (VMAWARE_X86_64)
                                #pragma pack(push, 1)
                                    struct {
                                        u16 limit;
                                        u64 base;
                                    } idtr;
                                #pragma pack(pop)
                                __sidt(&idtr);
                                std::memcpy(idtr_buffer, &idtr, sizeof(idtr));
                            #endif
                                sidt_executed = true;
                            }
                            __except ((GetExceptionCode() == EXCEPTION_PRIV_INSTRUCTION ||
                                GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION)
                                ? EXCEPTION_EXECUTE_HANDLER
                                : EXCEPTION_CONTINUE_SEARCH) {
                                sidt_executed = false;
                            }

                            if (sidt_executed) {
                                ULONG_PTR idt_base = 0;
                                std::memcpy(&idt_base, &idtr_buffer[2], sizeof(idt_base));

                                if ((idt_base >> 24) == 0xE8) {
                                    vma_debug("SIDT: VPC/Hyper-V signature detected on core ", i);
                                    core::add(brand_enum::VPC, 100);
                                    found = true;
                                }
                            }
                        }
                    }
                }
                if (found) {
                    break;
                }
            }

            SetThreadGroupAffinity(current_thread, &original_group_aff, nullptr);
        }

        /* Technique 4: SMSW (x86_32 only), no affinity pinning needed */
        #if (VMAWARE_X86_32)
            if (!found) {
                u32 reax = 0;
                bool smsw_executed = false;

                __try {
                #if (VMAWARE_CLANG || VMAWARE_GCC)
                    __asm__ volatile (
                        "movl $0xCCCCCCCC, %%eax\n\t"
                        "smsw %%eax\n\t"
                        "movl %%eax, %0"
                        : "=r"(reax)
                        :
                        : "eax"
                    );
                #else
                    __asm
                    {
                        mov eax, 0xCCCCCCCC
                        smsw eax
                        mov reax, eax
                    }
                #endif
                    smsw_executed = true;
                }
                __except (EXCEPTION_EXECUTE_HANDLER) {}

                if (smsw_executed) {
                    if ((((reax >> 24) & 0xFF) == 0xCC) && (((reax >> 16) & 0xFF) == 0xCC)) {
                        vma_debug("SMSW: Signature detected");
                        found = true;
                    }
                }
            }
        #endif
    #endif

        return found;
    }


    /**
     * @brief Check for default Azure hostname format
     * @category Windows, Linux
     * @implements VM::AZURE
     */
    VMAWARE_TECHNIQUE azure() noexcept {
    #if (VMAWARE_WINDOWS)
        char buf[MAX_COMPUTERNAME_LENGTH + 1] = { 0 };
        DWORD len = sizeof(buf);

        if (!GetComputerNameA(buf, &len) || len != 13) {
            return false;
        }
    #elif (VMAWARE_LINUX)
        /* 16 bytes fits 13-char hostname and the null-terminator */
        char buf[16] = { 0 };

        if (gethostname(buf, sizeof(buf)) != 0) {
            return false;
        }

        if (buf[13] != '\0') {
            return false;
        }
    #else
        return false;
    #endif

        if (!string::starts_with(buf, "runnervm")) {
            return false;
        }

        const bool is_match =
            string::is_alnum(buf[8]) &&
            string::is_alnum(buf[9]) &&
            string::is_alnum(buf[10]) &&
            string::is_alnum(buf[11]) &&
            string::is_alnum(buf[12]);

        if (is_match) {
            return core::add(brand_enum::AZURE_HYPERV);
        }
        return false;
    }


    /**
     * @brief Check for VM signatures on all firmware tables
     * @category Windows, Linux
     * @authors dmfrpro (DSDT parsing), MegaMax (VMWareHardenedLoader)
     * @warning Permissions required on Linux
     * @implements VM::FIRMWARE
     */
    VMAWARE_TECHNIQUE firmware() {
    #pragma pack(push, 1)
        struct acpi_header {
            char signature[4];
            u32 length;
            u8 revision;
            u8 checksum;
            char oem_id[6];
            char oem_table_id[8];
            u32 oem_revision;
            char asl_compiler_id[4];
            u32 asl_compiler_revision;
        };

        struct fadt_table {
            u32 signature;
            u32 length;
            u8 revision;
            u8 checksum;
            char oem_id[6];
            char oem_table_id[8];
            u32 oem_revision;
            char asl_compiler_id[4];
            u32 asl_compiler_revision;

            u32 firmware_ctrl;
            u32 dsdt;
            u8 reserved1;
            u8 preferred_pm_profile;
            u16 sci_interrupt;
            u32 smi_command_port;
            u8 acpi_enable;
            u8 acpi_disable;
            u8 s4_bios_req;
            u8 reserved2;
            u32 pstate_control;
            u32 pm1a_event_block;
            u32 pm1b_event_block;
            u32 pm1a_control_block;
            u32 pm1b_control_block;
            u32 pm2_control_block;
            u32 pm_timer_block;
            u32 gpe0_block;
            u32 gpe1_block;
            u8 pm1_event_length;
            u8 pm1_control_length;
            u8 pm2_control_length;
            u8 pm_timer_length;

            u16 p_lvl2_lat;
            u16 p_lvl3_lat;
        };
    #pragma pack(pop)

        constexpr std::array<const char*, 21> targets = { {
            "Parallels Software", "Parallels(R)",
            "innotek",            "Oracle",   "VirtualBox", "vbox", "VBOX",
            "VMware, Inc.",       "VMware",   "VMWARE",     "VMW0003",
            "QEMU",               "pc-q35",   "Q35 +",
            "OVMF",               "EDK II", "WAET", "S3 Corp.", "VS2005R2",
            "BXPC",               "Xen"
        } };

        constexpr std::array<brand_enum, 21> brands_map = { {
            brand_enum::PARALLELS,  brand_enum::PARALLELS,
            brand_enum::VBOX,       brand_enum::VBOX,       brand_enum::VBOX,       brand_enum::VBOX,       brand_enum::VBOX,
            brand_enum::VMWARE,     brand_enum::VMWARE,     brand_enum::VMWARE,     brand_enum::VMWARE,
            brand_enum::QEMU,       brand_enum::QEMU,       brand_enum::QEMU,
            brand_enum::NULL_BRAND, brand_enum::NULL_BRAND, brand_enum::NULL_BRAND, brand_enum::NULL_BRAND, brand_enum::NULL_BRAND,
            brand_enum::BOCHS,      brand_enum::XEN
        } };

        struct array_validator {
            static constexpr bool verify_no_nulls(const std::array<const char*, 21>& arr, size_t i) {
                return (i == arr.size())
                    ? true
                    : (arr[i] != nullptr && verify_no_nulls(arr, i + 1));
            }
        };

        static_assert(targets.size() == brands_map.size(), "VMAware: 'targets' and 'brands_map' must have the same size.");
        static_assert(array_validator::verify_no_nulls(targets, 0), "VMAware: 'targets' array contains NULLs.");
        static_assert(targets.size() == brands_map.size(), "VMAware: The target string array size must match the brands mapping array size.");

        /* Track cross-table validation parameters sequentially across buffers */
        bool dsdt_scanned = false;
        char dsdt_oem_id[7] = { 0 };
        bool saw_bochs_acpi_oem = false;

        auto scan_buffer = [&](const u8* buffer, const size_t buffer_len, const bool is_acpi) noexcept -> bool {
            auto find_pattern = [&](const char* pattern, size_t pattern_len) noexcept -> bool {
                if (!pattern || pattern_len == 0 || pattern_len > buffer_len) {
                    return false;
                }
                const u8 first_byte = static_cast<u8>(pattern[0]);
                const u8* base_ptr = buffer;
                const u8* search_ptr = base_ptr;
                size_t remaining_bytes = buffer_len;

                while (remaining_bytes >= pattern_len) {
                    const void* match = std::memchr(search_ptr, first_byte, remaining_bytes);
                    if (!match) {
                        return false;
                    }
                    const u8* match_ptr = static_cast<const u8*>(match);
                    const size_t index = static_cast<size_t>(match_ptr - base_ptr);
                    if (pattern_len > buffer_len - index) {
                        return false;
                    }
                    if (std::memcmp(match_ptr, pattern, pattern_len) == 0) {
                        return true;
                    }
                    search_ptr = match_ptr + 1;
                    const size_t consumed = static_cast<size_t>(search_ptr - base_ptr);
                    remaining_bytes = (consumed <= buffer_len) ? (buffer_len - consumed) : 0;
                }
                return false;
            };

            /*
             * Decodes ACPI AML PkgLength at pos
             * Sets pkg_total_len (total bytes including the PkgLength field itself) and hdr_len (1..4)
             */
            auto decode_pkg_length = [&](const size_t pos, size_t& pkg_total_len, size_t& hdr_len) noexcept -> bool {
                if (pos >= buffer_len) {
                    return false;
                }
                const u8 lead = buffer[pos];
                const size_t byte_count = (lead >> 6) & 0x03u;
                hdr_len = 1 + byte_count;
                if (hdr_len > buffer_len - pos) {
                    return false;
                }
                if (byte_count == 0) {
                    pkg_total_len = lead & 0x3Fu;
                }
                else {
                    if ((lead & 0x30u) != 0) { /* According to ACPI spec.. bits 5..4 must be 0 when byte_count > 0 */
                        return false;
                    }
                    size_t val = lead & 0x0Fu;
                    for (size_t i = 0; i < byte_count; ++i) {
                        val |= static_cast<size_t>(buffer[pos + 1 + i]) << (4u + 8u * i);
                    }
                    pkg_total_len = val;
                }
                return pkg_total_len >= hdr_len && pkg_total_len <= (buffer_len - pos);
            };

            if (!buffer) {
                return false;
            }

            acpi_header header{};
            if (is_acpi) {
                if (buffer_len < sizeof(acpi_header)) {
                    return false;
                }
                std::memcpy(&header, buffer, sizeof(header));

                /* Identify and record DSDT size and OEM details */
                if (std::memcmp(header.signature, "DSDT", 4) == 0) {
                    dsdt_scanned = true;
                    std::memcpy(dsdt_oem_id, header.oem_id, 6);
                    dsdt_oem_id[6] = '\0';
                }

                /* Record Bochs-lineage OEM identifiers without short-circuiting QEMU tables */
                if (std::memcmp(header.oem_id, "BOCHS ", 6) == 0 ||
                    std::memcmp(header.oem_table_id, "BXPC", 4) == 0 ||
                    std::memcmp(header.asl_compiler_id, "BXPC", 4) == 0) {
                    saw_bochs_acpi_oem = true;
                }

                const bool is_aml_table = (std::memcmp(header.signature, "DSDT", 4) == 0) || (std::memcmp(header.signature, "SSDT", 4) == 0);

                /* 1) AML Bytecode inspection */
                if (is_aml_table) {
                    /*
                     * OperationRegion (DBG, SystemIO, 0x0402, One)
                     * AML byte sequence: ExtOpPrefix (0x5B), OpRegionOp (0x80), 'D', 'B', 'G', '_' (0x5F padding), SystemIO (0x01), WordPrefix (0x0B), 0x02, 0x04, One (0x01)
                     */
                    constexpr u8 qemu_dbg_opregion[] = { 0x5B, 0x80, 0x44, 0x42, 0x47, 0x5F, 0x01, 0x0B, 0x02, 0x04, 0x01 };
                    if (find_pattern(reinterpret_cast<const char*>(qemu_dbg_opregion), sizeof(qemu_dbg_opregion))) {
                        vma_debug("FIRMWARE: Detected QEMU Debug Port OperationRegion at I/O 0x0402");
                        return core::add(brand_enum::QEMU);
                    }

                    /* Verify both Field(DBG_, ByteAcc, NoLock, Preserve) { DBGB, 8 } and Method(DBUG, 1, NotSerialized) */
                    {
                        bool has_dbg_field = false;
                        bool has_dbug_method = false;

                        for (size_t i = 0; i + 2 <= buffer_len; ++i) {
                            /* FieldOp: ExtOpPrefix (0x5B), FieldOp (0x81) */
                            if (!has_dbg_field && buffer[i] == 0x5B && buffer[i + 1] == 0x81) {
                                size_t pkg_len = 0, hdr_len = 0;
                                if (decode_pkg_length(i + 2, pkg_len, hdr_len)) {
                                    const size_t field_end = i + 2 + pkg_len;
                                    size_t p = i + 2 + hdr_len;
                                    if (p < field_end && buffer[p] == 0x5C) { /* Optional RootChar '\' */
                                        ++p;
                                    }
                                    /* "DBG_" + FieldFlags (0x00 = ByteAcc, NoLock, Preserve) + NamedField("DBGB", 8) */
                                    if (p + 10 <= field_end &&
                                        std::memcmp(buffer + p, "DBG_", 4) == 0 &&
                                        buffer[p + 4] == 0x00 &&
                                        std::memcmp(buffer + p + 5, "DBGB", 4) == 0 &&
                                        buffer[p + 9] == 0x08) {
                                        has_dbg_field = true;
                                    }
                                }
                            }

                            /* MethodOp: 0x14, PkgLength, [opt '\'], "DBUG", MethodFlags (0x01 = 1 arg, NotSerialized) */
                            if (!has_dbug_method && buffer[i] == 0x14) {
                                size_t pkg_len = 0, hdr_len = 0;
                                if (decode_pkg_length(i + 1, pkg_len, hdr_len)) {
                                    const size_t meth_end = i + 1 + pkg_len;
                                    size_t p = i + 1 + hdr_len;
                                    if (p < meth_end && buffer[p] == 0x5C) { /* Optional RootChar '\' */
                                        ++p;
                                    }
                                    if (p + 5 <= meth_end &&
                                        std::memcmp(buffer + p, "DBUG", 4) == 0 &&
                                        buffer[p + 4] == 0x01) {
                                        has_dbug_method = true;
                                    }
                                }
                            }

                            if (has_dbg_field && has_dbug_method) {
                                vma_debug("FIRMWARE: Detected QEMU DBG_/DBGB Field and DBUG Method");
                                return core::add(brand_enum::QEMU);
                            }
                        }
                    }

                    /* QEMU virtual DRAM Controller named "DRAC" with its corresponding System Board PNPID */
                    if (find_pattern("DRAC", 4) && find_pattern("PNP0C01", 7)) {
                        vma_debug("FIRMWARE: Detected QEMU virtual DRAM controller (DRAC)");
                        return core::add(brand_enum::QEMU);
                    }

                    /* QEMU System Management Interrupt Resources Reservation string or wildcard _UID and PNP0A06 device association */
                    for (size_t i = 0; i + 2 <= buffer_len; ++i) {
                        if (buffer[i] != 0x5B || buffer[i + 1] != 0x82) {
                            continue;
                        }

                        size_t pkg_len = 0, hdr_len = 0;
                        if (!decode_pkg_length(i + 2, pkg_len, hdr_len)) {
                            continue;
                        }

                        const size_t dev_start = i + 2 + hdr_len;
                        const size_t dev_end = i + 2 + pkg_len;
                        if (dev_start >= dev_end) {
                            continue;
                        }

                        constexpr u8 hid_eisa_pnp0a06[] = { 0x08, 0x5F, 0x48, 0x49, 0x44, 0x0C, 0x41, 0xD0, 0x0A, 0x06 };
                        constexpr u8 hid_str_pnp0a06[] = { 0x08, 0x5F, 0x48, 0x49, 0x44, 0x0D, 'P', 'N', 'P', '0', 'A', '0', '6', 0x00 };
                        constexpr u8 uid_smi_prefix[] = { 0x08, 0x5F, 0x55, 0x49, 0x44, 0x0D, 'S', 'M', 'I' };

                        bool has_pnp0a06_hid = false;
                        bool has_smi_uid = false;

                        for (size_t p = dev_start; p < dev_end; ++p) {
                            const size_t rem = dev_end - p;
                            if (!has_pnp0a06_hid) {
                                if ((rem >= sizeof(hid_eisa_pnp0a06) &&
                                    std::memcmp(buffer + p, hid_eisa_pnp0a06, sizeof(hid_eisa_pnp0a06)) == 0) ||
                                    (rem >= sizeof(hid_str_pnp0a06) &&
                                        std::memcmp(buffer + p, hid_str_pnp0a06, sizeof(hid_str_pnp0a06)) == 0)) {
                                    has_pnp0a06_hid = true;
                                }
                            }
                            if (!has_smi_uid && rem >= sizeof(uid_smi_prefix) &&
                                std::memcmp(buffer + p, uid_smi_prefix, sizeof(uid_smi_prefix)) == 0) {
                                has_smi_uid = true;
                            }
                            if (has_pnp0a06_hid && has_smi_uid) {
                                vma_debug("FIRMWARE: Detected QEMU PNP0A06 device with SMI _UID inside Device boundary");
                                return core::add(brand_enum::QEMU);
                            }
                        }
                    }

                    /* QEMU Hotplug Resource Description strings */
                    if (find_pattern("CPU Hotplug resources", 21)) {
                        vma_debug("FIRMWARE: Detected QEMU CPU Hotplug resources string");
                        return core::add(brand_enum::QEMU);
                    }
                    if (find_pattern("PCI Hotplug resources", 21)) {
                        vma_debug("FIRMWARE: Detected QEMU PCI Hotplug resources string");
                        return core::add(brand_enum::QEMU);
                    }

                    /* PRTP and PRTA variable-size relative symmetry check (replaces old exact-128 check) */
                    {
                        auto get_package_size = [&](const char* name) noexcept -> u8 {
                            if (!name) return 0;
                            const u8* search = buffer;
                            size_t rem = buffer_len;

                            while (rem >= 6) {
                                const void* hit = std::memchr(search, static_cast<u8>(name[0]), rem);
                                if (!hit) {
                                    return 0;
                                }
                                const u8* name_ptr = static_cast<const u8*>(hit);
                                const size_t offset = static_cast<size_t>(name_ptr - buffer);

                                /* Confirm it represents NameOp (0x08), NameSeg, PackageOp (0x12), PkgLength, NumElements */
                                if (offset >= 1 && buffer_len - offset >= 7 &&
                                    buffer[offset - 1] == 0x08 &&
                                    std::memcmp(name_ptr, name, 4) == 0 &&
                                    name_ptr[4] == 0x12) {

                                    size_t pkg_len = 0, hdr_len = 0;
                                    const size_t pkg_len_pos = offset + 5;
                                    if (decode_pkg_length(pkg_len_pos, pkg_len, hdr_len)) {
                                        const size_t num_elem_pos = pkg_len_pos + hdr_len;
                                        const size_t pkg_end = pkg_len_pos + pkg_len;
                                        if (num_elem_pos < pkg_end) {
                                            const u8 num_elements = buffer[num_elem_pos];
                                            if (num_elements >= 32) {
                                                return num_elements;
                                            }
                                        }
                                    }
                                }

                                const size_t next_off = offset + 1;
                                search = buffer + next_off;
                                rem = buffer_len - next_off;
                            }
                            return 0;
                        };

                        const u8 prtp_size = get_package_size("PRTP");
                        const u8 prta_size = get_package_size("PRTA");

                        if (prtp_size != 0 && prtp_size == prta_size) {
                            vma_debug("FIRMWARE: Detected QEMU routing symmetry (PRTP and PRTA matching size ", (int)prtp_size, ")");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* HPET dynamic check logic (VEND / PRD threshold) with a constant-agnostic structural _STA check */
                    /* Search for the exact QEMU HPET period limit: LOr(LEqual(Local1, Zero), LGreater(Local1, 0x05F5E100)) */
                    static const u8 qemu_hpet_signature[] = {
                        0x91, 0x93, 0x61, 0x00, // LOr, LEqual, Local1, Zero
                        0x94, 0x61,             // LGreater, Local1
                        0x0C, 0x00, 0xE1, 0xF5, 0x05 // DWordPrefix, 0x05F5E100
                    };

                    if (find_pattern("HPET", 4)) {
                        const u8* ptr = buffer;
                        if (buffer_len >= sizeof(qemu_hpet_signature)) {
                            const size_t end_offset = buffer_len - sizeof(qemu_hpet_signature);

                            for (size_t i = 0; i <= end_offset; ++i) {
                                if (std::memcmp(&ptr[i], qemu_hpet_signature, sizeof(qemu_hpet_signature)) == 0) {
                                    vma_debug("FIRMWARE: Detected QEMU HPET period-validation signature");
                                    return core::add(brand_enum::QEMU);
                                }
                            }
                        }
                    }

                    /* QEMU PIRQ Routing rotation names */
                    if (find_pattern("LNKE", 4) && find_pattern("LNKH", 4) && find_pattern("GSIE", 4) && find_pattern("GSIH", 4)) {
                        vma_debug("FIRMWARE: Detected QEMU sequential PIRQ routing names (LNKE-H, GSIE-H)");
                        return core::add(brand_enum::QEMU);
                    }

                    /* Motherboard resources mapped via PNP0A06 generic container on designated "GPE0" or "PHPR" virtual device */
                    if (find_pattern("GPE0", 4) || find_pattern("PHPR", 4)) {
                        if (find_pattern("PNP0A06", 7)) {
                            vma_debug("FIRMWARE: Detected QEMU resource reservation container (GPE0/PHPR)");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* Interrupt query helpers */
                    if (find_pattern("IQST", 4) && find_pattern("IQCR", 4) && find_pattern("PRR0", 4) && find_pattern("PRRI", 4)) {
                        vma_debug("FIRMWARE: Detected QEMU/SeaBIOS IQST and IQCR interrupt query methods");
                        return core::add(brand_enum::QEMU);
                    }

                    /* TPM 2.0 PPI via RAM OperationRegions */
                    if (find_pattern("MSFT0101", 8) || find_pattern("TPM 2.0 Device", 14)) {
                        if (find_pattern("TPP2", 4) && find_pattern("TPP3", 4) && find_pattern("TPFN", 4)) {
                            vma_debug("FIRMWARE: Detected QEMU TPM Physical Presence Interface (TPP2/TPP3/TPFN)");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* Zeroed S5 Sleep State SLP_TYP package */
                    {
                        /* NameOp (0x08), '_', 'S', '5', '_', PackageOp (0x12), PkgLength (0x06), NumElements (0x04), Zero, Zero, Zero, Zero */
                        auto match_zeroed_s5 = [&]() noexcept -> bool {
                            if (std::memcmp(header.oem_id, "BOCHS ", 6) == 0) {
                                return true;
                            }

                            size_t i = 0;
                            while (i + 10 <= buffer_len) {
                                const void* hit = std::memchr(buffer + i, 0x08, buffer_len - i); /* NameOp */
                                if (!hit) {
                                    return false;
                                }

                                const size_t pos = static_cast<const u8*>(hit) - buffer;
                                size_t p = pos + 1;

                                /* Optional RootChar ('\') followed by "_S5_" */
                                if (p < buffer_len && buffer[p] == 0x5C) {
                                    ++p;
                                }
                                if (p + 7 > buffer_len || std::memcmp(buffer + p, "_S5_", 4) != 0) {
                                    i = pos + 1;
                                    continue;
                                }
                                p += 4;

                                /* PackageOp (0x12), 1-byte PkgLength (< 0x40), NumElements (2..4) */
                                if (buffer[p] != 0x12) {
                                    i = pos + 1;
                                    continue;
                                }
                                const u8 pkg_len = buffer[p + 1];
                                const u8 num_elem = buffer[p + 2];

                                if (pkg_len < 4 || pkg_len >= 0x40 || num_elem < 2 || num_elem > 4) {
                                    i = pos + 1;
                                    continue;
                                }
                                if (p + 1 + pkg_len > buffer_len) {
                                    i = pos + 1;
                                    continue;
                                }

                                size_t cur = p + 3;
                                const size_t pkg_end = p + 1 + pkg_len;
                                bool all_zero = true;

                                for (u8 e = 0; e < num_elem; ++e) {
                                    if (cur < pkg_end && buffer[cur] == 0x00) { /* ZeroOp */
                                        ++cur;
                                    }
                                    else if (cur + 1 < pkg_end && buffer[cur] == 0x0A && buffer[cur + 1] == 0x00) { /* BytePrefix 0x00 */
                                        cur += 2;
                                    }
                                    else {
                                        all_zero = false;
                                        break;
                                    }
                                }

                                if (all_zero && cur == pkg_end) {
                                    return true;
                                }

                                i = pos + 1;
                            }
                            return false;
                        };

                        if (match_zeroed_s5()) {
                            vma_debug("FIRMWARE: Detected QEMU zeroed _S5 SLP_TYP package");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* GPE Scope containing Name(_HID, "ACPI0006") directly */
                    {
                        /* NameOp (0x08), '_', 'H', 'I', 'D', StringPrefix (0x0D), "ACPI0006\0" */
                        constexpr u8 hid_acpi0006[] = {
                            0x08, 0x5F, 0x48, 0x49, 0x44, 0x0D,
                            'A', 'C', 'P', 'I', '0', '0', '0', '6', 0x00
                        };

                        for (size_t i = 0; i < buffer_len; ++i) {
                            if (buffer[i] != 0x10) { /* ScopeOp */
                                continue;
                            }

                            size_t pkg_len = 0, hdr_len = 0;
                            if (!decode_pkg_length(i + 1, pkg_len, hdr_len)) {
                                continue;
                            }

                            const size_t scope_end = i + 1 + pkg_len;
                            size_t p = i + 1 + hdr_len;

                            /* Optional RootChar ('\') before "_GPE" */
                            if (p < scope_end && buffer[p] == 0x5C) {
                                ++p;
                            }
                            if (p + 4 > scope_end || std::memcmp(buffer + p, "_GPE", 4) != 0) {
                                continue;
                            }
                            p += 4;

                            /* Verify Name(_HID, "ACPI0006") is directly inside Scope(_GPE) */
                            if (p + sizeof(hid_acpi0006) <= scope_end &&
                                std::memcmp(buffer + p, hid_acpi0006, sizeof(hid_acpi0006)) == 0) {
                                vma_debug("FIRMWARE: Detected QEMU ACPI0006 declaration in GPE scope");
                                return core::add(brand_enum::QEMU);
                            }
                        }
                    }

                    /* Synthetic GSI Link Devices (GSIA-GSIH) with empty _DIS/_SRS and fixed GSI descriptors */
                    {
                        /* Extended Interrupt Descriptor for GSI 16 (0x10): Len 6, Active-High/Level, IRQ 16 */
                        constexpr u8 gsi16_descriptor[] = {
                            0x89, 0x06, 0x00, 0x09, 0x01, 0x10, 0x00, 0x00, 0x00, 0x79, 0x00
                        };
                        /* Empty _DIS stub: MethodOp, PkgLen 0x06, '_DIS', Flags 0x00 */
                        constexpr u8 empty_dis_stub[] = { 0x14, 0x06, 0x5F, 0x44, 0x49, 0x53, 0x00 };
                        /* Empty _SRS stub: MethodOp, PkgLen 0x07, '_SRS', Flags 0x01 */
                        constexpr u8 empty_srs_stub[] = { 0x14, 0x07, 0x5F, 0x53, 0x52, 0x53, 0x01 };

                        if (find_pattern(reinterpret_cast<const char*>(gsi16_descriptor), sizeof(gsi16_descriptor)) &&
                            find_pattern(reinterpret_cast<const char*>(empty_dis_stub), sizeof(empty_dis_stub)) &&
                            find_pattern(reinterpret_cast<const char*>(empty_srs_stub), sizeof(empty_srs_stub))) {
                            vma_debug("FIRMWARE: Detected QEMU synthetic GSI link device structure (GSIA-GSIH)");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* PCIe Root Bridge _OSC Capability Masking (Local0 &= 0x1F and CDW1 |= 0x10) */
                    {
                        /* Host Bridge UUID: 33db4d5b-1ff7-401c-9657-7441c03dd766 */
                        constexpr u8 pci_host_bridge_uuid[] = {
                            0x5B, 0x4D, 0xDB, 0x33, 0xF7, 0x1F, 0x1C, 0x40,
                            0x96, 0x57, 0x74, 0x41, 0xC0, 0x3D, 0xD7, 0x66
                        };
                        /* AndOp (0x7B), CDW3, BytePrefix (0x0A), 0x1F, Local0 (0x60) */
                        constexpr u8 osc_and_mask_sig[] = {
                            0x7B, 0x43, 0x44, 0x57, 0x33, 0x0A, 0x1F, 0x60
                        };

                        if (find_pattern(reinterpret_cast<const char*>(pci_host_bridge_uuid), sizeof(pci_host_bridge_uuid)) &&
                            find_pattern(reinterpret_cast<const char*>(osc_and_mask_sig), sizeof(osc_and_mask_sig))) {
                            vma_debug("FIRMWARE: Detected QEMU PCIe _OSC capability masking implementation");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* 5-argument EDSM PCI Device-Labeling Helper Method */
                    {
                        /* MethodOp (0x14), length wildcard skipped, 'E', 'D', 'S', 'M', Flags 0x05 (5 args, serialized) */
                        constexpr u8 edsm_decl[] = { 'E', 'D', 'S', 'M', 0x05 };
                        /* Device Labeling UUID: e5c937d0-3553-4d7a-9117-ea4d19c3434d */
                        constexpr u8 device_labeling_uuid[] = {
                            0xD0, 0x37, 0xC9, 0xE5, 0x53, 0x35, 0x7A, 0x4D,
                            0x91, 0x17, 0xEA, 0x4D, 0x19, 0xC3, 0x43, 0x4D
                        };

                        if (find_pattern(reinterpret_cast<const char*>(edsm_decl), sizeof(edsm_decl)) &&
                            find_pattern(reinterpret_cast<const char*>(device_labeling_uuid), sizeof(device_labeling_uuid))) {
                            vma_debug("FIRMWARE: Detected QEMU EDSM device-labeling helper method");
                            return core::add(brand_enum::QEMU);
                        }
                    }

                    /* PIRQ Link Devices _PRS Descriptor (Fixed IRQs 5, 10, 11) */
                    {
                        /* Extended Interrupt Descriptor: Length 14, 3 interrupts: 5, 10, 11 */
                        constexpr u8 pirq_prs_irqs[] = {
                            0x89, 0x0E, 0x00, 0x09, 0x03,
                            0x05, 0x00, 0x00, 0x00,
                            0x0A, 0x00, 0x00, 0x00,
                            0x0B, 0x00, 0x00, 0x00,
                            0x79, 0x00
                        };

                        /* OperationRegion (PIRQ, PCI_Config, 0x60, 0x0C) */
                        constexpr u8 pirq_opregion[] = {
                            0x5B, 0x80, 'P', 'I', 'R', 'Q', 0x02, 0x0A, 0x60, 0x0A, 0x0C
                        };

                        if (find_pattern(reinterpret_cast<const char*>(pirq_prs_irqs), sizeof(pirq_prs_irqs)) &&
                            find_pattern(reinterpret_cast<const char*>(pirq_opregion), sizeof(pirq_opregion))) {
                            vma_debug("FIRMWARE: Detected QEMU PIRQ router OperationRegion and fixed IRQ 5/10/11 _PRS descriptor");
                            return core::add(brand_enum::QEMU);
                        }
                    }
                }
            }

            /* 2) standard VM-specific firmware signature scanning */
            for (size_t i = 0; i < targets.size(); ++i) {
                const char* pattern = targets[i];
                const size_t pattern_len = strlen(pattern);
                if (pattern_len > buffer_len) {
                    continue;
                }

                if (find_pattern(pattern, pattern_len)) {
                    /* Defer Bochs attribution until all tables are scanned (on purpose) */
                    if (strcmp(pattern, "BXPC") == 0) {
                        saw_bochs_acpi_oem = true;
                        continue;
                    }

                    vma_debug("FIRMWARE: Detected ", pattern);
                    enum brand_enum detected_brand = brands_map[i];
                    if (detected_brand == brand_enum::QEMU) {
                        detected_brand = brand_enum::QEMU;
                    }
                    return core::add(detected_brand);
                }
            }

            /* 3) Known loader bypasses/patches */
            {
                constexpr char marker[] = "777777";

                if (buffer_len >= 36) {
                    char oem_id[7] = { 0 };
                    std::memcpy(oem_id, buffer + 10, 6);
                    char oem_table_id[9] = { 0 };
                    std::memcpy(oem_table_id, buffer + 16, 8);

                    if (strstr(oem_id, marker) != nullptr) {
                        vma_debug("FIRMWARE: VMWareHardenedLoader found in OEMID -> '", oem_id, "'");
                        return core::add(brand_enum::VMWARE_HARD);
                    }
                    if (strstr(oem_table_id, marker) != nullptr) {
                        vma_debug("FIRMWARE: VMWareHardenedLoader found in OEM Table ID -> '", oem_table_id, "'");
                        return core::add(brand_enum::VMWARE_HARD);
                    }
                }
            }

            if (is_acpi) {
                /* 4) FADT structure limits validation */
                if (std::memcmp(header.signature, "FACP", 4) == 0) {
                    if (buffer_len < sizeof(fadt_table) || header.length < sizeof(fadt_table)) {
                        return false;
                    }

                    fadt_table fadt{};
                    std::memcpy(&fadt, buffer, sizeof(fadt_table));

                    if (fadt.p_lvl2_lat == 0x0FFF || fadt.p_lvl3_lat == 0x0FFF) {
                        vma_debug("FIRMWARE: C2 and C3 latencies indicate VM");
                        return true;
                    }
                }

                /* 5) DMA Remapping table validation */
                if (std::memcmp(header.signature, "DMAR", 4) == 0) {
                    size_t offset = 48; /* Subtables start at offset 48 (0x30) */
                    while (buffer_len >= 4 && offset <= buffer_len - 4) {
                        u16 subtable_type = 0;
                        u16 subtable_len = 0;
                        std::memcpy(&subtable_type, buffer + offset, sizeof(u16));
                        std::memcpy(&subtable_len, buffer + offset + 2, sizeof(u16));

                        if (subtable_len < 4 || subtable_len > buffer_len - offset) {
                            break;
                        }

                        offset += subtable_len;
                    }
                }

                /* 6) APIC/MADT table validation */
                if (std::memcmp(header.signature, "APIC", 4) == 0) {
                    size_t offset = 44; /* MADT subtables start at offset 44 (0x2C) */
                    u8 qemu_override_mask = 0;

                    while (buffer_len >= 2 && offset <= buffer_len - 2) {
                        const u8 subtable_type = buffer[offset];
                        const u8 subtable_len = buffer[offset + 1];

                        if (subtable_len < 2 || subtable_len > buffer_len - offset) {
                            break;
                        }

                        /* Subtable type 0x02 is Interrupt Source Override */
                        if (subtable_type == 0x02 && subtable_len == 10) {
                            const u8 bus = buffer[offset + 2];
                            const u8 source = buffer[offset + 3];
                            u32 global_system_interrupt = 0;
                            u16 flags = 0;

                            std::memcpy(&global_system_interrupt, buffer + offset + 4, sizeof(u32));
                            std::memcpy(&flags, buffer + offset + 8, sizeof(u16));

                            u8 source_mask = 0;
                            switch (source) {
                                case 5:  source_mask = 1u << 0; break;
                                case 9:  source_mask = 1u << 1; break;
                                case 10: source_mask = 1u << 2; break;
                                case 11: source_mask = 1u << 3; break;
                                default: break;
                            }

                            /*
                             * QEMU's default PCI IRQ mask emits identity-mapped ISOs for
                             * IRQs 5, 9, 10, and 11 with active-high, level-triggered
                             * semantics. For the ISA bus, conforming polarity (0) and
                             * explicit active-high polarity (1) are equivalent, so both
                             * flags 0x000C and 0x000D represent the same interrupt.
                             */
                            const u16 polarity = flags & 0x0003;
                            const u16 trigger_mode = flags & 0x000C;
                            const bool valid_flags = (flags & 0xFFF0) == 0;
                            const bool active_high = polarity == 0 || polarity == 1;
                            const bool level_triggered = trigger_mode == 0x000C;

                            if (source_mask != 0 && bus == 0 && global_system_interrupt == source && valid_flags && active_high && level_triggered) {
                                qemu_override_mask |= source_mask;
                            }
                        }
                        offset += subtable_len;
                    }

                    if (qemu_override_mask == 0x0F) {
                        vma_debug("FIRMWARE: APIC table contains QEMU-specific Interrupt Source Overrides");
                        return core::add(brand_enum::QEMU);
                    }
                }
            }

            return false;
        };

    #if (VMAWARE_WINDOWS)
        /* To minimize heap allocations */
        std::vector<u8> work_buffer;
        try {
            work_buffer.reserve(65536);
        }
        catch (...) {}

        /* Enumerate ACPI tables */
        constexpr DWORD acpi_signature = 'ACPI';
        const DWORD acpi_enum_size = EnumSystemFirmwareTables(acpi_signature, nullptr, 0);
        if (acpi_enum_size == 0) {
            return false;
        }
        if (acpi_enum_size % sizeof(DWORD) != 0) {
            return false;
        }

        const size_t table_count = acpi_enum_size / sizeof(DWORD);
        std::vector<DWORD> tables;
        try {
            tables.resize(table_count);
        }
        catch (...) {
            return false;
        }
        if (EnumSystemFirmwareTables(acpi_signature, tables.data(), acpi_enum_size) != acpi_enum_size) {
            return false;
        }

        /* DSDT special fetch */
        {
            constexpr DWORD dsdt_sig = 'DSDT';
            constexpr DWORD dsdt_swapped =
                ((dsdt_sig >> 24) & 0x000000FFu)
                | ((dsdt_sig >> 8) & 0x0000FF00u)
                | ((dsdt_sig << 8) & 0x00FF0000u)
                | ((dsdt_sig << 24) & 0xFF000000u);

            const UINT sz = GetSystemFirmwareTable(acpi_signature, dsdt_swapped, nullptr, 0);
            if (sz > 0) {
                try {
                    if (sz > work_buffer.capacity()) {
                        work_buffer.reserve(sz);
                    }
                    work_buffer.resize(sz);
                    if (GetSystemFirmwareTable(acpi_signature, dsdt_swapped, work_buffer.data(), sz) == sz) {
                        if (scan_buffer(work_buffer.data(), work_buffer.size(), true)) {
                            return true;
                        }
                    }
                }
                catch (...) {}
            }
        }

        auto fetch_and_scan = [&](const DWORD provider, const DWORD table_id, bool is_acpi) -> bool {
            const DWORD sz = GetSystemFirmwareTable(provider, table_id, nullptr, 0);
            if (sz == 0) {
                return false;
            }

            try {
                if (sz > work_buffer.capacity()) {
                    work_buffer.reserve(sz);
                }
                work_buffer.resize(sz);
            }
            catch (...) {
                return false;
            }

            if (GetSystemFirmwareTable(provider, table_id, work_buffer.data(), sz) != sz) {
                return false;
            }

            return scan_buffer(work_buffer.data(), sz, is_acpi);
        };

        /* Scan every ACPI table */
        for (const auto table_id : tables) {
            if (fetch_and_scan(acpi_signature, table_id, true)) {
                return true;
            }
        }

        /* Scan SMBIOS (RSMB) / FIRM tables */
        constexpr DWORD smb_providers[] = { 'FIRM', 'RSMB' };

        for (const DWORD prov : smb_providers) {
            const UINT e = EnumSystemFirmwareTables(prov, nullptr, 0);
            if (!e) {
                continue;
            }
            if (e % sizeof(DWORD) != 0) {
                continue;
            }

            const size_t cnt = e / sizeof(DWORD);
            std::vector<DWORD> provider_tables;
            try {
                provider_tables.resize(cnt);
            }
            catch (...) {
                continue;
            }

            if (EnumSystemFirmwareTables(prov, provider_tables.data(), e) != e) {
                continue;
            }

            for (const auto table_id : provider_tables) {
                if (fetch_and_scan(prov, table_id, false)) {
                    return true;
                }
            }
        }
    #elif (VMAWARE_LINUX)
        DIR* raw_dir = opendir("/sys/firmware/acpi/tables/");
        if (!raw_dir) {
            vma_debug("FIRMWARE: could not open ACPI tables directory");
            return false;
        }

        const struct dir_closer { /* NOLINT(cppcoreguidelines-special-member-functions) */
            DIR* d;
            explicit dir_closer(DIR* dir) : d(dir) {}
            ~dir_closer() {
                if (d) {
                    closedir(d);
                }
            }
        } dir(raw_dir);

        struct dirent* entry{};
        constexpr long MAX_TABLE_SIZE = static_cast<long>(8 * 1024 * 1024);

        while ((entry = readdir(raw_dir)) != nullptr) {
            if ((strcmp(entry->d_name, ".") == 0) || (strcmp(entry->d_name, "..") == 0)) {
                continue;
            }

            char path[PATH_MAX];
            const int path_len = snprintf(path, sizeof(path), "/sys/firmware/acpi/tables/%s", entry->d_name);
            if (path_len < 0 || static_cast<size_t>(path_len) >= sizeof(path)) {
                vma_debug("FIRMWARE: path truncated or invalid for ", entry->d_name);
                continue;
            }

            const int fd = open(path, O_RDONLY);
            if (fd == -1) {
                vma_debug("FIRMWARE: could not open ACPI table ", entry->d_name);
                continue;
            }

            const struct fd_closer {
                int fd;
                explicit fd_closer(int f) : fd(f) {}
                ~fd_closer() {
                    if (fd != -1) {
                        close(fd);
                    }
                }
            } fdguard(fd);

            struct stat statbuf {};
            if (fstat(fd, &statbuf) != 0 || S_ISDIR(statbuf.st_mode)) {
                vma_debug("FIRMWARE: skipped ", entry->d_name);
                continue;
            }
            const long file_size = statbuf.st_size;

            std::vector<u8> buffer;
            size_t file_size_u = 0;

            if (file_size <= 0) {
                constexpr size_t chunk_size = 4096;
                u8 chunk[chunk_size];
                while (true) {
                    const ssize_t n = read(fdguard.fd, chunk, chunk_size);
                    if (n < 0) {
                        break;
                    }
                    if (n == 0) {
                        break;
                    }
                    if (buffer.size() >= static_cast<size_t>(MAX_TABLE_SIZE)) {
                        vma_debug("FIRMWARE: table size exceeds maximum limit, truncating");
                        break;
                    }
                    const size_t to_insert = std::min(static_cast<size_t>(n), static_cast<size_t>(MAX_TABLE_SIZE) - buffer.size());
                    try {
                        buffer.insert(buffer.end(), chunk, chunk + to_insert);
                    }
                    catch (...) {
                        vma_debug("FIRMWARE: failed to allocate memory for buffer");
                        break;
                    }
                    if (buffer.size() >= static_cast<size_t>(MAX_TABLE_SIZE)) {
                        vma_debug("FIRMWARE: table size exceeds maximum limit, truncating");
                        break;
                    }
                }
                file_size_u = buffer.size();
                if (file_size_u == 0) {
                    vma_debug("FIRMWARE: file empty or read error ", entry->d_name);
                    continue;
                }
            }
            else {
                if (file_size > MAX_TABLE_SIZE) {
                    vma_debug("FIRMWARE: table too large, skipping ", entry->d_name);
                    continue;
                }

                file_size_u = static_cast<size_t>(file_size);
                try {
                    buffer.resize(file_size_u);
                }
                catch (...) {
                    vma_debug("FIRMWARE: failed to allocate memory for buffer");
                    continue;
                }

                size_t total = 0;
                while (total < file_size_u) {
                    const ssize_t n = read(fdguard.fd, buffer.data() + total, file_size_u - total);
                    if (n <= 0) {
                        break;
                    }
                    total += static_cast<size_t>(n);
                }

                if (total != file_size_u) {
                    vma_debug("FIRMWARE: could not read full table ", entry->d_name);
                    continue;
                }
            }

            if (scan_buffer(buffer.data(), file_size_u, true)) {
                return true;
            }
        }
    #endif

        if (saw_bochs_acpi_oem) {
            vma_debug("FIRMWARE: BOCHS detected");
            return core::add(brand_enum::BOCHS);
        }

        return false;
    }


    /**
     * @brief Check for PCI vendor and device IDs that are VM-specific
     * @link https://www.pcilookup.com/?ven=&dev=&action=submit
     * @category Linux, Windows
     * @implements VM::DEVICES
     */
    VMAWARE_TECHNIQUE devices() {
        struct pci_device { u16 vendor_id; u32 device_id; };
        std::vector<pci_device> devices;

        #if (VMAWARE_LINUX)
            const std::string pci_path = "/sys/bus/pci/devices";
            #if (VMAWARE_CPP >= 17)
                /* std::filesystem throws exceptions when directories don't exist (SIGSEGV) */
                std::error_code ec;
                auto dir_iter = std::filesystem::directory_iterator(pci_path, ec);

                if (!ec) {
                    for (const auto& entry : dir_iter) {
                        std::ifstream vf(entry.path() / "vendor");
                        std::ifstream df(entry.path() / "device");

                        if (!vf || !df) {
                            continue;
                        }

                        u16 vid = 0; u32 did = 0;
                        vf >> std::hex >> vid;
                        df >> std::hex >> did;
                        devices.push_back({ vid, did });
                    }
                }
            #else
                std::unique_ptr<DIR, decltype(&closedir)> dir(opendir(pci_path.c_str()), closedir);
                if (dir) {
                    while (struct dirent* ent = readdir(dir.get())) {
                        std::string name = ent->d_name;
                        if (name == "." || name == "..") {
                            continue;
                        }
                        std::string base = pci_path + "/" + name;
                        std::ifstream vf(base + "/vendor"), df(base + "/device");
                        if (!vf || !df) {
                            continue;
                        }
                        u16 vid = 0; u32 did = 0;
                        vf >> std::hex >> vid;
                        df >> std::hex >> did;
                        devices.push_back({ vid, did });
                    }
                }
            #endif
        #elif (VMAWARE_WINDOWS)
        constexpr DWORD MAX_MULTI_SZ = 64 * 1024;

        auto hex_val = [](wchar_t c) noexcept -> int {
            if (c >= L'0' && c <= L'9') {
                return c - L'0';
            }
            const wchar_t lower = static_cast<wchar_t>((static_cast<int>(c) | 0x20));
            if (lower >= L'a' && lower <= L'f') {
                return lower - L'a' + 10;
            }

            return -1;
        };

        auto parse_hex = [&](const wchar_t* ptr, size_t maxDigits, size_t stopLen, unsigned long& out, size_t& consumed) noexcept -> bool {
            out = 0;
            consumed = 0;

            if (!ptr) return false;

            const size_t limit = (stopLen < maxDigits) ? stopLen : maxDigits;

            for (; consumed < limit; ++consumed) {
                const int v = hex_val(ptr[consumed]);
                if (v < 0) break;

                out = (out << 4) | static_cast<unsigned long>(v);
            }

            return consumed > 0;
        };

        std::unordered_set<unsigned long long> seen;

        auto add_device = [&](const u16 vid, const u32 did) {
            const unsigned long long key = (static_cast<unsigned long long>(vid) << 32) | static_cast<unsigned long long>(did);
            if (seen.insert(key).second) {
                devices.push_back({ vid, did });
            }
        };

        auto scan_text_ids = [&](const wchar_t* text) {
            if (!text) return;

            /* USB: VID_ and then PID_ */
            const wchar_t* p = text;
            while ((p = wcsstr(p, L"VID_")) != nullptr) {
                const wchar_t* v = p;
                p += 4;
                const wchar_t* d = wcsstr(v + 4, L"PID_");
                if (d && (d - v) < 64) {
                    unsigned long parsed_v = 0, parsed_d = 0;
                    size_t c_v = 0, c_d = 0;
                    if (parse_hex(v + 4, 4, SIZE_MAX, parsed_v, c_v) &&
                        parse_hex(d + 4, 8, SIZE_MAX, parsed_d, c_d)) {
                        add_device(static_cast<u16>(parsed_v & 0xFFFFu), static_cast<u32>(parsed_d));
                    }
                }
            }

            /* PCI or HDAUDIO = VEN_ and then DEV_ after it */
            p = text;
            while ((p = wcsstr(p, L"VEN_")) != nullptr) {
                const wchar_t* v = p;
                p += 4;
                const wchar_t* d = wcsstr(v + 4, L"DEV_");

                if (!(d && (d - v) < 64)) {
                    continue;
                }

                unsigned long parsed_v = 0;
                size_t c_v = 0;

                if (!parse_hex(v + 4, 4, SIZE_MAX, parsed_v, c_v)) {
                    continue;
                }

                const wchar_t* dev_start = d + 4;
                const wchar_t* amp_after_dev = wcschr(dev_start, L'&');
                const size_t dev_len = amp_after_dev ? static_cast<size_t>(amp_after_dev - dev_start) : wcslen(dev_start);

                if (!(dev_len > 0 && dev_len <= 8)) {
                    continue;
                }

                unsigned long parsed_d = 0;
                size_t c_d = 0;

                if (parse_hex(dev_start, 8, dev_len, parsed_d, c_d) && c_d == dev_len) {
                    add_device(static_cast<u16>(parsed_v & 0xFFFFu), static_cast<u32>(parsed_d));
                }
            }

            /* PCI Subsystem: SUBSYS_ (8 hex digits: SSSSVVVV) */
            p = text;
            while ((p = wcsstr(p, L"SUBSYS_")) != nullptr) {
                const wchar_t* s = p;
                p += 7;

                unsigned long parsed_sub = 0;
                size_t c_sub = 0;

                if (parse_hex(s + 7, 8, 8, parsed_sub, c_sub) && c_sub == 8) {
                    const u16 sub_vid = static_cast<u16>(parsed_sub & 0xFFFFu);
                    const u32 sub_did = static_cast<u32>((parsed_sub >> 16) & 0xFFFFu);
                    add_device(sub_vid, sub_did);
                }
            }
        };

        HDEVINFO h_dev_info = SetupDiGetClassDevsW(
            nullptr,
            nullptr,
            nullptr,
            DIGCF_ALLCLASSES | DIGCF_PRESENT
        );

        if (h_dev_info != INVALID_HANDLE_VALUE) {
            struct dev_info_closer {
                HDEVINFO handle;

                explicit dev_info_closer(const HDEVINFO h) noexcept : handle(h) {}

                ~dev_info_closer() {
                    if (handle != INVALID_HANDLE_VALUE) {
                        SetupDiDestroyDeviceInfoList(handle);
                        handle = INVALID_HANDLE_VALUE;
                    }
                }

                dev_info_closer(const dev_info_closer&) = delete;
                dev_info_closer& operator=(const dev_info_closer&) = delete;
                dev_info_closer(dev_info_closer&&) = delete;
                dev_info_closer& operator=(dev_info_closer&&) = delete;
            } closer{ h_dev_info };

            SP_DEVINFO_DATA dev_info_data{};

            for (DWORD i = 0; ; ++i) {
                dev_info_data.cbSize = sizeof(SP_DEVINFO_DATA);
                if (!SetupDiEnumDeviceInfo(h_dev_info, i, &dev_info_data)) {
                    break;
                }

                DWORD reg_type = 0;
                DWORD required_size = 0;

                const BOOL size_query_ok = SetupDiGetDeviceRegistryPropertyW(
                    h_dev_info,
                    &dev_info_data,
                    SPDRP_HARDWAREID,
                    &reg_type,
                    nullptr,
                    0,
                    &required_size
                );

                if (!size_query_ok && GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
                    continue;
                }

                if (required_size == 0 || required_size > MAX_MULTI_SZ) {
                    continue;
                }

                static thread_local std::vector<wchar_t> buf;
                const size_t aligned_size = (required_size + sizeof(wchar_t) - 1) & ~(sizeof(wchar_t) - 1);
                const size_t needed_wchars = aligned_size / sizeof(wchar_t);
                const size_t total_wchars_needed = needed_wchars + 2;

                buf.assign(total_wchars_needed, L'\0');

                DWORD bytes_read = 0;
                if (SetupDiGetDeviceRegistryPropertyW(
                    h_dev_info,
                    &dev_info_data,
                    SPDRP_HARDWAREID,
                    &reg_type,
                    reinterpret_cast<PBYTE>(buf.data()),
                    static_cast<DWORD>(aligned_size),
                    &bytes_read
                )) {
                    if (reg_type == REG_MULTI_SZ) {
                        buf[needed_wchars] = L'\0';
                        buf[needed_wchars + 1] = L'\0';

                        const wchar_t* const buf_end = buf.data() + needed_wchars;
                        for (wchar_t* p = buf.data(); p < buf_end && *p; p += wcslen(p) + 1) {
                            scan_text_ids(p);
                        }
                    }
                }
            }
        }
        #endif

        for (const auto d : devices) {
            const u64 id64 = (static_cast<u64>(d.vendor_id) << 32) | d.device_id;
            const u32 id32 = (static_cast<u32>(d.vendor_id) << 16) | static_cast<u32>(d.device_id);

            switch (id32) {
                /* Red Hat + Virtio */
                case 0x1af40022: case 0x1af41000: case 0x1af41001: case 0x1af41002:
                case 0x1af41003: case 0x1af41004: case 0x1af41005: case 0x1af41009:
                case 0x1af41041: case 0x1af41042: case 0x1af41043: case 0x1af41044:
                case 0x1af41045: case 0x1af41048: case 0x1af41049: case 0x1af41050:
                case 0x1af41052: case 0x1af41053: case 0x1af4105a: case 0x1af41100:
                case 0x1af41110: case 0x1af41b36:
                    vma_debug("DEVICES: Detected Red Hat + Virtio device -> 0x", std::hex, id32);
                    return true;

                /* VMware */
                case 0x15ad0710: case 0x15ad0720: case 0x15ad0770: case 0x15ad0774: 
                case 0x15ad0778: case 0x15ad0779: case 0x15ad0790: case 0x15ad07a0: 
                case 0x15ad07b0: case 0x15ad07c0: case 0x15ad07e0: case 0x15ad07f0: 
                case 0x15ad0801: case 0x15ad0820: case 0x15ad1977: case 0xfffe0710: 
                case 0x0e0f0001: case 0x0e0f0002: case 0x0e0f0003: case 0x0e0f0004: 
                case 0x0e0f0005: case 0x0e0f0006: case 0x0e0f000a: case 0x0e0f8001: 
                case 0x0e0f8002: case 0x0e0f8003: case 0x0e0ff80a:
                    vma_debug("DEVICES: Detected VMWARE device -> 0x", std::hex, id32);
                    return core::add(brand_enum::VMWARE);

                /* Red Hat + QEMU */
                case 0x1b360001: case 0x1b360002: case 0x1b360003: case 0x1b360004:
                case 0x1b360005: case 0x1b360008: case 0x1b360009: case 0x1b36000b:
                case 0x1b36000c: case 0x1b36000d: case 0x1b360010: case 0x1b360011:
                case 0x1b360013: case 0x1b360100:
                    vma_debug("DEVICES: Detected Red Hat + QEMU device -> 0x", std::hex, id32);
                    return core::add(brand_enum::QEMU);

                /* QEMU */
                case 0x06270001: case 0x1d1d1f1f: case 0x80865845: case 0x1d6b0200:
                    vma_debug("DEVICES: Detected QEMU device -> 0x", std::hex, id32);
                    return core::add(brand_enum::QEMU);

                /* VGPUs (NVIDIA + others) */
                case 0x10de0fe7: case 0x10de0ff7: case 0x10de118d: case 0x10de11b0:
                case 0x1ec6020f:
                    vma_debug("DEVICES: Detected virtual gpu device -> 0x", std::hex, id32);
                    return true;

                /* VirtualBox */
                case 0x80ee0021: case 0x80ee0022: case 0x80eebeef: case 0x80eecafe:
                    vma_debug("DEVICES: Detected VirtualBox device -> 0x", std::hex, id32);
                    return core::add(brand_enum::VBOX);

                /* Parallels */
                case 0x1ab84000: case 0x1ab84005: case 0x1ab84006:
                    vma_debug("DEVICES: Detected Parallels device -> 0x", std::hex, id32);
                    return core::add(brand_enum::PARALLELS);

                /* Xen */
                case 0x5853c000: case 0xfffd0101: case 0x5853c147:
                case 0x5853c110: case 0x5853c200: case 0x58530001:
                    vma_debug("DEVICES: Detected Xen device -> 0x", std::hex, id32);
                    return core::add(brand_enum::XEN);

                /* Connectix (VirtualPC) */
                case 0x29556e61:
                    vma_debug("DEVICES: Detected VirtualPC device -> 0x", std::hex, id32);
                    return core::add(brand_enum::VPC);

                default: break;
            }

            /* Devices with 32 bit device ids */
            switch (id64) {
                case 0x0000000011061100ULL:
                case 0x000000001af41100ULL:
                case 0x000000001b361100ULL:
                case 0x0000000010ec1100ULL:
                case 0x0000000010331100ULL:
                case 0x0000000080861100ULL:
                case 0x0000000010131100ULL:
                case 0x00000000106b1100ULL:
                case 0x0000000010221100ULL:
                    vma_debug("DEVICES: Detected QEMU device -> 0x", std::hex, id64);
                    return core::add(brand_enum::QEMU);
    
                case 0x0000000015ad0800ULL:  /* Hypervisor ROM Interface */
                    vma_debug("DEVICES: Detected Hypervisor ROM interface -> 0x", std::hex, id64);
                    return core::add(brand_enum::VMWARE);

                default: break;
            }
        }
        
        return false;
    }


    /**
     * @brief Check boot logo for known VM images
     * @category Windows, Linux, x86_64
     * @author Teselka (https://github.com/Teselka)
     * @implements VM::BOOT_LOGO
     */
    VMAWARE_TECHNIQUE boot_logo()
    #if (VMAWARE_X86 && (VMAWARE_CLANG || VMAWARE_GCC))
        __attribute__((__target__("crc32")))
    #endif
    {
    #if (VMAWARE_X86_64)       
        #if (VMAWARE_WINDOWS)
            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                return false;
            }

            constexpr const char* function_names[] = { "NtQuerySystemInformation" };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            using nt_query_sysinfo_fn = NTSTATUS(__stdcall*)(ULONG, PVOID, ULONG, PULONG); /* int is SYSTEM_INFORMATION_CLASS */
            nt_query_sysinfo_fn nt_query_system_information = reinterpret_cast<nt_query_sysinfo_fn>(functions[0]);
            if (!nt_query_system_information) {
                return false;
            }

            /* Parse header to locate the bitmap */
            struct boot_logo_info { ULONG flags, bitmap_offset; };

            constexpr int sys_boot_info = 140; /* SystemBootLogoInformation */
            ULONG needed = 0;
            NTSTATUS st = nt_query_system_information(sys_boot_info, nullptr, 0, &needed);
            if (st != static_cast<NTSTATUS>(0xC0000023) &&
                st != static_cast<NTSTATUS>(0x80000005) &&
                st != static_cast<NTSTATUS>(0xC0000004)) {
                return false;
            }

            constexpr ULONG max_buffer_size = 0x04000000; /* 64 MB cap */
            if (needed < sizeof(boot_logo_info) || needed > max_buffer_size) {
                return false;
            }

            const ULONG allocated = needed;
            std::vector<u8> buffer(allocated);

            /* Fetch the boot-logo data */
            st = nt_query_system_information(sys_boot_info, buffer.data(), allocated, &needed);
            if (!NT_SUCCESS(st)) {
                return false;
            }

            if (needed < sizeof(boot_logo_info) || needed > buffer.size()) {
                return false;
            }

            const auto* info = reinterpret_cast<const boot_logo_info*>(buffer.data());
            if (info->bitmap_offset < sizeof(boot_logo_info) || info->bitmap_offset >= needed) {
                return false;
            }

            const u8* bmp = buffer.data() + info->bitmap_offset;
            const size_t size = static_cast<size_t>(needed) - info->bitmap_offset;
        #else
            const int fd = open("/sys/firmware/acpi/bgrt/image", O_RDONLY);
            if (fd < 0) {
                vma_debug("BOOT_LOGO: failed to open /sys/firmware/acpi/bgrt/image");
                return false;
            }

            const off_t size = lseek(fd, 0, SEEK_END);
            constexpr off_t max_file_size = 0x04000000; /* 64 MB cap */
            if (size <= 0 || size > max_file_size) {
                vma_debug("BOOT_LOGO: failed to seek to the end");
                close(fd);
                return false;
            }

            if (lseek(fd, 0, SEEK_SET) < 0) {
                close(fd);
                return false;
            }

            std::vector<u8> buffer(static_cast<size_t>(size));
            ssize_t read_size = 0;
            size_t off = 0;
            for (;;) {
                read_size = read(fd, buffer.data() + off, static_cast<size_t>(size) - off);
                if (read_size <= 0) {
                    break;
                }
                off += static_cast<size_t>(read_size);
                if (off >= static_cast<size_t>(size)) {
                    break;
                }
            }

            close(fd);
            if (off != static_cast<size_t>(size)) {
                vma_debug("BOOT_LOGO: read failed or partial");
                return false;
            }

            const u8* bmp = buffer.data();
        #endif

        const u32 hash = util::hash::crc32c(0xFFFFFFFFu, bmp, size) ^ 0xFFFFFFFFu;

    #if (VMAWARE_WINDOWS)
        vma_debug("BOOT_LOGO: size=", needed, ", flags=", info->flags, ", offset=", info->bitmap_offset, ", crc=0x", std::hex, hash);
    #else
        vma_debug("BOOT_LOGO: size=", size, ", crc=0x", std::hex, hash);
    #endif

        switch (hash) {
            case 0x110350C5: return core::add(brand_enum::QEMU); /* TianoCore EDK2 */
            case 0x87c39681: return core::add(brand_enum::HYPERV);
            default:         return false;
        }
    #else
        return false;
    #endif
    }

    
    /**
    * @brief Check for presence of virtual disks
    * @category Windows
    * @implements VM::DISK
    */
    VMAWARE_TECHNIQUE disk() {
        bool result = false;

        /*
         * Helper to detect QEMU instances based on default hard drive serial patterns
         * QEMU drives often start with "QM000" followed by digits
         */
        auto is_qemu_serial = [](const char* str, const size_t len) noexcept -> bool {
            if (!str || len < 6) {
                return false;
            }
            return (string::to_lower(str[0]) == 'q' &&
                string::to_lower(str[1]) == 'm' &&
                str[2] == '0' && str[3] == '0' && str[4] == '0' && str[5] == '0');
        };

        /*
         * Helper to detect VirtualBox instances
         * VirtualBox uses a specific serial format "VB" followed by hex segments
         */
        auto is_vbox_serial = [](const char* str, const size_t len) noexcept -> bool {
            /* Format: VB12345678-12345678 (19 chars) */
            if (len != 19 || !str) {
                return false;
            }

            if (string::to_lower(str[0]) != 'v' || string::to_lower(str[1]) != 'b') {
                return false;
            }
            if (str[10] != '-') {
                return false;
            }

            for (size_t i = 2; i < 10; ++i) {
                if (!string::is_hex(str[i])) {
                    return false;
                }
            }

            for (size_t i = 11; i < 19; ++i) {
                if (!string::is_hex(str[i])) {
                    return false;
                }
            }

            return true;
        };

    #if (VMAWARE_WINDOWS)

        #ifndef StorageAdapterProtocolSpecificProperty
            #define StorageAdapterProtocolSpecificProperty static_cast<STORAGE_PROPERTY_ID>(49)
        #endif
        #ifndef StorageDeviceProtocolSpecificProperty
            #define StorageDeviceProtocolSpecificProperty static_cast<STORAGE_PROPERTY_ID>(50)
        #endif

        auto strnlen = [](const char* s, const size_t max) noexcept -> size_t {
            if (!s) {
                return 0;
            }
            const void* p = std::memchr(s, 0, max);
            if (!p) {
                return max;
            }
            return static_cast<size_t>(static_cast<const char*>(p) - s);
        };

        constexpr u16 MAX_PHYSICAL_DRIVES = 256;
        constexpr u16 MAX_CONSECUTIVE_MISSES = 4;
        constexpr size_t MAX_DESCRIPTOR_SIZE = 64 * 1024;
        u16 successful_opens = 0; /* u16 to prevent overflow at 256, althought it would be extremely weird for a disk to have 256 drives */
        u16 consecutive_misses = 0;

        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return result;
        }

        constexpr const char* function_names[] = {
            "RtlInitUnicodeString",
            "NtOpenFile",
            "NtDeviceIoControlFile",
            "NtAllocateVirtualMemory",
            "NtFreeVirtualMemory",
            "NtClose",
            "NtWaitForSingleObject",
            "NtCancelIoFileEx"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using ntopenfile_fn = NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PIO_STATUS_BLOCK, ULONG, ULONG);
        using nt_device_io_control_file_fn = NTSTATUS(__stdcall*)(HANDLE, HANDLE, PVOID, PVOID, PIO_STATUS_BLOCK, ULONG, PVOID, ULONG, PVOID, ULONG);
        using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
        using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);
        using ntclose_fn = NTSTATUS(__stdcall*)(HANDLE);
        using rtl_init_unicode_string_fn = void(__stdcall*)(PUNICODE_STRING, PCWSTR);
        using nt_wait_for_single_object_fn = NTSTATUS(__stdcall*)(HANDLE, BOOLEAN, PLARGE_INTEGER);
        using nt_cancel_io_file_ex_fn = NTSTATUS(__stdcall*)(HANDLE, PIO_STATUS_BLOCK, PIO_STATUS_BLOCK);

        const auto rtl_init_unicode_string = reinterpret_cast<rtl_init_unicode_string_fn>(functions[0]);
        const auto nt_open_file = reinterpret_cast<ntopenfile_fn>(functions[1]);
        const auto nt_device_io_control_file = reinterpret_cast<nt_device_io_control_file_fn>(functions[2]);
        const auto nt_allocate_virtual_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[3]);
        const auto nt_free_virtual_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[4]);
        const auto nt_close = reinterpret_cast<ntclose_fn>(functions[5]);
        const auto nt_wait_for_single_object = reinterpret_cast<nt_wait_for_single_object_fn>(functions[6]);
        const auto nt_cancel_io_file_ex = reinterpret_cast<nt_cancel_io_file_ex_fn>(functions[7]);

        if (!rtl_init_unicode_string || !nt_open_file || !nt_device_io_control_file ||
            !nt_allocate_virtual_memory || !nt_free_virtual_memory || !nt_close ||
            !nt_wait_for_single_object || !nt_cancel_io_file_ex) {
            return result;
        }

        const HANDLE current_process = reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-1));

        /* NVMe heuristic checks */
        struct nvme_protocol_client {
            HANDLE current_process;
            size_t max_descriptor_size;
            nt_device_io_control_file_fn nt_device_io_control_file;
            nt_allocate_virtual_memory_fn nt_allocate_virtual_memory;
            nt_free_virtual_memory_fn nt_free_virtual_memory;
            nt_wait_for_single_object_fn nt_wait_for_single_object;
            nt_cancel_io_file_ex_fn nt_cancel_io_file_ex;

            bool query_protocol(
                const HANDLE dev,
                const STORAGE_PROPERTY_ID prop_id,
                const DWORD data_type,
                const DWORD req_val,
                const DWORD req_sub_val,
                void* out_buf,
                const DWORD out_size
            ) const {
                struct protocol_descriptor {
                    DWORD Version;
                    DWORD Size;
                    struct {
                        DWORD ProtocolType;
                        DWORD DataType;
                        DWORD ProtocolDataRequestValue;
                        DWORD ProtocolDataRequestSubValue;
                        DWORD ProtocolDataOffset;
                        DWORD ProtocolDataLength;
                        DWORD FixedProtocolReturnData;
                        DWORD Reserved[3];
                    } protocol_data;
                };

                constexpr size_t header_size = sizeof(protocol_descriptor);
                if (!out_buf || out_size == 0 || out_size > (max_descriptor_size - header_size)) {
                    return false;
                }

                struct protocol_query {
                    STORAGE_PROPERTY_ID PropertyId;
                    STORAGE_QUERY_TYPE QueryType;
                    struct {
                        DWORD ProtocolType;
                        DWORD DataType;
                        DWORD ProtocolDataRequestValue;
                        DWORD ProtocolDataRequestSubValue;
                        DWORD ProtocolDataOffset;
                        DWORD ProtocolDataLength;
                        DWORD FixedProtocolReturnData;
                        DWORD Reserved[3];
                    } protocol_data;
                } qpacket{};

                qpacket.PropertyId = prop_id;
                qpacket.QueryType = PropertyStandardQuery;
                qpacket.protocol_data.ProtocolType = ProtocolTypeNvme;
                qpacket.protocol_data.DataType = data_type;
                qpacket.protocol_data.ProtocolDataRequestValue = req_val;
                qpacket.protocol_data.ProtocolDataRequestSubValue = req_sub_val;
                qpacket.protocol_data.ProtocolDataOffset = sizeof(qpacket.protocol_data);
                qpacket.protocol_data.ProtocolDataLength = out_size;

                const size_t total_size = header_size + out_size;

                /* Local stack buffer to avoid expensive virtual memory syscalls */
                alignas(protocol_descriptor) BYTE stack_query_buf[sizeof(protocol_descriptor) + 4096]{};
                PVOID allocation_base = nullptr;
                bool dynamic_allocated = false;

                if (total_size <= sizeof(stack_query_buf)) {
                    allocation_base = stack_query_buf;
                }
                else {
                    SIZE_T region_size = total_size;
                    const NTSTATUS query_status = nt_allocate_virtual_memory(current_process, &allocation_base, 0, &region_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
                    if (!NT_SUCCESS(query_status) || allocation_base == nullptr) {
                        return false;
                    }
                    dynamic_allocated = true;
                }

                RtlZeroMemory(allocation_base, total_size);
                *reinterpret_cast<protocol_query*>(allocation_base) = qpacket;

                IO_STATUS_BLOCK query_iosb{};
                NTSTATUS query_status = nt_device_io_control_file(dev, nullptr, nullptr, nullptr, &query_iosb,
                    IOCTL_STORAGE_QUERY_PROPERTY,
                    allocation_base, static_cast<ULONG>(total_size),
                    allocation_base, static_cast<ULONG>(total_size));

                /* If STATUS_PENDING, wait for completion or drain on failure */
                if (query_status == static_cast<NTSTATUS>(0x00000103L)) {
                    const NTSTATUS wait_status = nt_wait_for_single_object(dev, FALSE, nullptr);
                    if (NT_SUCCESS(wait_status)) {
                        query_status = query_iosb.Status;
                    }
                    else {
                        /*
                         * If wait fails, cancel the in-flight IRP to prevent the driver
                         * from writing to stack_query_buf or query_iosb after this scope exits
                         */
                        if (nt_cancel_io_file_ex) {
                            IO_STATUS_BLOCK cancel_iosb{};
                            nt_cancel_io_file_ex(dev, &query_iosb, &cancel_iosb);
                            nt_wait_for_single_object(dev, FALSE, nullptr);
                        }
                        query_status = static_cast<NTSTATUS>(0xC0000001L);
                    }
                }

                bool success = false;
                if (NT_SUCCESS(query_status)) {
                    const size_t valid_len = (query_iosb.Information < total_size)
                        ? static_cast<size_t>(query_iosb.Information)
                        : total_size;

                    if (valid_len >= header_size) {
                        const auto* desc = reinterpret_cast<const protocol_descriptor*>(allocation_base);
                        const size_t data_offset = desc->protocol_data.ProtocolDataOffset;
                        const size_t reported_len = desc->protocol_data.ProtocolDataLength;

                        if (reported_len >= out_size) {
                            size_t payload_offset = 0;
                            if (data_offset >= header_size) {
                                payload_offset = data_offset;
                            }
                            else if (data_offset >= sizeof(desc->protocol_data)) {
                                payload_offset = 8 + data_offset;
                            }

                            if (payload_offset >= header_size &&
                                payload_offset <= valid_len &&
                                out_size <= (valid_len - payload_offset)) {
                                const BYTE* payload = reinterpret_cast<const BYTE*>(allocation_base) + payload_offset;
                                std::memcpy(out_buf, payload, out_size);
                                success = true;
                            }
                        }
                    }
                }

                if (dynamic_allocated) {
                    SIZE_T free_size = 0;
                    nt_free_virtual_memory(current_process, &allocation_base, &free_size, MEM_RELEASE);
                }
                return success;
            }
        };

        const nvme_protocol_client nvme_client{
            current_process,
            MAX_DESCRIPTOR_SIZE,
            nt_device_io_control_file,
            nt_allocate_virtual_memory,
            nt_free_virtual_memory,
            nt_wait_for_single_object,
            nt_cancel_io_file_ex
        };

        /* NVMe heuristic checks */
        auto check_nvme_heuristics = [&](const HANDLE dev) -> bool {
            /* Verify dynamic virtualization & namespace support without device self-test support */
            BYTE identify_ctrl[4096];
            RtlZeroMemory(identify_ctrl, sizeof(identify_ctrl));
            if (nvme_client.query_protocol(dev, StorageAdapterProtocolSpecificProperty, 1, 0x01, 0, identify_ctrl, sizeof(identify_ctrl))) {
                u16 oacs = 0;
                std::memcpy(&oacs, &identify_ctrl[256], sizeof(oacs));
                const bool supports_virtualization_mgmt = (oacs & (1 << 8)) != 0;
                const bool supports_namespace_mgmt = (oacs & (1 << 3)) != 0;
                const bool lacks_self_test = (oacs & (1 << 4)) == 0;

                if (supports_virtualization_mgmt && supports_namespace_mgmt && lacks_self_test) {
                    vma_debug("DISK: Virtual OACS signature detected");
                    return true;
                }

                /* SUBNQN contains QEMU reverse domain authority (ctrl.c / subsys.c) */
                char subnqn[256]{};
                std::memcpy(subnqn, &identify_ctrl[768], sizeof(subnqn) - 1);
                subnqn[sizeof(subnqn) - 1] = '\0';
                if (std::strstr(subnqn, "org.qemu") != nullptr) {
                    vma_debug("DISK: QEMU SUBNQN signature detected");
                    return core::add(brand_enum::QEMU);
                }

                /* IEEE OUI registered to QEMU (00:54:52 or byte-swapped 52:54:00) */
                const u8 oui0 = identify_ctrl[73];
                const u8 oui1 = identify_ctrl[74];
                const u8 oui2 = identify_ctrl[75];
                if ((oui0 == 0x00 && oui1 == 0x54 && oui2 == 0x52) ||
                    (oui0 == 0x52 && oui1 == 0x54 && oui2 == 0x00)) {
                    vma_debug("DISK: QEMU IEEE OUI signature detected");
                    return core::add(brand_enum::QEMU);
                }

                /* Firmware-slot log frs1 = "1.0", contradicting Identify fr */
                BYTE fw_log[512]{};
                if (nvme_client.query_protocol(dev, StorageAdapterProtocolSpecificProperty, 2 /* NVMeDataTypeLogPage */, 0x03 /* LID 03h: Firmware Slot Info */, 0, fw_log, sizeof(fw_log))) {
                    const bool frs1_is_default = (fw_log[8] == '1' && fw_log[9] == '.' && fw_log[10] == '0');
                    const bool fr_mismatch = (std::memcmp(&fw_log[8], &identify_ctrl[64], 8) != 0);
                    if (frs1_is_default && fr_mismatch) {
                        vma_debug("DISK: NVMe firmware slot log frs1 contradicts Identify fr");
                        return core::add(brand_enum::QEMU);
                    }
                }
            }

            /* Verify if the drive supports exactly 8 formats containing metadata, enabled logical sectors */
            BYTE identify_ns[4096];
            RtlZeroMemory(identify_ns, sizeof(identify_ns));
            if (nvme_client.query_protocol(dev, StorageAdapterProtocolSpecificProperty, 1, 0x00, 1, identify_ns, sizeof(identify_ns))) {
                /* EUI64 auto-generated from NVME_EUI64_DEFAULT (0x5254000000000000) */
                const u8 eui0 = identify_ns[120];
                const u8 eui1 = identify_ns[121];
                const u8 eui2 = identify_ns[122];
                if ((eui0 == 0x52 && eui1 == 0x54 && eui2 == 0x00) ||
                    (eui0 == 0x00 && eui1 == 0x54 && eui2 == 0x52)) {
                    vma_debug("DISK: QEMU namespace EUI64 signature detected");
                    return core::add(brand_enum::QEMU);
                }

                const u8 nlbaf = identify_ns[25]; /* Number of LBA Formats (0 - based) */
                if (nlbaf == 7) { /* 8 available formats */
                    bool has_metadata_option = false;
                    for (int i = 0; i < 8; ++i) {
                        const size_t entry_offset = 128 + (static_cast<size_t>(i) * 4);
                        u16 ms = 0;
                        std::memcpy(&ms, &identify_ns[entry_offset], sizeof(ms));
                        if (ms != 0) {
                            has_metadata_option = true;
                            break;
                        }
                    }
                    if (has_metadata_option) {
                        vma_debug("DISK: Synthetic LBA structure with metadata option detected");
                        return core::add(brand_enum::QEMU);
                    }
                }
            }

            return false;
        };

        /* Iterate through all physical drives, we put 256 as the physical limit */
        for (u16 drive = 0; drive < MAX_PHYSICAL_DRIVES; ++drive) {
            wchar_t path[32];
            swprintf_s(path, L"\\??\\PhysicalDrive%u", drive);

            UNICODE_STRING unicode_path;
            rtl_init_unicode_string(&unicode_path, path);

            OBJECT_ATTRIBUTES object_attributes;
            RtlZeroMemory(&object_attributes, sizeof(object_attributes));
            object_attributes.Length = sizeof(object_attributes);
            object_attributes.ObjectName = &unicode_path;
            object_attributes.Attributes = OBJ_CASE_INSENSITIVE;
            object_attributes.RootDirectory = nullptr;

            IO_STATUS_BLOCK iosb{};
            HANDLE device = nullptr;

            constexpr ACCESS_MASK desired_access = SYNCHRONIZE | FILE_READ_ATTRIBUTES;
            constexpr ULONG share_access = FILE_SHARE_READ | FILE_SHARE_WRITE;
            constexpr ULONG open_options = FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT;

            NTSTATUS st = nt_open_file(&device, desired_access, &object_attributes, &iosb, share_access, open_options);
            if (!NT_SUCCESS(st) || device == nullptr) {
                ++consecutive_misses;
                if (consecutive_misses >= MAX_CONSECUTIVE_MISSES) {
                    break;
                }
                continue;
            }
            consecutive_misses = 0;
            ++successful_opens;

            /* Query standard StorageDeviceProperty first to quickly evaluate serial number and bus type */
            alignas(STORAGE_DEVICE_DESCRIPTOR) BYTE stack_buffer[1024] = { 0 };
            const STORAGE_DEVICE_DESCRIPTOR* descriptor = reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR*>(stack_buffer);

            STORAGE_PROPERTY_QUERY query{};
            query.PropertyId = StorageDeviceProperty;
            query.QueryType = PropertyStandardQuery;

            constexpr ULONG ioctl = IOCTL_STORAGE_QUERY_PROPERTY;

            st = nt_device_io_control_file(device, nullptr, nullptr, nullptr, &iosb,
                ioctl,
                &query, sizeof(query),
                stack_buffer, sizeof(stack_buffer));

            /* We need to handle STATUS_PENDING synchronously */
            if (st == static_cast<NTSTATUS>(0x00000103L)) {
                const NTSTATUS wait_status = nt_wait_for_single_object(device, FALSE, nullptr);
                if (NT_SUCCESS(wait_status)) {
                    st = iosb.Status;
                }
                else {
                    st = static_cast<NTSTATUS>(0xC0000001L);
                }
            }

            struct storage_descriptor_header {
                DWORD Version;
                DWORD Size;
            };
            constexpr size_t header_min_size = sizeof(storage_descriptor_header); // 8 bytes

            BYTE* allocated_buffer = nullptr;
            SIZE_T allocated_size = 0;

            const bool has_header = (iosb.Information >= header_min_size);
            const bool is_overflow = (st == static_cast<NTSTATUS>(0x80000005L));

            /*
             * Reallocate if:
             * Driver returned STATUS_BUFFER_OVERFLOW and populated the 8-byte header Size
             * Driver returned NT_SUCCESS, but the reported size exceeds our 1024 stack buffer
             */
            const bool need_realloc = has_header && (
                (is_overflow && descriptor->Size >= sizeof(STORAGE_DEVICE_DESCRIPTOR)) ||
                (NT_SUCCESS(st) && descriptor->Size > sizeof(stack_buffer))
            );

            if (need_realloc) {
                const DWORD reported_size = descriptor->Size;
                if (reported_size >= sizeof(STORAGE_DEVICE_DESCRIPTOR) &&
                    reported_size <= static_cast<DWORD>(MAX_DESCRIPTOR_SIZE)) {

                    allocated_size = static_cast<SIZE_T>(reported_size);
                    PVOID allocation_base = nullptr;
                    SIZE_T region_size = allocated_size;
                    st = nt_allocate_virtual_memory(current_process, &allocation_base, 0, &region_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
                    if (!NT_SUCCESS(st) || allocation_base == nullptr) {
                        nt_close(device);
                        continue;
                    }
                    allocated_buffer = reinterpret_cast<BYTE*>(allocation_base);

                    iosb = {};
                    st = nt_device_io_control_file(device, nullptr, nullptr, nullptr, &iosb, ioctl, &query, sizeof(query), allocated_buffer, static_cast<ULONG>(allocated_size));

                    if (st == static_cast<NTSTATUS>(0x00000103L)) {
                        const NTSTATUS wait_status = nt_wait_for_single_object(device, FALSE, nullptr);
                        if (NT_SUCCESS(wait_status)) {
                            st = iosb.Status;
                        }
                        else {
                            /* To avoid dangling write before free */
                            if (nt_cancel_io_file_ex) {
                                IO_STATUS_BLOCK cancel_iosb{};
                                nt_cancel_io_file_ex(device, &iosb, &cancel_iosb);
                                nt_wait_for_single_object(device, FALSE, nullptr);
                            }
                            st = static_cast<NTSTATUS>(0xC0000001L);
                        }
                    }

                    if (!NT_SUCCESS(st)) {
                        PVOID free_base = reinterpret_cast<PVOID>(allocated_buffer);
                        SIZE_T free_size = 0;
                        nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                        allocated_buffer = nullptr;
                        nt_close(device);
                        continue;
                    }
                    descriptor = reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR*>(allocated_buffer);
                }
                else {
                    nt_close(device);
                    continue;
                }
            }
            else if (!NT_SUCCESS(st)) {
                nt_close(device);
                continue;
            }

            const size_t current_buffer_size = allocated_buffer ? allocated_size : sizeof(stack_buffer);

            /* Validate that the full descriptor was successfully populated */
            if (iosb.Information < sizeof(STORAGE_DEVICE_DESCRIPTOR)) {
                if (allocated_buffer) {
                    PVOID free_base = reinterpret_cast<PVOID>(allocated_buffer);
                    SIZE_T free_size = 0;
                    nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                    allocated_buffer = nullptr;
                }
                nt_close(device);
                continue;
            }

            const DWORD reported_size = descriptor->Size;
            if (reported_size < sizeof(STORAGE_DEVICE_DESCRIPTOR) ||
                static_cast<SIZE_T>(reported_size) > MAX_DESCRIPTOR_SIZE ||
                static_cast<SIZE_T>(reported_size) > current_buffer_size) {
                if (allocated_buffer) {
                    PVOID free_base = reinterpret_cast<PVOID>(allocated_buffer);
                    SIZE_T free_size = 0;
                    nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                    allocated_buffer = nullptr;
                }
                nt_close(device);
                continue;
            }

            const size_t valid_bytes = (static_cast<size_t>(iosb.Information) < current_buffer_size)
                ? static_cast<size_t>(iosb.Information)
                : current_buffer_size;
            const size_t active_size = (static_cast<size_t>(descriptor->Size) < valid_bytes)
                ? static_cast<size_t>(descriptor->Size)
                : valid_bytes;

            bool serial_detected = false;
            const u32 serial_offset = descriptor->SerialNumberOffset;
            if (serial_offset >= sizeof(STORAGE_DEVICE_DESCRIPTOR) && static_cast<size_t>(serial_offset) < active_size) {
                const char* serial = reinterpret_cast<const char*>(descriptor) + serial_offset;
                const size_t max_avail = active_size - static_cast<size_t>(serial_offset);
                const size_t serialLen = strnlen(serial, max_avail);

                char safe_serial[256] = {};
                const size_t copy_len = (serialLen < sizeof(safe_serial) - 1) ? serialLen : sizeof(safe_serial) - 1;
                std::memcpy(safe_serial, serial, copy_len);
                safe_serial[copy_len] = '\0';

                vma_debug("DISK: ", safe_serial);

                if (is_qemu_serial(safe_serial, copy_len) || is_vbox_serial(safe_serial, copy_len)) {
                    serial_detected = true;
                }
            }

            const STORAGE_BUS_TYPE bus_type = descriptor->BusType;

            if (allocated_buffer) {
                PVOID free_base = reinterpret_cast<PVOID>(allocated_buffer);
                SIZE_T free_size = 0;
                nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                allocated_buffer = nullptr;
            }

            if (serial_detected) {
                nt_close(device);
                return true;
            }

            /* We only need to run NVMe heuristics only if serial didn't match and bus type is NVMe or Unknown */
            constexpr STORAGE_BUS_TYPE bus_type_nvme = static_cast<STORAGE_BUS_TYPE>(17);
            constexpr STORAGE_BUS_TYPE bus_type_unknown = static_cast<STORAGE_BUS_TYPE>(0);
            if (bus_type == bus_type_nvme || bus_type == bus_type_unknown) {
                if (check_nvme_heuristics(device)) {
                    nt_close(device);
                    return true;
                }
            }

            nt_close(device);
        }

        if (successful_opens == 0) {
            vma_debug("DISK: No physical drives detected");
            return true;
        }
    #else
        DIR* dir = opendir("/sys/block");
        if (!dir) {
            return false;
        }

        struct dirent* ent{};

        while ((ent = readdir(dir))) {
            const char* name = ent->d_name;
            if (name[0] == '.') {
                continue;
            }

            const char first_ch = name[0];
            if (first_ch != 'n' && first_ch != 's' && first_ch != 'h' && first_ch != 'v') {
                continue;
            }

            if (string::starts_with(name, "nvme") ||
                string::starts_with(name, "sd") ||
                string::starts_with(name, "sg") ||
                string::starts_with(name, "hd") ||
                string::starts_with(name, "vd")) {

                const char sys_block_str[] = "/sys/block/";
                char buf[512];

                /* Evaluate device serial */
                int written = snprintf(buf, sizeof(buf), "%s%s/device/serial", sys_block_str, name);
                if (written > 0 && static_cast<size_t>(written) < sizeof(buf)) {
                    const int fd = open(buf, O_RDONLY);
                    if (fd >= 0) {
                        char serial[1024];
                        const ssize_t rsize = read(fd, serial, sizeof(serial) - 1);
                        close(fd);

                        if (rsize > 0) {
                            serial[static_cast<size_t>(rsize)] = '\0';
                            size_t valid_len = static_cast<size_t>(rsize);
                            while (valid_len > 0 && (serial[valid_len - 1] == '\n' || serial[valid_len - 1] == '\r' || serial[valid_len - 1] == ' ')) {
                                serial[--valid_len] = '\0';
                            }

                            vma_debug("DISK: ", static_cast<const char*>(serial));
                            if (is_qemu_serial(serial, valid_len) || is_vbox_serial(serial, valid_len)) {
                                result = true;
                                break;
                            }
                        }
                    }
                }

                /* SUBNQN sysfs attribute for QEMU domain (evaluated even if serial is missing) */
                written = snprintf(buf, sizeof(buf), "%s%s/device/subsysnqn", sys_block_str, name);
                if (written > 0 && static_cast<size_t>(written) < sizeof(buf)) {
                    const int nqn_fd = open(buf, O_RDONLY);
                    if (nqn_fd >= 0) {
                        char nqn[256];
                        const ssize_t nqn_rsize = read(nqn_fd, nqn, sizeof(nqn) - 1);
                        close(nqn_fd);
                        if (nqn_rsize > 0) {
                            nqn[nqn_rsize] = '\0';
                            if (std::strstr(nqn, "org.qemu") != nullptr) {
                                vma_debug("DISK: QEMU SUBNQN detected");
                                result = true;
                                break;
                            }
                        }
                    }
                }

                /* EUI-64/WWID sysfs attribute for QEMU OUI prefix */
                written = snprintf(buf, sizeof(buf), "%s%s/device/wwid", sys_block_str, name);
                if (written > 0 && static_cast<size_t>(written) < sizeof(buf)) {
                    const int wwid_fd = open(buf, O_RDONLY);
                    if (wwid_fd >= 0) {
                        char wwid[256];
                        const ssize_t wwid_rsize = read(wwid_fd, wwid, sizeof(wwid) - 1);
                        close(wwid_fd);
                        if (wwid_rsize > 0) {
                            wwid[wwid_rsize] = '\0';
                            if (std::strstr(wwid, "eui.525400") != nullptr) {
                                vma_debug("DISK: QEMU namespace EUI64 detected");
                                result = true;
                                break;
                            }
                        }
                    }
                }
            }
        }

        closedir(dir);
    #endif
        return result;
    }
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
    #pragma region "Linux and Apple"
#endif

#if (VMAWARE_LINUX || VMAWARE_APPLE)
    /**
     * @brief Check if there are only 1 or 2 threads, which is a common pattern in VMs with default settings, nowadays physical CPUs should have at least 4 threads for modern CPUs
     * @category x86 (ARM might have very low thread counts, which is why it should be only for x86)
     * @implements VM::THREAD_COUNT
     */
    VMAWARE_TECHNIQUE thread_count() {
    #if (VMAWARE_X86 && !VMAWARE_APPLE)
        static const u32 hw = std::thread::hardware_concurrency();
        const u32 count = (hw != 0) ? hw : 1;

        vma_debug("THREAD_COUNT: threads = ", count);

        const struct cpu::stepping_struct steps = cpu::fetch_steppings();
        if (cpu::is_celeron(steps)) {
            return false;
        }

        return (count <= 2);
    #else 
        return false;
    #endif
    }
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
    #pragma region "Apple"
#endif

#if (VMAWARE_APPLE) 
    /**
     * @brief Check if the sysctl for the hwmodel does not contain the "Mac" string
     * @author MacRansom ransomware
     * @category MacOS
     * @implements VM::HWMODEL
     */
    VMAWARE_TECHNIQUE hwmodel() {      
        /* Hw.model strings are short (like for example MacBookPro16,1), 128 bytes is plenty */
        char buffer[128] = { 0 };
        size_t size = sizeof(buffer);

        /*
         * Sysctlbyname queries the kernel directly, bypassing the overhead of
         * fork(), exec(), and pipe() found in util::sys_result (popen)
         */
        if (sysctlbyname("hw.model", buffer, &size, nullptr, 0) != 0) {
            vma_debug("HWMODEL: ", "failed to read hw.model");
            return false;
        }

        buffer[127] = '\0';

        /*
         * Sysctlbyname returns the raw value (usually without a trailing newline),
         * so no trimming is required
         */
        vma_debug("HWMODEL: ", "output = ", buffer);

        if (strstr(buffer, "Mac") != nullptr) {
            return false;
        }

        if (strstr(buffer, "VMware") != nullptr) {
            return core::add(brand_enum::VMWARE);
        }

        /* Assumed true since it doesn't contain "Mac" string */
        return true;
    }


    /**
     * @brief Check if memory is too low for MacOS system
     * @category MacOS
     * @link https://evasions.checkpoint.com/src/MacOS/macos.html
     * @implements VM::MAC_MEMSIZE
     */
    VMAWARE_TECHNIQUE hw_memsize() {
        std::unique_ptr<std::string> result = util::sys_result("sysctl -n hw.memsize");
        const std::string ram = *result;

        if (ram == "0") {
            return false;
        }

        vma_debug("MAC_MEMSIZE: ", "ram size = ", ram);

        if (!string::is_numeric(ram)) {
            vma_debug("MAC_MEMSIZE: ", "found non-digit character, returned false");
            return false;
        }

        const u64 ram_u64 = std::stoull(ram);

        vma_debug("MAC_MEMSIZE: ", "ram size in u64 = ", ram_u64);

        constexpr u64 limit = 4000000000; /* 4GB */

        return (ram_u64 <= limit);
    }


    /**
     * @brief Check MacOS' IO kit registry for VM-specific strings
     * @category MacOS
     * @link https://evasions.checkpoint.com/src/MacOS/macos.html
     * @implements VM::MAC_IOKIT
     */
    VMAWARE_TECHNIQUE io_kit() {
        /* Board_ptr and manufacturer_ptr empty */
        std::unique_ptr<std::string> platform_ptr = util::sys_result("ioreg -rd1 -c IOPlatformExpertDevice");
        std::unique_ptr<std::string> board_ptr = util::sys_result("ioreg -rd1 -c board-id");
        std::unique_ptr<std::string> manufacturer_ptr = util::sys_result("ioreg -rd1 -c manufacturer");
        std::unique_ptr<std::string> keyboard_ptr = util::sys_result("ioreg -lw0 -p IODeviceTree");

        const std::string platform = *platform_ptr;
        const std::string board = *board_ptr;
        const std::string manufacturer = *manufacturer_ptr;
        const std::string keyboard = *keyboard_ptr;

        auto check_platform = [&]() noexcept -> bool {
            vma_debug("IO_KIT: ", "platform = ", platform);

            if (platform.empty()) {
                return false;
            }

            for (const char c : platform) {
                if (!std::isdigit(c)) {
                    return false;
                }
            }

            return (platform == "0");
        };

        auto check_board = [&]() noexcept -> bool {
            vma_debug("IO_KIT: ", "board = ", board);

            if (board.empty()) {
                return false;
            }

            if (util::find(board, "Mac")) {
                return false;
            }

            if (util::find(board, "VirtualBox")) {
                return core::add(brand_enum::VBOX);
            }

            if (util::find(board, "VMware")) {
                return core::add(brand_enum::VMWARE);
            }

            return false;
        };

        auto check_manufacturer = [&]() noexcept -> bool {
            vma_debug("IO_KIT: ", "manufacturer = ", manufacturer);

            if (manufacturer.empty()) {
                return false;
            }

            if (util::find(manufacturer, "Apple")) {
                return false;
            }

            if (util::find(manufacturer, "innotek")) {
                return core::add(brand_enum::VBOX);
            }

            return false;
        };

        auto check_keyboard = [&]() noexcept -> bool {
            vma_debug("IO_KIT: ", "keyboard = ", keyboard);

            if (keyboard.empty()) {
                return false;
            }

            if (util::find(keyboard, "Virtual Machine")) {
                return true;
            }

            return false;
        };

        return (
            check_platform() ||
            check_board() ||
            check_manufacturer() ||
            check_keyboard()
       );
    }


    /**
     * @brief Check for VM-strings in ioreg commands for MacOS
     * @category MacOS
     * @link https://evasions.checkpoint.com/src/MacOS/macos.html
     * @implements VM::IOREG_GREP
     */
    VMAWARE_TECHNIQUE ioreg_grep() {
        auto check_usb = []() -> bool {
            std::unique_ptr<std::string> result = util::sys_result("ioreg -rd1 -c IOUSBHostDevice | grep \"USB Vendor Name\"");
            const std::string usb = *result;

            if (util::find(usb, "Apple")) {
                return false;
            }

            if (util::find(usb, "VirtualBox")) {
                return core::add(brand_enum::VBOX);
            }

            return false;
        };

        auto check_rom = []() -> bool {
            std::unique_ptr<std::string> sys_rom = util::sys_result("system_profiler SPHardwareDataType | grep \"Boot ROM Version\"");
            const std::string rom = *sys_rom;

            if (util::find(rom, "VirtualBox")) {
                return core::add(brand_enum::VBOX);
            }

            return false;
        };

        return (
            check_usb() ||
            check_rom()
        );
    }


    /**
     * @brief Check for the status of System Integrity Protection and hv_mm_present
     * @category MacOS
     * @link https://evasions.checkpoint.com/src/MacOS/macos.html
     * @implements VM::MAC_SIP
     */
    VMAWARE_TECHNIQUE mac_sip() {
        int hv_present = 0;
        std::size_t size = sizeof(hv_present);
        if (sysctlbyname("kern.hv_vmm_present",
            &hv_present,
            &size,
            nullptr,
            0) != 0) {
            return false;
        }

        if (hv_present != 0) {
            return true;
        }

        std::unique_ptr<std::string> result = util::sys_result("csrutil status");

        if (!result) {
            return false;
        }

        std::string tmp = *result;

        auto pos = tmp.find('\n');

        if (pos != std::string::npos) {
            tmp.resize(pos);
        }

        vma_debug("MAC_SIP: ", "result = ", tmp);

        if (util::find(tmp, "unknown")) {
            return false;
        }

        return (util::find(tmp, "disabled"));
    }


    /**
     * @brief Check for VM-strings in system profiler commands for MacOS
     * @category MacOS
     * @implements VM::MAC_SYS
     */
    VMAWARE_TECHNIQUE mac_sys() {
        const char* keyword = "virtual machine";

        if (std::unique_ptr<std::string> profiler_res_ptr = util::sys_result("system_profiler SPHardwareDataType")) {
            std::string& output = *profiler_res_ptr;
            string::to_lower_inplace(output);

            if (util::find(output, keyword)) {
                return true;
            }
        }

        return false;
    }
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
#endif

#if (VMAWARE_MSVC)
    #pragma region "Windows"
#endif

#if (VMAWARE_WINDOWS)
    /**
     * @brief Check for VM-specific DLLs
     * @category Windows
     * @implements VM::DLL
     */
    VMAWARE_TECHNIQUE dll() {
        static constexpr struct {
            const wchar_t* dll_name;
            enum brand_enum brand;
        } dlls[] = {
            {L"sbiedll.dll",   brand_enum::SANDBOXIE},
            {L"pstorec.dll",   brand_enum::CWSANDBOX},
            {L"vmcheck.dll",   brand_enum::VPC},
            {L"cmdvrt32.dll",  brand_enum::COMODO},
            {L"cmdvrt64.dll",  brand_enum::COMODO},
            {L"cuckoomon.dll", brand_enum::CUCKOO},
            {L"SxIn.dll",      brand_enum::QIHOO}
        };

        for (const auto& x : dlls) {
            if (GetModuleHandleW(x.dll_name) != nullptr) {
                vma_debug("DLL: Found ", x.dll_name, " (", brands::brand_enum_to_string(x.brand), ")");
                return core::add(x.brand);
            }
        }

        return false;
    }

             
    /**
     * @brief Check for Wine Is Not An Emulator artifacts
     * @category Windows
     * @implements VM::WINE
     */
    VMAWARE_TECHNIQUE wine() {
        const HMODULE ntdll = memory::get_module(true);
        const char* ntdll_names[] = { "wine_get_version" };
        void* ntdll_funcs[1] = {};
        memory::get_function(ntdll, ntdll_names, ntdll_funcs, 1);

        if (ntdll_funcs[0]) {
            vma_debug("WINE: ntdll!wine_get_version detected");
            return core::add(brand_enum::WINE);
        }

        const HMODULE kernel32 = memory::get_module(false);
        if (!kernel32) {
            return false;
        }

        const char* k32_names[] = { "wine_get_unix_file_name", "IsNativeVhdBoot" };
        void* k32_funcs[2] = {};
        memory::get_function(kernel32, k32_names, k32_funcs, 2);

        if (k32_funcs[0]) {
            vma_debug("WINE: kernel32!wine_get_unix_file_name detected");
            return core::add(brand_enum::WINE);
        }

        if (MulDiv(1, INT_MIN, INT_MIN) == 0) {
            vma_debug("WINE: MulDiv zero-result quirk detected");
            return core::add(brand_enum::WINE);
        }

        if (util::is_windows_8_or_newer()) {
            if (!k32_funcs[1]) {
                vma_debug("WINE: IsNativeVhdBoot export missing in Win8+ environment");
                return core::add(brand_enum::WINE);
            }

            bool threw_exception = false;
            __try {
                BOOL is_vhd = FALSE;
                reinterpret_cast<BOOL(__stdcall*)(PBOOL)>(k32_funcs[1])(&is_vhd);
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                threw_exception = true;
            }

            if (threw_exception) {
                vma_debug("WINE: IsNativeVhdBoot threw an exception (Wine stub behavior)");
                return core::add(brand_enum::WINE);
            }
        }

        return false;
    }


    /**
     * @brief Check what power states are enabled
     * @category Windows
     * @implements VM::POWER_CAPABILITIES
     */
    VMAWARE_TECHNIQUE power_capabilities() {
        const HMODULE ntdll = memory::get_module(true);

        constexpr const char* function_names[] = { "NtPowerInformation" }; /* Win8 // Windows Server 2012 */
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));
        if (!functions[0]) {
            return false;
        }

        using nt_power_information_fn = NTSTATUS(__stdcall*)(POWER_INFORMATION_LEVEL, PVOID, ULONG, PVOID, ULONG);
        const auto nt_power_information = reinterpret_cast<nt_power_information_fn>(functions[0]);

        SYSTEM_POWER_CAPABILITIES caps{};
        const NTSTATUS status = nt_power_information(SystemPowerCapabilities, nullptr, 0, &caps, sizeof(caps));
        if (status != 0) {
            return false;
        }
        const bool s0_supported = caps.AoAc;
        const bool s1_supported = caps.SystemS1;
        const bool s2_supported = caps.SystemS2;
        const bool s3_supported = caps.SystemS3;
        const bool s4_supported = caps.SystemS4;
        const bool hiber_file_present = caps.HiberFilePresent;

        const bool is_physical_pattern = (s0_supported || s3_supported) && (s4_supported || hiber_file_present);

        if (is_physical_pattern) {
            return false;
        }

        const bool is_vm_pattern = !(s0_supported || s3_supported || s4_supported || hiber_file_present) &&
            (s1_supported || s2_supported);

        if (is_vm_pattern) {
            vma_debug("POWER_CAPABILITIES: Detected !(S0||S3||S4||HiberFilePresent) + S1|S2 pattern");
            return true;
        }

        /* Could check for HKLM\SYSTEM\CurrentControlSet\Control\Power\PlatformAoAcOverride */
        const bool no_sleep_states = !s0_supported && !s1_supported && !s2_supported && !s3_supported && !s4_supported && !hiber_file_present;
        if (no_sleep_states) {
            vma_debug("POWER_CAPABILITIES: Detected !(S0||S1||S2||S3||S4||H) pattern");
            return true;
        }

        return false;
    }


    /**
     * @brief Check for Gamarue ransomware technique which compares VM-specific Window product IDs
     * @category Windows
     * @implements VM::GAMARUE
     */
    VMAWARE_TECHNIQUE gamarue() {
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtOpenKey", "NtQueryValueKey", "RtlInitUnicodeString", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        const auto nt_open_key = reinterpret_cast<NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES)>(functions[0]);
        const auto nt_query_value_key = reinterpret_cast<NTSTATUS(__stdcall*)(HANDLE, PUNICODE_STRING, ULONG, PVOID, ULONG, PULONG)>(functions[1]);
        const auto rtl_init_unicode_string = reinterpret_cast<void(__stdcall*)(PUNICODE_STRING, PCWSTR)>(functions[2]);
        const auto nt_close = reinterpret_cast<NTSTATUS(__stdcall*)(HANDLE)>(functions[3]);

        if (!nt_open_key || !nt_query_value_key || !rtl_init_unicode_string || !nt_close) {
            return false;
        }

        UNICODE_STRING key_name;
        rtl_init_unicode_string(&key_name, L"\\Registry\\Machine\\Software\\Microsoft\\Windows NT\\CurrentVersion");

        OBJECT_ATTRIBUTES object_attributes;
        ZeroMemory(&object_attributes, sizeof(object_attributes));
        object_attributes.Length = sizeof(object_attributes);
        object_attributes.ObjectName = &key_name;
        object_attributes.Attributes = OBJ_CASE_INSENSITIVE;

        /* Query with KEY_WOW64_64KEY to ensure consistent view under WoW64 */
        constexpr ACCESS_MASK KEY_QUERY_ONLY = 0x0001 | 0x0100;
        HANDLE key = nullptr;
        NTSTATUS st = nt_open_key(&key, KEY_QUERY_ONLY, &object_attributes);
        if (!NT_SUCCESS(st) || !key) {
            return false;
        }

        /*
         * We specifically want the "ProductId". Automated malware analysis sandboxes often
         * neglect to randomize this value, thats why we flag it
         */
        UNICODE_STRING value_name;
        rtl_init_unicode_string(&value_name, L"ProductId");

        /* Buffer for KEY_VALUE_PARTIAL_INFORMATION */
        alignas(ULONG) BYTE buffer[128]{};
        ULONG result_length = 0;
        constexpr ULONG key_value_partial_information = 2;

        st = nt_query_value_key(key, &value_name, key_value_partial_information, buffer, sizeof(buffer), &result_length);
        nt_close(key);

        if (!NT_SUCCESS(st)) {
            return false;
        }

        /* Raw structure returned by the native API to manually parse the binary data */
        struct KEY_VALUE_PARTIAL_INFORMATION_LOCAL {
            ULONG TitleIndex;
            ULONG Type;
            ULONG DataLength;
            BYTE Data[1];
        };

        static_assert(offsetof(KEY_VALUE_PARTIAL_INFORMATION_LOCAL, Data) == 12, "VMAware: Offset of Data member in KEY_VALUE_PARTIAL_INFORMATION_LOCAL must be exactly 12 bytes.");

        constexpr size_t header_size = offsetof(KEY_VALUE_PARTIAL_INFORMATION_LOCAL, Data);
        if (result_length <= header_size || result_length > sizeof(buffer)) {
            return false;
        }

        const auto* kv = reinterpret_cast<const KEY_VALUE_PARTIAL_INFORMATION_LOCAL*>(buffer);

        /* Validate that is actually a REG_SZ(1) */
        constexpr ULONG reg_sz_type = 1;
        if (kv->Type != reg_sz_type) {
            return false;
        }

        const size_t max_safe_data_len = result_length - header_size;
        const ULONG declared_len = kv->DataLength;
        const size_t actual_data_len = (declared_len < max_safe_data_len) ? declared_len : max_safe_data_len;

        if (actual_data_len < sizeof(wchar_t)) {
            return false;
        }

        wchar_t product_id[64] = { 0 };
        size_t copy_bytes = (actual_data_len < sizeof(product_id) - sizeof(wchar_t))
            ? actual_data_len
            : (sizeof(product_id) - sizeof(wchar_t));

        copy_bytes -= (copy_bytes % sizeof(wchar_t));

        std::memcpy(product_id, kv->Data, copy_bytes);
        product_id[copy_bytes / sizeof(wchar_t)] = L'\0';

        /* A list of known Product IDs associated with public malware analysis sandboxes */
        struct target_pattern {
            const wchar_t* product_id;
            enum brand_enum brand;
        };

        constexpr target_pattern targets[] = {
            { L"55274-640-2673064-23950", brand_enum::JOEBOX },
            { L"76487-644-3177037-23510", brand_enum::CWSANDBOX },
            { L"76487-337-8429955-22614", brand_enum::ANUBIS }
        };

        constexpr size_t target_length = 23;
        if (wcslen(product_id) != target_length) {
            return false;
        }

        /*
         * Compare the current system's ProductId against the blacklist
         * if a match is found, we identify the specific sandbox environment and flag it
         */
        for (const auto& target : targets) {
            if (std::wmemcmp(product_id, target.product_id, target_length) == 0) {
                vma_debug("GAMARUE: Detected target product ID");
                return core::add(target.brand);
            }
        }

        return false;
    }
 

    /**
     * @brief Check for presence of VPC
     * @category Windows, x86_32
     * @implements VM::VPC_INVALID
     */
    VMAWARE_TECHNIQUE vpc_invalid() {
        bool rc = false;
    #if (VMAWARE_X86_32 && !VMAWARE_CLANG)
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        auto is_inside_vpc = [](PEXCEPTION_POINTERS ep) noexcept -> LONG {
            if (!ep || !ep->ExceptionRecord || !ep->ContextRecord) {
                return EXCEPTION_EXECUTE_HANDLER;
            }

            if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ILLEGAL_INSTRUCTION) {
                return EXCEPTION_EXECUTE_HANDLER;
            }

            const DWORD eip = ep->ContextRecord->Eip;
            if (reinterpret_cast<std::uintptr_t>(ep->ExceptionRecord->ExceptionAddress) != eip) {
                return EXCEPTION_EXECUTE_HANDLER;
            }

            const auto* ip = reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(eip));

            if (eip <= 0xFFFFFFFFu - 4) {
                if (ip[0] == 0x0F && ip[1] == 0x3F && ip[2] == 0x07 && ip[3] == 0x0B) {
                    ep->ContextRecord->Ebx = 0xFFFFFFFFu;
                    ep->ContextRecord->Eip = eip + 4;
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
            }

            return EXCEPTION_EXECUTE_HANDLER;
        };

        __try {
            __asm {
                push eax
                push ebx
                push ecx
                push edx

                mov ebx, 0h
                mov eax, 01h

                __emit 0Fh
                __emit 3Fh
                __emit 07h
                __emit 0Bh

                test ebx, ebx
                setz[rc]

                pop edx
                pop ecx
                pop ebx
                pop eax
            }
        }
        __except (is_inside_vpc(GetExceptionInformation())) {
            rc = false;
        }
    #endif

        if (rc) {
            return core::add(brand_enum::VPC);
        }
        return false;
    }


    /**
     * @brief Check str assembly instruction method for VMware
     * @author Alfredo Omella's (S21sec) STR technique, paper describing this technique is located in /papers/
     * @category Windows, x86_32
     * @implements VM::VMWARE_STR
     */
    VMAWARE_TECHNIQUE vmware_str() {
    #if (VMAWARE_X86_32)
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        u16 tr = 0;
        #if (VMAWARE_MSVC)
            __asm {
                str tr
            }
        #elif (VMAWARE_GCC || VMAWARE_CLANG)
            __asm__ __volatile__("str %0" : "=m"(tr));
        #endif

        if (tr == 0x4000) {
            return core::add(brand_enum::VMWARE);
        }

        return false;
    #else
        return false;
    #endif
    }


    /**
     * @brief Check for mutex strings of VM brands
     * @category Windows
     * @author from VMDE project
     * @author hfiref0x
     * @implements VM::MUTEX
     */
    VMAWARE_TECHNIQUE mutex() {
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtOpenMutant", "RtlInitUnicodeString", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using rtl_init_unicode_string_fn = void(__stdcall*)(PUNICODE_STRING DestinationString, PCWSTR SourceString);
        using ntclose_fn = NTSTATUS(__stdcall*)(HANDLE Handle);
        using nt_open_mutant_fn = NTSTATUS(__stdcall*)(PHANDLE MutantHandle, ACCESS_MASK DesiredAccess, POBJECT_ATTRIBUTES ObjectAttributes);

        const auto nt_open_mutant = reinterpret_cast<nt_open_mutant_fn>(functions[0]);
        const auto rtl_init_unicode_string = reinterpret_cast<rtl_init_unicode_string_fn>(functions[1]);
        const auto nt_close = reinterpret_cast<ntclose_fn>(functions[2]);

        if (!nt_open_mutant || !rtl_init_unicode_string || !nt_close) {
            return false;
        }

        auto try_mutex_name = [&](const wchar_t* base_name) noexcept -> bool {
            if (!base_name) {
                return false;
            }

            const size_t name_len = wcslen(base_name);
            // UNICODE_STRING Length is USHORT (bytes); protect against 16-bit integer truncation
            if (name_len == 0 || name_len > 32766) {
                return false;
            }

            constexpr wchar_t prefix[] = L"\\BaseNamedObjects\\";
            constexpr size_t prefix_len = (sizeof(prefix) / sizeof(wchar_t)) - 1;
            wchar_t full_path[260] = {};

            if (prefix_len + name_len < (sizeof(full_path) / sizeof(wchar_t))) {
                std::memcpy(full_path, prefix, prefix_len * sizeof(wchar_t));
                std::memcpy(full_path + prefix_len, base_name, (name_len + 1) * sizeof(wchar_t));
            }

            const wchar_t* attempts[] = { full_path, base_name };

            for (const wchar_t* path : attempts) {
                if (!path || *path == L'\0') {
                    continue;
                }

                UNICODE_STRING u_name;
                rtl_init_unicode_string(&u_name, path);

                OBJECT_ATTRIBUTES obj_attr{};
                InitializeObjectAttributes(&obj_attr, &u_name, OBJ_CASE_INSENSITIVE, nullptr, nullptr);

                HANDLE h_mutant = nullptr;
                const NTSTATUS st = nt_open_mutant(&h_mutant, MUTANT_QUERY_STATE, &obj_attr);

                if (NT_SUCCESS(st)) {
                    if (h_mutant && h_mutant != INVALID_HANDLE_VALUE) {
                        nt_close(h_mutant);
                    }
                    return true;
                }
            }

            return false;
        };

        if (try_mutex_name(L"Sandboxie_SingleInstanceMutex_Control") ||
            try_mutex_name(L"SBIE_BOXED_ServiceInitComplete_Mutex1")) {
            vma_debug("MUTEX: Detected Sandboxie");
            return core::add(brand_enum::SANDBOXIE);
        }

        if (try_mutex_name(L"MicrosoftVirtualPC7UserServiceMakeSureWe'reTheOnlyOneMutex")) {
            vma_debug("MUTEX: Detected VPC");
            return core::add(brand_enum::VPC);
        }

        return false;
    }


    /**
     * @brief Check for Cuckoo Sandbox artifacts (directory and communication pipe)
     * @category Windows
     * @author 一半人生, Thomas Roccia (fr0gger)
     * @link https://unprotect.it/snippet/checking-specific-folder-name/196/
     * @implements VM::CUCKOO
     */
    VMAWARE_TECHNIQUE cuckoo() {
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtOpenFile", "RtlInitUnicodeString", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_openfile_t = 
            NTSTATUS(__stdcall*)(PHANDLE FileHandle, ACCESS_MASK DesiredAccess,
            POBJECT_ATTRIBUTES ObjectAttributes, PIO_STATUS_BLOCK IoStatusBlock,
            ULONG ShareAccess, ULONG OpenOptions);
        using rtl_init_unicode_string_t = void(__stdcall*)(PUNICODE_STRING DestinationString, PCWSTR SourceString);
        using ntclose_t = NTSTATUS(__stdcall*)(HANDLE Handle);

        const auto nt_open_file = reinterpret_cast<nt_openfile_t>(functions[0]);
        const auto rtl_init_unicode_string = reinterpret_cast<rtl_init_unicode_string_t>(functions[1]);
        const auto nt_close = reinterpret_cast<ntclose_t>(functions[2]);

        if (!nt_open_file || !rtl_init_unicode_string || !nt_close) {
            return false;
        }

        struct target_artifact {
            const wchar_t* path;
            ACCESS_MASK desired_access;
            ULONG share_access;
            ULONG open_options;
        };

        const target_artifact targets[] = {
            /* Cuckoo Directory */
            {
                L"\\??\\C:\\Cuckoo",
                FILE_READ_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                FILE_OPEN | FILE_SYNCHRONOUS_IO_NONALERT | FILE_DIRECTORY_FILE
            },
            /* Cuckoo Pipe */
            {
                L"\\??\\pipe\\cuckoo",
                FILE_READ_ATTRIBUTES,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                FILE_OPEN | FILE_SYNCHRONOUS_IO_NONALERT
            }
        };

        for (const auto& target : targets) {
            UNICODE_STRING path;
            rtl_init_unicode_string(&path, target.path);

            OBJECT_ATTRIBUTES object_attributes{};
            InitializeObjectAttributes(&object_attributes, &path, OBJ_CASE_INSENSITIVE, nullptr, nullptr);

            IO_STATUS_BLOCK iosb{};
            HANDLE handle = nullptr;

            const NTSTATUS st = nt_open_file(
                &handle,
                target.desired_access,
                &object_attributes,
                &iosb,
                target.share_access,
                target.open_options
            );

            if (NT_SUCCESS(st)) {
                if (handle) {
                    nt_close(handle);
                }
                return true;
            }
        }

        return false;
    }


    /**
     * @brief Check for display configurations commonly found in VMs
     * @category Windows
     * @implements VM::DISPLAY
     */
    VMAWARE_TECHNIQUE display() {
        const HDC hdc = GetDC(nullptr);
        if (!hdc) {
            return false;
        }

        const int bpp = GetDeviceCaps(hdc, BITSPIXEL) * GetDeviceCaps(hdc, PLANES);
        const int logpix = GetDeviceCaps(hdc, LOGPIXELSX);
        ReleaseDC(nullptr, hdc);

        return (bpp != 32 || logpix < 90);
    }


    /**
     * @brief Check for drivers used in VMs
     * @category Windows
     * @implements VM::DRIVERS
     */
    VMAWARE_TECHNIQUE drivers() {
        struct _SYSTEM_MODULE_INFORMATION {
            PVOID  Reserved[2];
            PVOID  ImageBaseAddress;
            ULONG  ImageSize;
            ULONG  Flags;
            USHORT Index;
            USHORT NameLength;
            USHORT LoadCount;
            USHORT PathLength;
            CHAR   ImageName[256];
        };

        struct _SYSTEM_MODULE_INFORMATION_EX {
            ULONG  NumberOfModules;
            _SYSTEM_MODULE_INFORMATION Module[1];
        };

        using PSYSTEM_MODULE_INFORMATION_EX = _SYSTEM_MODULE_INFORMATION_EX*;

        typedef struct _KEY_FULL_INFORMATION {
            LARGE_INTEGER LastWriteTime;
            ULONG         TitleIndex;
            ULONG         ClassOffset;
            ULONG         ClassLength;
            ULONG         SubKeys;
            ULONG         MaxNameLen;
            ULONG         MaxClassLen;
            ULONG         Values;
            ULONG         MaxValueNameLen;
            ULONG         MaxValueDataLen;
            WCHAR         Class[1];
        } KEY_FULL_INFORMATION;

        typedef enum _KEY_INFORMATION_CLASS {
            KeyBasicInformation,
            KeyNodeInformation,
            KeyFullInformation
        } KEY_INFORMATION_CLASS;

        constexpr ULONG system_module_information = 11;
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = {
            "NtQuerySystemInformation",
            "NtAllocateVirtualMemory",
            "NtFreeVirtualMemory",
            "RtlInitUnicodeString",
            "NtOpenKey",
            "NtQueryKey",
            "NtClose"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_query_system_information_fn = NTSTATUS(__stdcall*)(ULONG, PVOID, ULONG, PULONG);
        using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
        using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);
        using rtl_init_unicode_string_fn = void(__stdcall*)(PUNICODE_STRING, PCWSTR);
        using nt_open_key_fn = NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES);
        using nt_query_key_fn = NTSTATUS(__stdcall*)(HANDLE, KEY_INFORMATION_CLASS, PVOID, ULONG, PULONG);
        using nt_close_fn = NTSTATUS(__stdcall*)(HANDLE);

        const auto nt_query_system_information = reinterpret_cast<nt_query_system_information_fn>(functions[0]);
        const auto nt_allocate_virtual_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[1]);
        const auto nt_free_virtual_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[2]);
        const auto rtl_init_unicode_string = reinterpret_cast<rtl_init_unicode_string_fn>(functions[3]);
        const auto nt_open_key = reinterpret_cast<nt_open_key_fn>(functions[4]);
        const auto nt_query_key = reinterpret_cast<nt_query_key_fn>(functions[5]);
        const auto nt_close = reinterpret_cast<nt_close_fn>(functions[6]);

        if (!nt_query_system_information || !nt_allocate_virtual_memory || !nt_free_virtual_memory ||
            !rtl_init_unicode_string || !nt_open_key || !nt_query_key || !nt_close) {
            return false;
        }

        const HANDLE current_process = reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-1));
        brand_enum detected_brand = brand_enum::NULL_BRAND;

        ULONG ul_size = 0;
        NTSTATUS status = nt_query_system_information(system_module_information, nullptr, 0, &ul_size);

        if (status == static_cast<NTSTATUS>(0xC0000004L) && ul_size > 0) {
            /* 16KB padding to prevent race conditions if drivers load between calls */
            ul_size += (4096 * 4);

            PVOID allocated_memory = nullptr;
            SIZE_T region_size = ul_size;

            status = nt_allocate_virtual_memory(
                current_process,
                &allocated_memory,
                0,
                &region_size,
                MEM_COMMIT | MEM_RESERVE,
                PAGE_READWRITE
            );

            if (NT_SUCCESS(status) && allocated_memory != nullptr) {
                ULONG return_length = 0;
                status = nt_query_system_information(
                    system_module_information,
                    allocated_memory,
                    static_cast<ULONG>(region_size),
                    &return_length
                );

                constexpr size_t header_size = offsetof(_SYSTEM_MODULE_INFORMATION_EX, Module);

                if (NT_SUCCESS(status) && return_length > header_size) {
                    const auto system_module_info_ex = reinterpret_cast<PSYSTEM_MODULE_INFORMATION_EX>(allocated_memory);
                    const size_t max_modules = (return_length - header_size) / sizeof(_SYSTEM_MODULE_INFORMATION);
                    const ULONG number_of_modules = (system_module_info_ex->NumberOfModules < max_modules)
                        ? system_module_info_ex->NumberOfModules
                        : static_cast<ULONG>(max_modules);

                    for (ULONG i = 0; i < number_of_modules; ++i) {
                        char driver_name[257] = { 0 };
                        std::memcpy(driver_name, system_module_info_ex->Module[i].ImageName, 256);
                        driver_name[256] = '\0';

                        for (char* p = driver_name; *p != '\0'; ++p) {
                            *p = static_cast<char>(tolower(static_cast<unsigned char>(*p)));
                        }

                        if (strstr(driver_name, "vboxguest") ||
                            strstr(driver_name, "vboxmouse") ||
                            strstr(driver_name, "vboxsf")) {
                            vma_debug("DRIVERS: Detected VBox driver: ", driver_name);
                            detected_brand = brand_enum::VBOX;
                            break;
                        }

                        if (strstr(driver_name, "vmusbmouse") ||
                            strstr(driver_name, "vmmemctl")) {
                            vma_debug("DRIVERS: Detected VMware driver: ", driver_name);
                            detected_brand = brand_enum::VMWARE;
                            break;
                        }
                    }
                }

                SIZE_T free_size = 0;
                nt_free_virtual_memory(current_process, &allocated_memory, &free_size, MEM_RELEASE);
                allocated_memory = nullptr;
            }
        }

        if (detected_brand != brand_enum::NULL_BRAND) {
            return core::add(detected_brand);
        }

        /*
         * Targeted GUIDs:
         * 1. IVSHMEM (Inter-VM Shared Memory) used in KVM/QEMU (e.g., Looking Glass).
         * 2. Looking Glass Indirect Display Driver (LGIdd).
         */
        constexpr GUID TARGETED_GUIDS[] = {
            { 0xdf576976, 0x569d, 0x4672, { 0x95, 0xa0, 0xf5, 0x7e, 0x4e, 0xa0, 0xb2, 0x10 } },
            { 0x997b0b66, 0xb74c, 0x4017, { 0x9a, 0x89, 0xe4, 0xaa, 0xd4, 0x1d, 0x37, 0x80 } }
        };

        constexpr size_t num_guids = sizeof(TARGETED_GUIDS) / sizeof(TARGETED_GUIDS[0]);

        for (size_t g = 0; g < num_guids; ++g) {
            const GUID& guid = TARGETED_GUIDS[g];

            wchar_t interface_class_path[256];
            const int written = swprintf_s(
                interface_class_path,
                sizeof(interface_class_path) / sizeof(interface_class_path[0]),
                L"\\Registry\\Machine\\SYSTEM\\CurrentControlSet\\Control\\DeviceClasses\\{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
                guid.Data1, guid.Data2, guid.Data3,
                guid.Data4[0], guid.Data4[1], guid.Data4[2],
                guid.Data4[3], guid.Data4[4], guid.Data4[5],
                guid.Data4[6], guid.Data4[7]
            );

            if (written <= 0) {
                continue;
            }

            UNICODE_STRING unicode_path{};
            rtl_init_unicode_string(&unicode_path, interface_class_path);

            constexpr ULONG obj_case_insensitive = 0x00000040L;
            OBJECT_ATTRIBUTES object_attributes = {
                sizeof(OBJECT_ATTRIBUTES),
                nullptr,
                &unicode_path,
                obj_case_insensitive,
                nullptr,
                nullptr
            };

            HANDLE key = nullptr;
            NTSTATUS st = nt_open_key(&key, KEY_READ, &object_attributes);
            if (!NT_SUCCESS(st) || key == nullptr) {
                continue;
            }

            BYTE info_buffer[512] = {};
            ULONG returned_len = 0;
            st = nt_query_key(key, KeyFullInformation, info_buffer, sizeof(info_buffer), &returned_len);

            DWORD number_of_subkeys = 0;
            if ((NT_SUCCESS(st) || st == static_cast<NTSTATUS>(0x80000005L)) &&
                returned_len >= sizeof(KEY_FULL_INFORMATION)) {
                const auto* kfi = reinterpret_cast<const KEY_FULL_INFORMATION*>(info_buffer);
                number_of_subkeys = static_cast<DWORD>(kfi->SubKeys);
            }

            nt_close(key);

            if (number_of_subkeys > 0) {
                vma_debug("DRIVERS: Detected QEMU/KVM device class interface (IVSHMEM/Looking Glass)");
                return core::add(brand_enum::QEMU);
            }
        }

        return false;
    }


    /**
     * @brief Check for virtual GPU capabilities
     * @category Windows
     * @implements VM::GPU_CAPABILITIES
     */
    VMAWARE_TECHNIQUE gpu_capabilities() {
        /*
            Microsoft::WRL::ComPtr<IDirect3D9> d3d9 {
                Direct3DCreate9(D3D_SDK_VERSION)
            };

            if (!d3d9) {
                vma_debug("GPU_CAPABILITIES: Direct3DCreate9 failed");
                return true;
            }

            D3DCAPS9 caps;
            if (FAILED(d3d9->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &caps))) {
                vma_debug("GPU_CAPABILITIES: GetDeviceCaps failed");
                return false;
            }

            // If the driver cannot adjust the display gamma ramp dynamically but only in full-screen mode—via the IDirect3DDevice9::SetGammaRamp API 
            return !(caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA);
        */

        const HDC hdc = GetDC(nullptr);
        if (!hdc) {
            /* Headless environments cannot open a DC, so we return false to avoid false positives */
            return false;
        }

        const int color_caps = GetDeviceCaps(hdc, COLORMGMTCAPS);
        ReleaseDC(nullptr, hdc);

        /* If GetDeviceCaps failed or does not have dynamic gamma support */
        return !(color_caps & CM_GAMMA_RAMP);
    }


    /**
     * @brief Check for VM-specific devices
     * @category Windows
     * @implements VM::HANDLES
     */
    VMAWARE_TECHNIQUE device_handles() {
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "RtlInitUnicodeString", "NtOpenFile", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        const auto rtl_init_unicode_string = reinterpret_cast<void(__stdcall*)(PUNICODE_STRING, PCWSTR)>(functions[0]);
        const auto nt_open_file = reinterpret_cast<NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES, PIO_STATUS_BLOCK, ULONG, ULONG)>(functions[1]);
        const auto nt_close = reinterpret_cast<NTSTATUS(__stdcall*)(HANDLE)>(functions[2]);

        if (!rtl_init_unicode_string || !nt_open_file || !nt_close) {
            return false;
        }

        auto check_device_presence = [&](const wchar_t* native_path) noexcept -> bool {
            if (!native_path) {
                return false;
            }

            UNICODE_STRING u_path{};
            rtl_init_unicode_string(&u_path, native_path);

            constexpr ULONG obj_case_insensitive = 0x00000040L;
            OBJECT_ATTRIBUTES obj_attr = {
                sizeof(OBJECT_ATTRIBUTES),
                nullptr,
                &u_path,
                obj_case_insensitive,
                nullptr,
                nullptr
            };

            IO_STATUS_BLOCK iosb{};
            HANDLE h_file = nullptr;

            constexpr ACCESS_MASK desired_access = FILE_READ_ATTRIBUTES | SYNCHRONIZE;
            constexpr ULONG share_access = FILE_SHARE_READ | FILE_SHARE_WRITE;
            constexpr ULONG open_options = FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT;

            const NTSTATUS st = nt_open_file(&h_file, desired_access, &obj_attr, &iosb, share_access, open_options);

            if (NT_SUCCESS(st)) {
                if (h_file && h_file != INVALID_HANDLE_VALUE) {
                    nt_close(h_file);
                }
                return true;
            }

            /* If access was denied, sharing violated, or pipe busy, the object definitively exists */
            if (st == static_cast<NTSTATUS>(0xC0000022L) /* STATUS_ACCESS_DENIED */ ||
                st == static_cast<NTSTATUS>(0xC0000043L) /* STATUS_SHARING_VIOLATION */ ||
                st == static_cast<NTSTATUS>(0xC00000ADL) /* STATUS_PIPE_BUSY */) {
                return true;
            }

            return false;
        };

        constexpr const wchar_t* vbox_paths[] = {
            L"\\??\\VBoxMiniRdrDN",     /* \\.\VBoxMiniRdrDN */
            L"\\??\\pipe\\VBoxMiniRdDN", /* \\.\pipe\VBoxMiniRdDN */
            L"\\??\\VBoxTrayIPC",       /* \\.\VBoxTrayIPC */
            L"\\??\\pipe\\VBoxTrayIPC"  /* \\.\pipe\VBoxTrayIPC */
        };

        for (const wchar_t* path : vbox_paths) {
            if (check_device_presence(path)) {
                vma_debug("HANDLES: Detected VBox related device handle: ", path);
                return core::add(brand_enum::VBOX);
            }
        }

        if (check_device_presence(L"\\??\\HGFS")) {
            vma_debug("HANDLES: Detected VMware related device (HGFS)");
            return core::add(brand_enum::VMWARE);
        }

        if (check_device_presence(L"\\??\\pipe\\cuckoo")) {
            vma_debug("HANDLES: Detected Cuckoo related device (pipe)");
            return core::add(brand_enum::CUCKOO);
        }

        return false;
    }


    /**
     * @brief Check if the number of virtual and logical processors are reported correctly by the system
     * @category Windows, x86
     * @implements VM::VIRTUAL_PROCESSORS
     */
    VMAWARE_TECHNIQUE virtual_processors() {
    #if (VMAWARE_X86)
        int regs[4];
        __cpuid(regs, cpu::leaf::hypervisor);

        const u32 max_leaf = static_cast<u32>(regs[0]);
        if (max_leaf < cpu::leaf::hv_processors || max_leaf > 0x400000FFu) {
            return false;
        }

        __cpuid(regs, cpu::leaf::hv_processors);
        const u32 max_virtual_processors = static_cast<u32>(regs[0]);
        const u32 max_logical_processors = static_cast<u32>(regs[1]);

        vma_debug("VIRTUAL_PROCESSORS: MaxVirtualProcessors -> ", max_virtual_processors, ", MaxLogicalProcessors -> ", max_logical_processors);

        if (max_virtual_processors == 0xFFFFFFFF || max_logical_processors == 0) {
            return true;
        }
    #endif
        return false;
    }

    
    /**
     * @brief Check for particular object directory which is present in Sandboxie virtual environment but not in usual host systems
     * @category Windows
     * @link https://evasions.checkpoint.com/src/Evasions/techniques/global-os-objects.html
     * @implements VM::VIRTUAL_REGISTRY
     */
    VMAWARE_TECHNIQUE virtual_registry() {
        struct custom_unicode_string {
            USHORT Length;
            USHORT MaximumLength;
            PWSTR  Buffer;
        };
        struct custom_object_attributes {
            ULONG Length;
            HANDLE RootDirectory;
            custom_unicode_string* ObjectName;
            ULONG Attributes;
            PVOID SecurityDescriptor;
            PVOID SecurityQualityOfService;
        };
        enum custom_object_information_class {
            ObjectBasicInformation = 0,
            ObjectNameInformation = 1,
            ObjectTypeInformation = 2
        };
        struct custom_object_name_information {
            custom_unicode_string Name;
        };

        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtOpenKey", "NtQueryObject", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_open_key_fn = NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, custom_object_attributes*);
        using nt_query_object_fn = NTSTATUS(__stdcall*)(HANDLE, custom_object_information_class, PVOID, ULONG, PULONG);
        using nt_close_fn = NTSTATUS(__stdcall*)(HANDLE);

        const auto nt_open_key = reinterpret_cast<nt_open_key_fn>(functions[0]);
        const auto nt_query_object = reinterpret_cast<nt_query_object_fn>(functions[1]);
        const auto nt_close = reinterpret_cast<nt_close_fn>(functions[2]);

        if (!nt_open_key || !nt_query_object || !nt_close) {
            return false;
        }

        /* Prepare to open the root USER registry hive */
        wchar_t raw_target[] = L"\\REGISTRY\\USER";
        constexpr USHORT target_char_count{ (sizeof(raw_target) / sizeof(wchar_t)) - 1 };
        constexpr USHORT target_byte_length{ target_char_count * sizeof(wchar_t) };

        custom_unicode_string key_path{};
        key_path.Buffer = raw_target;
        key_path.Length = target_byte_length;
        key_path.MaximumLength = target_byte_length + sizeof(wchar_t);

        constexpr ULONG obj_case_insensitive = 0x00000040L;
        custom_object_attributes object_attributes = {
            sizeof(custom_object_attributes),
            nullptr,
            &key_path,
            obj_case_insensitive,
            nullptr,
            nullptr
        };

        /*
         * Attempt to open the key. If we are sandboxed, this open call often succeeds,
         * but the underlying handle will point to a virtualized container, not the real OS path
         */
        HANDLE key = nullptr;
        NTSTATUS status = nt_open_key(&key, KEY_READ, &object_attributes);
        if (status < 0) {
            return false;
        }

        /*
         * Ask the kernel: "What is the actual name of the object this handle points to?"
         * Sandboxie implements file system and registry virtualization by redirecting access
         * While the API pretends we opened "\REGISTRY\USER", the handle might actually point to
         * something like "\Device\HarddiskVolume2\Sandbox\User\DefaultBox\RegHive"
         */
        alignas(16) BYTE buffer[1024]{};
        ULONG returned_length = 0;
        status = nt_query_object(key, ObjectNameInformation, buffer, sizeof(buffer), &returned_length);
        nt_close(key);

        /*
         * STATUS_INFO_LENGTH_MISMATCH (0xC0000004) or STATUS_BUFFER_OVERFLOW (0x80000005)
         * The authentic "\REGISTRY\USER" requires < 50 bytes. If 1024 bytes is insufficient,
         * the path has definitively been redirected
         */
        constexpr NTSTATUS status_info_length_mismatch = -0x3FFFFFFCL;
        constexpr NTSTATUS status_buffer_overflow = -0x7FFFFFFBL;
        if (status == status_info_length_mismatch || status == status_buffer_overflow) {
            return core::add(brand_enum::SANDBOXIE);
        }

        if (status < 0) {
            return false;
        }

        if (returned_length < sizeof(custom_object_name_information) || returned_length > sizeof(buffer)) {
            return false;
        }

        void* const raw_buffer = buffer;
        const auto object_name = static_cast<custom_object_name_information*>(raw_buffer);

        if (object_name->Name.Buffer == nullptr || object_name->Name.Length == 0) {
            return false;
        }

        uintptr_t buf_start = 0;
        const void* const buf_ptr = buffer;
        std::memcpy(&buf_start, &buf_ptr, sizeof(buf_start));
        const auto valid_end = buf_start + returned_length;

        uintptr_t str_start = 0;
        const void* const str_ptr = object_name->Name.Buffer;
        std::memcpy(&str_start, &str_ptr, sizeof(str_start));

        if (str_start < buf_start || str_start >= valid_end ||
            object_name->Name.Length >(valid_end - str_start) ||
            (str_start % alignof(wchar_t)) != 0) {
            return false;
        }

        /*
         * Compare the requested name vs the actual kernel object name
         * If they don't match, we have been redirected, confirming the presence of Sandboxie
         */
        bool mismatch = false;

        if (object_name->Name.Length != target_byte_length) {
            mismatch = true;
        }
        else {
            mismatch = (_wcsnicmp(object_name->Name.Buffer, raw_target, target_char_count) != 0);
        }

        if (mismatch) {
            return core::add(brand_enum::SANDBOXIE);
        }
        return false;
    }
    
    
    /**
     * @brief Check for VM-specific ACPI device signatures
     * @category Windows
     * @implements VM::ACPI_SIGNATURE
     */
    VMAWARE_TECHNIQUE acpi_signature() {
        /* Enumerate all devices */
        const HDEVINFO handle_dev_info = SetupDiGetClassDevsW(nullptr, nullptr, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
        if (handle_dev_info == INVALID_HANDLE_VALUE) {
            vma_debug("ACPI_SIGNATURE: SetupDiGetClassDevsW returned false");
            return false;
        }

        SP_DEVINFO_DATA dev_info;
        ZeroMemory(&dev_info, sizeof(dev_info));
        dev_info.cbSize = sizeof(dev_info);
        const DEVPROPKEY key = DEVPKEY_Device_LocationPaths;

        /* Bare metal tokens (case-sensitive to preserve handling against edge-cases) */
        static constexpr const wchar_t* excluded_tokens[] = {
            L"GFX",
            L"IGD", L"IGFX", L"IGPU",
            L"VGA", L"VIDEO", L"DISPLAY", L"GPU",
            L"PCIROOT", L"PNP0A03", L"PNP0A08",
            L"PCH", L"PXS", L"PEG", L"PEGP"
        };

        auto has_excluded_token = [&](const wchar_t* s) noexcept -> bool {
            if (!s || !*s) {
                return false;
            }
            for (const wchar_t* tok : excluded_tokens) {
                if (wcsstr(s, tok) != nullptr) {
                    return true;
                }
            }
            return false;
        };

        for (DWORD idx = 0; ; ++idx) {
            dev_info.cbSize = sizeof(dev_info);
            if (!SetupDiEnumDeviceInfo(handle_dev_info, idx, &dev_info)) {
                break;
            }

            wchar_t inst_id[MAX_PATH] = { 0 };
            if (!SetupDiGetDeviceInstanceIdW(handle_dev_info, &dev_info, inst_id, MAX_PATH, nullptr)) {
                inst_id[0] = L'\0';
            }

            if (wcsstr(inst_id, L"PNP0A06") && (wcsstr(inst_id, L"HOTPLUG") || wcsstr(inst_id, L"GPE0") || wcsstr(inst_id, L"SMI"))) {
                vma_debug("ACPI_SIGNATURE: Synthetic QEMU ACPI device detected (PNP0A06)");
                SetupDiDestroyDeviceInfoList(handle_dev_info);
                return core::add(brand_enum::QEMU);
            }

            DEVPROPTYPE prop_type = 0;
            DWORD required_size = 0;

            /* Query required size (bytes) */
            SetLastError(ERROR_SUCCESS);
            const BOOL size_query_ok = SetupDiGetDevicePropertyW(handle_dev_info, &dev_info, &key, &prop_type, nullptr, 0, &required_size, 0);

            if (size_query_ok || GetLastError() != ERROR_INSUFFICIENT_BUFFER || required_size == 0) {
                continue;
            }

            /* Ensure size is valid and aligned for wchar_t string list */
            if (required_size < (sizeof(wchar_t) * 2) || (required_size % sizeof(wchar_t)) != 0) {
                continue;
            }

            /* Fetch buffer (multi-sz) */
            std::vector<BYTE> buffer(required_size + (sizeof(wchar_t) * 2), 0);
            if (!SetupDiGetDevicePropertyW(handle_dev_info, &dev_info, &key, &prop_type,
                buffer.data(), required_size, &required_size, 0)) {
                continue;
            }

            /* Verify property type is a wide string list */
            if (prop_type != DEVPROP_TYPE_STRING_LIST || (required_size % sizeof(wchar_t)) != 0) {
                continue;
            }

            const wchar_t* ptr = reinterpret_cast<const wchar_t*>(buffer.data());
            const size_t total_wchars = required_size / sizeof(wchar_t); /* Number of wchar_t slots in buffer */
            const wchar_t* buf_end = ptr + total_wchars;

            static constexpr const wchar_t* vm_signatures[] = {
                L"#ACPI(VMOD)", L"#ACPI(VMBS)", L"#VMBUS(", L"#VPCI("
            };

            for (const wchar_t* p = ptr; p < buf_end && *p; ) {
                const size_t str_len = wcslen(p);
                if (p + str_len >= buf_end) {
                    break;
                }

                if (wcsstr(p, L"ACPI(DRAC)")) {
                    vma_debug("ACPI_SIGNATURE: QEMU virtual DRAM Controller (DRAC) ACPI node detected");
                    SetupDiDestroyDeviceInfoList(handle_dev_info);
                    return core::add(brand_enum::QEMU);
                }

                if (inst_id[0] != L'\0' && wcsstr(inst_id, L"VEN_1022")) {
                    if (wcsstr(p, L"PCI(1F00)") || wcsstr(p, L"PCI(1F02)") || wcsstr(p, L"PCI(1F03)")) {
                        vma_debug("ACPI_SIGNATURE: Impossible AMD Vendor ID mapped to Intel Q35 PCI slot");
                        SetupDiDestroyDeviceInfoList(handle_dev_info);
                        return core::add(brand_enum::QEMU);
                    }
                }

                if (!has_excluded_token(p)) {
                    for (const wchar_t* sig : vm_signatures) {
                        if (wcsstr(p, sig) != nullptr) {
                            vma_debug("ACPI_SIGNATURE: Detected Hyper-V signatures");
                            SetupDiDestroyDeviceInfoList(handle_dev_info);
                            return core::add(brand_enum::HYPERV);
                        }
                    }
                }

                p += (str_len + 1);
            }
        }

        SetupDiDestroyDeviceInfoList(handle_dev_info);
        return false;
    }


    /**
     * @brief Check if after raising two traps at the same RIP, a hypervisor interferes with the instruction pointer delivery
     * @category Windows, x86_64
     * @implements VM::TRAP
     */
    VMAWARE_TECHNIQUE trap() {
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        volatile bool hypervisor_caught = false;
    #if (VMAWARE_X86_64)
        /*
         * When a single-step (TF) and hardware breakpoint (DR0) collide, Intel CPUs set both DR6.BS and DR6.B0.
         * AMD CPUs prioritize the breakpoint, setting only its corresponding bit in DR6.
         */
        if (!cpu::is_intel()) {
            return false;
        }

        /* Mobile SKUs can "false flag" this check */
        const char* brand = cpu::get_brand();
        if (!brand) {
            return false;
        }

        for (const char* c = brand; *c; ++c) {
            if (*c == 'U') {
                if (c > brand && (c[-1] >= '0' && c[-1] <= '9')) {
                    if (c[1] == ' ' || c[1] == '\0') {
                        return false;
                    }
                }
            }
        }

        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = {
            "NtGetContextThread",
            "NtSetContextThread"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_get_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);
        using nt_set_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);

        nt_get_context_thread_fn nt_get_context_thread = reinterpret_cast<nt_get_context_thread_fn>(functions[0]);
        nt_set_context_thread_fn nt_set_context_thread = reinterpret_cast<nt_set_context_thread_fn>(functions[1]);

        if (!nt_get_context_thread || !nt_set_context_thread) {
            return false;
        }

        volatile u8 hit_count = 0;
        alignas(16) CONTEXT original_context {};
        original_context.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);

        if (!NT_SUCCESS(nt_get_context_thread(current_thread, &original_context))) {
            return false;
        }

        /*
         * Set DR0 to trampoline_stub + 14 (Instruction: mov rbx, r8)
         * Offset: mov_r8_rbx(3) + pushfq(1) + or(7) + popfq(1) + cpuid(2) = 14
         */
        const uintptr_t expected_trap_address = reinterpret_cast<uintptr_t>(trampoline_stub) + 14;

        alignas(16) CONTEXT debug_context = original_context;
        debug_context.Dr0 = expected_trap_address; /* Single-step breakpoint address */
        debug_context.Dr7 = 1;                     /* Enable Local Breakpoint 0 */

        if (!NT_SUCCESS(nt_set_context_thread(current_thread, &debug_context))) {
            nt_set_context_thread(current_thread, &original_context);
            return false;
        }

        /* Context structure to pass data to the static SEH handler */
        struct trap_context {
            uintptr_t expected_trap_address;
            volatile u8* hit_count;
            volatile bool* hypervisor_caught;
        };

        /* Static struct for SEH filtering to avoid release-mode lambda optimizations */
        struct exception_handler {
            static VMAWARE_NOINLINE LONG execute(const u32 code, EXCEPTION_POINTERS* info, const trap_context* ctx) {
                if (!info || !info->ExceptionRecord || !info->ContextRecord || !ctx || !ctx->hit_count || !ctx->hypervisor_caught) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                if (code != static_cast<DWORD>(0x80000004L)) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                /* Ensure debug registers are restored to hardware upon resuming execution */
                info->ContextRecord->ContextFlags |= CONTEXT_DEBUG_REGISTERS;

                /* Set RF */
                info->ContextRecord->EFlags |= 0x10000;

                /* Verify exception occurred at our calculated instruction offset */
                if (reinterpret_cast<uintptr_t>(info->ExceptionRecord->ExceptionAddress) != ctx->expected_trap_address) {
                    info->ContextRecord->EFlags &= ~0x100; /* Clear TF */
                    info->ContextRecord->Dr7 &= ~1;        /* Clear DR0 Enable */
                    info->ContextRecord->Dr6 = 0;
                    *ctx->hypervisor_caught = true;
                    return EXCEPTION_CONTINUE_EXECUTION;
                }

                const u8 current_hits = *ctx->hit_count;
                if (current_hits < 0xFF) {
                    *ctx->hit_count = static_cast<u8>(current_hits + 1);
                }

                /* Check if both Trap Flag and DR0 contributed to the exception status */
                constexpr u64 required_bits = (1ULL << 14) | 1ULL; /* BS | B0 */
                const u64 status = info->ContextRecord->Dr6;

                if ((status & required_bits) != required_bits) {
                    if (util::hyper_x() != HYPERV_HOST) {
                        *ctx->hypervisor_caught = true;
                    }
                }
                else {
                    if (util::hyper_x() != HYPERV_UNKNOWN) {
                        vma_debug("TRAP: L0 hypervisor with #DB interception disabled present");
                        *ctx->hypervisor_caught = true;
                    }
                }

                info->ContextRecord->EFlags &= ~0x100;
                info->ContextRecord->Dr7 &= ~1;
                info->ContextRecord->Dr6 = 0;

                return EXCEPTION_CONTINUE_EXECUTION;
            }
        };

        trap_context ctx = { expected_trap_address, &hit_count, &hypervisor_caught };
        VMAWARE_UNUSED(ctx);

        __try {
            __try {
                memory::execute(trampoline_stub);
            }
            __except (exception_handler::execute(GetExceptionCode(), GetExceptionInformation(), &ctx)) {}
        }
        __finally {
            nt_set_context_thread(current_thread, &original_context);
        }

        /* If the hypervisor swallowed the trap event entirely, the hitcount will be 0 */
        if (hit_count != 1) {
            hypervisor_caught = true;
        }
    #endif
        return hypervisor_caught;
    }


    /**
     * @brief Check if after executing an undefined instruction, a hypervisor misinterpret it as a system call
     * @category Windows
     * @implements VM::UD
     */
    VMAWARE_TECHNIQUE ud() {
    #if (VMAWARE_X86) || (VMAWARE_ARM32) || (VMAWARE_ARM64)
        bool saw_ud = false;

        __try {
            memory::execute(ud_stub);
        }
        __except (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
            saw_ud = true;
        }

        return !saw_ud;
    #else
        return false;
    #endif
    }


    /**
     * @brief Check if a hypervisor does not properly restore the interruptibility state after a VM-exit
     * @category Windows
     * @implements VM::INTERRUPT_SHADOW
     */
    VMAWARE_TECHNIQUE interrupt_shadow() {
    #if (VMAWARE_X86)
        if (util::hyper_x() == HYPERV_HOST) {
            return false;
        }
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        struct exception_handler {
            static VMAWARE_NOINLINE int execute(const unsigned int code, struct _EXCEPTION_POINTERS* ep, volatile ULONG_PTR* out_trap_ip, volatile bool* out_anomaly) {
                if (!ep || !ep->ContextRecord) {
                    return EXCEPTION_EXECUTE_HANDLER;
                }

            #if (VMAWARE_X86_64)
                ULONG_PTR* ip = &ep->ContextRecord->Rip;
            #else
                ULONG_PTR* ip = &ep->ContextRecord->Eip;
            #endif

                if (code == EXCEPTION_SINGLE_STEP) {
                    *out_trap_ip = *ip;
                    ep->ContextRecord->EFlags &= ~0x100; /* clear TF to resume execution */
                    return EXCEPTION_CONTINUE_EXECUTION;
                }

                /* KVM injects #UD by default */
                vma_debug("INTERRUPT_SHADOW: Exception anomaly detected, hypervisor seems to be present.");
                *out_anomaly = true;
                *out_trap_ip = *ip; /* Record where it failed (will be at RDPRU offset 18) */

                bool instruction_advanced = false;
                const unsigned char* ip_ptr = reinterpret_cast<const unsigned char*>(*ip);

                __try {
                    /* Safely inspect first two bytes */
                    const unsigned char b0 = ip_ptr[0];
                    const unsigned char b1 = ip_ptr[1];

                    /* Check if it crashed on CPUID (0x0F, 0xA2) */
                    if (b0 == 0x0F && b1 == 0xA2) {
                        *ip += 2; /* Advance past CPUID */
                        instruction_advanced = true;
                    }
                    /* Check prefix for RDPRU (0x0F, 0x01, 0xFD) */
                    else if (b0 == 0x0F && b1 == 0x01) {
                        if (ip_ptr[2] == 0xFD) {
                            *ip += 3; /* Advance past RDPRU */
                            instruction_advanced = true;
                        }
                    }
                }
                __except (EXCEPTION_EXECUTE_HANDLER) {
                    instruction_advanced = false;
                }

                ep->ContextRecord->EFlags &= ~0x100; /* Force clear TF just in case */

                if (!instruction_advanced) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                /* Resume execution at the fixed IP to bypass the need for stack unwinding */
                return EXCEPTION_CONTINUE_EXECUTION;
            }
        };

        volatile ULONG_PTR trap_ip = 0;
        volatile bool anomaly_detected = false;
        bool rdpru_available = false;

        if (cpu::is_amd()) {
            u32 a = 0, b = 0, c = 0, d = 0;
            cpu::cpuid(a, b, c, d, 0x80000000U);
            if (a >= 0x80000008U) {
                cpu::cpuid(a, b, c, d, 0x80000008U);
                rdpru_available = ((b & (1 << 4)) != 0);
            }
        }
    #endif

    #if (VMAWARE_X86_32) && !(VMAWARE_CLANG || VMAWARE_GCC)
        bool hypervisor_detected = false;
        volatile ULONG_PTR baremetal_target_ip = 0;

        trap_ip = 0;
        anomaly_detected = false;
        __try {
            __asm {
                mov dword ptr[baremetal_target_ip], offset baremetal_target
                push ebx
                xor eax, eax
                mov ax, ss
                pushfd
                or dword ptr[esp], 0x100 /* Set TF */
                popfd
                mov ss, ax
                cpuid
                baremetal_target :
                pop ebx
                    nop
                    pushfd
                    and dword ptr[esp], 0xFFFFFEFF
                    popfd
            }
        }
        __except (exception_handler::execute(GetExceptionCode(), GetExceptionInformation(), &trap_ip, &anomaly_detected)) {}

        if (anomaly_detected || trap_ip == 0 || trap_ip != baremetal_target_ip) {
            hypervisor_detected = true;
        }

        if (rdpru_available) {
            trap_ip = 0;
            anomaly_detected = false;
            __try {
                __asm {
                    mov dword ptr[baremetal_target_ip], offset baremetal_target_rdpru
                    push ebx
                    xor ecx, ecx
                    xor edx, edx /* Notify compiler of EDX clobber from RDPRU */
                    xor eax, eax
                    mov ax, ss
                    pushfd
                    or dword ptr[esp], 0x100 /* Set TF */
                    popfd
                    mov ss, ax
                    _emit 0x0F
                    _emit 0x01
                    _emit 0xFD
                    baremetal_target_rdpru :
                    pop ebx
                        nop
                        pushfd
                        and dword ptr[esp], 0xFFFFFEFF
                        popfd
                }
            }
            __except (exception_handler::execute(GetExceptionCode(), GetExceptionInformation(), &trap_ip, &anomaly_detected)) {}

            if (anomaly_detected || trap_ip == 0 || trap_ip != baremetal_target_ip) {
                hypervisor_detected = true;
            }
        }

        return hypervisor_detected;

    #elif (VMAWARE_X86_64) || ((VMAWARE_X86_32) && (VMAWARE_CLANG || VMAWARE_GCC))
        bool hypervisor_detected = false;
        volatile ULONG_PTR baremetal_target_ip = 0;

        trap_ip = 0;
        anomaly_detected = false;
        baremetal_target_ip = reinterpret_cast<ULONG_PTR>(cpuid_blockstep_stub) + 18;
        __try {
            memory::execute(cpuid_blockstep_stub);
        }
        __except (exception_handler::execute(GetExceptionCode(), GetExceptionInformation(), &trap_ip, &anomaly_detected)) {}

        if (anomaly_detected || trap_ip == 0 || trap_ip != baremetal_target_ip) {
            hypervisor_detected = true;
        }

        if (rdpru_available) {
            trap_ip = 0;
            anomaly_detected = false;
            baremetal_target_ip = reinterpret_cast<ULONG_PTR>(rdpru_blockstep_stub) + 21;
            __try {
                memory::execute(rdpru_blockstep_stub);
            }
            __except (exception_handler::execute(GetExceptionCode(), GetExceptionInformation(), &trap_ip, &anomaly_detected)) {}

            if (anomaly_detected || trap_ip == 0 || trap_ip != baremetal_target_ip) {
                hypervisor_detected = true;
            }
        }

        return hypervisor_detected;
    #else
        return false;
    #endif
    }


    /**
     * @brief Check if Dark Byte's VM is present
     * @category Windows
     * @implements VM::DBVM
     */
    VMAWARE_TECHNIQUE dbvm() {
    #if (!VMAWARE_X86_64)
        return false;
    #else
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        constexpr u32 PW2 = 0xFEDCBA98U;

        struct vmcall_info_t {
            u32 structsize;
            u32 level2pass;
            u32 command;
        };

        const bool is_amd = cpu::is_amd();
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtGetContextThread", "NtSetContextThread" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_get_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);
        using nt_set_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);

        const auto nt_get_context_thread = reinterpret_cast<nt_get_context_thread_fn>(functions[0]);
        const auto nt_set_context_thread = reinterpret_cast<nt_set_context_thread_fn>(functions[1]);

        if (!nt_get_context_thread || !nt_set_context_thread) {
            return false;
        }

        auto try_keys = [&]() noexcept -> bool {
            const void* target_stub = is_amd ? dbvm_amd_stub : dbvm_intel_stub;
            if (!target_stub) {
                return false;
            }

            vmcall_info_t vcall_info = {};
            vcall_info.structsize = static_cast<u32>(sizeof(vcall_info));
            vcall_info.level2pass = PW2;
            vcall_info.command = 0;

            u64 vmcall_result = 0;

            __try {
                memory::execute(target_stub, &vcall_info, &vmcall_result);
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                vmcall_result = 0;
            }

            /* DBVM command 0 returns status 0xCE in bits 24–31 on valid authentication */
            return (((vmcall_result >> 24) & 0xFF) == 0xCE);
        };

        if (try_keys()) {
            return core::add(brand_enum::DBVM);
        }

        return false;
    #endif
    }

    /**
     * @brief Check for any signs of VMs in Windows kernel object entities 
     * @category Windows
     * @implements VM::KERNEL_OBJECTS
     */
    VMAWARE_TECHNIQUE kernel_objects() {
        struct OBJECT_DIRECTORY_INFORMATION {
            UNICODE_STRING Name;
            UNICODE_STRING TypeName;
        };

        using POBJECT_DIRECTORY_INFORMATION = OBJECT_DIRECTORY_INFORMATION*;
        constexpr ACCESS_MASK DIRECTORY_QUERY = 0x0001;
        constexpr NTSTATUS STATUS_NO_MORE_ENTRIES = static_cast<NTSTATUS>(0x8000001AL);

        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = { "NtOpenDirectoryObject", "NtQueryDirectoryObject", "NtClose" };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_open_directory_object_fn = NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, POBJECT_ATTRIBUTES);
        using nt_query_directory_object_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID, ULONG, BOOLEAN, BOOLEAN, PULONG, PULONG);
        using nt_close_fn = NTSTATUS(__stdcall*)(HANDLE);

        const auto nt_open_directory_object = reinterpret_cast<nt_open_directory_object_fn>(functions[0]);
        const auto nt_query_directory_object = reinterpret_cast<nt_query_directory_object_fn>(functions[1]);
        const auto nt_close = reinterpret_cast<nt_close_fn>(functions[2]);

        if (!nt_open_directory_object || !nt_query_directory_object || !nt_close) {
            return false;
        }

        /*
         * Prepare to open the root "\Device" directory in the Object Manager namespace
         * This is different from the file system and we are looking for kernel objects created by drivers
         */
        wchar_t device_dir_path[] = L"\\Device";
        constexpr u16 device_dir_bytes = static_cast<u16>(sizeof(device_dir_path) - sizeof(wchar_t));

        UNICODE_STRING dir_name{};
        dir_name.Length = device_dir_bytes;
        dir_name.MaximumLength = static_cast<u16>(sizeof(device_dir_path));
        dir_name.Buffer = device_dir_path;

        OBJECT_ATTRIBUTES object_attributes{};
        InitializeObjectAttributes(&object_attributes, &dir_name, OBJ_CASE_INSENSITIVE, nullptr, nullptr);

        /* Open the directory object so we can enumerate its contents */
        HANDLE dir = nullptr;
        NTSTATUS status = nt_open_directory_object(&dir, DIRECTORY_QUERY, &object_attributes);
        if (!NT_SUCCESS(status) || !dir) {
            return false;
        }

        /*
         * Set up a buffer for querying directory entries
         * We process entries one by one using a context index
         */
        std::vector<BYTE> buffer(4096);
        constexpr size_t MAX_DIR_BUFFER = 64 * 1024;
        ULONG context = 0;
        ULONG returned_length = 0;

        bool detected = false;
        brand_enum detected_brand = brand_enum::NULL_BRAND;

        bool found_vmgen = false;
        bool found_vmgid = false;

        constexpr wchar_t target_vmgen[] = L"VmGenerationCounter";
        constexpr size_t target_vmgen_len = (sizeof(target_vmgen) / sizeof(wchar_t)) - 1;

        constexpr wchar_t target_vmgid[] = L"VmGid";
        constexpr size_t target_vmgid_len = (sizeof(target_vmgid) / sizeof(wchar_t)) - 1;

        while (true) {
            status = nt_query_directory_object(
                dir,
                buffer.data(),
                static_cast<ULONG>(buffer.size()),
                TRUE,  /* ReturnSingleEntry */
                FALSE, /* RestartScan */
                &context,
                &returned_length
            );

            /* Stop if we have iterated through all objects */
            if (status == STATUS_NO_MORE_ENTRIES) {
                break;
            }

            if (!NT_SUCCESS(status)) {
                if (returned_length > buffer.size()) {
                    size_t new_size = static_cast<size_t>(returned_length);
                    if (new_size > MAX_DIR_BUFFER) {
                        new_size = MAX_DIR_BUFFER;
                    }
                    if (new_size <= buffer.size()) {
                        break;
                    }
                    try {
                        buffer.resize(new_size);
                    }
                    catch (...) {
                        break;
                    }
                    continue;
                }
                break;
            }

            if (returned_length < sizeof(OBJECT_DIRECTORY_INFORMATION) || returned_length > buffer.size()) {
                break;
            }

            const auto* object_dir_info = reinterpret_cast<const OBJECT_DIRECTORY_INFORMATION*>(buffer.data());
            const size_t name_bytes = static_cast<size_t>(object_dir_info->Name.Length);
            const uintptr_t name_ptr = reinterpret_cast<uintptr_t>(object_dir_info->Name.Buffer);

            if (name_bytes == 0 || (name_bytes % sizeof(wchar_t) != 0) || (name_ptr % sizeof(wchar_t) != 0)) {
                continue; 
            }

            const uintptr_t buf_base = reinterpret_cast<uintptr_t>(buffer.data());
            const uintptr_t buf_end = buf_base + returned_length;
            const uintptr_t min_valid_ptr = buf_base + sizeof(OBJECT_DIRECTORY_INFORMATION);

            if (name_ptr < min_valid_ptr || name_ptr >= buf_end || name_bytes >(buf_end - name_ptr)) {
                continue; 
            }

            const auto* wname = reinterpret_cast<const wchar_t*>(name_ptr);
            const size_t wlen = name_bytes / sizeof(wchar_t);
            size_t effective_len = wlen;

            for (size_t i = 0; i < wlen; ++i) {
                if (wname[i] == L'\0') {
                    effective_len = i;
                    break;
                }
            }

            /* VmGenerationCounter and VmGid are created by the Hyper-V VM Bus provider */
            if (effective_len == target_vmgen_len && _wcsnicmp(wname, target_vmgen, target_vmgen_len) == 0) {
                found_vmgen = true;
            }
            else if (effective_len == target_vmgid_len && _wcsnicmp(wname, target_vmgid, target_vmgid_len) == 0) {
                found_vmgid = true;
            }

            if (found_vmgen && found_vmgid) {
                vma_debug("KERNEL_OBJECTS: Detected VmGenerationCounter and VmGid");
                detected = true;
                detected_brand = brand_enum::HYPERV;
                break;
            }
        }

        nt_close(dir);
        if (detected) {
            return core::add(detected_brand);
        }
        return false;
    }


    /**
     * @brief Check for known NVRAM signatures that are present on virtual firmware
     * @category Windows
     * @warning Permissions required
     * @implements VM::NVRAM
     */
    VMAWARE_TECHNIQUE nvram() {
        if (!util::is_admin()) {
            return false;
        }

        struct VARIABLE_NAME { ULONG NextEntryOffset; GUID VendorGuid; WCHAR Name[1]; };
        using variable_name_ptr = VARIABLE_NAME*;
        bool detection_result = false;

        /* Handles and buffers */
        HANDLE token_handle = nullptr;
        PVOID enum_base_buffer = nullptr;
        BYTE* pk_default_buf = nullptr;
        bool privilege_state_saved = false;
        TOKEN_PRIVILEGES previous_privileges{};
        DWORD previous_privileges_size = sizeof(previous_privileges);
        LUID luid_struct{};

        using nt_enumerate_system_environment_values_ex_fn = NTSTATUS(__stdcall*)(ULONG, PVOID, PULONG);
        using nt_query_system_environment_value_ex_fn = NTSTATUS(__stdcall*)(PUNICODE_STRING VariableName, LPGUID VendorGuid, PVOID Value, PULONG ValueLength, PULONG Attributes);
        using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
        using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);

        /* Function pointers */
        nt_enumerate_system_environment_values_ex_fn nt_enumerate_values = nullptr;
        nt_allocate_virtual_memory_fn nt_allocate_memory = nullptr;
        nt_free_virtual_memory_fn nt_free_memory = nullptr;
        nt_query_system_environment_value_ex_fn nt_query_value = nullptr;

        HANDLE current_process = reinterpret_cast<HANDLE>(-1);

        /* Helper lambdas */
        auto buffer_contains_ascii_ci = [](const BYTE* data, size_t len, const char* pat) noexcept -> bool {
            if (!data || len == 0 || !pat || pat[0] == '\0') {
                return false;
            }

            const size_t plen = strlen(pat);
            if (len < plen) {
                return false;
            }

            const BYTE p0 = static_cast<BYTE>((pat[0] >= 'A' && pat[0] <= 'Z') ? (pat[0] + 32) : pat[0]);
            const BYTE* end = data + (len - plen);
            for (const BYTE* p = data; p <= end; ++p) {
                BYTE c0 = *p;
                c0 = static_cast<BYTE>((c0 >= 'A' && c0 <= 'Z') ? (c0 + 32) : c0);
                if (c0 != p0) {
                    continue;
                }

                bool ok = true;
                for (size_t j = 1; j < plen; ++j) {
                    BYTE dj = p[j];
                    dj = static_cast<BYTE>((dj >= 'A' && dj <= 'Z') ? (dj + 32) : dj);
                    const BYTE pj = static_cast<BYTE>((pat[j] >= 'A' && pat[j] <= 'Z') ? (pat[j] + 32) : pat[j]);
                    if (dj != pj) {
                        ok = false;
                        break;
                    }
                }

                if (ok) {
                    return true;
                }
            }

            return false;
        };

        auto buffer_contains_utf16le_ci = [](const WCHAR* data, size_t wlen, const wchar_t* pat) noexcept -> bool {
            if (!data || wlen == 0 || !pat || pat[0] == L'\0') {
                return false;
            }

            const size_t plen = wcslen(pat);
            if (wlen < plen) {
                return false;
            }

            const WCHAR p0 = static_cast<WCHAR>((pat[0] >= L'A' && pat[0] <= L'Z') ? (pat[0] + 32) : pat[0]);
            const WCHAR* end = data + (wlen - plen);
            for (const WCHAR* p = data; p <= end; ++p) {
                WCHAR c0 = *p;
                c0 = static_cast<WCHAR>((c0 >= L'A' && c0 <= L'Z') ? (c0 + 32) : c0);
                if (c0 != p0) {
                    continue;
                }

                bool ok = true;
                for (size_t j = 1; j < plen; ++j) {
                    WCHAR dj = p[j];
                    dj = static_cast<WCHAR>((dj >= L'A' && dj <= L'Z') ? (dj + 32) : dj);
                    const WCHAR pj = static_cast<WCHAR>((pat[j] >= L'A' && pat[j] <= L'Z') ? (pat[j] + 32) : pat[j]);
                    if (dj != pj) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    return true;
                }
            }

            return false;
        };

        auto read_variable_to_buffer = [&](const std::wstring& name, GUID guid, u8*& out_buf, SIZE_T& out_len) noexcept -> bool {
            constexpr u32 max_var_name_len = 256;
            if (name.empty() || name.length() >= max_var_name_len) {
                return false;
            }

            wchar_t name_buffer[max_var_name_len];
            std::memcpy(name_buffer, name.c_str(), (name.length() + 1) * sizeof(wchar_t));

            UNICODE_STRING uni_str{};
            uni_str.Length = static_cast<u16>(name.length() * sizeof(wchar_t));
            uni_str.MaximumLength = static_cast<u16>(sizeof(name_buffer));
            uni_str.Buffer = name_buffer;

            ULONG required_size = 0;
            std::ignore = nt_query_value(&uni_str, &guid, nullptr, &required_size, nullptr);
            if (required_size == 0) {
                return false;
            }

            PVOID allocation_base = nullptr;
            SIZE_T alloc_size = required_size;
            if (alloc_size < 0x1000) {
                alloc_size = 0x1000;
            }

            NTSTATUS status = nt_allocate_memory(current_process, &allocation_base, 0, &alloc_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (status != 0 || !allocation_base) {
                out_buf = nullptr;
                out_len = 0;
                return false;
            }

            status = nt_query_value(&uni_str, &guid, allocation_base, &required_size, nullptr);
            if (status == 0) {
                out_buf = reinterpret_cast<BYTE*>(allocation_base);
                out_len = required_size;
                return true;
            }

            SIZE_T zero_s = 0;
            nt_free_memory(current_process, &allocation_base, &zero_s, 0x8000);
            out_buf = nullptr;
            out_len = 0;
            return false;
        };

        /* Main logic block */
        do {
            if (!OpenProcessToken(current_process, TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token_handle)) {
                break;
            }
            if (!LookupPrivilegeValue(nullptr, SE_SYSTEM_ENVIRONMENT_NAME, &luid_struct)) {
                break;
            }

            TOKEN_PRIVILEGES tp_enable{};
            tp_enable.PrivilegeCount = 1;
            tp_enable.Privileges[0].Luid = luid_struct;
            tp_enable.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

            previous_privileges_size = sizeof(previous_privileges);
            SetLastError(ERROR_SUCCESS);
            if (!AdjustTokenPrivileges(token_handle, FALSE, &tp_enable, previous_privileges_size, &previous_privileges, &previous_privileges_size)) {
                break;
            }
            if (GetLastError() == ERROR_NOT_ALL_ASSIGNED) {
                break;
            }
            privilege_state_saved = true;

            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                break;
            }

            constexpr const char* function_names[] = { "NtEnumerateSystemEnvironmentValuesEx", "NtAllocateVirtualMemory", "NtFreeVirtualMemory", "NtQuerySystemEnvironmentValueEx" };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            nt_enumerate_values = reinterpret_cast<nt_enumerate_system_environment_values_ex_fn>(functions[0]);
            nt_allocate_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[1]);
            nt_free_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[2]);
            nt_query_value = reinterpret_cast<nt_query_system_environment_value_ex_fn>(functions[3]);

            if (!nt_enumerate_values || !nt_allocate_memory || !nt_free_memory || !nt_query_value) {
                break;
            }

            NTSTATUS alloc_status = 0;
            ULONG buffer_required_length = 0;

            /* Ask for size */
            nt_enumerate_values(static_cast<ULONG>(1), nullptr, &buffer_required_length);

            if (buffer_required_length != 0) {
                SIZE_T enum_alloc_size = 0;
                enum_alloc_size = static_cast<SIZE_T>(buffer_required_length);
                alloc_status = nt_allocate_memory(current_process, &enum_base_buffer, 0, &enum_alloc_size, static_cast<ULONG>(MEM_COMMIT | MEM_RESERVE), static_cast<ULONG>(PAGE_READWRITE));

                if (alloc_status == 0 && enum_base_buffer) {
                    alloc_status = nt_enumerate_values(static_cast<ULONG>(1), enum_base_buffer, &buffer_required_length);
                    if (alloc_status != 0) {
                        SIZE_T zero_size = 0;
                        nt_free_memory(current_process, &enum_base_buffer, &zero_size, 0x8000);
                        enum_base_buffer = nullptr;
                    }
                }
            }

            if (alloc_status != 0 || !enum_base_buffer || buffer_required_length == 0) {
                vma_debug("NVRAM: System is not UEFI");
                break;
            }

            /* Constants and data */
            constexpr const char redhat_sig_ascii[] = "red hat";
            constexpr const wchar_t redhat_sig_wide[] = L"red hat";
            SIZE_T pk_default_len = 0;
            variable_name_ptr current_var = reinterpret_cast<variable_name_ptr>(enum_base_buffer);
            const size_t buffer_total_size = static_cast<size_t>(buffer_required_length);
            constexpr size_t MAX_NAME_BYTE_LIMIT = 4096;
            bool should_break_loop = false;

            /* Iteration loop */
            while (true) {
                const uintptr_t base_address = reinterpret_cast<uintptr_t>(enum_base_buffer);
                const uintptr_t current_address = reinterpret_cast<uintptr_t>(current_var);

                if (current_address < base_address) {
                    break;
                }

                const size_t current_offset = static_cast<size_t>(current_address - base_address);
                if (current_offset >= buffer_total_size) {
                    break;
                }

                constexpr size_t name_struct_offset = offsetof(VARIABLE_NAME, Name);
                if (buffer_total_size - current_offset < name_struct_offset) {
                    break;
                }

                size_t name_max_bytes = 0;
                if (current_var->NextEntryOffset != 0) {
                    const SIZE_T next_entry = static_cast<SIZE_T>(current_var->NextEntryOffset);
                    if (next_entry <= name_struct_offset) {
                        should_break_loop = true;
                        break;
                    }
                    if (next_entry > buffer_total_size - current_offset) {
                        break;
                    }

                    name_max_bytes = next_entry - name_struct_offset;
                }
                else {
                    if (current_offset + name_struct_offset >= buffer_total_size) {
                        should_break_loop = true;
                        break;
                    }

                    name_max_bytes = buffer_total_size - (current_offset + name_struct_offset);
                }

                if (name_max_bytes > MAX_NAME_BYTE_LIMIT) {
                    name_max_bytes = MAX_NAME_BYTE_LIMIT;
                }

                std::wstring var_name_view;
                if (name_max_bytes >= sizeof(WCHAR)) {
                    const WCHAR* name_ptr = reinterpret_cast<const WCHAR*>(reinterpret_cast<const BYTE*>(current_var) + name_struct_offset);
                    const size_t max_chars = name_max_bytes / sizeof(WCHAR);
                    size_t real_chars = 0;
                    while (real_chars < max_chars && name_ptr[real_chars] != L'\0') {
                        ++real_chars;
                    }

                    if (real_chars == max_chars) {
                        should_break_loop = true;
                        break;
                    }

                    var_name_view = std::wstring(name_ptr, real_chars);
                }

                /* Presence checks */
                if (!var_name_view.empty() && var_name_view.rfind(L"VMM", 0) == 0) {
                    vma_debug("NVRAM: Detected hypervisor signature");
                    should_break_loop = true;
                    detection_result = true;
                    break;
                }

                /* Read variables */
                if (var_name_view == L"PKDefault" && pk_default_buf == nullptr) {
                    const GUID var_guid = current_var->VendorGuid;
                    std::ignore = read_variable_to_buffer(var_name_view, var_guid, pk_default_buf, pk_default_len);
                }

                if (current_var->NextEntryOffset == 0) {
                    break;
                }

                const SIZE_T next_entry_off = static_cast<SIZE_T>(current_var->NextEntryOffset);
                const size_t next_var_offset = current_offset + next_entry_off;
                if (next_var_offset <= current_offset || next_var_offset > buffer_total_size) {
                    break;
                }

                current_var = reinterpret_cast<variable_name_ptr>(reinterpret_cast<PBYTE>(enum_base_buffer) + next_var_offset);
            }

            if (should_break_loop) {
                break;
            }

            /* Free enumeration buffer */
            SIZE_T z = 0;
            nt_free_memory(current_process, &enum_base_buffer, &z, 0x8000);
            enum_base_buffer = nullptr;

            /* Check for official red hat certs (QEMU/OVMF) */
            bool found_redhat = false;
            if (pk_default_buf && pk_default_len) {
                if (pk_default_len >= sizeof(WCHAR)) {
                    const WCHAR* wptr = reinterpret_cast<const WCHAR*>(pk_default_buf);
                    const size_t wlen = pk_default_len / sizeof(WCHAR);
                    if (buffer_contains_utf16le_ci(wptr, wlen, redhat_sig_wide)) {
                        found_redhat = true;
                    }
                }
                if (!found_redhat) {
                    if (buffer_contains_ascii_ci(pk_default_buf, pk_default_len, redhat_sig_ascii)) {
                        found_redhat = true;
                    }
                }
            }
            if (found_redhat) {
                vma_debug("NVRAM: QEMU/OVMF certificates detected");
                detection_result = core::add(brand_enum::QEMU);
                break;
            }
        } while (false);

        /* Cleanup */
        if (pk_default_buf) {
            PVOID base = pk_default_buf;
            SIZE_T size = 0;
            nt_free_memory(current_process, &base, &size, 0x8000);
            pk_default_buf = nullptr;
        }
        if (enum_base_buffer) {
            PVOID base = enum_base_buffer;
            SIZE_T size = 0;
            nt_free_memory(current_process, &base, &size, 0x8000);
            enum_base_buffer = nullptr;
        }

        if (privilege_state_saved && token_handle) {
            AdjustTokenPrivileges(token_handle, FALSE, &previous_privileges, previous_privileges_size, nullptr, nullptr);
        }

        if (token_handle) {
            CloseHandle(token_handle);
            token_handle = nullptr;
        }

        return detection_result;
    }


    /**
     * @brief Check whether the CPU is genuine and its reported instruction capabilities are not masked
     * @category Windows, x86
     * @implements VM::CPU_HEURISTIC
     */
    VMAWARE_TECHNIQUE cpu_heuristic() {
        bool spoofed = false;
    #if (VMAWARE_X86)
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);
        const DWORD_PTR old_affinity = SetThreadAffinityMask(current_thread, 1);

        /* 1) Check for commonly disabled instructions on patches and VMs */
        u32 max_leaf = 0, ebx_0 = 0, ecx_0 = 0, edx_0 = 0;
        cpu::cpuid(max_leaf, ebx_0, ecx_0, edx_0, cpu::leaf::basic_info);

        u32 a = 0, b = 0, c = 0, d = 0;
        if (max_leaf >= 1u) {
            cpu::cpuid(a, b, c, d, cpu::leaf::features);
        }

        constexpr u32 AES_NI_BIT = 1u << 25;
        const bool aes_support = (c & AES_NI_BIT) != 0;

        alignas(16) static constexpr std::array<u8, 16> plaintext = { {
            0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
            0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
        } };

        alignas(16) static constexpr std::array<u8, 16> key = { {
            0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09, 0x08,
            0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x00
        } };

        alignas(16) std::array<u8, 16> out = { { 0 } };

        /* Need to do a lambda wrapper to isolate SEH from the parent function's stack unwinding */
        struct aes_executor {
            #if (VMAWARE_CLANG || VMAWARE_GCC)
                __attribute__((__target__("aes")))
            #endif
                static bool VMAWARE_VECTORCALL check_aes_integrity(const __m128i block, const __m128i key_vec, unsigned char* o, const bool support) {
                __try {
                    __m128i tmp = _mm_xor_si128(block, key_vec);
                    tmp = _mm_aesenc_si128(tmp, key_vec);

                    _mm_storeu_si128(reinterpret_cast<__m128i*>(o), tmp);

                    if (!support) {
                        vma_debug("CPU_HEURISTIC: Hypervisor detected hiding AES capabilities");
                        return true;
                    }
                }
                __except (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION
                    ? EXCEPTION_EXECUTE_HANDLER
                    : EXCEPTION_CONTINUE_SEARCH
                    )
                {
                    if (support) {
                        vma_debug("CPU_HEURISTIC: Hypervisor reports AES, but it is not handled correctly");
                        return true;
                    }
                }
                return false;
            }
        };

        const __m128i block_val = _mm_loadu_si128(reinterpret_cast<const __m128i*>(plaintext.data()));
        const __m128i key_val = _mm_loadu_si128(reinterpret_cast<const __m128i*>(key.data()));

        bool is_spoofed = false;

        if (aes_executor::check_aes_integrity(block_val, key_val, out.data(), aes_support)) {
            is_spoofed = true;
        }

        /* Detect spoofed / masked AVX2 state */
        constexpr u32 CPUID1_OSXSAVE = 1u << 27;
        constexpr u32 CPUID1_AVX = 1u << 28;
        constexpr u32 CPUID7_AVX2 = 1u << 5;
        constexpr u64 XCR0_AVX_MASK = 0x6u; /* XMM (bit 1) + YMM (bit 2) */

        const bool avx_adv = (c & CPUID1_AVX) != 0;
        const bool osxsave_adv = (c & CPUID1_OSXSAVE) != 0;

        u32 a7 = 0, b7 = 0, c7 = 0, d7 = 0;
        if (max_leaf >= 7u) {
            cpu::cpuid(a7, b7, c7, d7, cpu::leaf::ext_features, 0u);
        }

        const bool avx2_adv = (b7 & CPUID7_AVX2) != 0;

        /*
         * AVX2 shares the exact same XCR0 state as AVX1 (XMM + YMM = 0x6)
         * If AVX1 is advertised, Windows enables XCR0 bits 1 and 2
         * CPU then executes AVX2 instructions without consulting CPUID
         * Therefore, if a hypervisor hides AVX2, AVX2 instructions still execute
         */
        struct avx2_executor {
            #if (VMAWARE_CLANG || VMAWARE_GCC)
                __attribute__((__target__("avx2")))
            #endif
                static bool check_integrity(const bool advertised) {
                __try {
                    const u64 xcr0 = static_cast<u64>(_xgetbv(0));
                    if ((xcr0 & XCR0_AVX_MASK) != XCR0_AVX_MASK) {
                        return false;
                    }

                    alignas(32) static constexpr std::array<u32, 8> in0 = { { 1, 2, 3, 4, 5, 6, 7, 8 } };
                    alignas(32) static constexpr std::array<u32, 8> in1 = { { 16, 15, 14, 13, 12, 11, 10, 9 } };
                    alignas(32) std::array<u32, 8> avx2_out = {};

                    const __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in0.data()));
                    const __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in1.data()));
                    const __m256i vc = _mm256_add_epi32(va, vb);
                    _mm256_storeu_si256(reinterpret_cast<__m256i*>(avx2_out.data()), vc);

                    if (avx2_out[0] != 17u) {
                        vma_debug("CPU_HEURISTIC: AVX2 arithmetic execution failed");
                        return true;
                    }

                    if (!advertised) {
                        vma_debug("CPU_HEURISTIC: Hypervisor detected hiding AVX2 capabilities");
                        return true;
                    }
                }
                __except (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION
                    ? EXCEPTION_EXECUTE_HANDLER
                    : EXCEPTION_CONTINUE_SEARCH)
                {
                    if (advertised) {
                        vma_debug("CPU_HEURISTIC: Hypervisor reports AVX2, but it is not supported by host hardware");
                        return true;
                    }
                }
                return false;
            }
        };

        if (!is_spoofed && avx_adv && osxsave_adv) {
            if (avx2_executor::check_integrity(avx2_adv)) {
                is_spoofed = true;
            }
        }

        if (old_affinity != 0) {
            SetThreadAffinityMask(current_thread, old_affinity);
        }

        if (is_spoofed) {
            return true;
        }

        /* 2. Test if the CPU vendor is spoofed (e.g., CPU reports AMD in CPUID, but host is Intel) */
        /*
            For this task, we want a instruction that:
            1. It is vendor-only, meaning that other CPU vendors never implemented the same instruction on their microcode
                -> Note: Even if an instruction is vendor-only, it may be treated as a NOP by other CPU vendors, we don't want this
            2. Is compatible enough, meaning both old and new CPUs of this vendor have it
            3. Is enabled by default, without needing BIOS/OS changes
            4. Never switches to kernel-mode, so that is harder to intercept
            5. Is not deprecated today
            6. Its side-effects can be measured from CPL3 (user-mode)

            On Intel, most options are unreliable:
            SGX are deprecated and disabled by default, MPX is deprecated and treated as NOP even in AMD CPUs, AVX-512 is not found in all processors (and AMD integrated part of this set), etc
            On AMD, 3dNow! could be an option, but since its being deprecated, CLZERO fits this criteria better

            So for example, if the CPU reports being Intel, and succesfully runs CLZERO without a NOP, then it's not an Intel CPU.
        */
    #if (VMAWARE_X86_64)
        /* Mov rax, imm64 (10 bytes) + clzero (3 bytes) + mfence (3 bytes) + ret (1 byte) */
        u8 amd_bytes[] = {
            0x48, 0xB8,                 /* mov rax, imm64 */
            0x00, 0x00, 0x00, 0x00,     /* imm64 low bytes (placeholder) */
            0x00, 0x00, 0x00, 0x00,     /* imm64 high bytes (placeholder) */
            0x0F, 0x01, 0xFC,           /* clzero */
            0x0F, 0xAE, 0xF0,           /* mfence - ensure weakly ordered CLZERO is committed */
            0xC3                        /* ret */
        };
    #else
        /* Mov eax, imm32 (5 bytes) + clzero (3 bytes) + mfence (3 bytes) + ret (1 byte) */
        u8 amd_bytes[] = {
            0xB8,                       /* mov eax, imm32 */
            0x00, 0x00, 0x00, 0x00,     /* imm32 (placeholder) */
            0x0F, 0x01, 0xFC,           /* clzero */
            0x0F, 0xAE, 0xF0,           /* mfence - ensure weakly ordered CLZERO is committed */
            0xC3                        /* ret */
        };
    #endif
        constexpr SIZE_T amd_stub_size = sizeof(amd_bytes);

        const u8* bytes = nullptr;
        SIZE_T code_size = 0;

        LPVOID amd_target_mem = nullptr;
        LPVOID exec_mem = nullptr;
        PVOID free_base = nullptr;
        SIZE_T free_size = 0;

        const bool claimed_amd = cpu::is_amd();
        const bool claimed_intel = cpu::is_intel();

        if (!claimed_amd && !claimed_intel) {
            vma_debug("CPU_HEURISTIC: x86 CPU vendor was not recognized as either Intel or AMD");
            return false; /* Zhaoxin? VIA/Centaur? */
        }

        bool proceed = true;
        bool expected_exception = false;
        bool clzero_cpuid_advertised = false;

        /*
          * A case where this check could false flag is when analyzing the AMD PRO A8-9600B CPU
          * is based on the "Bristol Ridge" platform, which uses the Excavator microarchitecture (the 4th and final generation of the Bulldozer family)
          * Excavator CPUs do not possess the CLZERO instruction
          */
        if (claimed_amd) {
            const cpu::model_struct model = cpu::get_model();
            if (!model.is_ryzen) {
                vma_debug("CPU_HEURISTIC: CPU is AMD but not Ryzen. Skipping CLZERO check");
                proceed = false;
            }

            /*
             * The idea is to query  leaf Fn8000_0008 EBX[0] solely for capability masking verification
             * We do NOT skip the test if bit 0 is cleared, because an Intel host
             * spoofing Ryzen will naturally clear this bit
             */
            u32 max_ext_leaf = 0, ext_b = 0, ext_c = 0, ext_d = 0;
            cpu::cpuid(max_ext_leaf, ext_b, ext_c, ext_d, 0x80000000u);
            if (max_ext_leaf >= 0x80000008u) {
                u32 a8 = 0, b8 = 0, c8 = 0, d8 = 0;
                cpu::cpuid(a8, b8, c8, d8, 0x80000008u);
                clzero_cpuid_advertised = (b8 & 1u) != 0;
            }
        }

        if (claimed_intel || !claimed_amd) {
            expected_exception = true;
        }

        if (proceed) {
            constexpr SIZE_T target_size = 64;
            const HMODULE ntdll = memory::get_module(true);
            if (!ntdll) {
                return false;
            }

            constexpr const char* function_names[] = {
                "NtAllocateVirtualMemory",
                "NtProtectVirtualMemory",
                "NtFlushInstructionCache",
                "NtFreeVirtualMemory"
            };
            void* functions[ARRAYSIZE(function_names)] = {};
            memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

            using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
            using nt_protect_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG, PULONG);
            using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);
            using nt_flush_instruction_cache_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID, SIZE_T);

            const auto nt_allocate_virtual_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[0]);
            const auto nt_protect_virtual_memory = reinterpret_cast<nt_protect_virtual_memory_fn>(functions[1]);
            const auto nt_flush_instruction_cache = reinterpret_cast<nt_flush_instruction_cache_fn>(functions[2]);
            const auto nt_free_virtual_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[3]);

            if (!nt_allocate_virtual_memory || !nt_protect_virtual_memory || !nt_flush_instruction_cache || !nt_free_virtual_memory) {
                return false;
            }

            const HANDLE current_process = reinterpret_cast<HANDLE>(-1LL);

            PVOID base = nullptr;
            SIZE_T sz = target_size;
            NTSTATUS st2 = nt_allocate_virtual_memory(current_process, &base, 0, &sz, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (NT_SUCCESS(st2) || base != nullptr) {
                amd_target_mem = base;
                std::memset(amd_target_mem, 0xA5, target_size);

                const std::uintptr_t paddr = reinterpret_cast<std::uintptr_t>(amd_target_mem);
            #if (VMAWARE_X86_64)
                const u64 addr = static_cast<u64>(paddr);
                for (u8 i = 0; i < 8; ++i) {
                    amd_bytes[2 + i] = static_cast<u8>((addr >> (i * 8)) & 0xFF);
                }
            #else
                const u32 addr = static_cast<u32>(paddr);
                for (u8 i = 0; i < 4; ++i) {
                    amd_bytes[1 + i] = static_cast<u8>((addr >> (i * 8)) & 0xFF);
                }
            #endif
                bytes = amd_bytes;
                code_size = amd_stub_size;

                PVOID exec_base = nullptr;
                SIZE_T exec_sz = code_size;
                st2 = nt_allocate_virtual_memory(current_process, &exec_base, 0, &exec_sz, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
                if (NT_SUCCESS(st2) && exec_base != nullptr) {
                    exec_mem = exec_base;
                    std::memcpy(exec_mem, bytes, code_size);

                    ULONG old_protection = 0;
                    PVOID tmp_base = exec_mem;
                    SIZE_T tmp_sz = code_size;
                    st2 = nt_protect_virtual_memory(current_process, &tmp_base, &tmp_sz, PAGE_EXECUTE_READ, &old_protection);
                    if (NT_SUCCESS(st2)) {
                        nt_flush_instruction_cache(current_process, exec_mem, code_size);

                        using code_func = void(*)();
                        using runner_func = u8(*)(code_func);
                        runner_func runner = +[](const code_func func) noexcept -> u8 {
                            __try {
                                func();
                                return 0;
                            }
                            __except (EXCEPTION_EXECUTE_HANDLER) {
                                return (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION) ? 1 : 2;
                            }
                        };

                        const u8 runner_rc = runner(reinterpret_cast<code_func>(exec_mem));

                        /* Order loads following CLZERO */
                        _mm_mfence();

                        /* Check if the target buffer was written to zero by CLZERO */
                        bool memory_all_zero = false;
                        if (amd_target_mem) {
                            volatile u8* p = reinterpret_cast<volatile u8*>(amd_target_mem);
                            memory_all_zero = true;
                            for (SIZE_T i = 0; i < target_size; ++i) {
                                if (p[i] != 0) {
                                    memory_all_zero = false;
                                    break;
                                }
                            }
                        }

                        if (runner_rc == 0 && expected_exception) {
                            /* Only treat as spoofed if CLZERO actually zeroed the target buffer */
                            if (memory_all_zero) {
                                vma_debug("CPU_HEURISTIC: CPU reports being Intel, but VMAware detected a hypervisor running an AMD CPU in the host");
                                spoofed = true;
                            }
                            else {
                                vma_debug("CPU_HEURISTIC: CLZERO returned without exception but target memory was NOT zeroed (NOP/emulated)");
                            }
                        }
                        else if (runner_rc == 1 && !expected_exception) {
                            vma_debug("CPU_HEURISTIC: CPU reports being AMD Ryzen, but VMAware detected a hypervisor running an Intel CPU in the host");
                            spoofed = true;
                        }
                        else if (runner_rc == 0 && !expected_exception) {
                            if (!memory_all_zero) {
                                vma_debug("CPU_HEURISTIC: CPU reports being AMD, CLZERO executed but did NOT zero the target memory");
                                spoofed = true;
                            }
                            else if (!clzero_cpuid_advertised) {
                                vma_debug("CPU_HEURISTIC: Hypervisor detected hiding CLZERO capabilities on AMD host");
                                spoofed = true;
                            }
                        }
                    }
                }
            }

            if (exec_mem) {
                free_base = exec_mem; free_size = 0;
                nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                exec_mem = nullptr;
            }
            if (amd_target_mem) {
                free_base = amd_target_mem; free_size = 0;
                nt_free_virtual_memory(current_process, &free_base, &free_size, MEM_RELEASE);
                amd_target_mem = nullptr;
            }
        }

        if (spoofed) {
            return spoofed;
        }

        /* 3. Check motherboard vendor vs CPU vendor */
        static constexpr u32 VID_INTEL = 0x8086;
        static constexpr u32 VID_AMD_MICRO = 0x1022;
        static constexpr u32 VID_AMD_ATI = 0x1002;

        enum class motherboard_vendor { Unknown = 0, Intel = 1, AMD = 2 };

        auto detect_motherboard = []() noexcept -> motherboard_vendor {
            HDEVINFO handle_dev_info = SetupDiGetClassDevsW(
                nullptr,
                L"PCI",
                nullptr,
                DIGCF_ALLCLASSES | DIGCF_PRESENT
            );

            if (handle_dev_info == INVALID_HANDLE_VALUE) {
                return motherboard_vendor::Unknown;
            }

            auto parse_hex4 = [](const wchar_t* p) noexcept -> u32 {
                u32 val = 0;
                for (int i = 0; i < 4; ++i) {
                    const wchar_t c = p[i];
                    if (c == L'\0') {
                        return 0;
                    }
                    u32 nib = 0;
                    if (c >= L'0' && c <= L'9') {
                        nib = static_cast<u32>(c - L'0');
                    }
                    else if ((c | 0x20) >= L'a' && (c | 0x20) <= L'f') {
                        nib = static_cast<u32>((c | 0x20) - L'a' + 10);
                    }
                    else {
                        return 0;
                    }
                    val = (val << 4) | nib;
                }
                return val;
            };

            SP_DEVINFO_DATA dev_info_data{};
            dev_info_data.cbSize = sizeof(SP_DEVINFO_DATA);

            wchar_t instance_id[256] = {};
            int intel_hits = 0;
            int amd_hits = 0;

            for (DWORD i = 0; SetupDiEnumDeviceInfo(handle_dev_info, i, &dev_info_data); ++i) {
                std::memset(instance_id, 0, sizeof(instance_id));
                if (SetupDiGetDeviceInstanceIdW(handle_dev_info, &dev_info_data, instance_id, ARRAYSIZE(instance_id), nullptr)) {
                    if (((instance_id[0] | 0x20) == L'p') &&
                        ((instance_id[1] | 0x20) == L'c') &&
                        ((instance_id[2] | 0x20) == L'i') &&
                        (instance_id[3] == L'\\') &&
                        ((instance_id[4] | 0x20) == L'v') &&
                        ((instance_id[5] | 0x20) == L'e') &&
                        ((instance_id[6] | 0x20) == L'n') &&
                        (instance_id[7] == L'_')) {

                        const u32 vid = parse_hex4(instance_id + 8);
                        if (vid == VID_INTEL) {
                            intel_hits++;
                        }
                        else if (vid == VID_AMD_MICRO) {
                            amd_hits += 2;
                        }
                        else if (vid == VID_AMD_ATI) {
                            amd_hits += 1;
                        }
                    }
                }
                dev_info_data.cbSize = sizeof(SP_DEVINFO_DATA);
            }

            SetupDiDestroyDeviceInfoList(handle_dev_info);

            if (intel_hits >= 3 && intel_hits > amd_hits * 2) {
                return motherboard_vendor::Intel;
            }
            if (amd_hits >= 3 && amd_hits > intel_hits * 2) {
                return motherboard_vendor::AMD;
            }

            return motherboard_vendor::Unknown;
        };

        const motherboard_vendor vendor = detect_motherboard();

        switch (vendor) {
        case motherboard_vendor::Intel:
            if (claimed_amd && !claimed_intel) {
                vma_debug("CPU_HEURISTIC: CPU reports AMD but chipset looks Intel");
                spoofed = true;
            }
            break;
        case motherboard_vendor::AMD:
            if (claimed_intel && !claimed_amd) {
                vma_debug("CPU_HEURISTIC: CPU reports Intel but chipset looks AMD");
                spoofed = true;
            }
            break;
        case motherboard_vendor::Unknown:
            vma_debug("CPU_HEURISTIC: Could not determine chipset vendor");
            break;
        default:
            VMAWARE_ASSUME(0);
        }
    #endif
        return spoofed;
    }


    /**
     * @brief Check whether the hypervisor mishandles MSR behavior
     * @category Windows, x86
     * @implements VM::MSR
     */
    VMAWARE_TECHNIQUE msr() {
    #if (!VMAWARE_X86)
        return false;
    #else
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        constexpr u32 random_msr = 0xDEADBEEFu;

    #if (VMAWARE_GCC || VMAWARE_CLANG) 
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) return false;

        constexpr const char* function_names[] = {
            "RtlAddVectoredExceptionHandler",
            "RtlRemoveVectoredExceptionHandler"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using rtl_add_vectored_exception_handler_fn = PVOID(__stdcall*)(ULONG, PVECTORED_EXCEPTION_HANDLER);
        using rtl_remove_vectored_exception_handler_fn = ULONG(__stdcall*)(PVOID);

        static rtl_add_vectored_exception_handler_fn volatile rtl_add_vectored_exception_handler = reinterpret_cast<rtl_add_vectored_exception_handler_fn>(functions[0]);
        static rtl_remove_vectored_exception_handler_fn volatile rtl_remove_vectored_exception_handler = reinterpret_cast<rtl_remove_vectored_exception_handler_fn>(functions[1]);

        if (!rtl_add_vectored_exception_handler || !rtl_remove_vectored_exception_handler) {
            return false;
        }
    #endif

        auto try_read = [](const u32 msr_index) noexcept -> bool {
        #if (VMAWARE_MSVC && !VMAWARE_CLANG)
            unsigned __int64 value = 0;
            __try {
                value = __readmsr(static_cast<unsigned long>(msr_index));
                VMAWARE_UNUSED(value);
                return true;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        #elif (VMAWARE_GCC || VMAWARE_CLANG)
            static thread_local bool g_msr_faulted = false;
            static thread_local uintptr_t g_expected_fault_ip = 0;
            g_msr_faulted = false;
            g_expected_fault_ip = 0;

            struct veh_read {
                static VMAWARE_NOINLINE LONG __stdcall handler(PEXCEPTION_POINTERS info) noexcept {
                    if (!info || !info->ExceptionRecord || !info->ContextRecord) {
                        return EXCEPTION_CONTINUE_SEARCH;
                    }

                    const DWORD code = info->ExceptionRecord->ExceptionCode;
                    const uintptr_t fault_ip = reinterpret_cast<uintptr_t>(info->ExceptionRecord->ExceptionAddress);

                    if (fault_ip == g_expected_fault_ip && (code == EXCEPTION_PRIV_INSTRUCTION || code == EXCEPTION_ACCESS_VIOLATION)) {
                        g_msr_faulted = true;
                        /* Skip the 'rdmsr' instruction (2 bytes: 0F 32) */
                #if (VMAWARE_X86_64)
                        info->ContextRecord->Rip += 2;
                    #else
                        info->ContextRecord->Eip += 2;
                    #endif
                        return EXCEPTION_CONTINUE_EXECUTION;
                    }
                    return EXCEPTION_CONTINUE_SEARCH;
                }
            };

            const PVOID handle = rtl_add_vectored_exception_handler(1, veh_read::handler);
            if (!handle) {
                return false;
            }

            u32 low = 0, high = 0;
            uintptr_t scratch = 0;

            #if (VMAWARE_X86_64)
                asm volatile (
                    "lea 1f(%%rip), %[tmp]\n\t"
                    "mov %[tmp], %[fault_ip]\n\t"
                    "1:\n\t"
                    "rdmsr\n\t"
                    : "=a"(low), "=d"(high), [fault_ip] "=m"(g_expected_fault_ip), [tmp] "=&r"(scratch)
                    : "c"(msr_index)
                    : "memory"
                );
            #else
                asm volatile (
                    "mov $1f, %[tmp]\n\t"
                    "mov %[tmp], %[fault_ip]\n\t"
                    "1:\n\t"
                    "rdmsr\n\t"
                    : "=a"(low), "=d"(high), [fault_ip] "=m"(g_expected_fault_ip), [tmp] "=&r"(scratch)
                    : "c"(msr_index)
                    : "memory"
                );
            #endif

            rtl_remove_vectored_exception_handler(handle);
            g_expected_fault_ip = 0;

            return !g_msr_faulted;
        #endif
        };

        auto try_write = [](const u32 msr_index, const unsigned __int64 value) noexcept -> bool {
        #if (VMAWARE_MSVC && !VMAWARE_CLANG)
            __try {
                __writemsr(static_cast<unsigned long>(msr_index), value);
                return true;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                return false;
            }
        #elif (VMAWARE_GCC || VMAWARE_CLANG)
            static thread_local bool g_msr_write_faulted = false;
            static thread_local uintptr_t g_expected_write_fault_ip = 0;
            g_msr_write_faulted = false;
            g_expected_write_fault_ip = 0;

            struct veh_write {
                static VMAWARE_NOINLINE LONG __stdcall handler(PEXCEPTION_POINTERS info) noexcept {
                    if (!info || !info->ExceptionRecord || !info->ContextRecord) {
                        return EXCEPTION_CONTINUE_SEARCH;
                    }

                    const DWORD code = info->ExceptionRecord->ExceptionCode;
                    const uintptr_t fault_ip = reinterpret_cast<uintptr_t>(info->ExceptionRecord->ExceptionAddress);

                    if (fault_ip == g_expected_write_fault_ip && (code == EXCEPTION_PRIV_INSTRUCTION || code == EXCEPTION_ACCESS_VIOLATION)) {
                        g_msr_write_faulted = true;
                        /* Skip the 'wrmsr' instruction (2 bytes: 0F 30) */
                    #if (VMAWARE_X86_64)
                        info->ContextRecord->Rip += 2;
                    #else
                        info->ContextRecord->Eip += 2;
                    #endif
                        return EXCEPTION_CONTINUE_EXECUTION;
                    }
                    return EXCEPTION_CONTINUE_SEARCH;
                }
            };

            const PVOID handle = rtl_add_vectored_exception_handler(1, veh_write::handler);
            if (!handle) {
                return false;
            }

            u32 low = static_cast<u32>(value & 0xFFFFFFFF);
            u32 high = static_cast<u32>(value >> 32);
            uintptr_t scratch = 0;

            #if (VMAWARE_X86_64)
                asm volatile (
                    "lea 1f(%%rip), %[tmp]\n\t"
                    "mov %[tmp], %[fault_ip]\n\t"
                    "1:\n\t"
                    "wrmsr\n\t"
                    : [fault_ip] "=m"(g_expected_write_fault_ip), [tmp] "=&r"(scratch)
                    : "c"(msr_index), "a"(low), "d"(high)
                    : "memory"
                );
            #else
                asm volatile (
                    "mov $1f, %[tmp]\n\t"
                    "mov %[tmp], %[fault_ip]\n\t"
                    "1:\n\t"
                    "wrmsr\n\t"
                    : [fault_ip] "=m"(g_expected_write_fault_ip), [tmp] "=&r"(scratch)
                    : "c"(msr_index), "a"(low), "d"(high)
                    : "memory"
                );
            #endif

            rtl_remove_vectored_exception_handler(handle);
            g_expected_write_fault_ip = 0;

            return !g_msr_write_faulted;
        #endif
        };

        if (try_read(random_msr)) {
            vma_debug("MSR: Detected hypervisor not correctly handling #GP on read");
            return true;
        }

        if (try_write(random_msr, 0ULL)) {
            vma_debug("MSR: Detected hypervisor not correctly handling #GP on write");
            return true;
        }

        return false;
    #endif
    }


    /**
     * @brief Check whether KVM attempts to patch a mismatched hypercall instruction
     * @link https://lists.nongnu.org/archive/html/qemu-devel/2025-07/msg05044.html
     * @category Windows, x86
     * @implements VM::KVM_INTERCEPTION
     */
    VMAWARE_TECHNIQUE kvm_interception() {
    #if (!VMAWARE_X86)
        return false;
    #else
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        const void* stubs[2] = { vmcall_stub, vmmcall_stub };
        const bool is_intel = cpu::is_intel();
        const bool is_amd = cpu::is_amd();

        for (int i = 0; i < 2; ++i) {
            memory::fault_info info{};
            const DWORD exception_status = memory::execute_handler(stubs[i], &info);
            const bool fault_hit = (exception_status != 0);

            if (!fault_hit) {
                /* If no exception occurs, then a hypervisor intercepted and handled it. Default behavior on latest KVM */
                vma_debug("KVM_INTERCEPTION: Detected a hypervisor intercepting hypercalls");
                return true;
            }

            /* Cross-vendor hypercall patching quirk only applies to VMMCALL on Intel or VMCALL on AMD */
            const bool is_cross_vendor =
                (i == 1 && is_intel) ||
                (i == 0 && is_amd);

            if (is_cross_vendor &&
                (exception_status == EXCEPTION_ACCESS_VIOLATION || exception_status == EXCEPTION_IN_PAGE_ERROR)) {
                /*
                 * KVM_X86_QUIRK_FIX_HYPERCALL_INSN attempts a 3-byte write over the faulting
                 * instruction itself, producing a write #PF (ExceptionInformation[0] == 1)
                 * whose CR2 (ExceptionInformation[1]) falls within [ExceptionAddress, ExceptionAddress + 3)
                 * Comparing against insn_addr also stays accurate under MSVC /INCREMENTAL ILT thunks
                 */
                const bool is_write_pf = (info.num_params >= 2) && (info.access_type == 1);
                const bool fault_at_insn =
                    (info.insn_addr != 0) &&
                    (info.fault_addr >= info.insn_addr) &&
                    (info.fault_addr < info.insn_addr + 3);

                if (is_write_pf && fault_at_insn) {
                    vma_debug("KVM_INTERCEPTION: Detected KVM attempting to patch instructions on the fly");
                    return true;
                }
            }
        }

        return false;
    #endif
    }


    /**
     * @brief Check whether a hypervisor delays trap flags over exiting instructions
     * @category Windows, x86
     * @implements VM::SINGLE_STEP
     */
    VMAWARE_TECHNIQUE single_step() {
    #if (!VMAWARE_X86)
        return false;
    #else
        if (util::hyper_x() == HYPERV_HOST) {
            return false;
        }
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        struct exception_handler {
            static VMAWARE_NOINLINE LONG execute(const EXCEPTION_POINTERS* info, volatile DWORD* _exception_code, const bool allow_gp = false) noexcept {
                if (!info || !info->ExceptionRecord) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                const DWORD code = info->ExceptionRecord->ExceptionCode;

                /* Only intercept expected instruction and debug traps */
                const bool is_expected =
                    (code == EXCEPTION_SINGLE_STEP) ||
                    (code == EXCEPTION_ILLEGAL_INSTRUCTION) ||
                    (allow_gp && (code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_PRIV_INSTRUCTION));

                if (!is_expected) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }

                if (_exception_code) {
                    *_exception_code = code;
                }

                if (info->ContextRecord) {
            #if (VMAWARE_X86_64)
                    info->ContextRecord->Rbx = info->ContextRecord->R8;
            #elif (VMAWARE_X86_32)
                    info->ContextRecord->Ebx = info->ContextRecord->Edi;
            #endif
                }
                return EXCEPTION_EXECUTE_HANDLER;
            }
        };

        bool cpuid_is_vm = true;
        volatile DWORD exc_code_cpuid = 0;

        __try {
            memory::execute(cpuid_singlestep_stub);
            /* If the hypervisor completely swallows all exceptions, is_vm still remains true */
        }
        __except (exception_handler::execute(GetExceptionInformation(), &exc_code_cpuid)) {
            /*
             * If the exception doesnt reach this block, hypervisor delayed the trap flag over cpuid, execution fell through into
             * the bad bytes (C7 B2) causing STATUS_ILLEGAL_INSTRUCTION
             */
            if (exc_code_cpuid == EXCEPTION_SINGLE_STEP) {
                cpuid_is_vm = false; /* Trap flag single-step exception triggered on CPUID */
            }
        }

        if (cpuid_is_vm || !cpu::is_amd()) {
            return cpuid_is_vm;
        }

        u32 max_ext_leaf = 0, unused = 0;
        cpu::cpuid(max_ext_leaf, unused, unused, unused, 0x80000000);
        if (max_ext_leaf < cpu::leaf::ext_limits) {
            return false;
        }

        u32 a = 0, b = 0, c = 0, d = 0;
        cpu::cpuid(a, b, c, d, cpu::leaf::ext_limits);
        const bool rdpru_available = ((b & (1 << 4)) != 0);

        if (!rdpru_available) {
            return false;
        }

        bool rdpru_is_vm = true;
        volatile DWORD exc_code_rdpru = 0;

        __try {
            memory::execute(rdpru_singlestep_stub);
        }
        __except (exception_handler::execute(GetExceptionInformation(), &exc_code_rdpru, true)) {
            /* CR4.TSD = 1 blocks user-mode RDPRU with #GP(0) */
            if (exc_code_rdpru == EXCEPTION_SINGLE_STEP ||
                exc_code_rdpru == EXCEPTION_ACCESS_VIOLATION ||
                exc_code_rdpru == EXCEPTION_PRIV_INSTRUCTION) {
                rdpru_is_vm = false;
            }
        }

        return rdpru_is_vm;
    #endif
    }


    /**
     * @brief Check whether a hypervisor does not correctly emulate instructions in compatibility mode
     * @category Windows, x86_64
     * @author Idea by @NickEverdox (https://github.com/everdox)
     * @implements VM::EIP_OVERFLOW
     */
    VMAWARE_TECHNIQUE eip_overflow() {
    #if (!VMAWARE_X86_64) 
        /*
         * This requires mapping executable memory at the end of the 4GB address space (0xFFFF0000) so an instruction can wrap the 32 bit boundary
         * because NtAllocateVirtualMemory will always return 0xC0000018 (STATUS_CONFLICTING_ADDRESSES) we physically cannot place an instruction at 0xFFFFFFFE
         */
        return false;
    #else   
        if (util::is_x86_process_on_arm()) {
            return false;
        }
        if (util::is_32bit_execution_disabled()) { /* People may uninstall the WOW64 subsystem */
            return false;
        }
        if (util::is_user_shadow_stack_enabled()) {
            return false;
        }

    #pragma pack(push, 1)
        struct iretq_frame {
            u64 ip;
            u64 cs;
        };
    #pragma pack(pop)

        static_assert(sizeof(iretq_frame) == 16, "VMAware: iretq_frame size must be exactly 16 bytes for proper hardware exception processing.");
        static_assert(std::is_standard_layout<iretq_frame>::value, "VMAware: iretq_frame must follow standard layout rules.");

        thread_local static bool hypervisor_detected = true;
        thread_local static u64 saved_rsp = 0;

        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = {
            "NtAllocateVirtualMemory",
            "NtFreeVirtualMemory",
            "RtlAddVectoredExceptionHandler",
            "RtlRemoveVectoredExceptionHandler",
            "NtFlushInstructionCache"
        };

        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
        using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);
        using rtl_add_vectored_exception_handler_fn = PVOID(__stdcall*)(ULONG, PVECTORED_EXCEPTION_HANDLER);
        using rtl_remove_vectored_exception_handler_fn = ULONG(__stdcall*)(PVOID);
        using nt_flush_instruction_cache_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID, SIZE_T);

        const auto nt_allocate_virtual_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[0]);
        const auto nt_free_virtual_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[1]);
        const auto rtl_add_vectored_exception_handler = reinterpret_cast<rtl_add_vectored_exception_handler_fn>(functions[2]);
        const auto rtl_remove_vectored_exception_handler = reinterpret_cast<rtl_remove_vectored_exception_handler_fn>(functions[3]);
        const auto nt_flush_instruction_cache = reinterpret_cast<nt_flush_instruction_cache_fn>(functions[4]);

        if (!nt_allocate_virtual_memory || !nt_free_virtual_memory || !rtl_add_vectored_exception_handler || !rtl_remove_vectored_exception_handler) {
            return false;
        }

        const HANDLE current_process = reinterpret_cast<HANDLE>(-1LL);
        hypervisor_detected = true;
        saved_rsp = 0;

        auto eip_overflow_veh = [](PEXCEPTION_POINTERS exc_info) noexcept -> LONG {
            if (!exc_info || !exc_info->ExceptionRecord || !exc_info->ContextRecord) {
                return EXCEPTION_CONTINUE_SEARCH;
            }

            if (exc_info->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
                const DWORD64 fault_ip = exc_info->ContextRecord->Rip;
                const DWORD cs_reg = exc_info->ContextRecord->SegCs;

                /* EIP wrapped to 0x0 in compatibility mode */
                if (fault_ip == 0x0 && cs_reg == 0x23) {
                    hypervisor_detected = false;
                }
            }

            const u64 current_saved_rsp = saved_rsp;
            saved_rsp = 0; /* To prevent any secondary fault from re-using this stack */

            if (current_saved_rsp != 0 && (current_saved_rsp % 8 == 0)) {
                /*
                static const unsigned char recover_stub[] = {
                    0x41, 0x5F, 0x41, 0x5E, 0x41, 0x5D, 0x41, 0x5C, 0x5E, 0x5F, 0x5D, 0x5B, // pop r15-r12, rsi, rdi, rbp, rbx
                    0xC3                                                                    // ret
                };
                */
                const u64* saved_stack = reinterpret_cast<const u64*>(current_saved_rsp);
                exc_info->ContextRecord->R15 = saved_stack[0];
                exc_info->ContextRecord->R14 = saved_stack[1];
                exc_info->ContextRecord->R13 = saved_stack[2];
                exc_info->ContextRecord->R12 = saved_stack[3];
                exc_info->ContextRecord->Rsi = saved_stack[4];
                exc_info->ContextRecord->Rdi = saved_stack[5];
                exc_info->ContextRecord->Rbp = saved_stack[6];
                exc_info->ContextRecord->Rbx = saved_stack[7];

                exc_info->ContextRecord->SegCs = 0x33;
                exc_info->ContextRecord->SegSs = 0x2B;
                exc_info->ContextRecord->ContextFlags |= (CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_SEGMENTS);
                exc_info->ContextRecord->Rip = saved_stack[8];  /* Cleanup shellcode */
                exc_info->ContextRecord->Rsp = current_saved_rsp + 72;

                return EXCEPTION_CONTINUE_EXECUTION;
            }

            return EXCEPTION_CONTINUE_SEARCH;
        };

        /*
         * Recovery jump target for VEH
         * dynamically allocate a 32-bit compatible stack (must reside below 4GB)
         */
        PVOID stack32_base = nullptr;
        for (uintptr_t addr = 0x20000000; addr < 0x80000000; addr += 0x10000000) {
            stack32_base = reinterpret_cast<PVOID>(addr);
            SIZE_T stack32_size = 0x10000;
            if (nt_allocate_virtual_memory(current_process, &stack32_base, 0, &stack32_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) >= 0) {
                break;
            }
            stack32_base = nullptr;
        }

        if (!stack32_base) {
            return false;
        }

        /* Align stack pointer */
        const uintptr_t stack32_ptr = reinterpret_cast<uintptr_t>(stack32_base) + 0x10000 - 0x20;

        /* High-boundary 32-bit execution target */
        PVOID boundary_base = reinterpret_cast<PVOID>(0xFFFF0000ULL);
        SIZE_T boundary_size = 0x10000ULL;
        const NTSTATUS alloc_status = nt_allocate_virtual_memory(current_process, &boundary_base, 0, &boundary_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

        if (alloc_status >= 0) {
            if (boundary_base == reinterpret_cast<PVOID>(0xFFFF0000ULL)) {
                /* Inject cpuid at the strict end of the compat-mode space */
                u8* execution_target = reinterpret_cast<u8*>(boundary_base) + 0xFFFEULL;

                /* Break Clang static analyzer's tracking of execution_target as a compile-time constant */
            #if (VMAWARE_GCC || VMAWARE_CLANG)
                asm volatile("" : "+r"(execution_target));
            #endif

                execution_target[0] = 0x0F;
                execution_target[1] = 0xA2;

                if (nt_flush_instruction_cache) {
                    nt_flush_instruction_cache(current_process, boundary_base, boundary_size);
                }

                const PVOID handler_ptr = rtl_add_vectored_exception_handler(1, static_cast<PVECTORED_EXCEPTION_HANDLER>(eip_overflow_veh));
                if (handler_ptr) {
                    iretq_frame frame = {};
                    frame.ip = 0xFFFFFFFEULL;
                    frame.cs = 0x23;

                    /* Dispatch hardware context switch shellcode */
                    memory::execute(switch_stub, &frame, stack32_ptr, &saved_rsp);

                    rtl_remove_vectored_exception_handler(handler_ptr);
                }
                else {
                    hypervisor_detected = false;
                }
            }
            else {
                hypervisor_detected = false;
            }

            SIZE_T free_size = 0;
            nt_free_virtual_memory(current_process, &boundary_base, &free_size, MEM_RELEASE);
        }
        else {
            hypervisor_detected = false;
        }

        saved_rsp = 0;

        SIZE_T free_size = 0;
        nt_free_virtual_memory(current_process, &stack32_base, &free_size, MEM_RELEASE);

        return hypervisor_detected;
    #endif  
    }


    /**
     * @brief Check whether a hypervisor leaks EFER.SVME into guest context via SVM instruction fault type
     * @category Windows, x86
     * @implements VM::SVM_EXCEPTIONS
     */
    VMAWARE_TECHNIQUE svm_exceptions() {
    #if (VMAWARE_X86)   
        if (!cpu::is_amd()) {
            vma_debug("SVM_EXCEPTIONS: AMD CPU not detected");
            return false;
        }

        if (util::hyper_x() == HYPERV_HOST) {
            return false;
        }
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        u32 eax = 0, ebx = 0, ecx = 0, edx = 0;
        cpu::cpuid(eax, ebx, ecx, edx, 0x80000000);
        const u32 max_ext = eax;
        if (max_ext < cpu::leaf::proc_ext) {
            return false;
        }

        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::proc_ext);
        const bool svm_visible = ((ecx >> 2) & 1) != 0;

        const DWORD exception_status = memory::execute_handler(vmload_stub);
        const bool fault_hit = (exception_status != 0);

        if (exception_status == EXCEPTION_ILLEGAL_INSTRUCTION) {
            return false; /* AMD CPUs only #UD if SVM is not active */
        }

        const bool is_gp =
            (exception_status == EXCEPTION_ACCESS_VIOLATION) ||
            (exception_status == EXCEPTION_PRIV_INSTRUCTION);

        /*
         * 1. If no exception occurred (!fault_hit), a hypervisor intercepted VMLOAD at CPL3
         * 2. If CPUID says SVM is not active (!svm_visible) yet VMLOAD raised #GP instead of #UD,
         *    a hypervisor leaked EFER.SVME = 1 into the guest context
         */
        if (!fault_hit || (!svm_visible && is_gp)) {
            vma_debug("SVM_EXCEPTIONS: Detected SVM hypervisor hiding CPU capabilities");
            return core::add(brand_enum::NULL_BRAND, 150);
        }

        /* svm_visible == true with #GP just means EFER.SVME is enabled on the host */
        return false;
    #else
        return false;
    #endif  
    }


    /**
     * @brief Check measured boot logs exported by the TPM
     * @category Windows
     * @implements VM::MEASURED_BOOT
     */
    VMAWARE_TECHNIQUE measured_boot() {
        using TBS_RESULT = UINT32;
        using TBS_HCONTEXT = void*;

        #ifndef TBS_E_INSUFFICIENT_BUFFER
            constexpr TBS_RESULT VMAWARE_TBS_INSUFFICIENT_BUFFER = 0x80284005;
        #else
            constexpr TBS_RESULT VMAWARE_TBS_INSUFFICIENT_BUFFER = static_cast<TBS_RESULT>(TBS_E_INSUFFICIENT_BUFFER);
        #endif

        constexpr UINT32 MAX_TCG_LOG_SIZE = 16 * 1024 * 1024; /* 16 MB sanity boundary */

        #pragma pack(push, 1)
            struct VMAWARE_TBS_CONTEXT_PARAMS {
                UINT32 version;
            };

            struct VMAWARE_TBS_CONTEXT_PARAMS2 {
                UINT32 version;
                UINT32 flags;
            };

            struct TCG_PCR_EVENT_HEADER {
                u32 pcrIndex;
                u32 eventType;
                u8  digest[20];
                u32 eventSize;
            };

            struct alg_size {
                u16 algId;
                u16 digestSize;
            };
        #pragma pack(pop)

        static_assert(sizeof(VMAWARE_TBS_CONTEXT_PARAMS) == 4, "VMAware: VMAWARE_TBS_CONTEXT_PARAMS must be exactly 4 bytes.");
        static_assert(sizeof(VMAWARE_TBS_CONTEXT_PARAMS2) == 8, "VMAware: VMAWARE_TBS_CONTEXT_PARAMS2 must be exactly 8 bytes.");
        static_assert(sizeof(TCG_PCR_EVENT_HEADER) == 32, "VMAware: TCG_PCR_EVENT_HEADER must be exactly 32 bytes.");
        static_assert(sizeof(alg_size) == 4, "VMAware: alg_size must be exactly 4 bytes.");

        using tbsi_get_tcg_log_ex_fn = TBS_RESULT(__stdcall*)(UINT32, PBYTE, PUINT32);
        using tbsi_context_create_fn = TBS_RESULT(__stdcall*)(const void*, TBS_HCONTEXT*);
        using tbsip_context_close_fn = TBS_RESULT(__stdcall*)(TBS_HCONTEXT);
        using tbsi_get_tcg_log_fn = TBS_RESULT(__stdcall*)(TBS_HCONTEXT, PBYTE, PUINT32);

        auto parse_log = [](const std::vector<u8>& log_data) noexcept -> bool {
            auto read_u16 = [](const u8* ptr) noexcept -> u16 {
                u16 val = 0;
                std::memcpy(&val, ptr, sizeof(u16));
                return val;
            };

            auto read_u32 = [](const u8* ptr) noexcept -> u32 {
                u32 val = 0;
                std::memcpy(&val, ptr, sizeof(u32));
                return val;
            };

            auto read_u64 = [](const u8* ptr) noexcept -> u64 {
                u64 val = 0;
                std::memcpy(&val, ptr, sizeof(u64));
                return val;
            };

            auto read_alg_size = [](const u8* ptr) noexcept -> alg_size {
                alg_size val = { 0, 0 };
                std::memcpy(&val, ptr, sizeof(alg_size));
                return val;
            };

            auto read_hdr = [](const u8* ptr) noexcept -> TCG_PCR_EVENT_HEADER {
                TCG_PCR_EVENT_HEADER val = { 0, 0, {0}, 0 };
                std::memcpy(&val, ptr, sizeof(TCG_PCR_EVENT_HEADER));
                return val;
            };

            if (log_data.size() < sizeof(TCG_PCR_EVENT_HEADER)) {
                return false;
            }

            const u8* p_buffer = log_data.data();
            const size_t total_size = log_data.size();

            /* Validate Spec ID Event header (legacy format) */
            const TCG_PCR_EVENT_HEADER first_hdr = read_hdr(p_buffer);
            if (first_hdr.pcrIndex != 0 || first_hdr.eventType != 0x00000003 /* EV_NO_ACTION */) {
                return false;
            }

            constexpr size_t first_event_data_offset = sizeof(TCG_PCR_EVENT_HEADER);
            if (total_size - first_event_data_offset < first_hdr.eventSize) {
                return false;
            }

            const u8* spec_id_payload = p_buffer + first_event_data_offset;
            const u32 spec_id_size = first_hdr.eventSize;

            if (spec_id_size < 28 || std::memcmp(spec_id_payload, "Spec ID Event03", 15) != 0) {
                return false;
            }

            const u32 num_algs = read_u32(spec_id_payload + 24);

            if (num_algs == 0 || num_algs > 16 || spec_id_size < 28 + (num_algs * sizeof(alg_size))) {
                return false;
            }

            alg_size active_algs[16] = {};
            const u8* alg_ptr = spec_id_payload + 28;
            for (u32 i = 0; i < num_algs; ++i) {
                active_algs[i] = read_alg_size(alg_ptr + (i * sizeof(alg_size)));
            }

            auto get_digest_size = [&active_algs, num_algs](const u16 algorithm_id) noexcept -> u16 {
                for (u32 i = 0; i < num_algs; ++i) {
                    if (active_algs[i].algId == algorithm_id) {
                        return active_algs[i].digestSize;
                    }
                }
                switch (algorithm_id) {
                    case 0x0004: return 20; /* SHA-1 */
                    case 0x000B: return 32; /* SHA-256 */
                    case 0x000C: return 48; /* SHA-384 */
                    case 0x000D: return 64; /* SHA-512 */
                    default:     return 0;
                }
            };

            /* Move pointer to sequential crypto-agile TCG_PCR_EVENT2 items */
            size_t current_offset = first_event_data_offset + spec_id_size;

            while (current_offset < total_size) {
                if (total_size - current_offset < 12) {
                    break;
                }

                const u8* event_ptr = p_buffer + current_offset;
                if (total_size - current_offset > 128) {
                    VMAWARE_PREFETCH(event_ptr + 128, _MM_HINT_T0);
                }

                const u32 pcr_index = read_u32(event_ptr);
                const u32 event_type = read_u32(event_ptr + 4);
                const u32 digest_count = read_u32(event_ptr + 8);

                if (digest_count == 0 || digest_count > 16) {
                    break;
                }

                size_t local_offset = 12;

                bool parse_error = false;
                for (u32 i = 0; i < digest_count; ++i) {
                    const size_t remaining_space = total_size - current_offset;

                    if (local_offset > remaining_space || remaining_space - local_offset < 2) {
                        parse_error = true;
                        break;
                    }
                    const u16 algorithm_id = read_u16(event_ptr + local_offset);
                    local_offset += 2;

                    const u16 digest_size = get_digest_size(algorithm_id);
                    if (digest_size == 0) {
                        parse_error = true;
                        break;
                    }

                    if (total_size - current_offset - local_offset < digest_size) {
                        parse_error = true;
                        break;
                    }
                    local_offset += digest_size;
                }

                if (parse_error) {
                    break;
                }

                if (total_size - current_offset - local_offset < 4) {
                    break;
                }
                const u32 event_size = read_u32(event_ptr + local_offset);
                local_offset += 4;

                if (total_size - current_offset - local_offset < event_size) {
                    break;
                }

                const u8* payload = event_ptr + local_offset;

                if (pcr_index == 0 && event_type == 0x80000008) {
                    if (event_size >= 16) {
                        const u64 base_addr = read_u64(payload);
                        const u64 blob_len = read_u64(payload + 8);

                        /* OVMF's memory bounds of the SEC and PEI execution phases */
                        if ((base_addr == 0x830000 && blob_len == 0xD0000) ||
                            (base_addr == 0x900000 && blob_len == 0xE80000)) {
                            return true;
                        }
                    }
                }

                current_offset += local_offset + event_size;
            }

            return false;
        };

        const HMODULE tbs = LoadLibraryExW(L"tbs.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (tbs == nullptr) {
            return false;
        }

        constexpr const char* function_names[] = {
            "Tbsi_Get_TCG_Log_Ex",
            "Tbsi_Context_Create",
            "Tbsip_Context_Close",
            "Tbsi_Get_TCG_Log"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(tbs, function_names, functions, ARRAYSIZE(function_names));

        tbsi_get_tcg_log_ex_fn tbsi_get_tcg_log_ex = reinterpret_cast<tbsi_get_tcg_log_ex_fn>(functions[0]);
        tbsi_context_create_fn tbsi_context_create = reinterpret_cast<tbsi_context_create_fn>(functions[1]);
        tbsip_context_close_fn tbsip_context_close = reinterpret_cast<tbsip_context_close_fn>(functions[2]);
        tbsi_get_tcg_log_fn    tbsi_get_tcg_log = reinterpret_cast<tbsi_get_tcg_log_fn>(functions[3]);

        bool vm_detected = false;

        if (tbsi_get_tcg_log_ex) {
            for (const UINT32 log_type : { 0, 2 }) {
                UINT32 log_size = 0;
                const TBS_RESULT res = tbsi_get_tcg_log_ex(log_type, nullptr, &log_size);
                if ((res == 0 || res == VMAWARE_TBS_INSUFFICIENT_BUFFER) && log_size > 0 && log_size <= MAX_TCG_LOG_SIZE) {
                    std::vector<u8> buffer;
                    try {
                        buffer.resize(log_size);
                    }
                    catch (...) {
                        buffer.clear();
                    }
                    if (!buffer.empty() && tbsi_get_tcg_log_ex(log_type, buffer.data(), &log_size) == 0) {
                        buffer.resize(log_size);
                        if (parse_log(buffer)) {
                            vm_detected = true;
                            break;
                        }
                    }
                }
            }
        }

        if (!vm_detected && tbsi_context_create && tbsip_context_close && tbsi_get_tcg_log) {
            const VMAWARE_TBS_CONTEXT_PARAMS2 params2 { 2, 0x6 }; /* TPM_VERSION_20, includeTpm12 | includeTpm20 */
            TBS_HCONTEXT context_handle = nullptr;
            TBS_RESULT create_res = tbsi_context_create(&params2, &context_handle);
            if (create_res != 0) {
                const VMAWARE_TBS_CONTEXT_PARAMS params1{ 1 }; /* TPM_VERSION_12 fallback */
                create_res = tbsi_context_create(&params1, &context_handle);
            }

            if (create_res == 0 && context_handle != nullptr) {
                UINT32 log_size = 0;
                TBS_RESULT res = tbsi_get_tcg_log(context_handle, nullptr, &log_size);
                if ((res == 0 || res == VMAWARE_TBS_INSUFFICIENT_BUFFER) && log_size > 0 && log_size <= MAX_TCG_LOG_SIZE) {
                    std::vector<u8> buffer;
                    try {
                        buffer.resize(log_size);
                    }
                    catch (...) {
                        buffer.clear();
                    }
                    if (!buffer.empty() && tbsi_get_tcg_log(context_handle, buffer.data(), &log_size) == 0) {
                        buffer.resize(log_size);
                        if (parse_log(buffer)) {
                            vm_detected = true;
                        }
                    }
                }
                tbsip_context_close(context_handle);
            }
        }

        FreeLibrary(tbs);
        return vm_detected;
    }


    /**
     * @brief Check whether a TPM is virtual or has been passed through to a VM
     * @category Windows
     * @implements VM::TPM
     */
    VMAWARE_TECHNIQUE tpm() {
    #pragma pack(push, 1)
        struct tcg_pcr_event_header {
            u32 pcr_index;
            u32 event_type;
            u8 digest[20];
            u32 event_size;
        };
    #pragma pack(pop)

        struct tracked_event {
            u32 event_type;
            u8 digest[32];
            u32 digest_size;
        };

        struct tracked_event_list {
            tracked_event* items = nullptr;
            u32 count = 0;
            u32 capacity = 0;

            bool push(const tracked_event& ev) noexcept {
                if (count == capacity) {
                    const u32 new_cap = capacity ? capacity * 2 : 16;
                    tracked_event* const new_items = static_cast<tracked_event*>(realloc(items, new_cap * sizeof(tracked_event)));
                    if (!new_items) {
                        return false;
                    }
                    items = new_items;
                    capacity = new_cap;
                }
                items[count++] = ev;
                return true;
            }

            void free_list() noexcept {
                if (items) {
                    free(items);
                    items = nullptr;
                }
                count = 0;
                capacity = 0;
            }
        };

        struct alg_size_pair {
            u16 alg_id;
            u16 digest_size;
        };

        struct alg_size_map {
            alg_size_pair pairs[16] = {};
            u32 count = 0;

            void set(const u16 alg_id, const u16 digest_size) noexcept {
                for (u32 i = 0; i < count; i++) {
                    if (pairs[i].alg_id == alg_id) {
                        pairs[i].digest_size = digest_size;
                        return;
                    }
                }
                if (count < 16) {
                    pairs[count].alg_id = alg_id;
                    pairs[count].digest_size = digest_size;
                    count++;
                }
            }

            u16 get(const u16 alg_id, bool* const found) const noexcept {
                for (u32 i = 0; i < count; i++) {
                    if (pairs[i].alg_id == alg_id) {
                        if (found) {
                            *found = true;
                        }
                        return pairs[i].digest_size;
                    }
                }
                if (found) {
                    *found = false;
                }
                return 0;
            }
        };

        struct tbs_context_params_2 {
            u32 version;
            u32 as_uint32;
        };

        using TBS_HCONTEXT = void*;
        using TBS_RESULT = unsigned long;

        using tbsi_context_create_t = TBS_RESULT(__stdcall*)(const void*, TBS_HCONTEXT*);
        using tbsi_get_tcg_log_ex_t = TBS_RESULT(__stdcall*)(u32, u8*, u32*);
        using tbsip_submit_command_t = TBS_RESULT(__stdcall*)(TBS_HCONTEXT, u32, u32, const u8*, u32, u8*, u32*);
        using tbsip_context_close_t = TBS_RESULT(__stdcall*)(TBS_HCONTEXT);

        static const char* default_algorithms_profile =
            "rsa,rsa-min-size=1024,tdes,tdes-min-size=128,sha1,hmac,"
            "aes,aes-min-size=128,mgf1,keyedhash,xor,sha256,sha384,sha512,"
            "null,rsassa,rsaes,rsapss,oaep,ecdsa,ecdh,ecdaa,sm2,ecschnorr,ecmqv,"
            "kdf1-sp800-56a,kdf2,kdf1-sp800-108,ecc,ecc-min-size=192,ecc-nist,"
            "ecc-bn,ecc-sm2-p256,symcipher,camellia,camellia-min-size=128,cmac,"
            "ctr,ofb,cbc,cfb,ecb";

        auto read_u16 = [](const u8* const ptr) noexcept -> u16 {
            u16 val;
            std::memcpy(&val, ptr, sizeof(val));
            return val;
        };

        auto read_u32 = [](const u8* const ptr) noexcept -> u32 {
            u32 val;
            std::memcpy(&val, ptr, sizeof(val));
            return val;
        };

        using bcrypt_open_algorithm_provider_t = NTSTATUS(__stdcall*)(BCRYPT_ALG_HANDLE*, LPCWSTR, LPCWSTR, ULONG);
        using bcrypt_get_property_t = NTSTATUS(__stdcall*)(BCRYPT_HANDLE, LPCWSTR, PUCHAR, ULONG, ULONG*, ULONG);
        using bcrypt_create_hash_t = NTSTATUS(__stdcall*)(BCRYPT_ALG_HANDLE, BCRYPT_HASH_HANDLE*, PUCHAR, ULONG, PUCHAR, ULONG, ULONG);
        using bcrypt_hash_data_t = NTSTATUS(__stdcall*)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
        using bcrypt_finish_hash_t = NTSTATUS(__stdcall*)(BCRYPT_HASH_HANDLE, PUCHAR, ULONG, ULONG);
        using bcrypt_destroy_hash_t = NTSTATUS(__stdcall*)(BCRYPT_HASH_HANDLE);
        using bcrypt_close_algorithm_provider_t = NTSTATUS(__stdcall*)(BCRYPT_ALG_HANDLE, ULONG);

        bcrypt_open_algorithm_provider_t p_bcrypt_open_algorithm_provider = nullptr;
        bcrypt_get_property_t p_bcrypt_get_property = nullptr;
        bcrypt_create_hash_t p_bcrypt_create_hash = nullptr;
        bcrypt_hash_data_t p_bcrypt_hash_data = nullptr;
        bcrypt_finish_hash_t p_bcrypt_finish_hash = nullptr;
        bcrypt_destroy_hash_t p_bcrypt_destroy_hash = nullptr;
        bcrypt_close_algorithm_provider_t p_bcrypt_close_algorithm_provider = nullptr;

        tbsi_context_create_t p_tbsi_context_create = nullptr;
        tbsi_get_tcg_log_ex_t p_tbsi_get_tcg_log_ex = nullptr;
        tbsip_submit_command_t p_tbsip_submit_command = nullptr;
        tbsip_context_close_t p_tbsip_context_close = nullptr;

        HMODULE bcrypt = nullptr;
        HMODULE tbs = nullptr;
        TBS_HCONTEXT h_tbs_context = nullptr;
        u8* log_buffer = nullptr;
        BCRYPT_ALG_HANDLE h_bcrypt_alg = nullptr;
        u8* hash_object_buffer = nullptr;
        DWORD cb_hash_object = 0;
        tracked_event_list pcr_events[24] = {};
        bool passthrough_detected = false;

        auto free_resources = [&]() noexcept {
            for (u32 i = 0; i < 24; ++i) {
                pcr_events[i].free_list();
            }
            if (log_buffer) {
                free(log_buffer);
                log_buffer = nullptr;
            }
            if (hash_object_buffer) {
                free(hash_object_buffer);
                hash_object_buffer = nullptr;
            }
            if (h_bcrypt_alg) {
                if (p_bcrypt_close_algorithm_provider) {
                    p_bcrypt_close_algorithm_provider(h_bcrypt_alg, 0);
                }
                h_bcrypt_alg = nullptr;
            }
            if (h_tbs_context && p_tbsip_context_close) {
                p_tbsip_context_close(h_tbs_context);
                h_tbs_context = nullptr;
            }
            if (tbs) {
                FreeLibrary(tbs);
                tbs = nullptr;
            }
            if (bcrypt) {
                FreeLibrary(bcrypt);
                bcrypt = nullptr;
            }
        };

        bcrypt = LoadLibraryExW(L"bcrypt.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!bcrypt) {
            return false;
        }

        constexpr const char* function_names[] = {
            "BCryptOpenAlgorithmProvider",
            "BCryptGetProperty",
            "BCryptCreateHash",
            "BCryptHashData",
            "BCryptFinishHash",
            "BCryptDestroyHash",
            "BCryptCloseAlgorithmProvider"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(bcrypt, function_names, functions, ARRAYSIZE(function_names));

        p_bcrypt_open_algorithm_provider = reinterpret_cast<bcrypt_open_algorithm_provider_t>(functions[0]);
        p_bcrypt_get_property = reinterpret_cast<bcrypt_get_property_t>(functions[1]);
        p_bcrypt_create_hash = reinterpret_cast<bcrypt_create_hash_t>(functions[2]);
        p_bcrypt_hash_data = reinterpret_cast<bcrypt_hash_data_t>(functions[3]);
        p_bcrypt_finish_hash = reinterpret_cast<bcrypt_finish_hash_t>(functions[4]);
        p_bcrypt_destroy_hash = reinterpret_cast<bcrypt_destroy_hash_t>(functions[5]);
        p_bcrypt_close_algorithm_provider = reinterpret_cast<bcrypt_close_algorithm_provider_t>(functions[6]);

        if (!p_bcrypt_open_algorithm_provider || !p_bcrypt_get_property || !p_bcrypt_create_hash ||
            !p_bcrypt_hash_data || !p_bcrypt_finish_hash || !p_bcrypt_destroy_hash || !p_bcrypt_close_algorithm_provider) {
            free_resources();
            return false;
        }

        NTSTATUS b_status = p_bcrypt_open_algorithm_provider(&h_bcrypt_alg, L"SHA256", nullptr, 0);
        if (b_status != 0) {
            free_resources();
            return false;
        }

        DWORD cb_data = sizeof(DWORD);
        b_status = p_bcrypt_get_property(h_bcrypt_alg, L"ObjectLength", reinterpret_cast<PBYTE>(&cb_hash_object), cb_data, &cb_data, 0);
        if (b_status != 0 || cb_hash_object == 0) {
            free_resources();
            return false;
        }

        hash_object_buffer = static_cast<u8*>(malloc(cb_hash_object));
        if (!hash_object_buffer) {
            free_resources();
            return false;
        }

        tbs = LoadLibraryExW(L"tbs.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!tbs) {
            free_resources();
            return false;
        }

        constexpr const char* tbs_function_names[] = {
            "Tbsi_Context_Create",
            "Tbsi_Get_TCG_Log_Ex",
            "Tbsip_Submit_Command",
            "Tbsip_Context_Close"
        };
        void* tbs_functions[ARRAYSIZE(tbs_function_names)] = {};
        memory::get_function(tbs, tbs_function_names, tbs_functions, ARRAYSIZE(tbs_function_names));

        p_tbsi_context_create = reinterpret_cast<tbsi_context_create_t>(tbs_functions[0]);
        p_tbsi_get_tcg_log_ex = reinterpret_cast<tbsi_get_tcg_log_ex_t>(tbs_functions[1]);
        p_tbsip_submit_command = reinterpret_cast<tbsip_submit_command_t>(tbs_functions[2]);
        p_tbsip_context_close = reinterpret_cast<tbsip_context_close_t>(tbs_functions[3]);

        if (!p_tbsi_context_create || !p_tbsi_get_tcg_log_ex || !p_tbsip_submit_command || !p_tbsip_context_close) {
            free_resources();
            return false;
        }

        auto calculate_sha256 = [&](const u8* const VMAWARE_RESTRICT data, const u32 size, u8* const VMAWARE_RESTRICT out_digest) noexcept -> bool {
            BCRYPT_HASH_HANDLE h_hash = nullptr;
            NTSTATUS status = p_bcrypt_create_hash(h_bcrypt_alg, &h_hash, hash_object_buffer, cb_hash_object, nullptr, 0, 0);
            if (status != 0) {
                return false;
            }

            status = p_bcrypt_hash_data(h_hash, const_cast<PUCHAR>(data), size, 0);
            if (status == 0) {
                status = p_bcrypt_finish_hash(h_hash, out_digest, 32, 0);
            }

            p_bcrypt_destroy_hash(h_hash);
            return (status == 0);
        };

        auto read_tpm_pcr = [&](const TBS_HCONTEXT h_context, const u32 pcr_index, const u16 alg_id, u8* const VMAWARE_RESTRICT out_digest, u32* const VMAWARE_RESTRICT out_digest_size) noexcept -> bool {
            if (pcr_index >= 24) {
                return false;
            }

            u8 cmd[20] = { 0 };
            cmd[0] = 0x80; cmd[1] = 0x01;
            cmd[2] = 0x00; cmd[3] = 0x00; cmd[4] = 0x00; cmd[5] = 0x14;
            cmd[6] = 0x00; cmd[7] = 0x00; cmd[8] = 0x01; cmd[9] = 0x7E;
            cmd[10] = 0x00; cmd[11] = 0x00; cmd[12] = 0x00; cmd[13] = 0x01;

            cmd[14] = static_cast<u8>((alg_id >> 8) & 0xFF);
            cmd[15] = static_cast<u8>(alg_id & 0xFF);
            cmd[16] = 0x03;
            cmd[17] = 0x00;
            cmd[18] = 0x00;
            cmd[19] = 0x00;
            cmd[17 + (pcr_index / 8)] = static_cast<u8>(1 << (pcr_index % 8));

            u8 resp[256] = { 0 };
            u32 resp_size = sizeof(resp);

            const TBS_RESULT hr = p_tbsip_submit_command(h_context, 0, 200, cmd, sizeof(cmd), resp, &resp_size);
            if (hr != 0) {
                return false;
            }

            if (resp_size < 10) {
                return false;
            }
            const u32 code = 
                (static_cast<u32>(resp[6]) << 24) |
                (static_cast<u32>(resp[7]) << 16) |
                (static_cast<u32>(resp[8]) << 8) |
                resp[9];

            if (code != 0) {
                return false;
            }

            u32 offset = 14;

            if (offset + 4 > resp_size) {
                return false;
            }
            const u32 sel_count = 
                (static_cast<u32>(resp[offset]) << 24) |
                (static_cast<u32>(resp[offset + 1]) << 16) |
                (static_cast<u32>(resp[offset + 2]) << 8) |
                resp[offset + 3];

            offset += 4;
            if (sel_count != 1) {
                return false;
            }

            offset += 2;
            if (offset + 1 > resp_size) {
                return false;
            }
            const u8 ret_sizeof_select = resp[offset];
            offset += 1 + ret_sizeof_select;

            if (offset + 4 > resp_size) { 
                return false;
            }
            const u32 digest_count = 
                (static_cast<u32>(resp[offset]) << 24) |
                (static_cast<u32>(resp[offset + 1]) << 16) |
                (static_cast<u32>(resp[offset + 2]) << 8) |
                resp[offset + 3];

            offset += 4;
            if (digest_count != 1) {
                return false;
            }

            if (offset + 2 > resp_size) { 
                return false;
            }
            const u16 digest_size = static_cast<u16>((resp[offset] << 8) | resp[offset + 1]);
            offset += 2;

            if (offset + digest_size > resp_size) {
                return false;
            }

            if (out_digest) {
                std::memcpy(out_digest, resp + offset, digest_size > 32 ? 32 : digest_size);
            }
            if (out_digest_size) {
                *out_digest_size = digest_size;
            }

            return true;
        };

        /* Establish context */
        const tbs_context_params_2 params = { 2, 5 };

        const TBS_RESULT hr = p_tbsi_context_create(&params, &h_tbs_context);
        if (hr != 0) {
            free_resources();
            return false;
        }

        /* Analyze TPM algorithms */
        struct alg_name_id {
            const char* name;
            u16 id;
        };

        static const alg_name_id alg_map[] = {
            {"rsa", 0x0001}, {"tdes", 0x0003}, {"sha1", 0x0004}, {"hmac", 0x0005},
            {"aes", 0x0006}, {"mgf1", 0x0007}, {"keyedhash", 0x0008}, {"xor", 0x000A},
            {"sha256", 0x000B}, {"sha384", 0x000C}, {"sha512", 0x000D}, {"null", 0x0010},
            {"rsassa", 0x0014}, {"rsaes", 0x0015}, {"rsapss", 0x0016}, {"oaep", 0x0017},
            {"ecdsa", 0x0018}, {"ecdh", 0x0019}, {"ecdaa", 0x001A}, {"sm2", 0x001B},
            {"ecschnorr", 0x001C}, {"ecmqv", 0x001D}, {"kdf1-sp800-56a", 0x0020},
            {"kdf2", 0x0021}, {"kdf1-sp800-108", 0x0022}, {"ecc", 0x0023},
            {"symcipher", 0x0025}, {"camellia", 0x0026}, {"cmac", 0x003F},
            {"ctr", 0x0040}, {"ofb", 0x0041}, {"cbc", 0x0042}, {"cfb", 0x0043},
            {"ecb", 0x0044}
        };

        auto name_to_alg = [](const std::string& s, u16* out) noexcept -> bool {
            for (u32 i = 0; i < sizeof(alg_map) / sizeof(alg_map[0]); ++i) {
                if (s == alg_map[i].name) {
                    *out = alg_map[i].id;
                    return true;
                }
            }

            return false;
        };

        auto has_id = [](const u16* list, u32 count, u16 id) noexcept -> bool {
            for (u32 i = 0; i < count; ++i) {
                if (list[i] == id) {
                    return true;
                }
            }

            return false;
        };

        auto add_id = [&](u16* list, u32& count, u16 id) noexcept -> bool {
            if (has_id(list, count, id)) {
                return true;
            }
            if (count >= 64) {
                return false;
            }
            list[count++] = id;
            return true;
        };

        u16 expected_algos[64] = {};
        u32 expected_alg_count = 0;
        u16 actual_algos[64] = {};
        u32 actual_alg_count = 0;

        std::stringstream ss(default_algorithms_profile);
        std::string t;

        while (std::getline(ss, t, ',')) {
            string::trim_inplace(t);
            if (t.empty() || t.find('=') != std::string::npos) {
                continue;
            }

            if (t == "ecc-nist" || t == "ecc-bn" || t == "ecc-sm2-p256" ||
                t == "ctr" || t == "ofb" || t == "cbc" || t == "cfb" || t == "ecb") {
                continue;
            }

            u16 id = 0;
            if (!name_to_alg(t, &id) || !add_id(expected_algos, expected_alg_count, id)) {
                free_resources();
                return false;
            }
        }       

        auto be16 = [](const u8* p) -> u16 {
            return static_cast<u16>((static_cast<u16>(p[0]) << 8) | p[1]);
        };

        auto be32 = [](const u8* p) -> u32 {
            return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) | (static_cast<u32>(p[2]) << 8) | static_cast<u32>(p[3]);
        };

        constexpr u8 cmd_alg[22] = {
            0x80, 0x01,
            0x00, 0x00, 0x00, 0x16,
            0x00, 0x00, 0x01, 0x7A,
            0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00,
            0x00, 0x00, 0xFF, 0xFF
        };

        u8 rsp_alg[4096] = {};
        u32 rsp_alg_size = sizeof(rsp_alg);

        const TBS_RESULT hr_alg = p_tbsip_submit_command(h_tbs_context, 0, 200, cmd_alg, sizeof(cmd_alg), rsp_alg, &rsp_alg_size);

        if (hr_alg != 0 || rsp_alg_size < 19) {
            free_resources();
            return false;
        }

        const u32 alg_rc = be32(rsp_alg + 6);
        const u8 alg_more = rsp_alg[10];
        const u32 alg_cap = be32(rsp_alg + 11);
        const u32 alg_count = be32(rsp_alg + 15);

        if (alg_rc != 0 || alg_more != 0 || alg_cap != 0x00000000) {
            free_resources();
            return false;
        }

        u32 off = 19;
        for (u32 i = 0; i < alg_count; ++i) {
            if (off + 6 > rsp_alg_size) {
                free_resources();
                return false;
            }

            const u16 alg_id = be16(rsp_alg + off);
            off += 6;

            if (!add_id(actual_algos, actual_alg_count, alg_id)) {
                free_resources();
                return false;
            }
        }

        bool alg_mismatch = (expected_alg_count != actual_alg_count);

        for (u32 i = 0; !alg_mismatch && i < expected_alg_count; ++i) {
            if (!has_id(actual_algos, actual_alg_count, expected_algos[i])) {
                alg_mismatch = true;
            }
        }

        for (u32 i = 0; !alg_mismatch && i < actual_alg_count; ++i) {
            if (!has_id(expected_algos, expected_alg_count, actual_algos[i])) {
                alg_mismatch = true;
            }
        }

        if (!alg_mismatch) {
            vma_debug("TPM: libtpm detected");
            free_resources();
            return true;
        }

        const char* manufacturer = nullptr;
        const char* model = nullptr;

        if (util::get_manufacturer_and_model(&manufacturer, &model)) {
            const bool is_lenovo = string::contains_ci(manufacturer, "LENOVO");
            const bool is_hp = string::contains_ci(manufacturer, "HP") || string::contains_ci(manufacturer, "Hewlett-Packard");
            const bool is_acer = string::contains_ci(manufacturer, "Acer");
            const bool is_dell = string::contains_ci(manufacturer, "Dell");

            if (is_lenovo || is_hp || is_acer || is_dell) {
                vma_debug("TPM: Recognized OEM manufacturer which normally manufactures buggy firmware, skipping PCR mismatch check.");
                free_resources();
                return false;
            }
        }

        /* Get raw log size and allocate log buffer */
        u32 log_size = 0;
        const TBS_RESULT hr_log_sz = p_tbsi_get_tcg_log_ex(0, nullptr, &log_size);
        if ((hr_log_sz != 0x80284005 && hr_log_sz != 0) || log_size == 0) {
            free_resources();
            return false;
        }

        u32 boot_log_size = 0;
        const TBS_RESULT hr_boot_sz = p_tbsi_get_tcg_log_ex(2, nullptr, &boot_log_size); /* TBS_TCGLOG_SRTM_BOOT */
        if ((hr_boot_sz != 0x80284005 && hr_boot_sz != 0) || boot_log_size != log_size) {
            free_resources();
            return false;
        }

        log_buffer = static_cast<u8*>(malloc(log_size));
        if (!log_buffer) {
            free_resources();
            return false;
        }

        const TBS_RESULT hr_log_rd = p_tbsi_get_tcg_log_ex(0, log_buffer, &log_size);
        if (hr_log_rd != 0) {
            free_resources();
            return false;
        }

        u8* const boot_log_buffer = static_cast<u8*>(std::malloc(boot_log_size));
        if (!boot_log_buffer) {
            free_resources();
            return false;
        }

        const TBS_RESULT hr_boot_rd = p_tbsi_get_tcg_log_ex(2, boot_log_buffer, &boot_log_size);
        const bool logs_match = (hr_boot_rd == 0) && (boot_log_size == log_size) && (std::memcmp(log_buffer, boot_log_buffer, log_size) == 0);
        std::free(boot_log_buffer);

        if (!logs_match) {
            vma_debug("TPM: Current TCG log differs from clean boot log (sleep/hibernate resume), skipping PCR mismatch check.");
            free_resources();
            return false;
        }

        /* Trace algorithm layouts and map indices */
        alg_size_map alg_to_size;
        alg_to_size.set(0x0004, 20);
        alg_to_size.set(0x000B, 32);

        size_t offset = 0;

        bool header_parsed = false;
        if (offset + sizeof(tcg_pcr_event_header) <= log_size) {
            const u32 first_event_type = read_u32(log_buffer + offset + 4);
            const u32 first_event_size = read_u32(log_buffer + offset + 28);
            offset += sizeof(tcg_pcr_event_header);

            if (offset + first_event_size <= log_size) {
                const u8* const first_event_data = log_buffer + offset;
                offset += first_event_size;

                if (first_event_type == 0x03 && first_event_size >= 28) {
                    if (std::memcmp(first_event_data, "Spec ID Event03", 15) == 0) {
                        const u32 num_algs = read_u32(first_event_data + 24);
                        u32 alg_offset = 28;
                        bool has_sha256 = false;

                        for (u32 i = 0; i < num_algs; ++i) {
                            if (alg_offset + 4 > first_event_size) {
                                break;
                            }
                            const u16 alg_id = read_u16(first_event_data + alg_offset);
                            const u16 digest_size = read_u16(first_event_data + alg_offset + 2);
                            alg_to_size.set(alg_id, digest_size);

                            if (alg_id == 0x000B && digest_size == 32) {
                                has_sha256 = true;
                            }
                            alg_offset += 4;
                        }

                        if (has_sha256) {
                            header_parsed = true;
                        }
                    }
                }
            }
        }

        if (!header_parsed) {
            free_resources();
            return false;
        }

        /* Process log packets sequentially */
        while (offset < log_size) {
            if (offset + 8 > log_size) {
                free_resources();
                return false;
            }
            const u32 pcr_index = read_u32(log_buffer + offset);
            const u32 event_type = read_u32(log_buffer + offset + 4);
            offset += 8;

            if (offset + 4 > log_size) {
                free_resources();
                return false;
            }
            const u32 digest_count = read_u32(log_buffer + offset);
            offset += 4;

            struct temp_digest {
                u16 alg_id;
                u8 digest[64];
                u32 size;
            };

            temp_digest temp_digests[16]{};
            u32 temp_digest_count = 0;
            bool parse_success = true;
            bool has_sha256 = false;

            for (u32 i = 0; i < digest_count; ++i) {
                if (offset + 2 > log_size) { 
                    parse_success = false;
                    break;
                }
                const u16 alg_id = read_u16(log_buffer + offset);
                offset += 2;

                bool found = false;
                const u16 size = alg_to_size.get(alg_id, &found);
                if (!found || size > 64) {
                    parse_success = false;
                    break;
                }

                if (offset + size > log_size) { 
                    parse_success = false; 
                    break;
                }

                if (alg_id == 0x000B) {
                    has_sha256 = true;
                }
                
                if (temp_digest_count < 16) {
                    temp_digests[temp_digest_count].alg_id = alg_id;
                    temp_digests[temp_digest_count].size = size;
                    std::memcpy(temp_digests[temp_digest_count].digest, log_buffer + offset, size);
                    temp_digest_count++;
                }
                offset += size;
            }

            if (!parse_success || !has_sha256) {
                free_resources();
                return false;
            }

            if (offset + 4 > log_size) {
                free_resources();
                return false;
            }

            const u32 event_size = read_u32(log_buffer + offset);
            offset += 4;

            if (offset + event_size > log_size) {
                free_resources();
                return false;
            }
            offset += event_size;

            for (u32 i = 0; i < temp_digest_count; ++i) {
                if (temp_digests[i].alg_id == 0x000B && pcr_index < 24) { /* tpm_alg_sha256 */
                    tracked_event ev{};
                    ev.event_type = event_type;
                    ev.digest_size = temp_digests[i].size;
                    std::memcpy(ev.digest, temp_digests[i].digest, temp_digests[i].size > 32 ? 32 : temp_digests[i].size);
                    if (!pcr_events[pcr_index].push(ev)) {
                        free_resources();
                        return false;
                    }
                }
            }
        }

        /* Perform step-by-step state reconstruction */
        u8 reconstructed_pcrs[24][32];
        std::memset(reconstructed_pcrs, 0, sizeof(reconstructed_pcrs));

        for (u32 pcr_idx = 0; pcr_idx < 8; ++pcr_idx) {
            u8 current_pcr[32] = { 0 };
            for (u32 j = 0; j < pcr_events[pcr_idx].count; ++j) {
                const auto& ev = pcr_events[pcr_idx].items[j];
                if (ev.event_type == 0x00000003) {
                    continue;
                }
                u8 concat[64];
                std::memcpy(concat, current_pcr, 32);
                std::memcpy(concat + 32, ev.digest, 32);
                if (!calculate_sha256(concat, 64, current_pcr)) {
                    free_resources();
                    return false;
                }
            }
            std::memcpy(reconstructed_pcrs[pcr_idx], current_pcr, 32);
        }

        auto is_uniform_byte = [](const u8* const buf, const u32 len, const u8 val) noexcept -> bool {
            for (u32 i = 0; i < len; ++i) {
                if (buf[i] != val) {
                    return false;
                }
            }
            return true;
        };

        /* Compare logs with active system registers */
        for (u32 pcr_idx = 0; pcr_idx < 8; ++pcr_idx) {
            u8 actual_pcr[32] = { 0 };
            u32 actual_pcr_size = 0;
            if (read_tpm_pcr(h_tbs_context, pcr_idx, 0x000B, actual_pcr, &actual_pcr_size)) {
                if (actual_pcr_size == 32 &&
                    (is_uniform_byte(actual_pcr, 32, 0x00) || is_uniform_byte(actual_pcr, 32, 0xFF))) {
                    continue;
                }
                if (actual_pcr_size != 32 || std::memcmp(actual_pcr, reconstructed_pcrs[pcr_idx], 32) != 0) {
                    if (pcr_idx != 0 && pcr_idx != 6) {
                        vma_debug("TPM: Detected mismatch on hardware PCR ", pcr_idx);
                        passthrough_detected = true;
                    }
                }
            }
        }

        free_resources();
        return passthrough_detected;
    }


    /**
     * @brief Check whether a hypervisor reschedules unpinned vCPUs
     * @category Windows
     * @implements VM::VCPU_SCHEDULING
     */
    VMAWARE_TECHNIQUE vcpu_scheduling() {
        /* Local descriptor representing a physical processor and its logical mask */
        struct physical_processor_entry {
            u32 physical_id;
            WORD group_id;
            KAFFINITY mask;
            u8 efficiency_class; /* 0 = E-CORE, >= 1 = P-CORE */
            bool is_pcore;
        };

        constexpr u32 run_count = 2;
        std::vector<std::vector<physical_processor_entry>> topology_runs(run_count);

        for (u32 r = 0; r < run_count; ++r) {
            DWORD buffer_size = 0;

            /* First query to determine the exact required buffer size */
            if (!GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &buffer_size)) {
                if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
                    return false;
                }
            }

            if (buffer_size == 0) {
                return false;
            }

            u8* raw_buffer = static_cast<u8*>(malloc(buffer_size));
            if (raw_buffer == nullptr) {
                return false;
            }

            if (!GetLogicalProcessorInformationEx(RelationProcessorCore,
                reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(raw_buffer),
                &buffer_size))
            {
                free(raw_buffer);
                return false;
            }

            /* Then parse physical cores and logical affinity masks */
            DWORD offset = 0;
            u32 physical_counter = 0;

            constexpr DWORD min_header_size = static_cast<DWORD>(sizeof(LOGICAL_PROCESSOR_RELATIONSHIP) + sizeof(DWORD));

            while (offset + min_header_size <= buffer_size) {
                const auto* info = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(raw_buffer + offset);

                if (info->Size < min_header_size || info->Size > buffer_size - offset) {
                    break;
                }

                if (info->Relationship == RelationProcessorCore) {
                    constexpr size_t min_proc_rel_size = offsetof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX, Processor)
                        + offsetof(PROCESSOR_RELATIONSHIP, GroupMask);
                    if (info->Size < min_proc_rel_size) {
                        offset += info->Size;
                        continue;
                    }

                    const u8 eff_class = info->Processor.EfficiencyClass;
                    const bool is_pcore = (eff_class > 0); /* 0 = E-Core, >= 1 = P-Core */

                    for (WORD g = 0; g < info->Processor.GroupCount; ++g) {
                        const size_t mask_offset = offsetof(PROCESSOR_RELATIONSHIP, GroupMask) + (static_cast<size_t>(g) + 1) * sizeof(GROUP_AFFINITY);
                        if (offsetof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX, Processor) + mask_offset > info->Size) {
                            break;
                        }

                        physical_processor_entry entry{};
                        entry.physical_id = physical_counter++;
                        entry.group_id = info->Processor.GroupMask[g].Group;
                        entry.mask = info->Processor.GroupMask[g].Mask;
                        entry.efficiency_class = eff_class;
                        entry.is_pcore = is_pcore;

                        topology_runs[r].push_back(entry);
                    }
                }

                offset += info->Size;
            }

            free(raw_buffer);
            raw_buffer = nullptr;

            if (topology_runs[r].empty()) {
                return false;
            }

            /* Allow hypervisor to migrate unpinned vCPUs so that we detect it */
            if (r + 1 < run_count) {
                SleepEx(25, FALSE);
            }
        }

        /* Check if the number of physical cores changed, this won't trigger 99% of time but it's a very cheap check */
        if (topology_runs[0].size() != topology_runs[1].size()) {
            return true;
        }

        /* Detect if any core mapping, affinity mask, or P/E identity shifted */
        for (size_t i = 0; i < topology_runs[0].size(); ++i) {
            const auto& core_before = topology_runs[0][i];
            const auto& core_after = topology_runs[1][i];

            if (core_before.group_id != core_after.group_id ||
                core_before.mask != core_after.mask ||
                core_before.efficiency_class != core_after.efficiency_class ||
                core_before.is_pcore != core_after.is_pcore)
            {
                return true;
            }
        }

        return false;
    }


    /**
     * @brief Check whether the environment is emulated
     * @category Windows, Linux, Apple
     * @implements VM::EMULATION
     */
    VMAWARE_TECHNIQUE emulation() {
    #if (VMAWARE_X86)
        if (util::is_x86_process_on_arm()) {
            return false;
        }

        /* 1. 15-byte instruction boundary enforcement */
        auto check_15_byte_limit = []() noexcept -> bool {
        #if (VMAWARE_WINDOWS)
            /* Silicon raises #GP(0), but decoders looping prefixes without length check return 0 */
            return (memory::execute_handler(limit_15_stub) == 0);
        #elif (VMAWARE_LINUX || VMAWARE_APPLE)
            static sigjmp_t env;
            struct sigaction sa;
            struct sigaction old_segv;
            struct sigaction old_ill;
            struct sigaction old_bus;

            std::memset(&sa, 0, sizeof(sa));
            sa.sa_handler = [](int) {
                siglongjmp(env, 1);
            };
            sigemptyset(&sa.sa_mask);

            sigaction(SIGSEGV, &sa, &old_segv);
            sigaction(SIGILL, &sa, &old_ill);
            sigaction(SIGBUS, &sa, &old_bus);

            bool fault_occurred = false;
            if (sigsetjmp(env, 1) == 0) {
                memory::execute(limit_15_stub);
            }
            else {
                fault_occurred = true;
            }

            sigaction(SIGSEGV, &old_segv, nullptr);
            sigaction(SIGILL, &old_ill, nullptr);
            sigaction(SIGBUS, &old_bus, nullptr);

            return !fault_occurred;
        #else
            return false;
        #endif
        };

        if (check_15_byte_limit()) {
            vma_debug("EMULATION: Detected anomaly at 15-byte instruction boundary");
            return true;
        }

        /*
         * 2. Instruction boundary page straddle
         * Tests if an instruction decoder or JIT engine correctly decodes and executes a
         * single instruction spanning across a 4KB boundary between two pages with distinct protections.
         */
        auto check_page_boundary_straddle = []() noexcept -> bool {
        #if (VMAWARE_WINDOWS)
            SYSTEM_INFO sys_info{};
            GetSystemInfo(&sys_info);
            const DWORD page_size = sys_info.dwPageSize ? sys_info.dwPageSize : 4096;
            const SIZE_T alloc_size = static_cast<SIZE_T>(page_size) * 2;

            /* Allocate two contiguous 4KB pages */
            u8* base = static_cast<u8*>(VirtualAlloc(nullptr, alloc_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
            if (!base) {
                return false;
            }

            u8* page0 = base;
            u8* page1 = base + page_size;

            /*
             * Place a 14-byte multi-byte NOP starting 8 bytes before the boundary (0xFF8..0xFFF),
             * with the remaining 6 bytes on Page 1 (0x1000..0x1005), followed immediately by RET (0xC3):
             *
             * Page 0 (0xFF8..0xFFF - 8 bytes):
             *   66 66 66 66 66 2E 0F 1F  ; 5x operand-size prefixes + CS segment prefix + 0F 1F (NOP opcode)
             *
             * Page 1 (0x1000..0x1006 - 7 bytes):
             *   84 00 00 00 00 00 C3     ; ModR/M + SIB + 32-bit displacement + RET
             */
            const u8 page0_bytes[] = { 0x66, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F };
            const u8 page1_bytes[] = { 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC3 };

            const size_t start_offset = page_size - sizeof(page0_bytes);
            std::memcpy(page0 + start_offset, page0_bytes, sizeof(page0_bytes));
            std::memcpy(page1, page1_bytes, sizeof(page1_bytes));

            /* Make Page 1 RX while Page 0 remains RWX to enforce distinct paging structures */
            DWORD old_prot = 0;
            bool straddle_failed = false;

            if (VirtualProtect(page1, page_size, PAGE_EXECUTE_READ, &old_prot)) {
                FlushInstructionCache(GetCurrentProcess(), base, alloc_size);

                /* Real hardware decodes across the boundary and returns 0 (no exception) */
                if (memory::execute_handler(page0 + start_offset) != 0) {
                    straddle_failed = true;
                }
            }

            VirtualFree(base, 0, MEM_RELEASE);
            return straddle_failed;

        #elif (VMAWARE_LINUX || VMAWARE_APPLE)
            const long sc_page = sysconf(_SC_PAGESIZE);
            const size_t page_size = (sc_page > 0) ? static_cast<size_t>(sc_page) : 4096;
            const size_t alloc_size = page_size * 2;

            u8* base = static_cast<u8*>(mmap(nullptr, alloc_size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
            if (base == MAP_FAILED) {
                return false;
            }

            u8* page0 = base;
            u8* page1 = base + page_size;

            const u8 page0_bytes[] = { 0x66, 0x66, 0x66, 0x66, 0x66, 0x2E, 0x0F, 0x1F };
            const u8 page1_bytes[] = { 0x84, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC3 };

            const size_t start_offset = page_size - sizeof(page0_bytes);
            std::memcpy(page0 + start_offset, page0_bytes, sizeof(page0_bytes));
            std::memcpy(page1, page1_bytes, sizeof(page1_bytes));

            bool straddle_failed = false;
            if (mprotect(page1, page_size, PROT_READ | PROT_EXEC) == 0) {
            #if (VMAWARE_GCC || VMAWARE_CLANG)
                __builtin___clear_cache(reinterpret_cast<char*>(base), reinterpret_cast<char*>(base + alloc_size));
            #endif

                static sigjmp_t env;
                struct sigaction sa;
                struct sigaction old_segv, old_ill, old_bus;

                std::memset(&sa, 0, sizeof(sa));
                sa.sa_handler = [](int) { siglongjmp(env, 1); };
                sigemptyset(&sa.sa_mask);

                sigaction(SIGSEGV, &sa, &old_segv);
                sigaction(SIGILL, &sa, &old_ill);
                sigaction(SIGBUS, &sa, &old_bus);

                if (sigsetjmp(env, 1) == 0) {
                    memory::execute(page0 + start_offset);
                }
                else {
                    straddle_failed = true;
                }

                sigaction(SIGSEGV, &old_segv, nullptr);
                sigaction(SIGILL, &old_ill, nullptr);
                sigaction(SIGBUS, &old_bus, nullptr);
            }

            munmap(base, alloc_size);
            return straddle_failed;
        #else
            return false;
        #endif
        };

        if (check_page_boundary_straddle()) {
            vma_debug("EMULATION: Detected failure during cross-page instruction fetch");
            return true;
        }

        /* 3. Two-byte INT 3 (0xCD 0x03) */
        auto check_two_byte_int3 = []() noexcept -> bool {
        #if (VMAWARE_WINDOWS)
            if (IsDebuggerPresent()) {
                return false;
            }
            const DWORD status = memory::execute_handler(int3_stub);
            /* Real hardware user-mode dispatch generates STATUS_BREAKPOINT */
            return (status != 0x80000003L);
        #elif (VMAWARE_LINUX || VMAWARE_APPLE)
            #if (VMAWARE_LINUX)
                const int fd = open("/proc/self/status", O_RDONLY);
                if (fd >= 0) {
                    char buf[512];
                    const ssize_t n = read(fd, buf, sizeof(buf) - 1);
                    close(fd);
                    if (n > 0) {
                        buf[n] = '\0';
                        const char* p = std::strstr(buf, "TracerPid:");
                        if (p) {
                            p += 10;
                            while (*p == ' ' || *p == '\t') {
                                p++;
                            }
                            if (*p != '0') {
                                return false;
                            }
                        }
                    }
                }
            #elif (VMAWARE_APPLE)
                int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
                struct kinfo_proc info;
                std::size_t size = sizeof(info);
                std::memset(&info, 0, sizeof(info));
                if (sysctl(mib, 4, &info, &size, nullptr, 0) == 0) {
                    if ((info.kp_proc.p_flag & P_TRACED) != 0) {
                        return false;
                    }
                }
            #endif

            static sigjmp_t env;
            struct sigaction sa;
            struct sigaction old_trap;
            struct sigaction old_segv;
            struct sigaction old_ill;

            std::memset(&sa, 0, sizeof(sa));
            sa.sa_handler = [](int sig) {
                siglongjmp(env, sig);
            };
            sigemptyset(&sa.sa_mask);

            sigaction(SIGTRAP, &sa, &old_trap);
            sigaction(SIGSEGV, &old_segv);
            sigaction(SIGILL, &old_ill);

            const int sig_code = sigsetjmp(env, 1);
            if (sig_code == 0) {
                memory::execute(int3_stub);
            }

            sigaction(SIGTRAP, &old_trap, nullptr);
            sigaction(SIGSEGV, &old_segv, nullptr);
            sigaction(SIGILL, &old_ill, nullptr);

            return (sig_code != SIGTRAP);
        #else
            return false;
        #endif
        };

        if (check_two_byte_int3()) {
            vma_debug("EMULATION: Breakpoint anomaly detected");
            return true;
        }

    #if (VMAWARE_X86_32)
        /* 4. Undocumented Radix Division via AAM */
        auto check_legacy_radix = []() noexcept -> bool {
        #if (VMAWARE_WINDOWS)
            u32 res = 0;
            if (memory::execute_ret_handler(aam_radix_stub, res) != 0) {
                return true; /* Emulator raised #UD */
            }
            return ((res & 0xFFFFu) != 0x0301u);
        #elif (VMAWARE_LINUX || VMAWARE_APPLE)
            static sigjmp_t env;
            struct sigaction sa;
            struct sigaction old_ill;

            std::memset(&sa, 0, sizeof(sa));
            sa.sa_handler = [](int) {
                siglongjmp(env, 1);
            };
            sigemptyset(&sa.sa_mask);
            sigaction(SIGILL, &sa, &old_ill);

            u32 res = 0;
            bool illegal_insn = false;
            if (sigsetjmp(env, 1) == 0) {
                res = memory::execute_ret(aam_radix_stub);
            }
            else {
                illegal_insn = true;
            }

            sigaction(SIGILL, &old_ill, nullptr);

            if (illegal_insn) {
                return true; /* Emulator raised #UD */
            }
            return ((res & 0xFFFFu) != 0x0301u);
        #else
            const u32 res = memory::execute_ret(aam_radix_stub);
            return ((res & 0xFFFFu) != 0x0301u);
        #endif
        };

        if (check_legacy_radix()) {
            vma_debug("EMULATION: Radix division not handled correctly");
            return true;
        }
    #endif

        /* 5. ALU parity and auxiliary flags evaluation */
        auto check_alu_flags = []() noexcept -> bool {
            const u32 flags = memory::execute_ret(alu_flags_stub);
            const bool af_set = (flags & (1u << 4)) != 0;
            const bool pf_set = (flags & (1u << 2)) != 0;
            /* INC 0x0F produces 0x10 -> half-carry AF=1, odd parity PF=0 */
            return (!af_set || pf_set);
        };

        if (check_alu_flags()) {
            vma_debug("EMULATION: ALU flags not preserved");
            return true;
        }

        /* 6. x87 80-Bit extended-precision storage integrity */
        auto check_x87_precision = []() noexcept -> bool {
            const u32 status = memory::execute_ret(x87_precision_stub);
            /* If truncated to 64-bit double, lowest 11 bits are lost -> diff == 0.0 -> C3 (bit 14) is set */
            return ((status & (1u << 14)) != 0);
        };

        if (check_x87_precision()) {
            vma_debug("EMULATION: Detected emulation of x87 extended precision");
            return true;
        }

        /* 7. FPU status word stack overflow & condition flags */
        auto check_x87_overflow = []() noexcept -> bool {
            const u32 sw = memory::execute_ret(fpu_overflow_stub);
            /* Physical x87 sets IE (bit 0), SF (bit 6), and C1 (bit 9) -> mask 0x0241 */
            constexpr u32 expected_mask = (1u << 0) | (1u << 6) | (1u << 9);
            return ((sw & expected_mask) != expected_mask);
        };

        if (check_x87_overflow()) {
            vma_debug("EMULATION: Detected FPU overflow");
            return true;
        }

        /* 8. Checks if default system clock time advances at 64Hz */
        auto is_kuser_time_static = []() noexcept -> bool {
            constexpr std::uintptr_t interrupt_time_addr = 0x7FFE0008u; /* KUSER_SHARED_DATA.InterruptTime */
            constexpr int max_retries = 1024;
            constexpr DWORD sleep_ms = 1; /* Reaches next default OS tick (15.625ms), even with timeBeginPeriod(1)/0.5ms resolution; 1ms guarantees a change from nt!KeTimeIncrement */

            const auto* t = reinterpret_cast<const volatile u32*>(interrupt_time_addr);

            u64 t1 = 0;
            int i = 0;
            for (; i < max_retries; ++i) {
                const u32 hi = t[1];
                const u32 lo = t[0];
                if (hi == t[2]) {
                    t1 = (static_cast<u64>(hi) << 32) | lo;
                    break;
                }
            }
            if (i == max_retries) {
                return true;
            }

            SleepEx(sleep_ms, FALSE);

            for (i = 0; i < max_retries; ++i) {
                const u32 hi = t[1];
                const u32 lo = t[0];
                if (hi == t[2]) {
                    return ((static_cast<u64>(hi) << 32) | lo) <= t1;
                }
            }
            return true;
        };

        if (is_kuser_time_static()) {
            vma_debug("EMULATION: Detected static KUSER_SHARED_DATA structure");
            return true;
        }

    #endif
        return false;
    }


    /**
     * @brief Check whether the ICEBP instruction is correctly handled
     * @category Windows 
     * @implements VM::ICEBP
     */
    VMAWARE_TECHNIQUE icebp() {
        if (util::is_x86_process_on_arm()) {
            return false;
        }

    #if (VMAWARE_X86_64)
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = {
            "NtGetContextThread",
            "NtSetContextThread"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_get_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);
        using nt_set_context_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PCONTEXT);

        nt_get_context_thread_fn nt_get_context_thread = reinterpret_cast<nt_get_context_thread_fn>(functions[0]);
        nt_set_context_thread_fn nt_set_context_thread = reinterpret_cast<nt_set_context_thread_fn>(functions[1]);

        if (!nt_get_context_thread || !nt_set_context_thread) {
            return false;
        }

        const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);

        /* Probes proper fault/trap delivery and RIP advancement */
        auto try_icebp = [&]() noexcept -> bool {
            alignas(16) CONTEXT ctx = {};
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS | CONTEXT_CONTROL;

            if (!NT_SUCCESS(nt_get_context_thread(current_thread, &ctx))) {
                return false;
            }

            if ((ctx.EFlags & 0x100U) != 0) {
                return false;
            }

            /* Save old debug register stuff */
            const auto old_dr0 = ctx.Dr0;
            const auto old_dr1 = ctx.Dr1;
            const auto old_dr2 = ctx.Dr2;
            const auto old_dr3 = ctx.Dr3;
            const auto old_dr6 = ctx.Dr6;
            const auto old_dr7 = ctx.Dr7;

            /* Clean all debug registers to ensure pure trap-class behavior */
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            ctx.Dr0 = 0;
            ctx.Dr1 = 0;
            ctx.Dr2 = 0;
            ctx.Dr3 = 0;
            ctx.Dr6 = 0;
            ctx.Dr7 = 0;

            if (!NT_SUCCESS(nt_set_context_thread(current_thread, &ctx))) {
                return false;
            }

            bool rip_failed = false;
            bool step_triggered = false;
            bool invalid_fault = false;
            const uintptr_t stub_base = reinterpret_cast<uintptr_t>(icebp_stub);

            struct exception_handler {
                static VMAWARE_NOINLINE LONG execute(
                    const EXCEPTION_POINTERS* ep,
                    DWORD exception_code,
                    bool* rip_failed_out,
                    bool* step_triggered_out,
                    bool* invalid_fault_out,
                    uintptr_t stub_base_addr
                ) noexcept {
                    if (exception_code == EXCEPTION_SINGLE_STEP) {
                        if (ep && ep->ContextRecord) {
                            *step_triggered_out = true;
                            const uintptr_t exception_rip = static_cast<uintptr_t>(ep->ContextRecord->Rip);

                            if (exception_rip != (stub_base_addr + 1)) {
                                *rip_failed_out = true;
                            }
                        }

                        return EXCEPTION_EXECUTE_HANDLER;
                    }

                    if (exception_code == EXCEPTION_ILLEGAL_INSTRUCTION || exception_code == EXCEPTION_PRIV_INSTRUCTION) {
                        if (ep && ep->ContextRecord) {
                            const uintptr_t exception_rip = static_cast<uintptr_t>(ep->ContextRecord->Rip);

                            if (exception_rip == stub_base_addr) {
                                *invalid_fault_out = true;
                                return EXCEPTION_EXECUTE_HANDLER;
                            }
                        }
                    }

                    return EXCEPTION_CONTINUE_SEARCH;
                }
            };

            __try {
                memory::execute(icebp_stub);
            }
            __except (exception_handler::execute(
                GetExceptionInformation(),
                GetExceptionCode(),
                &rip_failed,
                &step_triggered,
                &invalid_fault,
                stub_base
            )) { /* Execution resumes here upon single-step trap */ }

            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            ctx.Dr0 = old_dr0;
            ctx.Dr1 = old_dr1;
            ctx.Dr2 = old_dr2;
            ctx.Dr3 = old_dr3;
            ctx.Dr6 = old_dr6;
            ctx.Dr7 = old_dr7;
            nt_set_context_thread(current_thread, &ctx);

            if (invalid_fault) {
                vma_debug("ICEBP: raised #UD/#GP instead of #DB");
                return true;
            }

            if (!step_triggered) {
                vma_debug("ICEBP: exception didn't trigger #DB");
                return true; /* Hypervisor swallowed the trap entirely */
            }

            if (rip_failed) {
                vma_debug("ICEBP: failed to advance guest RIP");
                return true;
            }

            return false;
        };

        /*
         * - Under bare-metal silicon (and genuine Hyper-V hvax64), ICEBP natively suppresses/discards
         *   the pending single-step trap. DR6.BS is guaranteed to be 0
         * - Under AMD SVM, ICEBP is controlled by a dedicated intercept exit 0x88 which KVM enables.
         *   When #DB interception (bit 1) is stripped in KVM, exit 0x88 still fires per the AMD APM
         *   KVM's instruction emulator skips ICEBP, inspects RFLAGS.TF, and
         *   synthesizes a single-step exception, erroneously setting DR6.BS (bit 14)
         */
        auto try_icebp_tf = [&]() noexcept -> bool {
            alignas(16) CONTEXT ctx = {};
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS | CONTEXT_CONTROL;

            if (!NT_SUCCESS(nt_get_context_thread(current_thread, &ctx))) {
                return false;
            }

            if ((ctx.EFlags & 0x100U) != 0) {
                return false;
            }

            /* Save old debug register configuration */
            const auto old_dr0 = ctx.Dr0;
            const auto old_dr1 = ctx.Dr1;
            const auto old_dr2 = ctx.Dr2;
            const auto old_dr3 = ctx.Dr3;
            const auto old_dr6 = ctx.Dr6;
            const auto old_dr7 = ctx.Dr7;

            /* Clean all debug registers to ensure pure trap behavior */
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            ctx.Dr0 = 0;
            ctx.Dr1 = 0;
            ctx.Dr2 = 0;
            ctx.Dr3 = 0;
            ctx.Dr6 = 0;
            ctx.Dr7 = 0;

            if (!NT_SUCCESS(nt_set_context_thread(current_thread, &ctx))) {
                return false;
            }

            bool bs_flagged = false;
            bool step_triggered = false;

            struct exception_handler_tf {
                static VMAWARE_NOINLINE LONG execute(
                    const EXCEPTION_POINTERS* ep,
                    const DWORD exception_code,
                    bool* bs_flagged_out,
                    bool* step_triggered_out
                ) noexcept {
                    if (exception_code == EXCEPTION_SINGLE_STEP) {
                        if (ep && ep->ContextRecord) {
                            *step_triggered_out = true;

                            /* DR6.BS is bit 14 (so 0x4000) */
                            constexpr auto dr6_bs_mask = 0x4000ULL;
                            if ((ep->ContextRecord->Dr6 & dr6_bs_mask) != 0) {
                                *bs_flagged_out = true;
                            }
                        }

                        return EXCEPTION_EXECUTE_HANDLER;
                    }

                    return EXCEPTION_CONTINUE_SEARCH;
                }
            };

            __try {
                memory::execute(icebp_tf_stub);
            }
            __except (exception_handler_tf::execute(
                GetExceptionInformation(),
                GetExceptionCode(),
                &bs_flagged,
                &step_triggered
            )) { /* Execution resumes here upon single-step trap */
            }

            /* Restore original debug register state */
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            ctx.Dr0 = old_dr0;
            ctx.Dr1 = old_dr1;
            ctx.Dr2 = old_dr2;
            ctx.Dr3 = old_dr3;
            ctx.Dr6 = old_dr6;
            ctx.Dr7 = old_dr7;
            nt_set_context_thread(current_thread, &ctx);

            if (!step_triggered) {
                vma_debug("ICEBP: TF exception didn't trigger #DB");
                return true; /* Hypervisor swallowed the trap entirely */
            }

            if (bs_flagged) {
                vma_debug("ICEBP: single-step trap flag collision detected (DR6.BS set)");
                return true;
            }

            return false;
        };

        if (try_icebp()) {
            return true;
        }

        if (try_icebp_tf()) {
            return true;
        }
    #endif

        return false;
    }


    /**
     * @brief Check for hypervisor instruction emulation by abusing race conditions
     * @category Windows
     * @implements VM::SMC
     */
    VMAWARE_TECHNIQUE smc() {
    #if (!VMAWARE_X86_64)
            return false;
    #else
        const HMODULE ntdll = memory::get_module(true);
        if (!ntdll) {
            return false;
        }

        constexpr const char* function_names[] = {
            "NtQuerySystemInformation",
            "NtAllocateVirtualMemory",
            "NtFreeVirtualMemory",
            "NtQueryInformationThread",
            "NtSetInformationThread",
            "NtCreateThreadEx",
            "NtResumeThread",
            "NtWaitForSingleObject",
            "NtClose",
            "RtlAddVectoredExceptionHandler",
            "RtlRemoveVectoredExceptionHandler"
        };
        void* functions[ARRAYSIZE(function_names)] = {};
        memory::get_function(ntdll, function_names, functions, ARRAYSIZE(function_names));

        using nt_query_system_information_fn = NTSTATUS(__stdcall*)(ULONG, PVOID, ULONG, PULONG);
        using nt_allocate_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
        using nt_free_virtual_memory_fn = NTSTATUS(__stdcall*)(HANDLE, PVOID*, PSIZE_T, ULONG);
        using nt_query_information_thread_fn = NTSTATUS(__stdcall*)(HANDLE, ULONG, PVOID, ULONG, PULONG);
        using nt_set_information_thread_fn = NTSTATUS(__stdcall*)(HANDLE, ULONG, PVOID, ULONG);
        using nt_create_thread_ex_fn = NTSTATUS(__stdcall*)(PHANDLE, ACCESS_MASK, PVOID, HANDLE, PVOID, PVOID, ULONG, SIZE_T, SIZE_T, SIZE_T, PVOID);
        using nt_resume_thread_fn = NTSTATUS(__stdcall*)(HANDLE, PULONG);
        using nt_wait_for_single_object_fn = NTSTATUS(__stdcall*)(HANDLE, BOOLEAN, PLARGE_INTEGER);
        using nt_close_fn = NTSTATUS(__stdcall*)(HANDLE);
        using rtl_add_vectored_exception_handler_fn = PVOID(__stdcall*)(ULONG, PVECTORED_EXCEPTION_HANDLER);
        using rtl_remove_vectored_exception_handler_fn = ULONG(__stdcall*)(PVOID);

        const auto nt_query_system_information = reinterpret_cast<nt_query_system_information_fn>(functions[0]);
        const auto nt_allocate_virtual_memory = reinterpret_cast<nt_allocate_virtual_memory_fn>(functions[1]);
        const auto nt_free_virtual_memory = reinterpret_cast<nt_free_virtual_memory_fn>(functions[2]);
        const auto nt_query_information_thread = reinterpret_cast<nt_query_information_thread_fn>(functions[3]);
        const auto nt_set_information_thread = reinterpret_cast<nt_set_information_thread_fn>(functions[4]);
        const auto nt_create_thread_ex = reinterpret_cast<nt_create_thread_ex_fn>(functions[5]);
        const auto nt_resume_thread = reinterpret_cast<nt_resume_thread_fn>(functions[6]);
        const auto nt_wait_for_single_object = reinterpret_cast<nt_wait_for_single_object_fn>(functions[7]);
        const auto nt_close = reinterpret_cast<nt_close_fn>(functions[8]);
        const auto rtl_add_vectored_exception_handler = reinterpret_cast<rtl_add_vectored_exception_handler_fn>(functions[9]);
        const auto rtl_remove_vectored_exception_handler = reinterpret_cast<rtl_remove_vectored_exception_handler_fn>(functions[10]);

        if (!nt_query_system_information || !nt_allocate_virtual_memory || !nt_free_virtual_memory ||
            !nt_query_information_thread || !nt_set_information_thread || !nt_create_thread_ex ||
            !nt_resume_thread || !nt_wait_for_single_object || !nt_close ||
            !rtl_add_vectored_exception_handler || !rtl_remove_vectored_exception_handler) {
            return false;
        }

        u32 eax = 0, ebx = 0, ecx = 0, edx = 0;
        LONG test_patch = 0;
        bool expected_av = false;
        if (cpu::is_leaf_supported(cpu::leaf::ext_features)) {
            cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::ext_features, 0);
            if ((ecx >> 22) & 1U) {
                test_patch = static_cast<LONG>(0xF8C70FF3UL); /* rdpid rax */
            }
        }
        if (!test_patch && cpu::is_leaf_supported(cpu::leaf::features)) {
            cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::features, 0);
            if ((ecx >> 22) & 1U) {
                test_patch = static_cast<LONG>(0x01F0380FUL); /* movbe eax, [rcx] */
            }
        }
        if (!test_patch) {
            /* Fallback when both RDPID and MOVBE are masked by a stupid bypasser, em_movbe reads [rax=0] before guest_has_movbe (#PF vs #UD) */
            test_patch = static_cast<LONG>(0x00F0380FUL); /* movbe eax, [rax] */
            expected_av = true;
        }

        const HANDLE current_process = reinterpret_cast<HANDLE>(-1LL);
        const HANDLE current_thread = reinterpret_cast<HANDLE>(-2LL);

        constexpr ULONG system_logical_processor_info_class = 73;
        constexpr ULONG thread_basic_info_class = 0;
        constexpr ULONG thread_affinity_mask_class = 4;
        constexpr NTSTATUS status_info_length_mismatch = static_cast<NTSTATUS>(0xC0000004L);

        ULONG info_len = 0;
        NTSTATUS status = nt_query_system_information(system_logical_processor_info_class, nullptr, 0, &info_len);
        if (status != status_info_length_mismatch || !info_len) {
            return false;
        }

        PVOID info_buf = nullptr;
        SIZE_T free_size = 0;
        for (int attempt = 0; attempt < 2; attempt++) {
            SIZE_T info_size = info_len;
            if (nt_allocate_virtual_memory(current_process, &info_buf, 0, &info_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) < 0 || !info_buf) {
                return false;
            }
            status = nt_query_system_information(system_logical_processor_info_class, info_buf, info_len, &info_len);
            if (status != status_info_length_mismatch) {
                break;
            }
            free_size = 0;
            nt_free_virtual_memory(current_process, &info_buf, &free_size, MEM_RELEASE);
            info_buf = nullptr;
        }

        DWORD_PTR cpu0 = 0, cpu1 = 0;
        if (status >= 0 && info_buf) {
            auto* info = static_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION>(info_buf);
            DWORD_PTR fallback_mask = 0;
            for (DWORD i = 0; i < info_len / sizeof(*info) && !cpu1; i++) {
                if (info[i].Relationship == RelationProcessorCore && info[i].ProcessorMask) {
                    fallback_mask |= info[i].ProcessorMask;
                    const DWORD_PTR low = info[i].ProcessorMask & (0ULL - info[i].ProcessorMask);
                    if (!cpu0) {
                        cpu0 = low;
                    }
                    else {
                        cpu1 = low;
                    }
                }
            }
            if (cpu0 && !cpu1) {
                const DWORD_PTR rest = fallback_mask & ~cpu0;
                if (rest) {
                    cpu1 = rest & (0ULL - rest);
                }
            }
        }

        if (info_buf) {
            free_size = 0;
            nt_free_virtual_memory(current_process, &info_buf, &free_size, MEM_RELEASE);
        }
        if (status < 0 || !cpu0 || !cpu1) {
            return false;
        }

        /*
         *   +0      : 90                  nop
         *   +1..+5  : 31 C0 90 90 90      xor eax, eax; nop; nop; nop (rax=0 for fallback movbe [rax])
         *   +6..+11 : C7 01 01 00 00 00   mov dword ptr [rcx], 1
         *   +12..15 : 0F 0B 90 90         ud2; nop; nop               (or ud1 eax, eax; nop = 0x90C0B90F)
         *   +16..20 : B8 01 00 00 00      mov eax, 1                  (restore eax=1 after patch executes)
         *   +21     : C3                  ret
         */
        static const uint8_t smc_stub[22] = {
            0x90,
            0x31, 0xC0, 0x90, 0x90, 0x90,
            0xC7, 0x01, 0x01, 0x00, 0x00, 0x00,
            0x0F, 0x0B, 0x90, 0x90,
            0xB8, 0x01, 0x00, 0x00, 0x00,
            0xC3
        };

        PVOID rwx_base = nullptr;
        SIZE_T rwx_size = 4096;
        if (nt_allocate_virtual_memory(current_process, &rwx_base, 0, &rwx_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE) < 0 || !rwx_base) {
            return false;
        }
        auto* rwx_page = static_cast<uint8_t*>(rwx_base);
        std::memcpy(rwx_page, smc_stub, sizeof(smc_stub));

    #if (VMAWARE_MSVC)
        #pragma warning(push)
        #pragma warning(disable: 4324) 
    #endif
        struct smc_shared {
            alignas(64) volatile LONG signal;
            alignas(64) volatile LONG ack;
            alignas(64) volatile LONG stop;
            volatile LONG patch_val;
            volatile LONG64 delay;
            volatile LONG* patch_dword;
        };
    #if (VMAWARE_MSVC)
        #pragma warning(pop)
    #endif
        smc_shared sh = {};
        sh.patch_dword = reinterpret_cast<volatile LONG*>(rwx_page + 12);

        struct thread_basic_information {
            NTSTATUS exit_status;
            PVOID teb_base_address;
            struct {
                HANDLE unique_process;
                HANDLE unique_thread;
            } client_id;
            ULONG_PTR affinity_mask;
            LONG priority;
            LONG base_priority;
        };

        static uintptr_t stub_start = 0, stub_end = 0, stub_ret = 0;
        static volatile DWORD last_exc = 0;

        struct veh_smc {
            static VMAWARE_NOINLINE LONG __stdcall handler(PEXCEPTION_POINTERS info) noexcept {
                if (!info || !info->ExceptionRecord || !info->ContextRecord) {
                    return EXCEPTION_CONTINUE_SEARCH;
                }
                const uintptr_t rip = static_cast<uintptr_t>(info->ContextRecord->Rip);
                if (rip >= stub_start && rip < stub_end) {
                    last_exc = info->ExceptionRecord->ExceptionCode;
                    info->ContextRecord->Rip = stub_ret;
                    info->ContextRecord->Rax = 0;
                    return EXCEPTION_CONTINUE_EXECUTION;
                }
                return EXCEPTION_CONTINUE_SEARCH;
            }
        };

        struct smc_worker {
            static NTSTATUS __stdcall run(const PVOID p) noexcept {
                auto* s = static_cast<smc_shared*>(p);
                while (!s->stop) {
                    while (!s->signal) {
                        if (s->stop) {
                            return 0;
                        }
                    }
                    volatile uint64_t spin = 0;
                    const uint64_t target = static_cast<uint64_t>(s->delay);
                    while (spin < target) {
                        spin = spin + 1;
                    }
                    InterlockedExchange(s->patch_dword, s->patch_val);
                    InterlockedExchange(&s->signal, 0);
                    InterlockedExchange(&s->ack, 1);
                }
                return 0;
            }
        };

        stub_start = reinterpret_cast<uintptr_t>(rwx_page);
        stub_end = stub_start + sizeof(smc_stub);
        stub_ret = stub_start + 21;
        const PVOID veh_handle = rtl_add_vectored_exception_handler(1, veh_smc::handler);
        if (!veh_handle) {
            stub_start = 0;
            stub_end = 0;
            free_size = 0;
            nt_free_virtual_memory(current_process, &rwx_base, &free_size, MEM_RELEASE);
            return false;
        }

        thread_basic_information tbi = {};
        ULONG_PTR old_aff = 0;
        if (nt_query_information_thread(current_thread, thread_basic_info_class, &tbi, static_cast<ULONG>(sizeof(tbi)), nullptr) >= 0) {
            old_aff = tbi.affinity_mask;
        }
        const bool pinned_main = nt_set_information_thread(current_thread, thread_affinity_mask_class, &cpu0, static_cast<ULONG>(sizeof(cpu0))) >= 0;

        HANDLE thread_handle = nullptr;
        if (pinned_main) {
            nt_create_thread_ex(
                &thread_handle,
                THREAD_SET_INFORMATION | THREAD_SUSPEND_RESUME | SYNCHRONIZE,
                nullptr,
                current_process,
                reinterpret_cast<PVOID>(smc_worker::run),
                &sh,
                0x1UL, /* THREAD_CREATE_FLAGS_CREATE_SUSPENDED */
                0,
                0,
                0,
                nullptr
            );
        }

        const bool ready = thread_handle && (nt_set_information_thread(thread_handle, thread_affinity_mask_class, &cpu1, static_cast<ULONG>(sizeof(cpu1))) >= 0);
        const bool resumed = ready && (nt_resume_thread(thread_handle, nullptr) >= 0);
        bool detected = false;

        if (resumed) {
            using smc_fn_t = int (*)(volatile LONG*);
            constexpr int pairs = 128;
            constexpr LONG ud2_dword = static_cast<LONG>(0x90900B0FUL); /* ud2; nop; nop */
            constexpr LONG ud1_dword = static_cast<LONG>(0x90C0B90FUL); /* ud1 eax, eax; nop */
            constexpr LONG nop_dword = static_cast<LONG>(0x90909090UL);

            for (uint64_t delay = 0; delay <= 65536 && !detected; delay = (delay == 0) ? 16 : (delay << 1)) {
                InterlockedExchange64(&sh.delay, static_cast<LONG64>(delay));
                for (int pass = 0; pass < 2; pass++) {
                    int test_hit = 0, ctrl_hit = 0, unexpected_cnt = 0;
                    const LONG fault_insn = (pass == 0) ? ud2_dword : ud1_dword;
                    for (int i = 0; i < pairs * 2; i++) {
                        const bool is_test = ((i ^ (i >> 1)) & 1) == 0;
                        InterlockedExchange(&sh.patch_val, is_test ? test_patch : nop_dword);
                        InterlockedExchange(&sh.ack, 0);
                        InterlockedExchange(sh.patch_dword, fault_insn);
                        cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::basic_info, 0);
                        last_exc = 0;
                        const int no_fault = reinterpret_cast<smc_fn_t>(rwx_page)(&sh.signal);
                        while (sh.ack == 0) {}
                        if (expected_av) {
                            if (!no_fault && last_exc == EXCEPTION_ACCESS_VIOLATION) {
                                if (is_test) {
                                    test_hit++;
                                }
                                else {
                                    ctrl_hit++;
                                }
                            }
                            else if ((!no_fault && last_exc != EXCEPTION_ILLEGAL_INSTRUCTION) || (no_fault && is_test)) {
                                unexpected_cnt++;
                            }
                        }
                        else {
                            if (no_fault) {
                                if (is_test) {
                                    test_hit++;
                                }
                                else {
                                    ctrl_hit++;
                                }
                            }
                            else if (last_exc != EXCEPTION_ILLEGAL_INSTRUCTION) {
                                unexpected_cnt++;
                            }
                        }
                    }
                    if (unexpected_cnt > 4 || test_hit - ctrl_hit < 80) {
                        break;
                    }
                    if (pass == 1) {
                        detected = true;
                    }
                }
            }

            if (detected && expected_av) {
                /* Ensure late patch returns #UD rather than hardware MOVBE #PF from a non-KVM CPUID mask */
                InterlockedExchange64(&sh.delay, 131072);
                int late_av = 0, late_ud = 0;
                for (int i = 0; i < pairs; i++) {
                    InterlockedExchange(&sh.patch_val, test_patch);
                    InterlockedExchange(&sh.ack, 0);
                    InterlockedExchange(sh.patch_dword, ud2_dword);
                    cpu::cpuid(eax, ebx, ecx, edx, cpu::leaf::basic_info, 0);
                    last_exc = 0;
                    const int no_fault = reinterpret_cast<smc_fn_t>(rwx_page)(&sh.signal);
                    while (sh.ack == 0) {}
                    if (!no_fault && last_exc == EXCEPTION_ACCESS_VIOLATION) {
                        late_av++;
                    }
                    else if (!no_fault && last_exc == EXCEPTION_ILLEGAL_INSTRUCTION) {
                        late_ud++;
                    }
                }
                if (late_av > 16 || late_ud < pairs - 16) {
                    detected = false;
                }
            }
        }

        if (thread_handle) {
            InterlockedExchange(&sh.stop, 1);
            if (resumed) {
                nt_wait_for_single_object(thread_handle, FALSE, nullptr);
            }
            else if (nt_resume_thread(thread_handle, nullptr) >= 0) {
                nt_wait_for_single_object(thread_handle, FALSE, nullptr);
            }
            nt_close(thread_handle);
        }
        if (pinned_main && old_aff) {
            nt_set_information_thread(current_thread, thread_affinity_mask_class, &old_aff, static_cast<ULONG>(sizeof(old_aff)));
        }
        rtl_remove_vectored_exception_handler(veh_handle);
        stub_start = 0;
        stub_end = 0;
        free_size = 0;
        nt_free_virtual_memory(current_process, &rwx_base, &free_size, MEM_RELEASE);
        if (detected) {
            return core::add(brand_enum::KVM);
        }

        return false;
    #endif
    }

    /*
     * ADD NEW TECHNIQUE FUNCTION HERE
     */
    #if (VMAWARE_CLANG)
        #pragma clang diagnostic pop
    #endif
#endif

#if (VMAWARE_MSVC)
    #pragma endregion
#endif

    struct core {
        struct technique {
            u8 points;
            vmaware_technique(*run)();

            constexpr technique() noexcept
                : points(0), run(nullptr) {
            }

            constexpr technique(u8 points, vmaware_technique(*run)()) noexcept
                : points(points), run(run) {
            }
        };

        struct custom_technique {
            u8 points;
            u16 id;
            bool (*run)(); /* So that user-defined custom techniques don't need to know about internal result_t structures */
        };

        struct technique_entry {
            enum_flags id;
            technique tech;
        };

        struct brand_entry {
            brand_enum name;
            brand_score_t score;
        };

        struct execution_cache {
            vmaware_technique cache[enum_size + 1];
            bool executed[enum_size + 1];
        };

        static execution_cache& get_cache() noexcept {
            static execution_cache ec{};
            return ec;
        }

        static std::vector<custom_technique>& get_custom_table() noexcept {
            static std::vector<custom_technique> table;
            return table;
        }

        static flagset& get_disabled_flag_collector() noexcept {
            static flagset collector;
            return collector;
        }

        static const std::array<technique, enum_size + 1>& get_technique_table() noexcept;

        static constexpr vmaware_technique add(const brand_enum p_brand, const u8 score = 0) noexcept {
            return vmaware_technique(true, p_brand, score);
        }

        static constexpr vmaware_technique add(const brand_enum p_brand, const brand_enum extra_brand) noexcept {
            return vmaware_technique(true, p_brand, extra_brand, 0);
        }

        static constexpr vmaware_technique add_score(const brand_enum p_brand, const brand_enum extra_brand, const u8 score) noexcept {
            return vmaware_technique(true, p_brand, extra_brand, score);
        }

        [[nodiscard]] static constexpr bool is_disabled(const flagset& flags, const u8 flag_bit) noexcept {
            return flag_bit >= flags.size() || !flags.test(flag_bit);
        }

        [[nodiscard]] static constexpr bool is_enabled(const flagset& flags, const u8 flag_bit) noexcept {
            return flag_bit < flags.size() && flags.test(flag_bit);
        }

        static flagset get_techniques_mask() noexcept {
            static const flagset mask = []() {
                flagset m;
                for (size_t i = technique_begin; i < technique_end; ++i) {
                    m.set(i);
                }
                return m;
            }();
            return mask;
        }

        static flagset get_settings_mask() noexcept {
            static const flagset mask = []() {
                flagset m;
                for (size_t i = settings_begin; i < settings_end; ++i) {
                    m.set(i);
                }
                return m;
            }();
            return mask;
        }

        [[nodiscard]] static bool are_techniques_empty(const flagset& flags) noexcept {
            return (flags & get_techniques_mask()).none();
        }

        [[nodiscard]] static bool is_setting_flag_set(const flagset& flags) noexcept {
            return (flags & get_settings_mask()).any();
        }

        struct run_result {
            u16 points = 0;
            u8 detected_count = 0;
            std::array<brand_score_t, MAX_BRANDS> brand_scores{};

            constexpr operator u16() const noexcept {
                return points;
            }
        };

        static run_result run_all(const flagset& flags, const bool shortcut = false) noexcept {
            run_result result{};
            const u16 threshold_points = core::is_enabled(flags, HIGH_THRESHOLD) ? high_threshold_score : threshold_score;
            const auto& tech_table = get_technique_table();
            auto& ec = get_cache();

            /* 1. Built - in techniques loop */
            for (size_t i = technique_begin; i < technique_end; ++i) {
                const technique& tech = tech_table[i];

                if (!tech.run || core::is_disabled(flags, static_cast<u8>(i))) {
                    continue;
                }

                vmaware_technique res;
                if (ec.executed[i]) {
                    res = ec.cache[i];
                }
                else {
                    res = tech.run();
                    ec.cache[i] = res;
                    ec.executed[i] = true;
                }

                if (res.detected) {
                    const u8 pts = (res.score > 0) ? res.score : tech.points;
                    result.points += pts;
                    result.detected_count++;

                    if (res.brand != brand_enum::NULL_BRAND) {
                        result.brand_scores[static_cast<size_t>(res.brand)]++;
                    }
                    if (res.extra_brand != brand_enum::NULL_BRAND) {
                        result.brand_scores[static_cast<size_t>(res.extra_brand)]++;
                    }
                }

                if (shortcut && (result.points >= threshold_points)) {
                    return result;
                }
            }

            /* 2. Custom techniques loop */
            for (const auto& custom : get_custom_table()) {
                if (!custom.run) {
                    continue;
                }

                const bool res = custom.run();
                if (res) {
                    result.points += custom.points;
                    result.detected_count++;
                }

                if (shortcut && (result.points >= threshold_points)) {
                    return result;
                }
            }

            return result;
        }

        static flagset flag_collector;
        static flagset disabled_flag_collector;

        static flagset generate_default() {
            static const flagset default_flags = []() {
                flagset f;
                f.set();

                for (const auto id : get_disabled_techniques()) {
                    const auto idx = static_cast<size_t>(id);
                    if (idx < f.size()) {
                        f.reset(idx);
                    }
                }

                f.reset(EXPERIMENTAL);
                f.reset(HIGH_THRESHOLD);
                f.reset(NULL_ARG);
                f.reset(DYNAMIC);
                f.reset(MULTIPLE);
                f.reset(ALL);

                return f;
            }();

            return default_flags;
        }

        static flagset generate_all() {
            flagset flags = generate_default();

            for (const enum_flags technique : get_disabled_techniques()) {
                const auto idx = static_cast<size_t>(technique);
                if (idx < flags.size()) {
                    flags.set(idx, true);
                }
            }

            return flags;
        }

        static void disable_experimental_techniques(flagset& flags) {
            for (const auto technique : experimental_techniques) {
                const auto idx = static_cast<size_t>(technique);
                if (idx < flags.size()) {
                    flags.reset(idx);
                }
            }
        }

        template <typename... Args>
        static flagset arg_handler(Args... args) {
            flagset collector;
            const int dummy[] = { 0, (collector.set(static_cast<std::size_t>(args)), 0)... };
            VMAWARE_UNUSED(dummy);

            if (collector.test(DEFAULT) || are_techniques_empty(collector)) {
                collector |= generate_default();
                collector.reset(DEFAULT);
            }

            if (collector.test(ALL)) {
                collector |= generate_all();
                collector.reset(ALL);
            }

            if (collector.test(EXPERIMENTAL)) {
                disable_experimental_techniques(collector);
                collector.reset(EXPERIMENTAL);
            }

            collector &= ~get_disabled_flag_collector();
            get_disabled_flag_collector().reset();

            return collector;
        }
    };

    // START OF PUBLIC FUNCTIONS

    /**
     * @brief Check for a specific technique based on flag argument
     * @param u8 (flags from VM wrapper)
     * @return bool
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmcheck
     */
    static bool check(
        const enum_flags flag_bit
    #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
        , [[maybe_unused]] const std::source_location& loc = std::source_location::current()
    #endif
    ) {
    #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
        VMAWARE_UNUSED(loc);
    #endif
        if (VMAWARE_UNLIKELY(util::is_unsupported(flag_bit))) {
            return false;
        }

        auto throw_error = [&](const char* text) -> void {
            std::string msg = text;
        #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
            msg += ", error in ";
            msg += loc.function_name();
            msg += " at ";
            msg += loc.file_name();
            msg += ":" + std::to_string(loc.line());
        #endif
            msg += ". Consult the documentation's flag handler for VM::check()";
            throw std::invalid_argument(msg);
        };

        if (flag_bit > enum_size) {
            throw_error("Flag argument must be a valid");
        }

        /* Check if the bit is a settings flag, which shouldn't be allowed */
        if (
            (flag_bit == HIGH_THRESHOLD) ||
            (flag_bit == DYNAMIC) ||
            (flag_bit == MULTIPLE)
        ) {
            throw_error("Flag argument must be a technique flag and not a settings flag");
        }

        if (flag_bit >= technique_end) {
            return false;
        }

        const core::technique& pair = core::get_technique_table().at(flag_bit);

        if (auto run_fn = pair.run) {
            auto& ec = core::get_cache();
            if (ec.executed[flag_bit]) {
                return ec.cache[flag_bit].detected;
            }

            const vmaware_technique res = run_fn();
            ec.cache[flag_bit] = res;
            ec.executed[flag_bit] = true;

            return res.detected;
        }

        throw_error("Flag is not known or not implemented");
        return false; /* Useless but avoids compiler warnings */
    }


    /**
     * @brief Fetch the VM brand
     * @param any flag combination in VM structure or nothing (VM::MULTIPLE can be added)
     * @return const char*
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmbrand
     */
    static std::string brand(const flagset& flags = core::generate_default()) {
        if (core::is_enabled(flags, MULTIPLE)) {
            return brands::brand_multiple(flags);
        }
        const enum brand_enum b = brands::brand_single(flags);
        return brands::brand_enum_to_string(b);
    }

    template <typename T, typename... Args>
    static std::string brand(T first, Args... rest) {
        return brand(core::arg_handler(first, rest...));
    }


    /**
     * @brief Detect if running inside a VM
     * @param any flag combination in VM structure or nothing
     * @return bool
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmdetect
     */
    static bool detect(const flagset& flags = core::generate_default()) {
        const u16 points = core::run_all(flags, SHORTCUT);
        const u16 threshold = core::is_enabled(flags, HIGH_THRESHOLD) ? high_threshold_score : threshold_score;
        return (points >= threshold);
    }

    template <typename T, typename... Args>
    static bool detect(T first, Args... rest) {
        return detect(core::arg_handler(first, rest...));
    }


    /**
     * @brief Get the percentage of how likely it's a VM
     * @param any flag combination in VM structure or nothing
     * @return std::uint8_t
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmpercentage
     */
    static u8 percentage(const flagset& flags = core::generate_default()) {
        const u16 points = core::run_all(flags, SHORTCUT);
        const u16 threshold = core::is_enabled(flags, HIGH_THRESHOLD) ? high_threshold_score : threshold_score;

        if (points >= threshold) return 100;
        if (points >= 100) return 99;
        return static_cast<u8>(std::min<u16>(points, 99));
    }

    template <typename T, typename... Args>
    static u8 percentage(T first, Args... rest) {
        return percentage(core::arg_handler(first, rest...));
    }


    /**
     * @brief Add a custom technique to the VM detection technique collection
     * @param either a function pointer, lambda function, or std::function<bool()>
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmaddcustom
     * @return void
     */
    static void add_custom(
        const u8 percent,
        bool(*detection_func)()
        #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
        , const std::source_location& loc = std::source_location::current()
        #endif
    ) {
        #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
            VMAWARE_UNUSED(loc);
        #endif

        auto throw_error = [&](const char* text) -> void {
            std::string msg = text;
        #if (VMAWARE_SOURCE_LOCATION_SUPPORTED)
            msg += ", error in ";
            msg += loc.function_name();
            msg += " at ";
            msg += loc.file_name();
            msg += ":" + std::to_string(loc.line());
        #endif
            msg += ". Consult the documentation's flag handler for VM::add_custom()";
            throw std::invalid_argument(msg);
        };

        if (VMAWARE_UNLIKELY(percent > 100)) {
            throw_error("Percentage parameter must be between 0 and 100");
        }

        auto& table = core::get_custom_table();
        const size_t current_index = table.size();

        const core::custom_technique query{
            percent,
            static_cast<u16>(static_cast<int>(base_technique_count) + static_cast<int>(current_index) + 1),
            detection_func
        };

        table.push_back(query);
    }


    /**
     * @brief disable the provided technique flags so they are not counted to the overall result
     * @param technique flag(s) only
     * @link https://github.com/NotRequiem/VMAware/blob/main/docs/documentation.md#vmdetect
     * @return flagset
     */
    template <typename ...Args>
    static enum_flags DISABLE(const Args ...args) {
        auto& disabled = core::get_disabled_flag_collector();
        const int dummy[] = { 0, (disabled.set(static_cast<std::size_t>(args)), 0)... };
        VMAWARE_UNUSED(dummy);
        return VM::NULL_ARG;
    }


    /**
     * @brief This will convert the technique flag into a string, which will correspond to the technique name
     * @param single technique flag in VM structure
     */
    [[nodiscard]] static std::string flag_to_string(const enum_flags flag) {
        switch (flag) {
            /* Cross-platform & Architecture */
            case VMID:                return "VMID";
            case CPU_BRAND:           return "CPU_BRAND";
            case HYPERVISOR_BIT:      return "HYPERVISOR_BIT";
            case HYPERVISOR_STR:      return "HYPERVISOR_STR";
            case TIMER:               return "TIMER";
            case CPUID_SIGNATURE:     return "CPUID_SIGNATURE";
            case BOCHS_CPU:           return "BOCHS_CPU";
            case KGT_SIGNATURE:       return "KGT_SIGNATURE";

            /* Windows */
            case GPU_CAPABILITIES:    return "GPU_CAPABILITIES";
            case ACPI_SIGNATURE:      return "ACPI_SIGNATURE";
            case POWER_CAPABILITIES:  return "POWER_CAPABILITIES";
            case DRIVERS:             return "DRIVERS";
            case HANDLES:             return "HANDLES";
            case VIRTUAL_PROCESSORS:  return "VIRTUAL_PROCESSORS";
            case DISPLAY:             return "DISPLAY";
            case DLL:                 return "DLL";
            case WINE:                return "WINE";
            case VIRTUAL_REGISTRY:    return "VIRTUAL_REGISTRY";
            case MUTEX:               return "MUTEX";
            case VPC_INVALID:         return "VPC_INVALID";
            case VMWARE_STR:          return "VMWARE_STR";
            case GAMARUE:             return "GAMARUE";
            case CUCKOO:              return "CUCKOO";
            case TRAP:                return "TRAP";
            case UD:                  return "UD";
            case INTERRUPT_SHADOW:    return "INTERRUPT_SHADOW";
            case DBVM:                return "DBVM";
            case KERNEL_OBJECTS:      return "KERNEL_OBJECTS";
            case NVRAM:               return "NVRAM";
            case CPU_HEURISTIC:       return "CPU_HEURISTIC";
            case MSR:                 return "MSR";
            case KVM_INTERCEPTION:    return "KVM_INTERCEPTION";
            case SINGLE_STEP:         return "SINGLE_STEP";
            case EIP_OVERFLOW:        return "EIP_OVERFLOW";
            case SVM_EXCEPTIONS:      return "SVM_EXCEPTIONS";
            case MEASURED_BOOT:       return "MEASURED_BOOT";
            case TPM:                 return "TPM";
            case VCPU_SCHEDULING:     return "VCPU_SCHEDULING";
            case EMULATION:           return "EMULATION";
            case ICEBP:               return "ICEBP";
            case SMC:                 return "SMC";

            /* Linux and Windows */
            case SYSTEM_REGISTERS:    return "SYSTEM_REGISTERS";
            case FIRMWARE:            return "FIRMWARE";
            case DEVICES:             return "DEVICES";
            case AZURE:               return "AZURE";
            case BOOT_LOGO:           return "BOOT_LOGO";
            case DISK:                return "DISK";

            /* Linux */
            case SMBIOS_VM_BIT:       return "SMBIOS_VM_BIT";
            case KMSG:                return "KMSG";
            case CVENDOR:             return "CVENDOR";
            case QEMU_FW_CFG:         return "QEMU_FW_CFG";
            case SYSTEMD:             return "SYSTEMD";
            case CTYPE:               return "CTYPE";
            case DOCKERENV:           return "DOCKERENV";
            case DMIDECODE:           return "DMIDECODE";
            case DMESG:               return "DMESG";
            case HWMON:               return "HWMON";
            case LINUX_USER_HOST:     return "LINUX_USER_HOST";
            case QEMU_VIRTUAL_DMI:    return "QEMU_VIRTUAL_DMI";
            case QEMU_USB:            return "QEMU_USB";
            case HYPERVISOR_DIR:      return "HYPERVISOR_DIR";
            case UML_CPU:             return "UML_CPU";
            case VBOX_MODULE:         return "VBOX_MODULE";
            case SYSINFO_PROC:        return "SYSINFO_PROC";
            case DMI_SCAN:            return "DMI_SCAN";
            case PODMAN_FILE:         return "PODMAN_FILE";
            case WSL_PROC:            return "WSL_PROC";
            case MAC:                 return "MAC";
            case CONTAINER_PID:       return "CONTAINER_PID";
            case BLUESTACKS_FOLDERS:  return "BLUESTACKS_FOLDERS";
            case AMD_SEV_MSR:         return "AMD_SEV_MSR";
            case TEMPERATURE:         return "TEMPERATURE";
            case CGROUP:              return "CGROUP";
            case PROCESSES:           return "PROCESSES";
            case MMIO:                return "MMIO";

            /* Linux and MacOS */
            case THREAD_COUNT:        return "THREAD_COUNT";

            /* MacOS */
            case MAC_MEMSIZE:         return "MAC_MEMSIZE";
            case MAC_IOKIT:           return "MAC_IOKIT";
            case MAC_SIP:             return "MAC_SIP";
            case IOREG_GREP:          return "IOREG_GREP";
            case HWMODEL:             return "HWMODEL";
            case MAC_SYS:             return "MAC_SYS";

           /* Settings */
            case DEFAULT:             return "DEFAULT";
            case ALL:                 return "ALL";
            case NULL_ARG:            return "NULL_ARG";
            case HIGH_THRESHOLD:      return "HIGH_THRESHOLD";
            case DYNAMIC:             return "DYNAMIC";
            case MULTIPLE:            return "MULTIPLE";

            default:                  return "Unknown flag";
        }
    }


    /**
     * @brief Fetch all the brands that were detected in a vector
     * @param any flag combination in VM structure or nothing
     * @return VM::enum_vector
     */
    static std::vector<enum_flags> detected_enums(const flagset& flags = core::generate_default()) {
        std::vector<enum_flags> tmp;
        for (u8 i = technique_begin; i < technique_end; ++i) {
            const enum_flags technique_enum = static_cast<enum_flags>(i);
            if (flags.test(technique_enum) && check(technique_enum)) {
                tmp.push_back(technique_enum);
            }
        }
        return tmp;
    }

    template <typename T, typename... Args>
    static std::vector<enum_flags> detected_enums(T first, Args... rest) {
        return detected_enums(core::arg_handler(first, rest...));
    }


    /**
     * @brief Fetch the total number of detected techniques
     * @param any flag combination in VM structure or nothing
     * @return std::uint8_t
     */
    static u8 detected_count(const flagset& flags = core::generate_default()) {
        return core::run_all(flags).detected_count;
    }

    template <typename T, typename... Args>
    static u8 detected_count(T first, Args... rest) {
        return detected_count(core::arg_handler(first, rest...));
    }


    /**
     * @brief Fetch the VM type
     * @param any flag combination in VM structure or nothing
     * @return std::string
     */
    static std::string type(const flagset& flags = core::generate_default()) {
        const brand_list_t& list = brands::brand_list(flags);

        if (core::is_enabled(flags, MULTIPLE) && list.size() > 1) {
            return "Unknown";
        }

        const enum brand_enum brand = brands::brand_single(list);

        switch (brand) {
            case brand_enum::XEN:               return "Hypervisor (Type 1)";
            case brand_enum::VMWARE_ESX:        return "Hypervisor (Type 1)";
            case brand_enum::ACRN:              return "Hypervisor (Type 1)";
            case brand_enum::QNX:               return "Hypervisor (Type 1)";
            case brand_enum::HYPERV:            return "Hypervisor (Type 2)";
            case brand_enum::AZURE_HYPERV:      return "Hypervisor (Type 1)";
            case brand_enum::KVM:               return "Hypervisor (Type 1)";
            case brand_enum::KVM_HYPERV:        return "Hypervisor (Type 1)";
            case brand_enum::QEMU_KVM_HYPERV:   return "Hypervisor (Type 1)";
            case brand_enum::QEMU_KVM:          return "Hypervisor (Type 1)";
            case brand_enum::INTEL_KGT:         return "Hypervisor (Type 1)";
            case brand_enum::SIMPLEVISOR:       return "Hypervisor (Type 1)";
            case brand_enum::OPENSTACK:         return "Hypervisor (Type 1)";
            case brand_enum::KUBEVIRT:          return "Hypervisor (Type 1)";
            case brand_enum::POWERVM:           return "Hypervisor (Type 1)";
            case brand_enum::AWS_NITRO:         return "Hypervisor (Type 1)";
            case brand_enum::LKVM:              return "Hypervisor (Type 1)";
            case brand_enum::NOIRVISOR:         return "Hypervisor (Type 1)";
            case brand_enum::WSL:               return "Hypervisor (Type 1)";
            case brand_enum::DBVM:              return "Hypervisor (Type 1)";
            case brand_enum::BHYVE:             return "Hypervisor (Type 2)";
            case brand_enum::VBOX:              return "Hypervisor (Type 2)";
            case brand_enum::VMWARE:            return "Hypervisor (Type 2)";
            case brand_enum::VMWARE_EXPRESS:    return "Hypervisor (Type 2)";
            case brand_enum::VMWARE_GSX:        return "Hypervisor (Type 2)";
            case brand_enum::VMWARE_WORKSTATION:return "Hypervisor (Type 2)";
            case brand_enum::VMWARE_FUSION:     return "Hypervisor (Type 2)";
            case brand_enum::PARALLELS:         return "Hypervisor (Type 2)";
            case brand_enum::VPC:               return "Hypervisor (Type 2)";
            case brand_enum::NVMM:              return "Hypervisor (Type 2)";
            case brand_enum::BSD_VMM:           return "Hypervisor (Type 2)";
            case brand_enum::HYPERV_VPC:        return "Hypervisor (Type 2)";
            case brand_enum::VMWARE_HARD:       return "Hypervisor (Type 2)";
            case brand_enum::UTM:               return "Hypervisor (Type 2)";
            case brand_enum::INTEL_HAXM:        return "Hosted hypervisor / accelerator (Type 2)";
            case brand_enum::CUCKOO:            return "Sandbox";
            case brand_enum::SANDBOXIE:         return "Sandbox";
            case brand_enum::HYBRID:            return "Sandbox";
            case brand_enum::CWSANDBOX:         return "Sandbox";
            case brand_enum::JOEBOX:            return "Sandbox";
            case brand_enum::ANUBIS:            return "Sandbox";
            case brand_enum::COMODO:            return "Sandbox";
            case brand_enum::THREATEXPERT:      return "Sandbox";
            case brand_enum::QIHOO:             return "Sandbox";
            case brand_enum::BOCHS:             return "Emulator";
            case brand_enum::BLUESTACKS:        return "Emulator";
            case brand_enum::NEKO_PROJECT:      return "Emulator";
            case brand_enum::COMPAQ:            return "Emulator";
            case brand_enum::INSIGNIA:          return "Emulator";
            case brand_enum::CONNECTIX:         return "Emulator";
            case brand_enum::QEMU:              return "Emulator/Hypervisor (Type 2)";
            case brand_enum::JAILHOUSE:         return "Partitioning Hypervisor";
            case brand_enum::UNISYS:            return "Partitioning Hypervisor";
            case brand_enum::DOCKER:            return "Container";
            case brand_enum::PODMAN:            return "Container";
            case brand_enum::OPENVZ:            return "Container";
            case brand_enum::CONTAINERD:        return "Container";
            case brand_enum::LMHS:              return "Hypervisor (unknown type)";
            case brand_enum::WINE:              return "Compatibility layer";
            case brand_enum::INTEL_TDX:         return "Trusted Domain";
            case brand_enum::APPLE_VZ:          return "Unknown";
            case brand_enum::UML:               return "Paravirtualised/Hypervisor (Type 2)";
            case brand_enum::AMD_SEV:           return "VM encryptor";
            case brand_enum::AMD_SEV_ES:        return "VM encryptor";
            case brand_enum::AMD_SEV_SNP:       return "VM encryptor";
            case brand_enum::GCE:               return "Cloud VM service";
            case brand_enum::BAREVISOR:         return "Hypervisor (Type 1)";
            case brand_enum::HYPERPLATFORM:     return "Hypervisor (Type 1)";
            case brand_enum::MINIVISOR:         return "Hypervisor (Type 1)";
            case brand_enum::HYPERV_ROOT:       return "Host machine";
            case brand_enum::NULL_BRAND:        return "Unknown";
            default:                            return "Invalid";
        }
    }

    template <typename T, typename... Args>
    static std::string type(T first, Args... rest) {
        return type(core::arg_handler(first, rest...));
    }


    /**
      * @brief Fetch the conclusion message based on the brand and percentage
      * @param any flag combination in VM structure or nothing
      * @return std::string
      */
    static std::string conclusion(const flagset& flags = core::generate_default()) {
        const u8 percent_tmp = percentage(flags);

        constexpr const char* very_unlikely = "Very unlikely";
        constexpr const char* unlikely = "Unlikely";
        constexpr const char* potentially = "Potentially";
        constexpr const char* might = "Might be";
        constexpr const char* likely = "Likely";
        constexpr const char* very_likely = "Very likely";
        constexpr const char* inside_vm = "Running inside";

        auto make_conclusion = [&](const char* category) -> std::string {
            const brand_list_t& list = brands::brand_list(flags);
            const brand_enum first_brand = brands::brand_single(list);
            const char* addition = " a ";

            if ((first_brand == brand_enum::ACRN) ||
                (first_brand == brand_enum::ANUBIS) ||
                (first_brand == brand_enum::BSD_VMM) ||
                (first_brand == brand_enum::INTEL_HAXM) ||
                (first_brand == brand_enum::APPLE_VZ) ||
                (first_brand == brand_enum::INTEL_KGT) ||
                (first_brand == brand_enum::POWERVM) ||
                (first_brand == brand_enum::OPENSTACK) ||
                (first_brand == brand_enum::AWS_NITRO) ||
                (first_brand == brand_enum::OPENVZ) ||
                (first_brand == brand_enum::INTEL_TDX) ||
                (first_brand == brand_enum::AMD_SEV) ||
                (first_brand == brand_enum::AMD_SEV_ES) ||
                (first_brand == brand_enum::AMD_SEV_SNP) ||
                (first_brand == brand_enum::NULL_BRAND))
            {
                addition = " an ";
            }

            std::string brand_str;
            if (first_brand == brand_enum::NULL_BRAND) {
                brand_str = "unknown";
            }
            else {
                brand_str = core::is_enabled(flags, MULTIPLE)
                    ? brands::brand_multiple(flags)
                    : brands::brand_enum_to_string(first_brand);
            }

            return std::string(category) + addition + brand_str +
                (first_brand == brand_enum::HYPERV_ROOT ? "" : " VM");
        };

        if (core::is_enabled(flags, DYNAMIC)) {
            if (percent_tmp == 0)   return "Running on bare metal";
            if (percent_tmp <= 20)  return make_conclusion(very_unlikely);
            if (percent_tmp <= 35)  return make_conclusion(unlikely);
            if (percent_tmp < 50)   return make_conclusion(potentially);
            if (percent_tmp <= 62)  return make_conclusion(might);
            if (percent_tmp <= 75)  return make_conclusion(likely);
            if (percent_tmp < 100)  return make_conclusion(very_likely);
        }

        if (percent_tmp == 100) {
            return make_conclusion(inside_vm);
        }

        return "Running on bare metal";
    }

    template <typename T, typename... Args>
    static std::string conclusion(T first, Args... rest) {
        return conclusion(core::arg_handler(first, rest...));
    }

    inline static u16 technique_count() noexcept {
        return static_cast<u16>(base_technique_count + core::get_custom_table().size());
    }

    struct vmaware {
        std::string brand;
        std::string type;
        std::string conclusion;
        bool is_vm = false;
        u8 percentage = 0;
        u8 detected_count = 0;
        u16 technique_count = 0;
        std::vector<enum_flags> detected_techniques;
        std::vector<std::string> detected_technique_strings;
        std::vector<enum_flags> disabled_techniques;

        template <typename ...Args>
        vmaware(Args ...args) noexcept {
            const flagset flags = core::arg_handler(args...);
            initialise(flags);
        }

        vmaware(const flagset& flags) noexcept {
            initialise(flags);
        }

        /* Having this design avoids some niche errors */
        void initialise(const flagset& flags) {
            brand = VM::brand(flags);
            type = VM::type(flags);
            conclusion = VM::conclusion(flags);
            is_vm = VM::detect(flags);
            percentage = VM::percentage(flags);
            detected_count = VM::detected_count(flags);
            technique_count = VM::technique_count();
            disabled_techniques = VM::get_disabled_techniques();
            detected_techniques = VM::detected_enums(flags);
            detected_technique_strings = [&]() -> std::vector<std::string> {
                std::vector<std::string> tmp{};
                tmp.reserve(detected_techniques.size());

                for (const auto technique : detected_techniques) {
                    tmp.push_back(VM::flag_to_string(technique));
                }

                return tmp;
            }();
        }

    };
};

inline const std::array<VM::core::technique, VM::enum_size + 1>& VM::core::get_technique_table() noexcept {
    static const std::array<technique, enum_size + 1> table = []() {
        std::array<technique, enum_size + 1> tbl{};
        const technique_entry entries[] = {
        #if (VMAWARE_WINDOWS)
            { VM::TRAP, { 150, VM::trap } },
            { VM::KVM_INTERCEPTION, { 150, VM::kvm_interception } },
            { VM::SVM_EXCEPTIONS, { 95, VM::svm_exceptions } },
            { VM::SMC,{ 100, VM::smc } },
            { VM::MEASURED_BOOT, { 150, VM::measured_boot } },
            { VM::INTERRUPT_SHADOW, { 150, VM::interrupt_shadow } },
            { VM::ICEBP, { 100, VM::icebp } },
            { VM::EIP_OVERFLOW, { 150, VM::eip_overflow } },
            { VM::SINGLE_STEP, { 100, VM::single_step } },
            { VM::TPM, { 45, VM::tpm } },
            { VM::VCPU_SCHEDULING, { 100, VM::vcpu_scheduling } },
            { VM::NVRAM, { 100, VM::nvram } },
            { VM::CPU_HEURISTIC, { 90, VM::cpu_heuristic } },
            { VM::ACPI_SIGNATURE, { 100, VM::acpi_signature } },
            { VM::POWER_CAPABILITIES, { 25, VM::power_capabilities } },
            { VM::GPU_CAPABILITIES, { 20, VM::gpu_capabilities } },
            { VM::MSR, { 100, VM::msr } },
            { VM::VIRTUAL_PROCESSORS, { 100, VM::virtual_processors } },
            { VM::WINE, { 150, VM::wine } },
            { VM::DBVM, { 150, VM::dbvm } },
            { VM::UD, { 100, VM::ud } },
            { VM::DRIVERS, { 50, VM::drivers } },
            { VM::HANDLES, { 100, VM::device_handles } },
            { VM::KERNEL_OBJECTS, { 100, VM::kernel_objects } },
            { VM::EMULATION, { 100, VM::emulation } },
            { VM::DLL, { 50, VM::dll } },
            { VM::DISPLAY, { 25, VM::display } },
            { VM::VIRTUAL_REGISTRY, { 100, VM::virtual_registry } },
            { VM::MUTEX, { 100, VM::mutex } },
            { VM::VPC_INVALID, { 75, VM::vpc_invalid } },
            { VM::VMWARE_STR, { 35, VM::vmware_str } },
            { VM::GAMARUE, { 30, VM::gamarue } },
            { VM::CUCKOO, { 30, VM::cuckoo } },
        #endif

        #if (VMAWARE_LINUX || VMAWARE_WINDOWS)
            { VM::FIRMWARE, { 100, VM::firmware } },
            { VM::DISK, { 150, VM::disk } },
            { VM::DEVICES, { 95, VM::devices } },
            { VM::SYSTEM_REGISTERS, { 50, VM::system_registers } },
            { VM::BOOT_LOGO, { 90, VM::boot_logo } },
            { VM::AZURE, { 30, VM::azure } },
        #endif

        #if (VMAWARE_LINUX)
            { VM::SMBIOS_VM_BIT, { 50, VM::smbios_vm_bit } },
            { VM::KMSG, { 5, VM::kmsg } },
            { VM::CVENDOR, { 65, VM::chassis_vendor } },
            { VM::QEMU_FW_CFG, { 70, VM::qemu_fw_cfg } },
            { VM::SYSTEMD, { 35, VM::systemd_virt } },
            { VM::CTYPE, { 20, VM::chassis_type } },
            { VM::DOCKERENV, { 100, VM::dockerenv } },
            { VM::DMIDECODE, { 55, VM::dmidecode } },
            { VM::DMESG, { 55, VM::dmesg } },
            { VM::HWMON, { 35, VM::hwmon } },
            { VM::LINUX_USER_HOST, { 10, VM::linux_user_host } },
            { VM::QEMU_VIRTUAL_DMI, { 40, VM::qemu_virtual_dmi } },
            { VM::QEMU_USB, { 20, VM::qemu_usb } },
            { VM::HYPERVISOR_DIR, { 20, VM::hypervisor_dir } },
            { VM::UML_CPU, { 80, VM::uml_cpu } },
            { VM::VBOX_MODULE, { 15, VM::vbox_module } },
            { VM::SYSINFO_PROC, { 15, VM::sysinfo_proc } },
            { VM::DMI_SCAN, { 50, VM::dmi_scan } },
            { VM::PODMAN_FILE, { 5, VM::podman_file } },
            { VM::WSL_PROC, { 30, VM::wsl_proc_subdir } },
            { VM::MAC, { 20, VM::mac_address_check } },
            { VM::CONTAINER_PID, { 75, VM::container_proc_id } },
            { VM::BLUESTACKS_FOLDERS, { 5, VM::bluestacks } },
            { VM::AMD_SEV_MSR, { 50, VM::amd_sev_msr } },
            { VM::TEMPERATURE, { 20, VM::temperature } },
            { VM::CGROUP, { 70, VM::cgroup } },
            { VM::PROCESSES, { 40, VM::processes } },
            { VM::MMIO, { 150, VM::mmio } },
        #endif    

        #if (VMAWARE_LINUX || VMAWARE_APPLE)
            { VM::THREAD_COUNT, { 35, VM::thread_count } },
        #endif

        #if (VMAWARE_APPLE)
            { VM::MAC_MEMSIZE, { 15, VM::hw_memsize } },
            { VM::MAC_IOKIT, { 100, VM::io_kit } },
            { VM::MAC_SIP, { 100, VM::mac_sip } },
            { VM::IOREG_GREP, { 100, VM::ioreg_grep } },
            { VM::HWMODEL, { 100, VM::hwmodel } },
            { VM::MAC_SYS, { 100, VM::mac_sys } },
        #endif

            { VM::TIMER, { 45, VM::timer } },
            { VM::VMID, { 100, VM::vmid } },
            { VM::CPU_BRAND, { 95, VM::cpu_brand } },
            { VM::CPUID_SIGNATURE, { 95, VM::cpuid_signature } },
            { VM::HYPERVISOR_STR, { 150, VM::hypervisor_str } },
            { VM::HYPERVISOR_BIT, { 150, VM::hypervisor_bit } },
            { VM::BOCHS_CPU, { 100, VM::bochs_cpu } },
            { VM::KGT_SIGNATURE, { 80, VM::intel_kgt_signature } }
        };

        for (const auto& entry : entries) {
            if (static_cast<size_t>(entry.id) < tbl.size()) {
                tbl.at(entry.id) = entry.tech;
            }
        }
        return tbl;
    }();
    return table;
}

#endif /* VMAWARE_HEADER */
