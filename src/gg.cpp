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
** @file gg.cpp
** @author Kohe Tokoi
** @date 9/15/2020
**
*/

// クラス定義
#include "gg.h"

// Visual Studio のリリースビルドではコンソールを出さない
#if defined(_MSC_VER) && !defined(DEBUG)
#  pragma comment(linker, "/subsystem:\"windows\" /entry:\"mainCRTStartup\"")
#endif

//
// OpenGL のエラーチェックの本体
//
void gg::_ggError(const char* name, unsigned int line)
{
  const GLenum error(glGetError());

  if (error != GL_NO_ERROR)
  {
    std::string head("gg");
    if (name) head += ": " + ofToString(name);
    if (line > 0) head += ": " + ofToString(line);

    switch (error)
    {
    case GL_INVALID_ENUM:
      ofLogError(head) << "An unacceptable value is specified for an enumerated argument.";
      break;
    case GL_INVALID_VALUE:
      ofLogError(head) << "A numeric argument is out of range.";
      break;
    case GL_INVALID_OPERATION:
      ofLogError(head) << "The specified operation is not allowed in the current state.";
      break;
    case GL_OUT_OF_MEMORY:
      ofLogError(head) << "There is not enough memory left to execute the command.";
      break;
    case GL_INVALID_FRAMEBUFFER_OPERATION:
      ofLogError(head) << "The specified operation is not allowed current frame buffer.";
      break;
    default:
      ofLogError(head) << "An OpenGL error has occured: " << std::hex << std::showbase << error << ".";
      break;
    }
  }
}

//
// FBO のエラーチェックの本体
//
void gg::_ggFBOError(const char* name, unsigned int line)
{
  const GLenum status(glCheckFramebufferStatus(GL_FRAMEBUFFER));

  if (status != GL_FRAMEBUFFER_COMPLETE)
  {
    std::string head("gg");
    if (name) head += ": " + ofToString(name);
    if (line > 0) head += ": " + ofToString(line);

    switch (status)
    {
    case GL_FRAMEBUFFER_UNSUPPORTED:
      ofLogError(head) << "Unsupported framebuffer internal.";
      break;
    case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
      ofLogError(head) << "Framebuffer incomplete, missing attachment.";
      break;
    case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
      ofLogError(head) << "Framebuffer incomplete, duplicate attachment.";
      break;
    case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
      ofLogError(head) << "Framebuffer incomplete, missing draw buffer.";
      break;
    case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
      ofLogError(head) << "Framebuffer incomplete, missing read buffer.";
      break;
    default:
      ofLogError(head) << "Programming error; will fail on all hardware: " << std::hex << std::showbase << status << ".";
      break;
    }
  }
}

//
// シェーダオブジェクトのコンパイル結果を表示する
//
static GLboolean printShaderInfoLog(GLuint shader, const char* str)
{
  // コンパイル結果を取得する
  GLint status;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) ofLogError() << str << ": Compilation errors has occurred.";

  // シェーダのコンパイル時のログの長さを取得する
  GLsizei bufSize;
  glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &bufSize);

  if (bufSize > 1)
  {
    // シェーダのコンパイル時のログの内容を取得する
    std::vector<GLchar> infoLog(bufSize);
    GLsizei length;
    glGetShaderInfoLog(shader, bufSize, &length, &infoLog[0]);
    ofLogError() << '\n' << &infoLog[0];
  }

  // コンパイル結果を返す
  return static_cast<GLboolean>(status);
}

//
// プログラムオブジェクトのリンク結果を表示する
//
static GLboolean printProgramInfoLog(GLuint program)
{
  // リンク結果を取得する
  GLint status;
  glGetProgramiv(program, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) ofLogError() << "A link error has occurred.";

  // シェーダのリンク時のログの長さを取得する
  GLsizei bufSize;
  glGetProgramiv(program, GL_INFO_LOG_LENGTH, &bufSize);

  // シェーダのリンク時のログの内容を取得する
  if (bufSize > 1)
  {
    std::vector<GLchar> infoLog(bufSize);
    GLsizei length;
    glGetProgramInfoLog(program, bufSize, &length, &infoLog[0]);
    ofLogError() << '\n' << &infoLog[0];
  }

  // リンク結果を返す
  return static_cast<GLboolean>(status);
}

