#pragma once

/*!
** @mainpage ゲームグラフィックス特論の宿題用補助プログラム openFrameworks 版
**

Copyright (c) 2020 Kohe Tokoi. All Rights Reserved.

Permission is hereby granted, free of charge,  to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction,  including without limitation the rights
to use, copy,  modify, merge,  publish, distribute,  sublicense,  and/or sell
copies or substantial portions of the Software.

The above  copyright notice  and this permission notice  shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE  IS PROVIDED "AS IS",  WITHOUT WARRANTY OF ANY KIND,  EXPRESS OR
IMPLIED,  INCLUDING  BUT  NOT LIMITED  TO THE WARRANTIES  OF MERCHANTABILITY,
FITNESS  FOR  A PARTICULAR PURPOSE  AND NONINFRINGEMENT.  IN  NO EVENT  SHALL
KOHE TOKOI  BE LIABLE FOR ANY CLAIM,  DAMAGES OR OTHER LIABILITY,  WHETHER IN
AN ACTION  OF CONTRACT,  TORT  OR  OTHERWISE,  ARISING  FROM,  OUT OF  OR  IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

**
** @file gg.h
** @author Kohe Tokoi
** @date 9/15/2020
**
*/

#include "ofMain.h"
#include <glm/gtx/quaternion.hpp>

// Windows (Visual Studio) 用の設定
#if defined(_MSC_VER) && defined(_DEBUG) && !defined(DEBUG)
#  define DEBUG
#endif

namespace gg
{
  ///
  /// OpenGL のエラーチェックの本体
  ///
  /// OpenGL の API を呼び出し直後に実行すればエラーのあるときにメッセージを表示する.
  ///
  /// @param name エラー発生時に標準エラー出力に出力する文字列, nullptr なら何も出力しない.
  /// @param line エラー発生時に標準エラー出力に出力する数値, 0 なら何も出力しない.
  ///
  extern void _ggError(const char* name = nullptr, unsigned int line = 0);

  ///
  /// OpenGL のエラーチェック
  ///
  /// OpenGL のエラーの発生を検知したときにソースファイル名と行番号を表示する.
  ///
  /// - このマクロを置いた場所（より前）で OpenGL のエラーが発生していた時に, このマクロを置いたソースファイル名と行番号を出力する.
  /// - リリースビルドでは無視される.
  ///
  /// @def ggError()
  ///
#if defined(DEBUG)
#  define ggError() gg::_ggError(__FILE__, __LINE__)
#else
#  define ggError()
#endif

  ///
  /// FBO のエラーチェックの本体
  ///
  /// FBO の API を呼び出し直後に実行すればエラーのあるときにメッセージを表示する.
  ///
  /// @param name エラー発生時に標準エラー出力に出力する文字列, nullptr なら何も出力しない.
  /// @param line エラー発生時に標準エラー出力に出力する数値, 0 なら何も出力しない.
  ///
  extern void _ggFBOError(const char* name = nullptr, unsigned int line = 0);

  ///
  /// FBO のエラーチェック
  ///
  /// FBO のエラーの発生を検知したときにソースファイル名と行番号を表示する.
  ///
  /// - このマクロを置いた場所（より前）で FBO のエラーが発生していた時に, このマクロを置いたソースファイル名と行番号を出力する.
  /// - リリースビルドでは無視される.
  ///
  /// @def ggFBOError()
  ///
#if defined(DEBUG)
#  define ggFBOError() gg::_ggFBOError(__FILE__, __LINE__)
#else
#  define ggFBOError()
#endif

  ///
  /// シェーダのソースプログラムの文字列を読み込んでプログラムオブジェクトを作成
  ///
  /// @param vsrc バーテックスシェーダのソースプログラムの文字列.
  /// @param fsrc フラグメントシェーダのソースプログラムの文字列 (nullptr なら不使用).
  /// @param gsrc ジオメトリシェーダのソースプログラムの文字列 (nullptr なら不使用).
  /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
  /// @param varyings フィードバックする varying 変数のリスト (nullptr なら不使用).
  /// @param vtext バーテックスシェーダのコンパイル時のメッセージに追加する文字列.
  /// @param ftext フラグメントシェーダのコンパイル時のメッセージに追加する文字列.
  /// @param gtext ジオメトリシェーダのコンパイル時のメッセージに追加する文字列.
  /// @return プログラムオブジェクトのプログラム名 (作成できなければ 0).
  ///
  extern GLuint ggCreateShader(const char* vsrc, const char* fsrc = nullptr, const char* gsrc = nullptr,
    GLint nvarying = 0, const char* const varyings[] = nullptr,
    const char* vtext = "vertex shader",
    const char* ftext = "fragment shader",
    const char* gtext = "geometry shader");

  ///
  /// シェーダのソースファイルを読み込んでプログラムオブジェクトを作成
  ///
  /// @param vert バーテックスシェーダのソースファイル名.
  /// @param frag フラグメントシェーダのソースファイル名 (nullptr なら不使用).
  /// @param geom ジオメトリシェーダのソースファイル名 (nullptr なら不使用).
  /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
  /// @param varyings フィードバックする varying 変数のリスト (nullptr なら不使用).
  /// @return プログラムオブジェクトのプログラム名 (作成できなければ 0).
  ///
  extern GLuint ggLoadShader(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
    GLint nvarying = 0, const char* const varyings[] = nullptr);

#if !defined(__APPLE__)
  ///
  /// コンピュートシェーダのソースプログラムの文字列を読み込んでプログラムオブジェクトを作成
  ///
  /// @param csrc コンピュートシェーダのソースプログラムの文字列.
  /// @param ctext コンピュートシェーダのコンパイル時のメッセージに追加する文字列.
  /// @return プログラムオブジェクトのプログラム名 (作成できなければ 0).
  ///
  extern GLuint ggCreateComputeShader(const char* csrc,
    const char* ctext = "compute shader");

  ///
  /// コンピュートシェーダのソースファイルを読み込んでプログラムオブジェクトを作成
  ///
  /// @param comp コンピュートシェーダのソースファイル名.
  /// @returnプログラムオブジェクトのプログラム名 (作成できなければ 0).
  ///
  extern GLuint ggLoadComputeShader(const char* comp);
#endif

  ///
  /// 頂点配列オブジェクト
  ///
  class GgVertexArray
  {
    // 頂点配列オブジェクト名
    const GLuint vao;

  public:

    ///
    /// コンストラクタ
    /// 
    GgVertexArray()
      : vao{ [] { GLuint vao; glGenVertexArrays(1, &vao); return vao; } () }
    {
      glBindVertexArray(vao);
    }

    ///
    /// デストラクタ
    ///
    virtual ~GgVertexArray()
    {
      glBindVertexArray(0);
      glDeleteVertexArrays(1, &vao);
    }

    // コピーコンストラクタは使用禁止
    GgVertexArray(const GgVertexArray& o) = delete;

    // 代入演算子は使用禁止
    GgVertexArray& operator=(const GgVertexArray& o) = delete;

    ///
    /// 頂点配列オブジェクト名の取り出し
    /// 
    /// @return 頂点配列オブジェクト名.
    /// 
    GLuint get() const
    {
      return vao;
    }

    ///
    /// 頂点配列オブジェクトの結合
    /// 
    void bind() const
    {
      glBindVertexArray(vao);
    }

    ///
    /// 頂点配列オブジェクトの結語の解除
    /// 
    void unbind() const
    {
      glBindVertexArray(0);
    }
  };

  ///
  /// バッファオブジェクト
  ///
  /// @param T バッファオブジェクトに格納する一つのデータのデータ型,
  ///
  template <typename T>
  class GgBuffer
  {
    // バッファオブジェクト名
    const GLuint bo;

    // ターゲット
    const GLenum target;

    // バッファオブジェクトのデータの間隔
    const GLsizei stride;

    // データの数
    const GLsizei count;

  public:

