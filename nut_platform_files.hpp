#pragma once

#include "nut_types.hpp"
#include "nut_platform_strings.hpp"
#include "nut_filepath.hpp"

namespace nut {

  namespace platform {

    inline Filepath getCurrentDirectory()
    {
      array<wchar_t, MAX_PATH> currentDirectory { 0 };
      if ( !GetCurrentDirectoryW( MAX_PATH, currentDirectory.data() ) )
        NUT_RUNTIME_EXCEPT( "GetCurrentDirectoryW failed" );
      return { currentDirectory.data() };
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

    //! \class FileWriter
    //! Simple native file writer.
    class FileWriter {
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
          NUT_RUNTIME_EXCEPT( "Failed to open file for writing" );

        if ( append )
          SetFilePointer( file_, 0, nullptr, FILE_END );
#elif NUT_PLATFORM_LINUX
        file_ = fopen( filename, append ? "a" : "w" );

        if ( !file_  )
          NUT_RUNTIME_EXCEPT( "Failed to open file for writing" );
#endif
      }
      void write( const void* buffer, uint32_t length )
      {
#ifdef NUT_PLATFORM_WINDOWS
        DWORD written = 0;
        auto ret = WriteFile( file_, buffer, length, &written, nullptr );
        if ( !ret || written != length )
          NUT_RUNTIME_EXCEPT( "Failed to write file" );
#elif NUT_PLATFORM_LINUX
        if ( fwrite( buffer, 1, length, file_ ) < static_cast<size_t>( length ) )
          NUT_RUNTIME_EXCEPT( "Failed to write file" );
#endif
      }
      ~FileWriter()
      {
#ifdef NUT_PLATFORM_WINDOWS
        if ( file_ != INVALID_HANDLE_VALUE )
          CloseHandle( file_ );
#elif NUT_PLATFORM_LINUX
        if ( file_ )
          fclose( file_ );
#endif
      }
    };

  }

}