//
// シェーダのソースプログラムの文字列を読み込んでプログラムオブジェクトを作成
//
// vsrc バーテックスシェーダのソースプログラムの文字列
// fsrc フラグメントシェーダのソースプログラムの文字列 (nullptr なら不使用)
// gsrc ジオメトリシェーダのソースプログラムの文字列 (nullptr なら不使用)
// nvarying フィードバックする varying 変数の数 (0 なら不使用)
// varyings フィードバックする varying 変数のリスト (nullptr なら不使用)
// vtext バーテックスシェーダのコンパイル時のメッセージに追加する文字列
// ftext フラグメントシェーダのコンパイル時のメッセージに追加する文字列
// gtext ジオメトリシェーダのコンパイル時のメッセージに追加する文字列
// 戻り値 プログラムオブジェクトのプログラム名 (作成できなければ 0)
//
GLuint gg::ggCreateShader(const char* vsrc, const char* fsrc, const char* gsrc,
  GLint nvarying, const char* const varyings[],
  const char* vtext, const char* ftext, const char* gtext)
{
  // シェーダプログラムの作成
  const GLuint program(glCreateProgram());

  if (program > 0)
  {
    bool status = true;

    if (vsrc)
    {
      // バーテックスシェーダのシェーダオブジェクトを作成する
      const GLuint vertShader(glCreateShader(GL_VERTEX_SHADER));
      glShaderSource(vertShader, 1, &vsrc, nullptr);
      glCompileShader(vertShader);

      // バーテックスシェーダのシェーダオブジェクトをプログラムオブジェクトに組み込む
      if (printShaderInfoLog(vertShader, vtext))
        glAttachShader(program, vertShader);
      else
        status = false;
      glDeleteShader(vertShader);
    }

    if (fsrc)
    {
      // フラグメントシェーダのシェーダオブジェクトを作成する
      const GLuint fragShader(glCreateShader(GL_FRAGMENT_SHADER));
      glShaderSource(fragShader, 1, &fsrc, nullptr);
      glCompileShader(fragShader);

      // フラグメントシェーダのシェーダオブジェクトをプログラムオブジェクトに組み込む
      if (printShaderInfoLog(fragShader, ftext))
        glAttachShader(program, fragShader);
      else
        status = false;
      glDeleteShader(fragShader);
    }

    if (gsrc)
    {
      // ジオメトリシェーダのシェーダオブジェクトを作成する
      const GLuint geomShader(glCreateShader(GL_GEOMETRY_SHADER));
      glShaderSource(geomShader, 1, &gsrc, nullptr);
      glCompileShader(geomShader);

      // ジオメトリシェーダのシェーダオブジェクトをプログラムオブジェクトに組み込む
      if (printShaderInfoLog(geomShader, gtext))
        glAttachShader(program, geomShader);
      else
        status = false;
      glDeleteShader(geomShader);
    }

    // feedback に使う varying 変数を指定する
    if (nvarying > 0)
      glTransformFeedbackVaryings(program, nvarying, varyings, GL_SEPARATE_ATTRIBS);

    // 全てのシェーダオブジェクトのコンパイルに成功したら
    if (status)
    {
      // シェーダプログラムをリンクする
      glLinkProgram(program);

      // リンクに成功したらプログラムオブジェクト名を返す
      if (printProgramInfoLog(program) != GL_FALSE) return program;
    }
  }

  // プログラムオブジェクトが作成できなかった
  glDeleteProgram(program);

  // プログラムオブジェクト作成失敗
  return 0;
}