    ///
    /// コンストラクタ
    ///
    /// @param target バッファオブジェクトのターゲット.
    /// @param data データの先頭のポインタ (nullptr ならデータを転送しない).
    /// @param count データの数.
    /// @param stride データの間隔.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    ///
    GgBuffer(GLenum target, const T* data, GLsizei stride, GLsizei count, GLenum usage)
      : bo{ [] { GLuint bo; glGenBuffers(1, &bo); return bo; } () }
      , target{ target }, stride{ stride }, count{ count }
    {
      // バッファオブジェクトのメモリを確保してデータを転送する
      glBindBuffer(target, bo);
      glBufferData(target, static_cast<GLsizeiptr>(stride) * static_cast<GLsizeiptr>(count), data, usage);
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgBuffer()
    {
      // バッファオブジェクトを削除する
      glBindBuffer(target, 0);
      glDeleteBuffers(1, &bo);
    }

    // コピーコンストラクタは使用禁止
    GgBuffer(const GgBuffer& o) = delete;

    // 代入演算子は使用禁止
    GgBuffer& operator=(const GgBuffer& o) = delete;

    ///
    /// バッファオブジェクト名の取り出し
    /// 
    /// @return このバッファオブジェクト名.
    /// 
    GLuint get() const
    {
      return bo;
    }

    ///
    /// バッファオブジェクトのターゲットの取り出し
    /// 
    /// @return このバッファオブジェクトのターゲット.
    /// 
    GLuint getTarget() const
    {
      return target;
    }

    ///
    /// バッファオブジェクトのデータの間隔の取り出し
    /// 
    /// @return このバッファオブジェクトのデータの間隔.
    /// 
    GLsizeiptr getStride() const
    {
      return static_cast<GLsizeiptr>(stride);
    }

    ///
    /// バッファオブジェクトが保持する頂点数の取り出し
    /// 
    /// @return このバッファオブジェクトが保持する頂点数.
    /// 
    GLsizei getCount() const
    {
      return count;
    }

    ///
    /// バッファオブジェクトの結合
    /// 
    void bind() const
    {
      glBindBuffer(target, bo);
    }

    ///
    /// バッファオブジェクトの結合の解除
    /// 
    void unbind() const
    {
      glBindBuffer(target, 0);
    }

    ///
    /// バッファオブジェクトのメモリへのマップ
    ///
    /// @param access マップしたメモリへのアクセス方法.
    /// @return マップしたメモリの先頭のポインタ.
    /// 
    void* map(GLenum access = GL_WRITE_ONLY) const
    {
      glBindBuffer(target, bo);
      return glMapBuffer(target, access);
    }

    ///
    /// 指定した範囲のバッファオブジェクトのメモリへのマップ
    /// 
    /// @param first マップする範囲のバッファオブジェクトの先頭からの位置.
    /// @param map_count マップするデータの数 (0 ならバッファオブジェクト全体).
    /// @param access マップした範囲へのアクセス方法を指定するフラグの組み合わせ.
    /// @return マップしたメモリの先頭のポインタ.
    /// 
    void* map(GLint first, GLsizei map_count, GLbitfield access = GL_MAP_WRITE_BIT) const
    {
      // map_count が 0 なら全データをマップする
      if (map_count == 0) map_count = count;
      if (first + map_count > count) map_count = count - first;

      glBindBuffer(target, bo);
      return glMapBufferRange(target, stride * first, stride * map_count, access);
    }

    ///
    /// メモリにマップしたバッファオブジェクトのアンマップ
    /// 
    void unmap() const
    {
      glUnmapBuffer(target);
    }

    ///
    /// バッファオブジェクトへのデータの転送
    /// 
    /// @param data 転送するデータの先頭のポインタ.
    /// @param first 転送先のバッファオブジェクトの先頭の要素番号.
    /// @param data_count 転送するデータの数 (0 ならバッファオブジェクト全体).
    /// 
    void load(const T* data, GLint first, GLsizei data_count) const
    {
      // send_count が 0 なら全データを転送する
      if (data_count == 0) data_count = count;
      if (first + data_count > count) data_count = count - first;

      // データを既存のバッファオブジェクトに転送する
      glBindBuffer(target, bo);
      glBufferSubData(target, stride * first, stride * data_count, data);
    }

    ///
    /// バッファオブジェクトからのデータの取り出し
    /// 
    /// @param data 抽出先の領域の先頭のポインタ.
    /// @param first 抽出元のバッファオブジェクトの取り出すデータの領域の先頭の要素番号.
    /// @param data_count 抽出するデータの数 (0 ならバッファオブジェクト全体).
    /// 
    void read(T* data, GLint first, GLsizei data_count) const
    {
      // read_count が 0 なら全データを抽出する
      if (data_count == 0) data_count = count;
      if (first + data_count > count) data_count = count - first;

      // データをバッファオブジェクトから抽出する
      glBindBuffer(target, bo);
      glGetBufferSubData(target, stride * first, stride * data_count, data);
    }

    ///
    /// バッファオブジェクト間のデータの複写
    /// 
    /// @param src_buffer 複写元のバッファオブジェクト名.
    /// @param src_first 複写元 (src_buffer) の先頭のデータの位置.
    /// @param dst_first 複写先 (getBuffer()) の先頭のデータの位置.
    /// @param copy_count 複写するデータの数 (0 ならバッファオブジェクト全体).
    /// 
    void copy(GLuint src_buffer, GLint src_first = 0, GLint dst_first = 0, GLsizei copy_count = 0) const
    {
      // copy_count が 0 なら全データを複写する
      if (copy_count == 0) copy_count = count;
      if (src_first + copy_count > count) copy_count = count - src_first;
      if (dst_first + copy_count > count) copy_count = count - dst_first;

      glBindBuffer(GL_COPY_READ_BUFFER, src_buffer);
      glBindBuffer(GL_COPY_WRITE_BUFFER, bo);
      glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
        stride * src_first, stride * dst_first, stride * copy_count);
      glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
      glBindBuffer(GL_COPY_READ_BUFFER, 0);
    }
  };

  ///
  /// ユニフォームバッファオブジェクト
  ///
  /// ユニフォーム変数を格納するバッファオブジェクトの基底クラス.
  ///
  /// @param T バッファオブジェクトに格納する一つのデータのデータ型,
  ///
  template <typename T>
  class GgUniformBuffer
  {
    // ユニフォームバッファオブジェクト
    std::shared_ptr<GgBuffer<T>> uniform;

    // ユニフォームバッファのデータの間隔
    GLsizeiptr getBufferStride() const
    {
      // 使用している GPU のバッファアライメントを調べる
      GLint bufferAlignment;
      glGetIntegerv(GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &bufferAlignment);

      // このユニフォームバッファ上のデータの間隔を求める
      return (((sizeof(T) - 1) / bufferAlignment) + 1) * bufferAlignment;
    }

  public:

    ///
    /// コンストラクタ
    ///
    GgUniformBuffer<T>()
    {
    }

    ///
    /// ユニフォームバッファオブジェクトのブロックごとにデータを転送するコンストラクタ
    /// 
    /// @param data データが格納されている領域の先頭のポインタ (nullptr ならデータを転送しない).
    /// @param count データの数.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    GgUniformBuffer<T>(const T* data, GLsizei count, GLenum usage = GL_STATIC_DRAW)
    {
      load(data, count, usage);
    }

    ///
    /// ユニフォームバッファオブジェクトの全ブロックに同じデータを格納するコンストラクタ
    /// 
    /// @param data 格納するデータ.
    /// @param count 格納する数.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    GgUniformBuffer<T>(const T& data, GLsizei count, GLenum usage = GL_STATIC_DRAW)
    {
      load(data, count, usage);
    }

    ///
    /// デストラクタ.
    /// 
    virtual ~GgUniformBuffer<T>()
    {
    }

    ///
    /// ユニフォームバッファオブジェクト名の取り出し
    /// 
    /// @return このユニフォームバッファオブジェクト名.
    /// 
    GLuint get() const
    {
      return uniform->get();
    }

    ///
    /// ユニフォームバッファオブジェクトのアライメントを考慮したデータの間隔の取り出し
    /// 
    /// @return このユニフォームバッファオブジェクトのデータの間隔.
    /// 
    GLsizeiptr getStride() const
    {
      return  uniform->getStride();
    }

    ///
    /// データ数の取り出し
    /// 
    /// @return このユニフォームバッファオブジェクトのデータの数.
    /// 
    GLsizei getCount() const
    {
      return uniform->getCount();
    }

    ///
    /// ユニフォームバッファオブジェクトの結合
    /// 
    void bind() const
    {
      uniform->bind();
    }

    ///
    /// ユニフォームバッファオブジェクトの結合の解除
    /// 
    void unbind() const
    {
      uniform->unbind();
    }

    ///
    /// ユニフォームバッファオブジェクトのメモリへのマップ
    /// 
    /// @return マップしたメモリの先頭のポインタ.
    /// 
    void* map() const
    {
      return uniform->map();
    }

    ///
    /// ユニフォームバッファオブジェクトの指定した範囲のメモリへのマップ
    /// 
    /// @param first マップする範囲のバッファオブジェクトの先頭からの位置.
    /// @param count マップするデータの数 (0 ならバッファオブジェクト全体).
    /// @return マップしたメモリの先頭のポインタ.
    /// 
    void* map(GLint first, GLsizei count) const
    {
      return uniform->map(first, count);
    }

    ///
    /// メモリにマップしたバッファオブジェクトのアンマップ
    /// 
    void unmap() const
    {
      uniform->unmap();
    }

    ///
    /// ユニフォームバッファオブジェクトの指定した範囲のブロックの同じメンバに異なるデータを転送
    /// 
    /// @param data データが格納されている領域の先頭のポインタ.
    /// @param first 格納先のバッファオブジェクトのブロックの先頭の番号.
    /// @param count 格納するデータの数.
    /// @param offset 格納先のメンバのブロックの先頭からのバイトオフセット.
    /// @param size 格納するデータの一個あたりのバイト数.
    /// @param stride 格納するデータの間隔.
    /// 
    void send(const GLvoid* data, GLint first = 0, GLsizei count = 0,
      GLint offset = 0, GLsizei size = sizeof(T), GLsizei stride = sizeof(T)) const
    {
      // count が 0 なら全ブロックにデータを転送する
      if (count == 0) count = getCount();
      if (first + count > getCount()) count = getCount() - first;

      // 転送元のデータの先頭
      const char* source(reinterpret_cast<const char*>(data));

      // ブロックの間隔
      const GLsizeiptr bufferStride(getBufferStride());

      // first 番目のブロックから count 個の各ブロックの先頭から offset バイトの位置にデータを転送する
      bind();
      for (GLsizei i = 0; i < count; ++i)
      {
        glBufferSubData(GL_UNIFORM_BUFFER, bufferStride * (first + i) + offset, size, source + stride * i);
      }
    }

    ///
    /// バインドされているユニフォームバッファオブジェクトの指定した範囲のブロックの同じメンバに同じデータを転送
    /// 
    /// @param data 格納するデータ.
    /// @param first 格納先のバッファオブジェクトのブロックの先頭の番号.
    /// @param count 格納するデータの数.
    /// @param offset 格納先のメンバのブロックの先頭からのバイトオフセット.
    /// @param size 格納するデータの一個あたりのバイト数.
    /// 
    void fill(const GLvoid* data, GLint first = 0, GLsizei count = 0,
      GLint offset = 0, GLsizei size = sizeof(T)) const
    {
      send(data, first, count, offset, size, 0);
    }

