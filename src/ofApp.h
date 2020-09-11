#pragma once

#include "ofMain.h"
#include "ofxImGui.h"

class ofApp : public ofBaseApp {

  // ユーザインタフェース
  ofxImGui::Gui gui;

  // 表示するウィンドウ
  bool showNodataWindow;
  bool showCameraWindow;
  bool showObjectWindow;
  bool showInputWindow;
  bool showTrimWindow;

  // カメラ入力
  ofVideoGrabber video;

  // 画像ファイル入力
  ofImage image;

  // マッピングするテクスチャ
  ofTexture texture;

  // テクスチャのパン・チルト・ロールとズーム・オフセット
  float pan, tilt, roll, zoom, offset;

  // テクスチャの繰り返し
  bool textureRepeat;

  // シェーダ―
  ofShader shader;

public:
  void setup();
  void update();
  void draw();

  void keyPressed(int key);
  void keyReleased(int key);
  void mouseMoved(int x, int y);
  void mouseDragged(int x, int y, int button);
  void mousePressed(int x, int y, int button);
  void mouseReleased(int x, int y, int button);
  void mouseEntered(int x, int y);
  void mouseExited(int x, int y);
  void windowResized(int w, int h);
  void dragEvent(ofDragInfo dragInfo);
  void gotMessage(ofMessage msg);

  // アプリケーション本体のコンストラクタ
  ofApp()
    : showNodataWindow(false)
    , showCameraWindow(true)
    , showObjectWindow(true)
    , showInputWindow(false)
    , showTrimWindow(false)
    , pan(0.0f)
    , tilt(0.0f)
    , roll(0.0f)
    , zoom(50.0f)
    , offset(0.0f)
    , textureRepeat(true)
  {}
};
