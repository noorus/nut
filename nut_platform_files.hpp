#pragma once

#include "nut_types.hpp"
#include "nut_platform_strings.hpp"
#include "nut_filepath.hpp"

namespace nut {

  namespace platform {

    inline Filepath getCurrentDirectory()
    {
      array<wchar_t, MAX_PATH> curdir { 0 };
      if ( !GetCurrentDirectoryW( MAX_PATH, curdir.data() ) )
        NUT_RUNTIME_EXCEPT( "GetCurrentDirectoryW failed" );
      return { curdir.data() };
    }

    inline void setCurrentDirectory( const Filepath& path )
    {
      SetCurrentDirectoryW( path.canonical().wide().c_str() );
    }

    inline bool fileExists( const Filepath& path )
    {
      DWORD attributes = GetFileAttributesW( path.canonical().wide().c_str() );
      return ( attributes != INVALID_FILE_ATTRIBUTES && !( attributes & FILE_ATTRIBUTE_DIRECTORY ) );
    }

    inline bool moveFile( const Filepath& from, const Filepath& to )
    {
      return ( MoveFileW( from.canonical().wide().c_str(), to.canonical().wide().c_str() ) ? true : false );
    }

    inline bool deleteFile( const Filepath& path )
    {
      return ( DeleteFileW( path.canonical().wide().c_str() ) ? true : false );
    }

    enum FileSeek
    {
      FileSeek_Beginning,
      FileSeek_Current,
      FileSeek_End
    };

    //! \class FileReader
    //! Simple native file reader.
    class FileReader {
    protected:
      HANDLE file_ = INVALID_HANDLE_VALUE;
      uint64_t size_ = 0;
    public:
      FileReader( const char* filename )
      {
        auto widefilename = utf8ToWide( filename );

        file_ = CreateFileW( widefilename.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
          FILE_ATTRIBUTE_NORMAL, nullptr );

        if ( file_ == INVALID_HANDLE_VALUE )
        {
          auto msg = string( "Failed to open file for reading: " ) + filename;
          NUT_RUNTIME_EXCEPT( msg.c_str() );
        }

        DWORD sizeHigh = 0;
        DWORD sizeLow = GetFileSize( file_, &sizeHigh );

        size_ = ( (uint64_t)sizeHigh << 32 | sizeLow );

        SetFilePointer( file_, 0, nullptr, FILE_BEGIN );
      }

      void read( void* out, uint32_t length )
      {
        DWORD read = 0;
        if ( ReadFile( file_, out, length, &read, nullptr ) != TRUE || read < length )
          NUT_RUNTIME_EXCEPT( "File read failed or length mismatch" );
      }

      inline uint64_t size() const
      {
        return size_;
      }

      uint32_t seek( FileSeek direction, int32_t distance )
      {
        auto dir = ( direction == FileSeek_Beginning ? FILE_BEGIN
                     : direction == FileSeek_Current ? FILE_CURRENT
                                                     : FILE_END );
        auto ret = SetFilePointer( file_, distance, nullptr, dir );
        if ( ret == INVALID_SET_FILE_POINTER )
          NUT_RUNTIME_EXCEPT( "SetFilePointer failed" );
        return ret;
      }

      uint32_t tell() const
      {
        auto ptr = static_cast<uint32_t>( SetFilePointer( file_, 0, nullptr, FILE_CURRENT ) );
        if ( ptr == INVALID_SET_FILE_POINTER )
          NUT_RUNTIME_EXCEPT( "SetFilePointer failed" );
        return ptr;
      }

      ~FileReader()
      {
        if ( file_ != INVALID_HANDLE_VALUE )
          CloseHandle( file_ );
      }
    };

    //! \class FileWriter
    //! Simple native file writer.
    class FileWriter {
    private:
      FileWriter( const FileWriter& ) = delete;
      FileWriter& operator=( const FileWriter& ) = delete;
    protected:
#ifdef NUT_PLATFORM_WINDOWS
      HANDLE file_ = INVALID_HANDLE_VALUE;
#elif NUT_PLATFORM_LINUX
      FILE* file_ = nullptr;
#endif
    public:
      FileWriter( const char* filename, bool append = false )
      {
#ifdef NUT_PLATFORM_WINDOWS
        auto widefilename = utf8ToWide( filename );

        file_ = CreateFileW( widefilename.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
          append ? OPEN_ALWAYS : CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr );

        if ( file_ == INVALID_HANDLE_VALUE )
        {
          auto msg = string( "Failed to open file for writing: " ) + filename;
          NUT_RUNTIME_EXCEPT( msg.c_str() );
        }

        if ( append )
          SetFilePointer( file_, 0, nullptr, FILE_END );
#elif NUT_PLATFORM_LINUX
        file_ = fopen( filename, append ? "a" : "w" );

        if ( !file_  )
          NUT_RUNTIME_EXCEPT( "Failed to open file for writing" );
#endif
      }

      FileWriter( FileWriter&& other ) noexcept : file_( other.file_ )
      {
#ifdef NUT_PLATFORM_WINDOWS
        other.file_ = INVALID_HANDLE_VALUE;
#elif NUT_PLATFORM_LINUX
        other.file_ = nullptr;
#endif
      }

      FileWriter& operator=( FileWriter&& other ) noexcept
      {
        if ( this != &other )
        {
#ifdef NUT_PLATFORM_WINDOWS
          if ( file_ != INVALID_HANDLE_VALUE )
            CloseHandle( file_ );
          file_ = other.file_;
          other.file_ = INVALID_HANDLE_VALUE;
#elif NUT_PLATFORM_LINUX
          if ( file_ )
            fclose( file_ );
          file_ = other.file_;
          other.file_ = nullptr;
#endif
        }
        return *this;
      }

      ~FileWriter() noexcept
      {
#ifdef NUT_PLATFORM_WINDOWS
        if ( file_ != INVALID_HANDLE_VALUE )
          CloseHandle( file_ );
#elif NUT_PLATFORM_LINUX
        if ( file_ )
          fclose( file_ );
#endif
      }

      bool write( const void* buffer, uint32_t length, bool throwIfFailure = true )
      {
#ifdef NUT_PLATFORM_WINDOWS
        DWORD written = 0;
        auto ret = WriteFile( file_, buffer, length, &written, nullptr );
        if ( !ret || written != length )
#elif NUT_PLATFORM_LINUX
        if ( fwrite( buffer, 1, length, file_ ) < static_cast<size_t>( length ) )
#endif
        {
          if ( throwIfFailure )
            NUT_RUNTIME_EXCEPT( "Failed to write file" );
          return false;
        }
        return true;
      }
    };

  }

}
