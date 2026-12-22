#pragma once

#include "nut_types.hpp"

namespace nut {

  namespace platform {

    //! UTF-8 to wide string conversion.
    inline wstring utf8ToWide( string_view in ) noexcept
    {
      int length = MultiByteToWideChar( CP_UTF8, 0, in.data(), static_cast<int>( in.length() ), nullptr, 0 );
      if ( length < 1 )
        return {};

      wstring out( 0, static_cast<size_t>( length ) );
      MultiByteToWideChar( CP_UTF8, 0, in.data(), static_cast<int>( in.length() ), out.data(), length );
      return out;
    }

    //! Wide string to UTF-8 conversion.
    inline string wideToUtf8( wstring_view in ) noexcept
    {
      int length = WideCharToMultiByte( CP_UTF8, 0, in.data(), static_cast<int>( in.length() ), nullptr, 0, nullptr, FALSE );
      if ( length < 1 )
        return {};

      string out( 0, static_cast<size_t>( length ) );
      WideCharToMultiByte( CP_UTF8, 0, in.data(), static_cast<int>( in.length() ), out.data(), length, nullptr, FALSE );
      return out;
    }

  }

}