//
// シェーダのソースファイルを読み込んだ vector を返す
//
// name ソースファイル名
// src 読み込んだソースファイルの文字列
// 戻り値 読み込みの成功すれば true, 失敗したら false
//
static bool readShaderSource(const char* name, std::vector<GLchar>& src)
{
  // ソースファイルを開く
  std::filesystem::path path(std::filesystem::path("data") / name);
  std::filesystem::ifstream file(path, std::ios::binary);
  if (!file)
  {
    // ファイルが開けなければエラーで戻る
    ofLogError() << path << ": Can't open source file.";

    return false;
  }

  // ファイルの末尾に移動する
  file.seekg(0L, std::ios::end);

  // ファイルサイズ (= ファイルの末尾の位置) + 1 文字のメモリを確保する
  src.resize(static_cast<GLsizei>(file.tellg()) + 1);

  // ファイルを先頭から読み込む
  file.seekg(0L, std::ios::beg);
  file.read(src.data(), src.size());
  src.push_back('\0');

  // ファイルがうまく読み込めなければ戻る
  if (file.bad())
  {
    ofLogError() << path << ": Could not read souce file.";
    file.close();
    return false;
  }

  // ファイルを閉じて戻る
  file.close();

  // ファイルの読み込み成功
  return true;
}

//
// シェーダのソースファイルを読み込んでプログラムオブジェクトを作成
//
// vert バーテックスシェーダのソースファイル名
// frag フラグメントシェーダのソースファイル名 (nullptr なら不使用)
// geom ジオメトリシェーダのソースファイル名 (nullptr なら不使用)
// nvarying フィードバックする varying 変数の数 (0 なら不使用)
// varyings フィードバックする varying 変数のリスト (nullptr なら不使用)
// 戻り値 シェーダプログラムのプログラム名 (作成できなければ 0)
//
GLuint gg::ggLoadShader(const char* vert, const char* frag, const char* geom,
  GLint nvarying, const char* const varyings[])
{
  // シェーダのソースファイルを読み込む
  std::vector<GLchar> vsrc, fsrc, gsrc;
  const bool vresult(vert != nullptr && readShaderSource(vert, vsrc) && !vsrc.empty());
  const bool fresult(frag == nullptr || readShaderSource(frag, fsrc) && !fsrc.empty());
  const bool gresult(geom == nullptr || readShaderSource(geom, gsrc) && !gsrc.empty());

  // すべてのソースファイルが読み込めていたら
  if (vresult && fresult && gresult)
  {
    // プログラムオブジェクトを作成する
    return ggCreateShader(vsrc.data(), fsrc.data(), gsrc.data(), nvarying, varyings, vert, frag, geom);
  }

  // プログラムオブジェクト作成失敗
  return 0;
}

#if !defined(__APPLE__)
//
// コンピュートシェーダのソースプログラムの文字列を読み込んでプログラムオブジェクトを作成する
//
// csrc コンピュートシェーダのソースプログラムの文字列
// 戻り値 プログラムオブジェクトのプログラム名 (作成できなければ 0)
//
GLuint gg::ggCreateComputeShader(const char* csrc, const char* ctext)
{
  // シェーダプログラムの作成
  const GLuint program(glCreateProgram());

  if (program > 0)
  {
    if (csrc)
    {
      // コンピュートシェーダのシェーダオブジェクトを作成する
      const GLuint compShader(glCreateShader(GL_COMPUTE_SHADER));
      glShaderSource(compShader, 1, &csrc, nullptr);
      glCompileShader(compShader);

      // コンピュートシェーダのシェーダオブジェクトをプログラムオブジェクトに組み込む
      if (printShaderInfoLog(compShader, ctext))
        glAttachShader(program, compShader);
      glDeleteShader(compShader);
    }

    // シェーダプログラムをリンクする
    glLinkProgram(program);

    // プログラムオブジェクトが作成できなければ 0 を返す
    if (printProgramInfoLog(program) == GL_FALSE)
    {
      glDeleteProgram(program);
      return 0;
    }
  }

  // プログラムオブジェクトを返す
  return program;
}

//
// コンピュートシェーダのソースファイルを読み込んでプログラムオブジェクトを作成する
//
//   comp コンピュートシェーダのソースファイル名
//   戻り値 プログラムオブジェクトのプログラム名 (作成できなければ 0)
//
GLuint gg::ggLoadComputeShader(const char* comp)
{
  // シェーダのソースファイルを読み込む
  std::vector<GLchar> csrc;
  if (comp != nullptr && readShaderSource(comp, csrc) && !csrc.empty())
  {
    // プログラムオブジェクトを作成する
    return ggCreateComputeShader(csrc.data(), comp);
  }

  // プログラムオブジェクト作成失敗
  return 0;
}
#endif
