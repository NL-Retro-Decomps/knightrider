// The window procedure of the program: passes the messages on to the application window (NiAppWindow in the program's
// RTTI). The other names are ours.

#include <windows.h>

// The program's calls into other libraries go through this one slot.
extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp
#define IMPORT_CALL(type) (reinterpret_cast<type>(g_unk0x006adec0))

struct CUnkWindowMessage {
    HWND m_window;
    UINT m_message;
    WPARAM m_wParam;
    LPARAM m_lParam;
};

// The functions that take a message return whether they dealt with it.
class CUnkMessageWindow {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual bool OnCommand(int p_code, int p_id, LPARAM p_control); // vtable+0x24
    virtual bool OnPaint(HDC p_context);                            // vtable+0x28
    virtual bool OnErase(HWND p_window);                            // vtable+0x2c
    virtual void V12();
    virtual bool OnCreate(LPARAM p_create);                                     // vtable+0x34
    virtual bool OnSize(int p_width, int p_height, WPARAM p_kind, int p_unk);   // vtable+0x38
    virtual void V15();
    virtual void OnDestroy(int p_unk0, int p_unk1);  // vtable+0x40
    virtual bool OnMove(int p_x, int p_y, int p_unk); // vtable+0x44
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual bool OnOther(CUnkWindowMessage* p_message); // vtable+0x74
};

extern int g_unk0x0065a51c; // trivial_methods.cpp: the application

// Whether the window is gone.
// GLOBAL: KNIGHTRIDER 0x0065a52c
bool g_unk0x0065a52c;

// FUNCTION: KNIGHTRIDER 0x0047fa30
LRESULT __stdcall Unk0x0047fa30(HWND p_window, UINT p_message, WPARAM p_wParam, LPARAM p_lParam)
{
    typedef LRESULT(__stdcall * DefaultProcedure)(HWND, UINT, WPARAM, LPARAM);

    CUnkMessageWindow* application = reinterpret_cast<CUnkMessageWindow*>(g_unk0x0065a51c);
    if (!application) {
        return IMPORT_CALL(DefaultProcedure)(p_window, p_message, p_wParam, p_lParam);
    }
    switch (p_message) {
    case WM_MOVE:
        if (application->OnMove(LOWORD(p_lParam), HIWORD(p_lParam), 0)) {
            return 0;
        }
        break;
    case WM_DESTROY:
        application->OnDestroy(0, 0);
        IMPORT_CALL(void(__stdcall*)(int))(0);
        g_unk0x0065a52c = true;
        return 0;
    case WM_CREATE:
        return application->OnCreate(p_lParam) ? 0 : -1;
    case WM_SIZE:
        if (application->OnSize(LOWORD(p_lParam), HIWORD(p_lParam), p_wParam, 0)) {
            return 0;
        }
        break;
    case WM_COMMAND:
        if (application->OnCommand(HIWORD(p_wParam), LOWORD(p_wParam), p_lParam)) {
            return 0;
        }
        break;
    case WM_ERASEBKGND:
        if (application->OnErase(p_window)) {
            return 0;
        }
        break;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC context = IMPORT_CALL(HDC(__stdcall*)(HWND, PAINTSTRUCT*))(p_window, &paint);
        if (application->OnPaint(context)) {
            IMPORT_CALL(BOOL(__stdcall*)(HWND, const PAINTSTRUCT*))(p_window, &paint);
            return 0;
        }
        IMPORT_CALL(BOOL(__stdcall*)(HWND, const PAINTSTRUCT*))(p_window, &paint);
        break;
    }
    default: {
        CUnkWindowMessage message;
        message.m_window = p_window;
        message.m_message = p_message;
        message.m_wParam = p_wParam;
        message.m_lParam = p_lParam;
        if (application->OnOther(&message)) {
            return 0;
        }
        break;
    }
    }
    return IMPORT_CALL(DefaultProcedure)(p_window, p_message, p_wParam, p_lParam);
}
