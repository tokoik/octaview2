#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main() {
  ofGLWindowSettings settings;

#if defined(TARGET_OPENGLES)
  settings.setGLESVersion(3);
#else
  settings.setGLVersion(4, 1);
#endif

  settings.title = "Octaview 2";
  settings.setSize(1280, 640);
  ofCreateWindow(settings);

  return ofRunApp(new ofApp());
}