    ///
    /// バインドされているユニフォームバッファオブジェクトの指定した範囲のブロックからのデータの読み込み
    /// 
    /// @param data 抽出先の領域の先頭のポインタ.
    /// @param first 抽出元のユニフォームバッファオブジェクトのブロックの先頭の番号.
    /// @param count 抽出するデータの数 (0 ならユニフォームバッファオブジェクト全体).
    /// @param offset 抽出元のユニフォームバッファオブジェクトのメンバのブロックの先頭からのバイトオフセット.
    /// @param size 抽出するデータの一個あたりのバイト数.
    /// @param stride 格納するデータの間隔.
    /// 
    void read(GLvoid* data, GLint first = 0, GLsizei count = 0,
      GLint offset = 0, GLsizei size = sizeof(T), GLsizei stride = sizeof(T)) const
    {
      // count が 0 なら全データを転送する
      if (count == 0) count = getCount();
      if (first + count > getCount()) count = getCount() - first;

      // 抽出先のデータの先頭
      char* const destination(reinterpret_cast<char*>(data));

      // ブロックの間隔
      const GLsizeiptr bufferStride(getBufferStride());

      // データをユニフォームバッファオブジェクトから抽出する
      bind();
      for (GLsizei i = 0; i < count; ++i)
      {
        glGetBufferSubData(GL_UNIFORM_BUFFER, bufferStride * (first + i) + offset, size, destination + stride * i);
      }
    }

    ///
    /// ユニフォームバッファオブジェクトを確保して各ブロックにデータ転送
    /// 
    /// @param data データが格納されている領域の先頭のポインタ (nullptr ならデータを転送しない).
    /// @param count データの数.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    void load(const T* data, GLsizei count, GLenum usage = GL_STATIC_DRAW)
    {
      // ユニフォームバッファオブジェクトを確保する
      uniform.reset(new GgBuffer<T>(GL_UNIFORM_BUFFER, nullptr, getBufferStride(), count, usage));

      // 確保したユニフォームバッファオブジェクトにデータを転送する
      if (data) send(data, 0, count);
    }

    ///
    /// ユニフォームバッファオブジェクトを確保して全てのブロックに同じデータを格納
    /// 
    /// @param data 格納するデータ.
    /// @param count 格納する数.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    void load(const T& data, GLsizei count, GLenum usage = GL_STATIC_DRAW)
    {
      // ユニフォームバッファオブジェクトを確保する
      uniform.reset(new GgBuffer<T>(GL_UNIFORM_BUFFER, nullptr, getBufferStride(), count, usage));

      // 確保したユニフォームバッファオブジェクトにデータを転送する
      fill(&data, 0, count);
    }

