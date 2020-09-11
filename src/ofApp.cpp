#include "ofApp.h"

// 標準ライブラリ
#include <algorithm>

//
// テクスチャのラッピングモードを指定する
//
static void wrappingMode(bool flag)
{
  const GLint mode(flag ? GL_REPEAT : GL_CLAMP_TO_BORDER);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, mode);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, mode);
}

//
// テクスチャを作成する
//
static GLuint createTexture(int width, int height, const GLfloat* border, bool flag)
{
  GLuint texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR, GL_UNSIGNED_BYTE, NULL);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
  wrappingMode(flag);
  return texture;
}

//--------------------------------------------------------------
void ofApp::setup() {

  // GUI の初期化
  gui.setup();

  // 使えるデバイスの一覧を得る
  for (auto device : video.listDevices()) {
    cout << device.id << ": " << device.deviceName;
    if (device.bAvailable) {
      for (auto& f : device.formats) {
        cout << " width = " << f.width << "height = " << f.height;
      }
      // 使えるデバイスの後ろに "available" を付ける
      cout << " - available\n";
    }
    else {
      // 使えないデバイスの後ろに "unavailable" を付ける
      cout << " - unavailable\n";
    }
  }
  cout << endl;

  // ビデオデバイスを開く
  video.setDeviceID(1);
  video.setup(1280, 720);

  // 画像を読み込む
  image.load("image.jpg");
}

//--------------------------------------------------------------
void ofApp::update() {

  // 新しいフレームを取り込む
  video.update();

  // 新しいフレームが存在すれば
  if (video.isFrameNew()) {

    // 画素を取り出して
    const ofPixels &frame(video.getPixels());

    // テクスチャに格納する
    texture.loadData(frame);
  }
}

