#include <windows.h>
#include <unknwn.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <string>

#include "alt_f4.h"
#include "borderless.h"
#include "clips.h"
#include "device_scan.h"
#include "glide.h"
#include "grapple.h"
#include "hook.h"
#include "keybinds.h"
#include "mouse_controls.h"
#include "orbit_camera.h"
#include "pause_save.h"
#include "player2.h"
#include "studs.h"
#include "vehicle.h"
#include "vsync_default.h"

namespace {

HMODULE self;

using DirectInput8CreateFn = HRESULT(WINAPI*)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN);
DirectInput8CreateFn gameDirectInput8Create;

// The game's DirectInput factory call, so the device scan fix can attach to the object it creates.
HRESULT WINAPI OnDirectInput8Create(HINSTANCE instance, DWORD version, REFIID riid, LPVOID* out, LPUNKNOWN outer) {
  HRESULT hr = gameDirectInput8Create(instance, version, riid, out, outer);
  if (SUCCEEDED(hr) && riid.Data1 == 0xBF798030) devscan::Attach(*out);  // IID_IDirectInput8A
  return hr;
}

void Install() {
  static bool done;
  if (done) return;
  done = true;

  std::string ini(MAX_PATH, '\0');
  ini.resize(GetModuleFileNameA(self, ini.data(), MAX_PATH));
  ini = ini.substr(0, ini.find_last_of('\\') + 1) + "LegoArkham.ini";

  HMODULE game = GetModuleHandleA(nullptr);
  hook::Import(game, "dinput8.dll", "DirectInput8Create", &OnDirectInput8Create, gameDirectInput8Create);
  clips::Install(ini);
  altf4::Install(game);
  vsync::DefaultOn(game);
  devscan::Install();
  if (GetPrivateProfileIntA("Display", "Borderless", 1, ini.c_str())) borderless::Install(game);
  if (GetPrivateProfileIntA("Players", "F2Toggle", 1, ini.c_str())) player2::Install();
  if (GetPrivateProfileIntA("Controls", "Mouse", 1, ini.c_str())) mousectl::Install(ini);
  if (GetPrivateProfileIntA("Controls", "ArkhamKeys", 1, ini.c_str())) keybinds::Install();
  if (GetPrivateProfileIntA("Controls", "Grapple", 1, ini.c_str())) grapple::Install(ini);
  if (GetPrivateProfileIntA("Vehicle", "Enabled", 1, ini.c_str())) vehicle::Install(ini);
  studs::Install();
  if (GetPrivateProfileIntA("Gameplay", "PauseMenuSave", 1, ini.c_str())) pausesave::Install();
  if (GetPrivateProfileIntA("Gameplay", "Glide", 1, ini.c_str())) {
    char boost[32];
    GetPrivateProfileStringA("Gameplay", "GlideBoost", "1.0", boost, sizeof(boost), ini.c_str());
    glide::Install(std::clamp(static_cast<float>(atof(boost)), 0.0f, 10.0f), ini);
  }
  if (GetPrivateProfileIntA("Camera", "Orbit", 1, ini.c_str())) {
    char distance[32];
    GetPrivateProfileStringA("Camera", "Distance", "2.0", distance, sizeof(distance), ini.c_str());
    orbit::Install(std::clamp(static_cast<float>(atof(distance)), 0.5f, 10.0f),
                   GetPrivateProfileIntA("Camera", "Collision", 1, ini.c_str()) != 0, ini);
  }
}

}  // namespace

// Ultimate ASI Loader calls this once the game's own startup code runs, outside the loader lock.
extern "C" __declspec(dllexport) void InitializeASI() { Install(); }

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    self = module;
    DisableThreadLibraryCalls(module);
  }
  return TRUE;
}