    ///
    /// ユニフォームバッファオブジェクト間のデータの複写
    /// 
    /// @param src_buffer 複写元のバッファオブジェクト名.
    /// @param src_first 複写元 (buffer) の先頭のデータの位置.
    /// @param dst_first 複写先 (getBuffer()) の先頭のデータの位置.
    /// @param count 複写するデータの数 (0 ならバッファオブジェクト全体).
    /// 
    void copy(GLuint src_buffer, GLint src_first = 0, GLint dst_first = 0, GLsizei count = 0) const
    {
      // count が 0 なら全データを複写する
      if (count == 0) count = getCount();
      if (src_first + count > getCount()) count = getCount() - src_first;
      if (dst_first + count > getCount()) count = getCount() - dst_first;

      // データの間隔
      const GLsizeiptr bufferStride(getBufferStride());

      // ユニフォームバッファオブジェクトではブロックごとに転送する
      glBindBuffer(GL_COPY_READ_BUFFER, src_buffer);
      glBindBuffer(GL_COPY_WRITE_BUFFER, get());
      for (GLsizei i = 0; i < count; ++i)
      {
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER,
          bufferStride * (src_first + i), bufferStride * (dst_first + i), sizeof(T));
      }
      glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
      glBindBuffer(GL_COPY_READ_BUFFER, 0);
    }
  };

  ///
  /// 形状データの基底クラス
  ///
  /// - 形状データのクラスはこのクラスを派生して作る.
  /// - 基本図形の種類と頂点配列オブジェクトを保持する.
  /// 
  class GgShape
  {
    // 頂点配列オブジェクト
    std::shared_ptr<GgVertexArray> vertexArray;

  public:

    ///
    /// コンストラクタ
    ///
    GgShape()
      : vertexArray{ new GgVertexArray }
    {
    }

    ///
    /// デストラクタ
    ///
    virtual ~GgShape()
    {
    }

    ///
    /// 頂点配列オブジェクトクラス (GgVertexArray) のインスタンスの参照の取り出し
    /// 
    /// @return 頂点配列オブジェクトクラス (GgVertexArray) のインスタンスの参照.
    /// 
    const std::shared_ptr<GgVertexArray>& getVertexArray() const
    {
      return vertexArray;
    }

    ///
    /// 頂点配列オブジェクトの取り出し
    ///
    GLuint getVertexArrayObject() const
    {
      return vertexArray->get();
    }

    ///
    /// 図形の描画
    ///
    /// - 派生クラスでこの手続きをオーバーライドする.
    /// 
    /// @param first 描画する最初のアイテム.
    /// @param count 描画するアイテムの数, 0 なら全部のアイテムを描画する.
    /// 
    virtual void draw(GLint first = 0, GLsizei count = 0) const
    {
      vertexArray->bind();
    }
  };

  ///
  /// 頂点配列
  ///
  /// @param T 頂点属性のデータ型.
  ///
  template <typename T>
  class GgArrays
    : public GgShape
  {
    // 頂点バッファオブジェクト
    std::shared_ptr<GgBuffer<T>> vertexBuffer;

    // 図形の種類
    GLenum mode;

  public:

    ///
    /// コンストラクタ
    /// 
    GgArrays(GLenum mode = GL_POINTS)
      : mode{ mode }
    {
    }

    ///
    /// コンストラクタ
    /// 
    /// @param vertex この図形の頂点属性データの配列 (nullptr ならデータを転送しない).
    /// @param vertex_count 頂点数.
    /// @param mode 描画する基本図形の種類.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    GgArrays(const T* vertex, GLsizei vertex_count, GLenum mode = GL_POINTS, GLenum usage = GL_STATIC_DRAW)
    {
      load(vertex, vertex_count, mode, usage);
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgArrays()
    {
    }

    ///
    /// 基本図形の種類の取り出し
    /// 
    /// @return この頂点配列オブジェクトの基本図形の種類.
    /// 
    GLenum getMode() const
    {
      return mode;
    }

    ///
    /// 基本図形の種類の設定
    ///
    /// @param mode 基本図形の種類.
    ///
    void setMode(GLenum mode)
    {
      this->mode = mode;
    }

    ///
    /// 頂点属性の頂点バッファオブジェクトクラスのインスタンスの参照の取り出し
    /// 
    /// @return この図形の頂点属性の頂点バッファオブジェクトクラスのインスタンスの参照.
    /// 
    const std::shared_ptr<GgBuffer<T>>& getVertexBuffer() const
    {
      return vertexBuffer;
    }

    ///
    /// 頂点属性の頂点バッファオブジェクト名の取り出し
    ///
    /// @return この図形の頂点属性の頂点バッファオブジェクト名.
    ///
    GLuint getVertexBufferObject() const
    {
      return vertexBuffer->get();
    }

    ///
    /// 頂点数の取り出し
    /// 
    /// @return この図形の頂点数.
    /// 
    GLsizei getVertexCount() const
    {
      return vertexBuffer->getCount();
    }

    ///
    /// 頂点バッファオブジェクトへの頂点属性データの転送
    /// 
    /// @param vertex 転送元の頂点属性データの先頭のポインタ.
    /// @param first 転送先の頂点バッファオブジェクトの先頭の要素番号.
    /// @param vertex_count 転送する頂点の位置データの数 (0 なら頂点バッファオブジェクト全体).
    /// 
    void send(const T* vertex, GLint first = 0, GLsizei vertex_count = 0) const
    {
      vertexBuffer->send(vertex, first, vertex_count);
    }

    ///
    /// 頂点バッファオブジェクトからの頂点属性データの取り出し
    /// 
    /// @param vertex 転送先の頂点属性データの領域の先頭のポインタ.
    /// @param first 転送元の頂点バッファオブジェクトの先頭の要素番号.
    /// @param vertex_count 転送する頂点の位置データの数 (0 なら頂点バッファオブジェクト全体).
    /// 
    void read(T* vertex, GLint first = 0, GLsizei vertex_count = 0) const
    {
      vertexBuffer->read(vertex, first, vertex_count);
    }

    ///
    /// 頂点バッファオブジェクトの確保と頂点属性データの格納
    /// 
    /// @param vertex 格納する頂点属性データの先頭のポインタ.
    /// @param vertex_count 頂点のデータの数 (頂点数).
    /// @param mode 基本図形の種類.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    void load(const T* vertex, GLsizei vertex_count, GLenum mode = GL_POINTS, GLenum usage = GL_STATIC_DRAW)
    {
      // 描画する基本図形を指定する
      this->mode = mode;

      // 頂点バッファオブジェクトを作成する
      vertexBuffer.reset(new GgBuffer<T>(GL_ARRAY_BUFFER, vertex, sizeof(T), vertex_count, usage));
    }

    ///
    /// 頂点配列の描画
    /// 
    /// 
    /// @param first 描画を開始する最初の頂点の番号.
    /// @param count 描画する点の数, 0 なら全部の頂点を描く.
    /// 
    virtual void draw(GLint first = 0, GLsizei count = 0) const
    {
      // 頂点配列オブジェクトを指定する
      GgShape::draw(first, count);

      // 図形を描画する
      if (count <= 0) count = getVertexCount() - first;
      glDrawArrays(mode, first, count);
    }
  };

  ///
  /// インデックス付き頂点配列
  /// 
  /// @param T 頂点属性のデータ型.
  ///
  template <typename T>
  class GgElements
    : public GgArrays<T>
  {
    // インデックスを格納する頂点バッファオブジェクト
    std::shared_ptr<GgBuffer<GLuint>> indexBuffer;

  public:

    ///
    /// コンストラクタ
    /// 
    /// @param mode 描画する基本図形の種類
    /// 
    GgElements(GLenum mode = GL_TRIANGLES)
      : GgArrays<T>{ mode }
    {}

    ///
    /// コンストラクタ
    /// 
    /// @param vertex この図形の頂点属性の配列 (nullptr ならデータを転送しない).
    /// @param vertex_count 頂点数.
    /// @param index この図形の頂点インデックスの配列 (nullptr ならデータを転送しない).
    /// @param index_count 頂点インデックス数.
    /// @param mode 描画する基本図形の種類.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    GgElements(const T* vertex, GLsizei vertex_count, const GLuint* index, GLsizei index_count,
      GLenum mode = GL_TRIANGLES, GLenum usage = GL_STATIC_DRAW)
      : GgArrays<T>{ mode }
    {
      load(vertex, vertex_count, index, index_count, usage);
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgElements()
    {
    }

    ///
    /// 頂点インデックスの頂点バッファオブジェクトクラスのインスタンスの参照の取り出し
    /// 
    /// @return この図形の頂点インデックスの頂点バッファオブジェクトクラスのインスタンスの参照.
    /// 
    const std::shared_ptr<GgBuffer<GLuint>>& getIndexBuffer() const
    {
      return indexBuffer;
    }

    ///
    /// 頂点インデックスの頂点バッファオブジェクト名の取り出し
    ///
    /// @return この図形の頂点インデックスの頂点バッファオブジェクト名.
    ///
    GLuint getIndexBufferObject() const
    {
      return indexBuffer->get();
    }

    ///
    /// インデックス数の取り出し
    /// 
    /// @param この図形のインデックス数.
    /// 
    GLsizei getIndexCount() const
    {
      return indexBuffer->getCount();
    }

    ///
    /// 頂点バッファオブジェクトへの頂点属性データと頂点インデックスデータの転送
    /// 
    /// @param vertex 頂点属性データの先頭のポインタ.
    /// @param vertex_first 頂点属性の転送先のバッファオブジェクトの先頭の要素番号.
    /// @param vertex_count 頂点のデータの数 (頂点数).
    /// @param index 頂点インデックスデータの先頭のポインタ.
    /// @param index_first インデックスの転送先のバッファオブジェクトの先頭の要素番号.
    /// @param index_count インデックス数.
    /// 
    void send(const T* vertex, GLuint vertex_first, GLsizei vertex_count,
      const GLuint* index = nullptr, GLuint index_first = 0, GLsizei index_count = 0) const
    {
      GgArrays<T>::send(vertex, vertex_first, vertex_count);
      if (index != nullptr && index_count > 0) indexBuffer->load(index, index_first, index_count);
    }

    ///
    /// 頂点バッファオブジェクトの確保と頂点属性データと頂点インデックスデータの格納
    /// 
    /// @param vertex 頂点属性データの先頭のポインタ.
    /// @param vertex_count 頂点属性データの数 (頂点数).
    /// @param index 頂点インデックスデータの先頭のポインタ.
    /// @param index_count 頂点インデックスの数.
    /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
    /// 
    void load(const T* vertex, GLsizei vertex_count, const GLuint* index, GLsizei index_count,
      GLenum usage = GL_STATIC_DRAW)
    {
      // インデックスの頂点バッファオブジェクトを作成する
      indexBuffer.reset(new GgBuffer<GLuint>(GL_ELEMENT_ARRAY_BUFFER, index, sizeof(GLuint), index_count, usage));

      // 頂点バッファオブジェクトを作成する
      GgArrays<T>::load(vertex, vertex_count, usage);
    }

    ///
    /// インデックスを使った描画
    /// 
    /// @param first 描画を開始する最初の頂点番号.
    /// @param count 描画する頂点数, 0 なら全部の頂点を描く.
    /// 
    virtual void draw(GLint first = 0, GLsizei count = 0) const
    {
      // 頂点配列オブジェクトを指定する
      GgShape::draw(first, count);

      // 図形を描画する
      if (count <= 0) count = getIndexCount() - first;
      glDrawElements(getMode(), count, GL_UNSIGNED_INT, static_cast<GLuint*>(0) + first);
    }
  };


  ///
  /// シェーダのプログラムオブジェクト
  ///
  class GgShader
  {
    // プログラム名
    const GLuint program;

  public:

    ///
    /// コンストラクタ
    /// 
    /// @param vert バーテックスシェーダのソースファイル名.
    /// @param frag フラグメントシェーダのソースファイル名 (0 なら不使用).
    /// @param geom ジオメトリシェーダのソースファイル名 (0 なら不使用).
    /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
    /// @param varyings フィードバックする varying 変数のリスト.
    /// 
    GgShader(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
      int nvarying = 0, const char** varyings = nullptr)
      : program{ ggLoadShader(vert, frag, geom, nvarying, varyings) }
    {
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgShader()
    {
      // 参照しているオブジェクトが一つだけならシェーダを削除する
      glUseProgram(0);
      glDeleteProgram(program);
    }

    // コピーコンストラクタは使用禁止
    GgShader(const GgShader& o) = delete;

    // 代入演算子は使用禁止
    GgShader& operator=(const GgShader& o) = delete;

    ///
    /// シェーダプログラムの使用開始
    /// 
    void use() const
    {
      glUseProgram(program);
    }

    ///
    /// シェーダプログラムの使用終了
    /// 
    void unuse() const
    {
      glUseProgram(0);
    }

    ///
    /// シェーダのプログラムオブジェクト名の取得
    /// 
    /// @return シェーダのプログラムオブジェクト名.
    /// 
    GLuint get() const
    {
      return program;
    }
  };

  ///
  /// 点のシェーダ
  ///
  class GgPointShader
  {
    // シェーダー
    std::shared_ptr<GgShader> shader;

    // 投影変換行列の uniform 変数の場所
    GLint mpLoc;

    // モデルビュー変換行列の uniform 変数の場所
    GLint mvLoc;

  public:

    ///
    /// コンストラクタ
    /// 
    GgPointShader()
      : mpLoc{ -1 }, mvLoc{ -1 }
    {
    }

    ///
    /// コンストラクタ
    /// 
    /// @param vert バーテックスシェーダのソースファイル名.
    /// @param frag フラグメントシェーダのソースファイル名 (0 なら不使用).
    /// @param geom ジオメトリシェーダのソースファイル名 (0 なら不使用).
    /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
    /// @param varyings フィードバックする varying 変数のリスト.
    /// 
    GgPointShader(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
      GLint nvarying = 0, const char** varyings = nullptr)
    {
      load(vert, frag, geom, nvarying, varyings);
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgPointShader()
    {
    }

    ///
    /// ソースファイルの読み込んでプログラムオブジェクト作成
    ///
    /// @param vert バーテックスシェーダのソースファイル名.
    /// @param frag フラグメントシェーダのソースファイル名 (0 なら不使用).
    /// @param geom ジオメトリシェーダのソースファイル名 (0 なら不使用).
    /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
    /// @param varyings フィードバックする varying 変数のリスト.
    /// 
    void load(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
      GLint nvarying = 0, const char** varyings = nullptr)
    {
      // シェーダを作成する
      shader.reset(new GgShader(vert, frag, geom, nvarying, varyings));

      // プログラム名を取り出す
      const GLuint program(get());

      // 変換行列の uniform 変数の場所
      mpLoc = glGetUniformLocation(program, "mp");
      mvLoc = glGetUniformLocation(program, "mv");
    }

    ///
    /// 投影変換行列の設定
    /// 
    /// @param mp GLfloat 型の 16 要素の配列変数に格納された投影変換行列.
    /// 
    void loadProjectionMatrix(const GLfloat* mp) const
    {
      glUniformMatrix4fv(mpLoc, 1, GL_FALSE, mp);
    }

    ///
    /// 投影変換行列の設定
    /// 
    /// @param mp glm::mat4 型の投影変換行列.
    /// 
    void loadProjectionMatrix(const glm::mat4& mp) const
    {
      loadProjectionMatrix(glm::value_ptr(mp));
    }

    ///
    /// モデルビュー変換行列の設定
    /// 
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// 
    void loadModelviewMatrix(const GLfloat* mv) const
    {
      glUniformMatrix4fv(mvLoc, 1, GL_FALSE, mv);
    }

    ///
    /// モデルビュー変換行列の設定
    /// 
    /// @param mv glm::mat4 型のモデルビュー変換行列.
    /// 
    void loadModelviewMatrix(const glm::mat4& mv) const
    {
      loadModelviewMatrix(glm::value_ptr(mv));
    }

    ///
    /// 投影変換行列とモデルビュー変換行列の設定
    /// 
    /// @param mp GLfloat 型の 16 要素の配列変数に格納された投影変換行列.
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// 
    void loadMatrix(const GLfloat* mp, const GLfloat* mv) const
    {
      loadProjectionMatrix(mp);
      loadModelviewMatrix(mv);
    }

    ///
    /// 投影変換行列とモデルビュー変換行列の設定する
    /// 
    /// @param mp glm::mat4 型の投影変換行列.
    /// @param mv glm::mat4 型のモデルビュー変換行列.
    /// 
    void loadMatrix(const glm::mat4& mp, const glm::mat4& mv) const
    {
      loadMatrix(glm::value_ptr(mp), glm::value_ptr(mv));
    }

    ///
    /// シェーダプログラムの使用開始
    /// 
    void use() const
    {
      shader->use();
    }

    ///
    /// シェーダプログラムの使用終了
    /// 
    void unuse() const
    {
      shader->unuse();
    }

    ///
    /// シェーダのプログラム名の取得
    /// @return シェーダのプログラム名.
    GLuint get() const
    {
      return shader->get();
    }
  };

  ///
  /// 単純な陰影付けを行うシェーダ
  ///
  class GgSimpleShader
    : public GgPointShader
  {
    // 材質データの uniform block のインデックス
    GLint materialIndex;

    // 光源データの uniform block のインデックス
    GLint lightIndex;

    // モデルビュー変換の法線変換行列の uniform 変数の場所
    GLint mnLoc;

    // 法線の変換行列の算出
    void normalMatrix(const GLfloat* mv, GLfloat* mn) const
    {
      mn[0] = mv[5] * mv[10] - mv[6] * mv[9];
      mn[1] = mv[6] * mv[8] - mv[4] * mv[10];
      mn[2] = mv[4] * mv[9] - mv[5] * mv[8];
      mn[4] = mv[9] * mv[2] - mv[10] * mv[1];
      mn[5] = mv[10] * mv[0] - mv[8] * mv[2];
      mn[6] = mv[8] * mv[1] - mv[9] * mv[0];
      mn[8] = mv[1] * mv[6] - mv[2] * mv[5];
      mn[9] = mv[2] * mv[4] - mv[0] * mv[6];
      mn[10] = mv[0] * mv[5] - mv[1] * mv[4];

      mn[3] = mn[7] = mn[11] = mn[12] = mn[13] = mn[14] = 0.0f;
      mn[15] = 1.0f;
    }

    // 光源と材質の uniform buffer object の結合ポイント.
    enum BindingPoints
    {
      LightBindingPoint = 0,
      MaterialBindingPoint
    };

  public:

    ///
    /// コンストラクタ
    /// 
    GgSimpleShader()
      : lightIndex{ 0 }, materialIndex{ 1 }, mnLoc{ -1 }
    {
    }

    ///
    /// コンストラクタ
    /// 
    /// @param vert バーテックスシェーダのソースファイル名.
    /// @param frag フラグメントシェーダのソースファイル名 (0 なら不使用).
    /// @param geom ジオメトリシェーダのソースファイル名 (0 なら不使用).
    /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
    /// @param varyings フィードバックする varying 変数のリスト.
    /// 
    GgSimpleShader(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
      GLint nvarying = 0, const char** varyings = nullptr)
    {
      load(vert, frag, geom, nvarying, varyings);
    }

    ///
    /// デストラクタ
    /// 
    virtual ~GgSimpleShader()
    {
    }

    ///
    /// ソースファイルの読み込んでプログラムオブジェクト作成
    ///
    /// @param vert バーテックスシェーダのソースファイル名.
    /// @param frag フラグメントシェーダのソースファイル名 (0 なら不使用).
    /// @param geom ジオメトリシェーダのソースファイル名 (0 なら不使用).
    /// @param nvarying フィードバックする varying 変数の数 (0 なら不使用).
    /// @param varyings フィードバックする varying 変数のリスト.
    /// 
    void load(const char* vert, const char* frag = nullptr, const char* geom = nullptr,
      GLint nvarying = 0, const char** varyings = nullptr)
    {
      // シェーダを作成する
      GgPointShader::load(vert, frag, geom, nvarying, varyings);

      // プログラム名を取り出す
      const GLuint program(get());

      // 変換行列の uniform 変数の場所
      mnLoc = glGetUniformLocation(program, "mn");

      // uniform ブロックの場所
      materialIndex = glGetUniformBlockIndex(get(), "Material");
      lightIndex = glGetUniformBlockIndex(get(), "Light");

      // ユニフォームバッファオブジェクトの結合ポイントの設定
      glUniformBlockBinding(get(), materialIndex, MaterialBindingPoint);
      glUniformBlockBinding(get(), lightIndex, LightBindingPoint);
    }

    ///
    /// モデルビュー変換行列と法線変換行列の設定
    /// 
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// @param mn GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列の法線変換行列.
    /// 
    void loadModelviewMatrix(const GLfloat* mv, const GLfloat* mn) const
    {
      GgPointShader::loadModelviewMatrix(mv);
      glUniformMatrix4fv(mnLoc, 1, GL_FALSE, mn);
    }

    ///
    /// モデルビュー変換行列と法線変換行列の設定
    /// 
    /// @param mv glm::mat4 型のモデルビュー変換行列.
    /// @param mn glm::mat4 型のモデルビュー変換行列の法線変換行列.
    /// 
    void loadModelviewMatrix(const glm::mat4& mv, const glm::mat4& mn) const
    {
      loadModelviewMatrix(glm::value_ptr(mv), glm::value_ptr(mn));
    }

    ///
    /// モデルビュー変換行列とそれから求めた法線変換行列の設定
    /// 
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// 
    void loadModelviewMatrix(const GLfloat* mv) const
    {
      GLfloat mn[16];

      normalMatrix(mv, mn);
      loadModelviewMatrix(mv, mn);
    }

    ///
    /// モデルビュー変換行列とそれから求めた法線変換行列の設定
    /// 
    /// @param mv glm::mat4 型のモデルビュー変換行列.
    /// 
    void loadModelviewMatrix(const glm::mat4& mv) const
    {
      loadModelviewMatrix(glm::value_ptr(mv));
    }

    ///
    /// 投影変換行列とモデルビュー変換行列と法線変換行列の設定
    /// 
    /// @param mp GLfloat 型の 16 要素の配列変数に格納された投影変換行列.
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// @param mn GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列の法線変換行列.
    /// 
    void loadMatrix(const GLfloat* mp, const GLfloat* mv, const GLfloat* mn) const
    {
      GgPointShader::loadMatrix(mp, mv);
      glUniformMatrix4fv(mnLoc, 1, GL_FALSE, mn);
    }

    ///
    /// 投影変換行列とモデルビュー変換行列と法線変換行列の設定
    /// 
    /// @param mp glm::mat4 型の投影変換行列.
    /// @param mv glm::mat4 型のモデルビュー変換行列.
    /// @param mn glm::mat4 型のモデルビュー変換行列の法線変換行列.
    /// 
    void loadMatrix(const glm::mat4& mp, const glm::mat4& mv, const glm::mat4& mn) const
    {
      loadMatrix(glm::value_ptr(mp), glm::value_ptr(mv), glm::value_ptr(mn));
    }

    ///
    /// 投影変換行列とモデルビュー変換行列とモデルビュー変換行列から求めた法線変換行列を設定
    /// 
    /// @param mp GLfloat 型の 16 要素の配列変数に格納された投影変換行列.
    /// @param mv GLfloat 型の 16 要素の配列変数に格納されたモデルビュー変換行列.
    /// 
    void loadMatrix(const GLfloat* mp, const GLfloat* mv) const
    {
      GLfloat mn[16];

      normalMatrix(mv, mn);
      loadMatrix(mp, mv, mn);
    }

    ///
    /// 投影変換行列とモデルビュー変換行列とモデルビュー変換行列から求めた法線変換行列を設定
    /// 
    /// @param mp GgMatrix 型の投影変換行列.
    /// @param mv GgMatrix 型のモデルビュー変換行列.
    /// 
    void loadMatrix(const glm::mat4& mp, const glm::mat4& mv) const
    {
      loadMatrix(glm::value_ptr(mp), glm::value_ptr(mv));
    }

    ///
    /// 単純な陰影付けを行うシェーダが参照する光源データ
    ///
    struct Light
    {
      glm::vec4 ambient;    ///< 光源強度の環境光成分.
      glm::vec4 diffuse;    ///< 光源強度の拡散反射光成分.
      glm::vec4 specular;   ///< 光源強度の鏡面反射光成分.
      glm::vec4 position;   ///< 光源の位置.
    };

    ///
    /// 単純な陰影付けを行うシェーダが参照する光源データのユニフォームバッファオブジェクト
    ///
    class LightBuffer
      : public GgUniformBuffer<Light>
    {
    public:

      ///
      /// コンストラクタ
      ///
      LightBuffer()
      {
      }

      ///
      /// 個々の光源に異なるデータを設定するコンストラクタ
      /// 
      /// @param light GgSimpleShader::Light 型の光源データのポインタ.
      /// @param count バッファ中の GgSimpleShader::Light 型の光源データの数.
      /// @param usage バッファの使い方のパターン, glBufferData() の第 4 引数の usage に渡される.
      /// 
      LightBuffer(const Light* light, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        load(light, count, usage);
      }

      ///
      /// 全ての光源に同じデータを設定するコンストラクタ
      /// 
      /// @param light GgSimpleShader::Light 型の光源データ.
      /// @param count バッファ中の GgSimpleShader::Light 型の光源データの数.
      /// @param usage バッファの使い方のパターン, glBufferData() の第 4 引数の usage に渡される.
      /// 
      LightBuffer(const Light& light, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        load(light, count, usage);
      }

      ///
      /// デストラクタ
      /// 
      virtual ~LightBuffer()
      {
      }

      ///
      /// 個々の光源の強度の環境光成分に異なる値を設定
      /// 
      /// @param ambient 光源の強度の環境光成分を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setAmbient(const glm::vec4* ambient, GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Light, ambient));
      }

      ///
      /// 個々の光源の強度の環境光成分に異なる値を設定
      /// 
      /// @param ambient 光源の強度の環境光成分を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setAmbient(const GLfloat(*ambient)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Light, ambient));
      }

      ///
      /// 個々の光源の強度の環境光成分に異なる値を設定
      /// 
      /// @param ambient 光源の強度の環境光成分を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setAmbient(const GLfloat* ambient, GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Light, ambient));
      }

      ///
      /// 全ての光源の強度の環境光成分に同じ値を設定
      ///
      /// @ambient 光源の強度の環境光成分.
      /// @first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @count 値を設定する光源データの数, デフォルトは 1.
      ///
      void setAmbient(const glm::vec4& ambient, GLint first = 0, GLsizei count = 1) const
      {
        fill(&ambient, first, count, offsetof(Light, ambient), sizeof(Light::ambient));
      }

      ///
      /// 全ての光源の強度の環境光成分に同じ値を設定
      /// 
      /// @param r 光源の強度の環境光成分の赤成分.
      /// @param g 光源の強度の環境光成分の緑成分.
      /// @param b 光源の強度の環境光成分の青成分.
      /// @param a 光源の強度の拡散反射光成分の不透明度, デフォルトは 1.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setAmbient(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setAmbient(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の光源の強度の拡散反射光成分に異なる設定
      /// 
      /// @param diffuse 光源の強度の拡散反射光成分を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setDiffuse(const glm::vec4* diffuse, GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Light, diffuse), sizeof(Light::diffuse));
      }

      ///
      /// 個々の光源の強度の拡散反射光成分に異なる設定
      /// 
      /// @param diffuse 光源の強度の拡散反射光成分を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setDiffuse(const GLfloat(*diffuse)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Light, diffuse), sizeof(Light::diffuse));
      }

      ///
      /// 個々の光源の強度の拡散反射光成分に異なる設定
      /// 
      /// @param diffuse 光源の強度の拡散反射光成分を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setDiffuse(const GLfloat* diffuse, GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Light, diffuse), sizeof(Light::diffuse));
      }

      ///
      /// 全ての光源の強度の拡散反射光成分に同じ値を設定
      /// 
      /// @diffuse 光源の強度の拡散反射光成分.
      /// @first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @count 値を設定する光源データの数, デフォルトは 1.
      ///
      void setDiffuse(const glm::vec4& diffuse, GLint first = 0, GLsizei count = 1) const
      {
        fill(&diffuse, first, count, offsetof(Light, diffuse), sizeof(Light::diffuse));
      }

      ///
      /// 全ての光源の強度の拡散反射光成分に同じ値を設定
      /// 
      /// @param r 光源の強度の拡散反射光成分の赤成分.
      /// @param g 光源の強度の拡散反射光成分の緑成分.
      /// @param b 光源の強度の拡散反射光成分の青成分.
      /// @param a 光源の強度の拡散反射光成分の不透明度, デフォルトは 1.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setDiffuse(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setDiffuse(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の光源の強度の鏡面反射光成分に異なる値を設定
      /// 
      /// @param specular 光源の強度の鏡面反射光成分を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setSpecular(const glm::vec4* specular, GLint first = 0, GLsizei count = 1) const
      {
        // first 番目のブロックから count 個の specular 要素に値を設定する
        send(specular, first, count, offsetof(Light, specular), sizeof(Light::specular));
      }

      ///
      /// 個々の光源の強度の鏡面反射光成分に異なる値を設定
      /// 
      /// @param specular 光源の強度の鏡面反射光成分を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setSpecular(const GLfloat(*specular)[4], GLint first = 0, GLsizei count = 1) const
      {
        // first 番目のブロックから count 個の specular 要素に値を設定する
        send(specular, first, count, offsetof(Light, specular), sizeof(Light::specular));
      }

      ///
      /// 個々の光源の強度の鏡面反射光成分に異なる値を設定
      /// 
      /// @param specular 光源の強度の鏡面反射光成分を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setSpecular(const GLfloat* specular, GLint first = 0, GLsizei count = 1) const
      {
        // first 番目のブロックから count 個の specular 要素に値を設定する
        send(specular, first, count, offsetof(Light, specular), sizeof(Light::specular));
      }

      ///
      /// 全ての光源の強度の鏡面反射光成分に同じ値を設定
      /// 
      /// @diffuse 光源の強度の鏡面反射光成分.
      /// @first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @count 値を設定する光源データの数, デフォルトは 1.
      ///
      void setSpecular(const glm::vec4& specular, GLint first = 0, GLsizei count = 1) const
      {
        fill(&specular, first, count, offsetof(Light, specular), sizeof(Light::specular));
      }

      ///
      /// 全ての光源の強度の鏡面反射光成分に同じ値を設定
      /// 
      /// @param r 光源の強度の鏡面反射光成分の赤成分.
      /// @param g 光源の強度の鏡面反射光成分の緑成分.
      /// @param b 光源の強度の鏡面反射光成分の青成分.
      /// @param a 光源の強度の鏡面反射光成分の不透明度, デフォルトは 1.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setSpecular(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setSpecular(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の光源の位置を変えずに異なるデータを設定
      /// 
      /// @param color 光源の特性の GgSimpleShader::Light 構造体の配列, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setColor(const Light* color, GLint first = 0, GLsizei count = 1) const
      {
        send(color, first, count, 0, sizeof(Light) - sizeof(Light::position));
      }

      ///
      /// 全ての光源の位置を変えずに同じデータを設定
      /// 
      /// @param color 光源の特性の GgSimpleShader::Light 構造体.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setColor(const Light& color, GLint first = 0, GLsizei count = 1) const
      {
        fill(&color, first, count, 0, sizeof(Light) - sizeof(Light::position));
      }

      ///
      /// 個々の光源に異なる位置を設定
      /// 
      /// @param position 光源の位置の同次座標を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setPosition(const glm::vec4* position, GLint first = 0, GLsizei count = 1) const
      {
        send(position, first, count, offsetof(Light, position), sizeof(Light::position));
      }

      ///
      /// 個々の光源に異なる位置を設定
      /// 
      /// @param position 光源の位置の同次座標を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setPosition(const GLfloat(*position)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(position, first, count, offsetof(Light, position), sizeof(Light::position));
      }

      ///
      /// 個々の光源に異なる位置を設定
      /// 
      /// @param position 光源の位置の同次座標を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setPosition(const GLfloat* position, GLint first = 0, GLsizei count = 1) const
      {
        send(position, first, count, offsetof(Light, position), sizeof(Light::position));
      }

      ///
      /// 全ての光源に同じ位置を設定
      /// 
      /// @param position 光源の位置の同次座標.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setPosition(const glm::vec4& position, GLint first = 0, GLsizei count = 1) const
      {
        fill(&position, first, count, offsetof(Light, position), sizeof(Light::position));
      }

      ///
      /// 全ての光源に同じ位置を設定
      /// 
      /// @param x 光源の位置の x 座標.
      /// @param y 光源の位置の y 座標.
      /// @param z 光源の位置の z 座標.
      /// @param w 光源の位置の w 座標, デフォルトは 1.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void setPosition(GLfloat x, GLfloat y, GLfloat z, GLfloat w = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setPosition(glm::vec4(x, y, z, w), first, count);
      }

      ///
      /// 個々の光源に異なる色と位置を設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体のポインタ, 複数設定可能.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void set(const Light* light, GLint first = 0, GLsizei count = 1) const
      {
        send(light, first, count);
      }

      ///
      /// 全ての光源に同じ色と位置を設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体.
      /// @param first 値を設定する光源データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// 
      void set(const Light& light, GLint first = 0, GLsizei count = 1) const
      {
        fill(&light, first, count);
      }

      ///
      /// 光源のユニフォームバッファオブジェクトを作成して個々の光源に異なる色と位置を設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体のポインタ, 複数設定可能.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      void load(const Light* light, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        GgUniformBuffer<Light>::load(light, count, usage);
      }

      ///
      /// 光源のユニフォームバッファオブジェクトを作成して全ての光源に同じ色と位置を設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      void load(const Light& light, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        GgUniformBuffer<Light>::load(&light, count, usage);
      }

      ///
      /// 光源の選択
      /// 
      /// @param i 光源データの uniform block のインデックス.
      /// 
      void select(GLint i = 0) const
      {
        // バッファオブジェクトの i 番目のブロックの位置
        const GLintptr offset(static_cast<GLintptr>(getStride()) * i);
        glBindBufferRange(GL_UNIFORM_BUFFER, LightBindingPoint, get(), offset, sizeof(Light));
      }
    };

    ///
    /// 単純な陰影付けを行うシェーダが参照する材質データ
    ///
    struct Material
    {
      glm::vec4 ambient;    ///< 環境光に対する反射係数.
      glm::vec4 diffuse;    ///< 拡散反射係数.
      glm::vec4 specular;   ///< 鏡面反射係数.
      GLfloat shininess;    ///< 輝き係数.
    };

    ///
    /// 単純な陰影付けを行うシェーダが参照する材質データのユニフォームバッファオブジェクト
    ///
    class MaterialBuffer
      : public GgUniformBuffer<Material>
    {
    public:

      ///
      /// コンストラクタ
      ///
      MaterialBuffer()
      {
      }

      ///
      /// 個々の材質データに異なる値を設定するコンストラクタ
      /// 
      /// @param material GgSimpleShader::Material 型の材質データのポインタ.
      /// @param count バッファ中の GgSimpleShader::Material 型の材質データの数.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      MaterialBuffer(const Material* material, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        load(material, count, usage);
      }

      ///
      /// 全ての材質データに同じ値を設定するコンストラクタ
      /// 
      /// @param material GgSimpleShader::Material 型の材質データ.
      /// @param count バッファ中の GgSimpleShader::Material 型の材質データの数.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      MaterialBuffer(const Material& material, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        load(material, count, usage);
      }

      ///
      ///  デストラクタ
      /// 
      virtual ~MaterialBuffer()
      {
      }

      ///
      /// 個々の環境光に対する反射係数に異なる値を設定
      /// 
      /// @param ambient 環境光に対する反射係数を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbient(const glm::vec4* ambient, GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Material, ambient), sizeof(Material::ambient));
      }

      ///
      /// 個々の環境光に対する反射係数に異なる値を設定
      /// 
      /// @param ambient 環境光に対する反射係数を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbient(const GLfloat(*ambient)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Material, ambient), sizeof(Material::ambient));
      }

      ///
      /// 個々の環境光に対する反射係数に異なる値を設定
      /// 
      /// @param ambient 環境光に対する反射係数を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbient(const GLfloat* ambient, GLint first = 0, GLsizei count = 1) const
      {
        send(ambient, first, count, offsetof(Material, ambient), sizeof(Material::ambient));
      }

      ///
      /// 全ての環境光に対する反射係数に同じ値を設定
      /// 
      /// @param ambient 環境光に対する反射係数.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbient(const glm::vec4& ambient, GLint first = 0, GLsizei count = 1) const
      {
        fill(&ambient, first, count, offsetof(Material, ambient), sizeof(Material::ambient));
      }

      ///
      /// 全ての環境光に対する反射係数に同じ値を設定
      /// 
      /// @param r 環境光に対する反射係数の赤成分.
      /// @param g 環境光に対する反射係数の緑成分.
      /// @param b 環境光に対する反射係数の青成分.
      /// @param a 環境光に対する反射係数の不透明度, デフォルトは 1.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbient(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1)
      {
        setAmbient(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の拡散反射係数に異なる値を設定
      /// 
      /// @param diffuse 拡散反射係数を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setDiffuse(const glm::vec4* diffuse, GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Material, diffuse), sizeof(Material::diffuse));
      }

      ///
      /// 個々の拡散反射係数に異なる値を設定
      /// 
      /// @param diffuse 拡散反射係数を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setDiffuse(const GLfloat(*diffuse)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Material, diffuse), sizeof(Material::diffuse));
      }

      ///
      /// 個々の拡散反射係数に異なる値を設定
      /// 
      /// @param diffuse 拡散反射係数を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setDiffuse(const GLfloat* diffuse, GLint first = 0, GLsizei count = 1) const
      {
        send(diffuse, first, count, offsetof(Material, diffuse), sizeof(Material::diffuse));
      }

      ///
      /// 全ての拡散反射係数に同じ値を設定
      /// 
      /// @param difflse 拡散反射係数.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setDiffuse(const glm::vec4& diffuse, GLint first = 0, GLsizei count = 1) const
      {
        fill(&diffuse, first, count, offsetof(Material, diffuse), sizeof(Material::diffuse));
      }

      ///
      /// 全ての拡散反射係数に同じ値を設定
      /// 
      /// @param r 拡散反射係数の赤成分.
      /// @param g 拡散反射係数の緑成分.
      /// @param b 拡散反射係数の青成分.
      /// @param a 拡散反射係数の不透明度, デフォルトは 1.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setDiffuse(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setDiffuse(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 全ての環境光に対する反射係数と拡散反射係数に同じ値を設定
      /// 
      void setAmbientAndDiffuse(const glm::vec4& ambient_and_diffuse, GLint first = 0, GLsizei count = 1) const
      {
        const Material material{ ambient_and_diffuse, ambient_and_diffuse };
        fill(&material, first, count, 0, sizeof material);
      }

      ///
      /// 全ての環境光に対する反射係数と拡散反射係数に同じ値を設定
      /// 
      /// @param r 環境光に対する反射係数と拡散反射係数の赤成分.
      /// @param g 環境光に対する反射係数と拡散反射係数の緑成分.
      /// @param b 環境光に対する反射係数と拡散反射係数の青成分.
      /// @param a 環境光に対する反射係数と拡散反射係数の不透明度, デフォルトは 1.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setAmbientAndDiffuse(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setAmbientAndDiffuse(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の鏡面反射係数に異なる値を設定
      /// 
      /// @param specular 鏡面反射係数を格納した glm::vec4 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setSpecular(const glm::vec4* specular, GLint first = 0, GLsizei count = 1) const
      {
        send(specular, first, count, offsetof(Material, specular), sizeof(Material::specular));
      }

      ///
      /// 個々の鏡面反射係数に異なる値を設定
      /// 
      /// @param specular 鏡面反射係数を格納した GLfloat 型の 4 要素の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setSpecular(const GLfloat(*specular)[4], GLint first = 0, GLsizei count = 1) const
      {
        send(specular, first, count, offsetof(Material, specular), sizeof(Material::specular));
      }

      ///
      /// 個々の鏡面反射係数に異なる値を設定
      /// 
      /// @param specular 鏡面反射係数を格納した GLfloat 型の配列変数, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setSpecular(const GLfloat* specular, GLint first = 0, GLsizei count = 1) const
      {
        send(specular, first, count, offsetof(Material, specular), sizeof(Material::specular));
      }

      ///
      /// 全ての鏡面反射係数に同じ値を設定
      /// 
      /// @param specular 鏡面反射係数.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setSpecular(const glm::vec4& specular, GLint first = 0, GLsizei count = 1) const
      {
        fill(&specular, first, count, offsetof(Material, specular), sizeof(Material::specular));
      }

      ///
      /// 全ての鏡面反射係数に同じ値を設定
      /// 
      /// @param r 鏡面反射係数の赤成分.
      /// @param g 鏡面反射係数の緑成分.
      /// @param b 鏡面反射係数の青成分.
      /// @param a 鏡面反射係数の不透明度, デフォルトは 1.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setSpecular(GLfloat r, GLfloat g, GLfloat b, GLfloat a = 1.0f, GLint first = 0, GLsizei count = 1) const
      {
        setSpecular(glm::vec4(r, g, b, a), first, count);
      }

      ///
      /// 個々の輝き係数に異なる値を設定
      /// 
      /// @param shininess 輝き係数のポインタ, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setShininess(const GLfloat* shininess, GLint first = 0, GLsizei count = 1) const
      {
        send(shininess, first, count, offsetof(Material, shininess), sizeof(Material::shininess));
      }

      ///
      /// 全ての輝き係数に同じ値を設定
      /// 
      /// @param shininess 輝き係数.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void setShininess(GLfloat shininess, GLint first = 0, GLsizei count = 1) const
      {
        fill(&shininess, first, count, offsetof(Material, shininess), sizeof(Material::shininess));
      }

      ///
      /// 個々の材質に異なるデータを設定
      /// 
      /// @param material 光源の特性の GgSimpleShader::Material 構造体のポインタ, 複数設定可能.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void set(const Material* material, GLint first = 0, GLsizei count = 1) const
      {
        send(material, first, count);
      }

      ///
      /// 全ての材質に同じデータを設定
      /// 
      /// @param material 光源の特性の GgSimpleShader::Material 構造体.
      /// @param first 値を設定する材質データの最初の番号, デフォルトは 0.
      /// @param count 値を設定する材質データの数, デフォルトは 1.
      /// 
      void set(const Material& material, GLint first = 0, GLsizei count = 1) const
      {
        fill(&material, first, count);
      }

      ///
      /// 材質のユニフォームバッファオブジェクトを作成して個々の材質に異なるデータを設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体のポインタ, 複数設定可能.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      void load(const Material* light, GLsizei count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        GgUniformBuffer<Material>::load(light, count, usage);
      }

      ///
      /// 材質のユニフォームバッファオブジェクトを作成して全ての材質に同じデータを設定
      /// 
      /// @param light 光源の特性の GgSimpleShader::Light 構造体.
      /// @param count 値を設定する光源データの数, デフォルトは 1.
      /// @param usage バッファの使い方, glBufferData() の第 4 引数の usage に渡される.
      /// 
      void load(const Material& light, GLint count = 1, GLenum usage = GL_STATIC_DRAW)
      {
        GgUniformBuffer<Material>::load(&light, count, usage);
      }

      ///
      /// 材質の選択
      /// 
      /// @param i 材質データの uniform block のインデックス.
      /// 
      void select(GLint i = 0) const
      {
        // バッファオブジェクトの i 番目のブロックの位置
        const GLintptr offset(static_cast<GLintptr>(getStride()) * i);
        glBindBufferRange(GL_UNIFORM_BUFFER, MaterialBindingPoint, get(), offset, sizeof(Material));
      }
    };
  };

  ///
  /// マウス操作の基底クラス
  /// 
  class GgMouse
  {
  protected:

    bool drag;        // ドラッグ中か否か
    glm::vec2 start;  // ドラッグ開始位置
    glm::vec2 scale;  // マウスの絶対位置→ウィンドウ内での相対位置の換算係数
    glm::mat4 rt;     // 結果の変換行列

  public:

    ///
    /// コンストラクタ
    ///
    GgMouse()
      : drag{ false }, rt{ glm::identity<glm::mat4>() }
    {
    }

    ///
    /// デストラクタ
    ///
    virtual ~GgMouse()
    {
    }

    ///
    /// マウスの移動範囲の指定
    ///
    /// - ウィンドウのリサイズ時に呼び出す.
    /// 
    /// @param size 領域の大きさ.
    /// 
    void region(glm::vec2& size)
    {
      // マウスカーソルの位置をウィンドウ内の相対的位置に換算する係数
      scale = 1.0f / size;
    }

    ///
    /// マウスの移動範囲の指定
    ///
    /// - ウィンドウのリサイズ時に呼び出す.
    /// 
    /// @param w 領域の横幅.
    /// @param h 領域の高さ.
    /// 
    void region(float w, float h)
    {
      region(glm::vec2{ w, h });
    }

    ///
    /// マウス操作開始
    /// 
    /// - マウスのドラッグ開始時 (マウスボタンを押したとき) に呼び出す.
    /// 
    /// @param position 現在のマウスカーソルの位置.
    /// 
    void begin(glm::vec2& position)
    {
      // ドラッグ開始
      drag = true;

      // ドラッグ開始点を記録する
      start = position;
    }

    ///
    /// マウス操作開始
    /// 
    /// - マウスのドラッグ開始時 (マウスボタンを押したとき) に呼び出す.
    /// 
    /// @param x 現在のマウスカーソルの位置の x 座標.
    /// @param y 現在のマウスカーソルの位置の y 座標.
    /// 
    void begin(float x, float y)
    {
      // ドラッグ開始点を記録する
      begin(glm::vec2{ x, y });
    }

    ///
    /// マウス処理のリセット
    /// 
    void reset()
    {
      // ドラッグ中ではない
      drag = false;

      // 変換行列を初期化する
      rt = glm::identity<glm::mat4>();
    }

    ///
    /// マウス処理の開始位置の取り出し
    ///
    /// @return トラックボールの開始位置.
    /// 
    const glm::vec2& getStart() const
    {
      return start;
    }

    ///
    /// マウス処理の換算係数の取り出し
    /// 
    /// @return トラックボールの換算係数のポインタ.
    /// 
    const glm::vec2& getScale() const
    {
      return scale;
    }
  };

  ///
  /// 簡易トラックボール処理
  ///
  class GgTrackball
    : public GgMouse
  {
    glm::quat cq;     // 回転の初期値 (四元数)
    glm::quat tq;     // ドラッグ中の回転 (四元数)
    glm::vec2 speed;  // 移動速度

  public:

    ///
    /// コンストラクタ
    ///
    GgTrackball()
      : cq{ glm::identity<glm::quat>() }, tq{ cq }
    {
    }

    ///
    /// デストラクタ
    ///
    virtual ~GgTrackball()
    {
    }

    ///
    /// 回転の変換行列の計算
    /// 
    /// - マウスのドラッグ中に呼び出す.
    /// 
    /// @param position 現在のマウスカーソルの位置.
    /// 
    void motion(glm::vec2& position)
    {
      // ドラッグ中でなければ何もしない
      if (!drag) return;

      // マウスポインタの位置のドラッグ開始位置からの変位
      const glm::vec2 d{ (position - start) * scale };

      // 回転軸
      const glm::vec3 a{ d.y, d.x, 0.0f };

      // マウスポインタの位置のドラッグ開始位置からの距離
      const float l(glm::length(a));

      if (l != 0.0)
      {
        // 現在の回転の四元数に作った四元数を掛けて合成する
        tq = glm::angleAxis(l * 6.283185f, a / l) * cq;
      }
    }

    ///
    /// 回転の変換行列の計算
    /// 
    /// - マウスのドラッグ中に呼び出す.
    /// 
    /// @param x 現在のマウスカーソルのの x 座標.
    /// @param y 現在のマウスカーソルのの y 座標.
    /// 
    void motion(float x, float y)
    {
      motion(glm::vec2{ x, y });
    }

    ///
    /// トラックボールの回転角の修正
    /// 
    /// @param q 修正分の回転角の四元数.
    /// 
    void rotate(const glm::quat& q)
    {
      // 保存されている四元数に修正分の四元数を掛けて合成する
      tq = glm::normalize(q * cq);

      // 修正結果を保存する
      cq = tq;
    }

    ///
    /// トラックボール処理の停止
    /// 
    /// - マウスのドラッグ終了時 (マウスボタンを離したとき) に呼び出す.
    /// 
    /// @param position 現在のマウスカーソルの位置.
    /// 
    void end(glm::vec2& position)
    {
      // ドラッグ中でなければ何もしない
      if (!drag) return;

      // ドラッグ終了点における回転を求める
      motion(position);

      // 誤差を吸収するために正規化して保存する
      cq = glm::normalize(tq);

      // ドラッグ終了
      drag = false;
    }

    ///
    /// トラックボール処理の停止
    /// 
    /// - マウスのドラッグ終了時 (マウスボタンを離したとき) に呼び出す.
    /// 
    /// @param x 現在のマウスカーソルのの x 座標.
    /// @param y 現在のマウスカーソルのの y 座標.
    /// 
    void end(float x, float y)
    {
      end(glm::vec2{ x, y });
    }

    ///
    /// トラックボール処理のリセット
    /// 
    void reset()
    {
      // マウス処理をリセットする
      GgMouse::reset();

      // 単位クォーターニオンで初期化する
      cq = tq = glm::identity<glm::quat>();
    }

    ///
    /// 現在の回転の四元数の取り出し
    /// 
    /// @return 回転の変換を表す Quaternion 型の四元数.
    /// 
    const glm::quat& getQuaternion() const
    {
      return tq;
    }

    ///
    /// 現在の回転の変換行列の取り出し
    /// 
    /// @return 回転の変換行列.
    /// 
    const glm::mat4& getMatrix()
    {
      // 四元数から回転の変換行列を求める
      rt = glm::mat4{ tq };

      // 求めた変換行列を返す
      return rt;
    }

    ///
    /// 現在の回転の変換行列のポインタの取り出し
    /// 
    /// @return 回転の変換行列.
    /// 
    const GLfloat* get()
    {
      // 求めた変換行列のポインタを返す
      return glm::value_ptr(getMatrix());
    }
  };

  ///
  /// 簡易トランスレーション処理
  ///
  class GgTranslation
    : public GgMouse
  {
    glm::vec3 ct;     // 並行移動の初期値
    glm::vec3 tt;     // ドラッグ中の平行移動

  public:

    ///
    /// コンストラクタ
    ///
    GgTranslation()
      : ct{ glm::vec3{ 0.0f } }, tt{ ct }
    {
    }

    ///
    /// デストラクタ
    ///
    virtual ~GgTranslation()
    {
    }

    ///
    /// 平行移動の変換行列の計算
    /// 
    /// - マウスのドラッグ中に呼び出す.
    /// 
    /// @param position 現在のマウスカーソルの位置.
    /// 
    void motion(glm::vec2& position)
    {
      // ドラッグ中でなければ何もしない
      if (!drag) return;

      // xy 平面からの距離にもとづくスケール
      const GLfloat d(fabs(ct.z) + 1.0f);

      // xy 平面上の平行移動量
      tt.x = (start.x - position.x) * scale.x * d + ct.x;
      tt.y = (position.y - start.y) * scale.y * d + ct.y;
    }

    ///
    /// 平行移動の変換行列の計算
    /// 
    /// - マウスのドラッグ中に呼び出す.
    /// 
    /// @param x 現在のマウスカーソルの位置の x 座標.
    /// @param y 現在のマウスカーソルの位置の y 座標.
    /// 
    void motion(float x, float y)
    {
      motion(glm::vec2{ x, y });
    }

    ///
    /// マウスホイールのスクロール
    ///
    /// @param position マウスホイールの回転量.
    /// 
    void scroll(glm::vec2& position)
    {
      // マウスホイールのスクロールで平行移動量の z 値を修正する
      tt.z += position.y * 0.2f;

      // 修正結果を保存する
      ct = tt;
    }

    ///
    /// マウスホイールのスクロール
    ///
    /// @param x マウスホイールの回転量の x 座標.
    /// @param y マウスホイールの回転量の y 座標.
    /// 
    void scroll(float x, float y)
    {
      scroll(glm::vec2{ x, y });
    }

    ///
    /// 平行移動量の修正
    /// 
    /// @param distance 修正分の平行移動量.
    /// 
    void offset(const glm::vec3& distance)
    {
      // 保存されている平行移動量に修正分を加える
      tt += distance;

      // 修正結果を保存する
      ct = tt;
    }

    ///
    /// 平行移動量の修正
    /// 
    /// @param x 修正分の平行移動量の x 座標.
    /// @param y 修正分の平行移動量の y 座標.
    /// @param z 修正分の平行移動量の z 座標.
    /// 
    void offset(float x, float y, float z = 0.0f)
    {
      offset(glm::vec3{ x, y, z });
    }

    ///
    /// 平行移動処理の停止
    /// 
    /// - マウスのドラッグ終了時 (マウスボタンを離したとき) に呼び出す.
    /// 
    /// @param position 現在のマウスカーソルの位置.
    /// 
    void end(glm::vec2& position)
    {
      // ドラッグ中でなければ何もしない
      if (!drag) return;

      // ドラッグ終了点における回転を求める
      motion(position);

      // 平行移動量を保存する
      ct = tt;

      // ドラッグ終了
      drag = false;
    }

    ///
    /// 平行移動処理の停止
    /// 
    /// - マウスのドラッグ終了時 (マウスボタンを離したとき) に呼び出す.
    /// 
    /// @param x 現在のマウスカーソルの位置の x 座標.
    /// @param y 現在のマウスカーソルの位置の y 座標.
    /// 
    void end(float x, float y)
    {
      end(glm::vec2{ x, y });
    }

    ///
    /// 平行移動処理のリセット
    /// 
    void reset()
    {
      // マウス処理をリセットする
      GgMouse::reset();

      // 平行移動量を 0 にする
      ct = tt = glm::vec3{ 0.0f };
    }

    ///
    /// 現在の平行移動量の取り出し
    /// 
    /// @return 現在の平行移動量.
    /// 
    const glm::vec3& getTranslation() const
    {
      return tt;
    }

    ///
    /// 現在の平行移動の変換行列の取り出し
    /// 
    /// @return 平行移動の変換行列.
    /// 
    const glm::mat4& getMatrix()
    {
      // 平行移動量から変換行列を求める
      rt = glm::translate(tt);

      // 求めた変換行列を返す
      return rt;
    }

    ///
    /// 現在の平行移動の変換行列のポインタの取り出し
    /// 
    /// @return 平行移動の変換行列.
    /// 
    const GLfloat* get()
    {
      // 求めた変換行列のポインタを返す
      return glm::value_ptr(getMatrix());
    }
  };

}
