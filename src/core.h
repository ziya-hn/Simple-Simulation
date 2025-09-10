#pragma once
#include <raylib.h>
#include <windows.h>
//
#include <cstdlib>
#include <iostream>
#include <cmath>
//#include <random>
#include <chrono>
//#include <thread>
#include <string>
//#include <string_view>
#include <vector>
#include <cstring>
//#include <type_traits>
//#include <cassert>
#include <map>

// I paste this file every time i start a new project btw


void SETUP();
void UPDATE();
void RENDER();  // no more using this to share loop variables across updating and drawing code
void CLEAN();

#define  DRAWER()   BeginDrawing(); ClearBackground(win_clr);

# define  log   std::cerr << 
# define  Module namespace
# define foreach for
# define lambda auto

//  expression --> stringifyed type of expression
#define typeof(_expr)  decltype(_expr)
#define ttos(_expr)  type_name<decltype(_expr)>()
#define strType(_typen)   type_name<_typen>()


#define stringify(x) #x
#define merge(a, b) a##b

// type-safe Macro for converting anything to std::string (ngl chatgpt wrote it)
#define tostr(x) ([](auto&& val) -> std::string {             \
    using T = std::decay_t<decltype(val)>;                    \
    if constexpr (std::is_same_v<T, char>)                   \
        return std::string(1, val);                           \
    else                                                      \
        return std::to_string(val);                           \
})(x)


#define  is_null(_ch_or_int)   ((_ch_or_int) == 0)


#define is_default_param(_struct_obj_name_to_store) \
struct _struct_obj_name_to_store##_t {}; \
inline constexpr _struct_obj_name_to_store##_t _struct_obj_name_to_store {}; \



// Type Aliases

using int8 = int8_t;
using int16 = int16_t;
using int32 = int32_t;
using int64 = int64_t;
using int128 = __int128_t;

// CHARACTER
using uchar = unsigned char;
using zchar = unsigned char;

// UNSIGNED
using uint8 = unsigned int8;
using uint16 = unsigned int16;
using uint = unsigned int;
using uint32 = unsigned int;  // =uint
using uint64 = unsigned long long;
using uint128 = __uint128_t;

// FLOATS
using f16 = _Float16;
using f32 = float;
using f = double;
using f64 = double;  // =f
using fpn = double;  // =f
using f128 = __float128;

// Containters
using std::string;
using strview = std::string_view;
template<typename T> using initlist = std::initializer_list<T>;

// Pointers
//using std::unique_ptr;
//using std::make_unique;
//using std::shared_ptr;
//using std::make_shared;


// Chrono
//using namespace std::chrono;
//using Clock = std::chrono::high_resolution_clock;
//using seconds = std::chrono::seconds;
//using milliseconds = std::chrono::milliseconds;
//using timepoint = std::chrono::_V2::system_clock::time_point;

using Vec2 = Vector2;
using Rect = Rectangle;


namespace concepts
{
    template <typename T>
    concept is_number = (
        // float 16, 32, 64, 128
        std::is_same_v<T, f16> || std::is_same_v<T, f32>
        || std::is_same_v<T, f64> || std::is_same_v<T, f128>

        || std::is_same_v<T, float>
        || std::is_same_v<T, double>
        || std::is_same_v<T, long double>

        // int 8, 16, 32, 64, 128
        || std::is_same_v<T, int8> || std::is_same_v<T, int16>
        || std::is_same_v<T, int32> || std::is_same_v<T, int64>
        || std::is_same_v<T, int128>

        // uint 8, 16, 32, 64, 128
        || std::is_same_v<T, uint8> || std::is_same_v<T, uint16>
        || std::is_same_v<T, uint32> || std::is_same_v<T, uint64>
        || std::is_same_v<T, uint128> ||


        // signed type combinations

        std::is_same_v<T, signed char>  ||
        std::is_same_v<T, short>        ||
        std::is_same_v<T, int>          ||
        std::is_same_v<T, long>         ||
        std::is_same_v<T, long long>    ||

        // unsigned type combinations
        std::is_same_v<T, unsigned char>     ||
        std::is_same_v<T, unsigned short>    ||
        std::is_same_v<T, unsigned int>      ||
        std::is_same_v<T, unsigned long>     ||
        std::is_same_v<T, unsigned long long>
    );

    template <typename C>
    concept is_char = (
        std::is_same_v<C, char> || std::is_same_v<C, uchar>
    );

    template <typename CWC>
    concept char_or_wchar = (
        std::is_same_v<CWC, char> || std::is_same_v<CWC, uchar>
        || std::is_same_v<CWC, wchar_t>
    );

    template <typename Str>
    concept is_String = (
        std::is_same_v<Str, string> || std::is_same_v<Str, strview>
    );

};


