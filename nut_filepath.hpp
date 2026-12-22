#pragma once

#include "nut_types.hpp"
#include "nut_platform_strings.hpp"

namespace nut {

  class Filepath {
  private:
    std::filesystem::path internal_;
  public:
    Filepath() = default;

    Filepath( const std::filesystem::path& other )
    {
      static_assert( std::is_same_v<std::filesystem::path::string_type, std::wstring> );
      internal_ = other;
    }

    template <typename T>
      requires WideStringLike<T>
    Filepath( T source )
    {
      static_assert( std::is_same_v<std::filesystem::path::string_type, std::wstring> );
      std::replace( source.begin(), source.end(), L'/', L'\\' );
      internal_ = std::filesystem::path( source );
    }

    Filepath( const wchar_t* source ): Filepath( wstring( source ) )
    {
    }

    template <typename T>
      requires Utf8StringLike<T>
    Filepath( const T& source ): Filepath( platform::utf8ToWide( source ) )
    {
    }

    bool operator < ( const Filepath& rhs ) const
    {
      return ( internal_ < rhs.internal_ );
    }

    Filepath( HANDLE file )
    {
      DWORD ret = MAX_PATH + 1;
      vector<wchar_t> buffer;
      while ( ret > buffer.size() )
      {
        buffer.resize( static_cast<size_t>( ret ), L'\0' );
        ret = GetFinalPathNameByHandleW(
          file, buffer.data(), static_cast<DWORD>( buffer.size() ), FILE_NAME_NORMALIZED | VOLUME_NAME_DOS );
        if ( !ret )
          NUT_RUNTIME_EXCEPT( "GetFinalPathNameByHandleW failed" );
      }
      internal_ = std::filesystem::path( buffer.data() );
    }

    static Filepath normalizeFrom( const wstring& path_, const wstring& directory_ )
    {
      Filepath absolute;
      Filepath path( path_ );
      if ( path.isAbsolute() )
        absolute = path;
      else if ( !directory_.empty() && directory_[directory_.size() - 1] != L'\\' )
        absolute = Filepath( directory_ + L'\\' + path_ );
      else
        absolute = Filepath( directory_ + path_ );
      absolute.canonicalize();
      return absolute;
    }

    static Filepath normalizeFrom( const Filepath& path, const Filepath& directory )
    {
      return normalizeFrom( path.wide(), directory.wide() );
    }

    Filepath& operator /= ( const Filepath& rhs )
    {
      internal_ /= rhs.internal_;
      return *this;
    }

    Filepath& operator += ( const Filepath& rhs )
    {
      internal_ += rhs.internal_;
      return *this;
    }

    Filepath operator + ( const Filepath& rhs )
    {
      Filepath cpy( internal_ );
      cpy += rhs;
      return cpy;
    }

    Filepath operator / ( const Filepath& rhs )
    {
      Filepath cpy( internal_ );
      cpy /= rhs;
      return cpy;
    }

    inline void append( const Filepath& rhs )
    {
      internal_ /= rhs.internal_;
    }

    inline void concat( const Filepath& rhs )
    {
      internal_ += rhs.internal_;
    }

    inline wstring wide() const
    {
      return wstring( internal_.wstring().c_str() );
    }

    inline string utf8() const
    {
      return nut::platform::wideToUtf8( wide() );
    }

    inline void canonicalize()
    {
      internal_ = std::filesystem::weakly_canonical( internal_ );
    }

    inline Filepath canonical() const
    {
      return std::filesystem::weakly_canonical( internal_ );
    }

    inline bool isRelative() const
    {
      return internal_.is_relative();
    }

    inline bool isAbsolute() const
    {
      return internal_.is_absolute();
    }

    inline bool empty() const
    {
      return internal_.empty();
    }

    inline std::filesystem::path internal() const
    {
      return internal_;
    }

    inline bool hasFilename() const
    {
      return internal_.has_filename();
    }

    inline Filepath filename() const
    {
      if ( !hasFilename() )
        return {};
      return internal_.filename();
    }

    inline void replaceFilename( const string& replacement )
    {
      internal_.replace_filename( replacement );
    }

    inline void replaceFilename( const wstring& replacement )
    {
      internal_.replace_filename( replacement );
    }

    inline bool hasExtension() const
    {
      return internal_.has_extension();
    }

    inline Filepath extension() const
    {
      if ( !hasExtension() )
        return {};
      return internal_.extension();
    }

    inline void replaceExtension( const string& replacement )
    {
      internal_.replace_extension( replacement );
    }

    inline void replaceExtension( const wstring& replacement )
    {
      internal_.replace_extension( replacement );
    }

    inline bool hasDirectory() const
    {
      return internal_.has_parent_path();
    }

    inline Filepath directory() const
    {
      if ( !internal_.has_parent_path() )
        NUT_RUNTIME_EXCEPT( "Path has no directory" );

      return internal_.parent_path();
    }
  };

}