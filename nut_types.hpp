#pragma once

#ifdef _MSC_VER
# define NUT_PLATFORM_WINDOWS
#else
# define NUT_PLATFORM_LINUX
#endif

#include <cstdint>
#include <exception>
#include <stdexcept>
#include <optional>
#include <ranges>
#include <span>
#include <vector>
#include <string>
#include <array>

#ifdef NUT_PLATFORM_WINDOWS
# include <windows.h>
# include <strsafe.h>
#elif NUT_PLATFORM_LINUX
# include <errno.h>
# include <sys/types.h>
# include <sys/eventfd.h>
# include <sys/random.h> // getrandom
# include <pthread.h>
# include <poll.h>
# include <inttypes.h>
# include <unistd.h> // sleep
# include <time.h> // clock
#endif

#ifdef NUT_CUSTOM_INCLUDE
# include NUT_CUSTOM_INCLUDE
#endif

#define NUT_CONFIG_WANT_THREAD_NAMING

namespace nut {

  template <typename Range, typename T>
  concept ContiguousRangeOf = ( std::ranges::contiguous_range<Range> && std::same_as<std::ranges::range_value_t<Range>, T> );

  template <typename T>
  concept Utf8StringLike = requires( T t ) {
    { t.c_str() } -> std::same_as<const char*>;
  };

  template <typename T>
  concept WideStringLike = requires( T t ) {
    { t.c_str() } -> std::same_as<const wchar_t*>;
  };

  using RuntimeError = std::runtime_error;

  using std::size_t;

  using std::array;
  using std::optional;
  using std::span;
  using std::string_view;
  using std::wstring_view;

  using NativeThreadHandle = HANDLE;

  // intrinsic byte order swap for uint32
  inline uint32_t boswap32( uint32_t x )
  {
#if defined( __clang__ ) || defined( __GNUC__ )
    return __builtin_bswap32( x );
#else
    return _byteswap_ulong( x );
#endif
  }

  // intrinsic byte order swap for uint64
  inline uint64_t boswap64( uint64_t x )
  {
#if defined( __clang__ ) || defined( __GNUC__ )
    return __builtin_bswap64( x );
#else
    return _byteswap_uint64( x );
#endif
  }

#ifdef NUT_STRING_TYPE
  using string = NUT_STRING_TYPE;
#else
  using std::string;
#endif

#ifdef NUT_VECTOR_TYPE
  template <typename T>
  using vector = NUT_VECTOR_TYPE<T>;
#else
  using std::vector;
#endif

#ifdef NUT_WSTRING_TYPE
  using wstring = NUT_WSTRING_TYPE;
#else
  using std::wstring;
#endif

#define NUT_RUNTIME_EXCEPT( rsn ) throw nut::RuntimeError( rsn )

}