#define $__clear_console__()\
{\
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);\
        CONSOLE_SCREEN_BUFFER_INFO csbi;\
        DWORD written;\
        DWORD cells;\
        if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return 0;\
        cells = csbi.dwSize.X * csbi.dwSize.Y;\
        FillConsoleOutputCharacter(hOut, ' ', cells, {0, 0}, &written);\
        (void)FillConsoleOutputAttribute(hOut, csbi.wAttributes, cells, {0, 0}, &written);\
        SetConsoleCursorPosition(handle, COORD) \
};
    /*     * PERFORMANT -  CONSOLE - CLEANER - WITH - WINDOWS - API *     */
//


#define MERGE(a, b) a##b
#define MERGE2(a, b) MERGE(a, b)
#define MERGE3(a, b, c) MERGE2(MERGE2(a, b), c)

// Call statement once in a function with static + lambdas
#define Call_Once(statement) \
    static bool MERGE3(__call_once__, __COUNTER__, MERGE2(__line, __LINE__)) = [](){ \
        statement; \
        return true; \
    }()
//

#define func auto
#define ret(typename) ->typename
#define pub public:

#define forceInln(fn_name, x, y)([]()constexpr{if constexpr(noexcept(fn_name(x, y)))\
    return fn_name(x, y);else static_assert(false, "Unsafe \"INSERT\"");})()
\





template <typename T>
constexpr std::string_view type_name() {
    std::string_view p;

#ifdef __clang__
    p = __PRETTY_FUNCTION__;  // T = type]
#elif defined(__GNUC__)
    p = __PRETTY_FUNCTION__;  // T = type; string_view = ...
#elif defined(_MSC_VER)
    p = __FUNCSIG__;
#else
    return "Unsupported compiler";
#endif

    auto start = p.find("T = ") + 4;
    auto end = p.find_first_of("];", start); // ends at ] or ;
    return p.substr(start, end - start).data();
}


//  expression --> stringifyed type of expression
#define typeof(_expr)  decltype(_expr)
#define typetostr(_expr)  type_name<decltype(_expr)>()
#define strtotype(_typen)   type_name<_typen>()


#define stringify(x)  #x
#define merge3(x, y, z) merge(merge(x, y), z)
#define merge4(v, x, y, z) merge(merge3(v, x, y), z)
#define merge5(w, v, x, y, z) merge(merge4(w, v, x, y), z)
#define merge6(u, w, v, x, y, z) merge(merge3(u, w, v), merge3(x, y, z))




#define start_loop(_labelname, _cond, _assign, _statements_) \
    do { \
        if (_cond) goto _labelname; \
        _labelname: \
        _assign; \
        _statements_ \
        if (_cond) goto _labelname; \
    } while(0)

#define end_loop(_labelname) start_loop(_labelname, 0, VOID(0);, VOID(0);)



inline constexpr f64 operator"" _ms(const uint64 s) {
    return s / 1000u;
}

/* F.P. SUFFIX */
inline constexpr float fp(const uint128 x) {
    return (float)x;
}

/* SQUARE ^2 */
inline constexpr uint128 operator"" _2(const uint64 x) {
    return x*x;
}

/* CUBE ^3 */
inline constexpr uint128 operator"" _3(const uint64 x) {
    return x*x*x;
}

/* Sqrt √ */
inline float operator"" _sq(unsigned long long x) {
    return sqrt(static_cast<float>(x));
}



#if defined(_WIN32)
#include <conio.h>
#else
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#endif

struct Console
{

    // Cross-platform init for non-blocking console
    static void InitNoneBlocking() {
    #if !defined(_WIN32)
        termios newt;
        tcgetattr(STDIN_FILENO, &newt);
        newt.c_lflag &= ~(ICANON | ECHO); // Disable line buffering & echo
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    #endif
    }

    // Cross-platform key check
    static bool hasChar() {
    #if defined(_WIN32)
        return _kbhit();
    #else
        timeval tv = {0, 0};
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv);
        return FD_ISSET(STDIN_FILENO, &fds);
    #endif
    }

    // Cross-platform char read
    static char readChar() {
    #if defined(_WIN32)
        return _getch();
    #else
        char c;
        read(STDIN_FILENO, &c, 1);
        return c;
    #endif
    }

    // Reads a C-string without blocking
    static const char* readString() {
        static std::string buffer;

        while (hasChar()) {
            char c = readChar();

            if (c == '\n' || c == '\r') {
                static char out[256];
                strncpy(out, buffer.c_str(), sizeof(out));
                out[sizeof(out)-1] = '\0';
                buffer.clear();
                return out;
            }                   
            else if ((c == '\b' || c == 127) && !buffer.empty()) {
                buffer.pop_back();
            }            
            else {
                buffer.push_back(c);
            }
        }

        return nullptr;
    }

};