//--------------------------------------------------------------
void ofApp::draw() {

  // GUI の設定開始
  gui.begin();

  // メインメニューバー
  if (ImGui::BeginMainMenuBar())
  {
    // File メニュー
    if (ImGui::BeginMenu("File"))
    {
      // ファイルを開く
      if (ImGui::MenuItem("Open", NULL))
      {
      }

      // 終了
      if (ImGui::MenuItem("Quit", NULL)) this->shouldClose(1);

      // File メニュー修了
      ImGui::EndMenu();
    }

    // Window メニュー
    if (ImGui::BeginMenu("Window"))
    {
      // オブジェクトを表示するか
      if (ImGui::MenuItem("Display Object", NULL, &displayObject) && displayObject) window.reset();

      // テクスチャをリピートするか
      ImGui::MenuItem("Repeat Texture", NULL, &textureRepeat);

      // カメラ設定ウィンドウを開くか
      ImGui::MenuItem("Camera Control", NULL, &showCameraWindow);

      // シーン設定ウィンドウを開くか
      ImGui::MenuItem("Scene Control", NULL, &showObjectWindow);

      // 入力設定ウィンドウを開くか
      ImGui::MenuItem("Input Control", NULL, &showInputWindow, !list.dev().empty());

      // トリミングウィンドウを開くか
      ImGui::MenuItem("Trimming", NULL, &showTrimWindow, camera.getFrames() > 0.0);

      // Window メニュー終了
      ImGui::EndMenu();
    }

    // メインメニューバー終了
    ImGui::EndMainMenuBar();
  }

  // データ読み込みエラー表示ウィンドウ
  if (showNodataWindow)
  {
    // エラー表示ウィンドウ
    ImGui::Begin("Error", &showNodataWindow);
    ImGui::Text("Cannot read the file");
    if (ImGui::Button("Dismiss")) showNodataWindow = false;
    ImGui::End();
  }

  // カメラ設定ウィンドウの表示
  if (showCameraWindow)
  {
    // カメラ設定ウィンドウ
    ImGui::Begin("Camera Control", &showCameraWindow);

    // 設定の選択コンボボックス
    if (ImGui::BeginCombo("Preference", config.desc.c_str()))
    {
      // 現在選択されている設定
      const ShaderData* current(select);

      // すべての設定について
      for (auto& setting : list.cfg())
      {
        // その設定が現在選択されている設定なら真
        const bool selected(current == &setting);

        // 設定を（それが現在の設定ならハイライトして）コンボボックスに表示する
        if (ImGui::Selectable(setting.desc.c_str(), selected))
        {
          // 表示した設定が選択されていたらそれを現在の選択とする
          select = &setting;
          config = setting;
        }
        if (selected)
          ImGui::SetItemDefaultFocus();
      }
      ImGui::EndCombo();
    }

    // レンズの画角と中心位置
    ImGui::DragFloat2("Fovy", config.circle.data(), 0.1f, 1.0f, 360.0f, "%.1f");
    ImGui::DragFloat2("Center", config.circle.data() + 2, 0.001f, -1.0f, 1.0f, "%.3f");

    // レンズの姿勢とズーム
    ImGui::SliderAngle("Pan", &pan, -180.0f, 180.0f, "%.1f deg");
    ImGui::SliderAngle("Tilt", &tilt, -180.0f, 180.0f, "%.1f deg");
    ImGui::SliderAngle("Roll", &roll, -180.0f, 180.0f, "%.1f deg");
    ImGui::SliderFloat("Zoom", &zoom, 10.0f, 300.0f, "%.0f");
    ImGui::SliderAngle("Offset", &offset, 0.0f, 360.0f, "%.1f deg");

    // Camera 設定ウィンドウの設定終了
    ImGui::End();
  }

  // 入力設定ウィンドウの表示
  if (showInputWindow)
  {
    // 入力設定ウィンドウ
    ImGui::Begin("Input Control", &showInputWindow);

    // デバイス番号の選択
    if (ImGui::BeginCombo("Input", devName))
    {
      for (auto d = list.dev().begin(); d != list.dev().end(); ++d)
      {
        const bool selected(d == device);
        if (ImGui::Selectable(d->name.c_str(), selected))
          devName = (device = d)->name.c_str();
        if (selected)
          ImGui::SetItemDefaultFocus();
      }
      ImGui::EndCombo();
    }

    // キャプチャするサイズとフレームレート
    ImGui::InputInt2("Frame size", config.size);
    ImGui::InputInt("Frame rate", &config.rate);

    // 利得と露光
    static int gain(0), exposure(0);
    if (ImGui::InputInt("Gain", &gain)) camera.setGain(gain);
    if (ImGui::InputInt("Exposure", &exposure)) camera.setExposure(exposure);

    // 現在のコーデックの見出しを作る
    char defaultCodec[sizeof config.fourcc + 3];
    memcpy(defaultCodec + 1, config.fourcc, sizeof config.fourcc);
    defaultCodec[0] = isprint(defaultCodec[1]) ? '(' : 0;
    defaultCodec[sizeof config.fourcc + 1] = ')';
    defaultCodec[sizeof config.fourcc + 2] = 0;

    // 現在のコーデックの見出しを加えたコーデックの一覧
    static const char* const codecs[]{ defaultCodec, "MJPG", "H264", "YUY2", "NV12" };

    // コーデックを選択する
    int encode(0);
    if (ImGui::Combo("Encode", &encode, codecs, sizeof codecs / sizeof codecs[0]) && encode > 0)
    {
      // 選択したコーデックを保存する
      memcpy(config.fourcc, codecs[encode], sizeof config.fourcc);
    }

    // デバイスプリファレンスを選択する
    ImGui::RadioButton("ANY", &pref, cv::CAP_ANY);
    ImGui::SameLine();
    ImGui::RadioButton("DSHOW", &pref, cv::CAP_DSHOW);
    ImGui::SameLine();
    ImGui::RadioButton("MSMF", &pref, cv::CAP_MSMF);

    // デバイス設定の変更
    if (ImGui::Button("Configure"))
    {
      // キャプチャを停止
      camera.stop();

      // カメラを閉じる
      camera.close();

      // 新しい設定でデバイスを開く
      if (
        (device->id >= 0 && camera.open(device->id, config.size[0], config.size[1], config.rate, config.fourcc, pref))
        ||
        (!device->name.empty() && camera.open(device->name, config.size[0], config.size[1], config.rate, config.fourcc, pref))
        )
      {
        // 切り替えたデバイスの特性を取り出す
        config.size[0] = camera.getWidth();
        config.size[1] = camera.getHeight();
        config.rate = static_cast<int>(camera.getFps());
        camera.getCodec(config.fourcc);

        // 今まで使っていたテクスチャを捨てて新しいテクスチャを作る
        if (image > 0) glDeleteTextures(1, &image);
        image = createTexture(camera.getWidth(), camera.getHeight(), list.border.data(), textureRepeat);

        // キャプチャを再開
        camera.start();
      }
    }

    // デバイスの状態表示
    if (!camera.running())
    {
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.0f, 1.0f), "Input is not available");
    }

    // 入力設定ウィンドウの設定終了
    ImGui::End();
  }

  // Object ウィンドウ
  if (showObjectWindow)
  {
    // Object 設定ウィンドウ
    ImGui::Begin("Scene Control", &showObjectWindow);

    // 図形のスケール
    ImGui::InputFloat3("Object Scale", scale, "%.2f");

    // 図形に投影するテクスチャの投影中心
    ImGui::InputFloat3("Camera Position", origin, "%.2f");

    // Object 設定ウィンドウの設定終了
    ImGui::End();
  }

  if (showTrimWindow)
  {
    // ImGui のフレームに二つ目の ImGui のウィンドウを描く
    ImGui::Begin("Trimming");

    // ムービーファイルの再生開始位置と終了位置
    double in(camera.in), out(camera.out), start(0.0), end(camera.getFrames());
    if (ImGui::SliderScalar("In point", ImGuiDataType_Double, &in, &start, &end, "%.0f")
      && in >= start && in <= camera.out) camera.in = in;
    if (ImGui::SliderScalar("Out point", ImGuiDataType_Double, &out, &start, &end, "%.0f")
      && out >= camera.in && out <= end) camera.out = out;

    // 進捗
    const auto position(camera.getPosition());
    const auto frames(camera.getFrames());
    const auto count(static_cast<unsigned int>(position));
    const auto total(static_cast<unsigned int>(frames));
    char buf[32];
    sprintf_s(buf, sizeof buf, "%u/%u", count, total);
    ImGui::ProgressBar(static_cast<float>(position / frames), ImVec2(0.0f, 0.0f), buf);

    // Trimming ウィンドウの設定終了
    ImGui::End();
  }

  gui.end();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {

}
