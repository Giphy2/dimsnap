#ifdef Q_OS_WIN

#include "windowsintegration.h"
#include <QDebug>
#include <shellapi.h>
#include <shlobj.h>

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "dwmapi.lib")

WindowsIntegration* WindowsIntegration::m_instance = nullptr;

WindowsIntegration::WindowsIntegration(QObject *parent)
    : QObject(parent)
    , m_mainWindow(nullptr)
{
}

WindowsIntegration::~WindowsIntegration()
{
}

WindowsIntegration* WindowsIntegration::instance()
{
    if (!m_instance) {
        m_instance = new WindowsIntegration();
    }
    return m_instance;
}

void WindowsIntegration::setTaskbarProgress(int percentage)
{
    if (!m_mainWindow) {
        HWND hwnd = FindWindow(nullptr, L"DimSnap");
        if (!hwnd) return;
        m_mainWindow = hwnd;
    }
    
    ITaskbarList3 *pTaskbarList;
    HRESULT hr = CoCreateInstance(CLSID_TaskbarList, NULL, 
                                   CLSCTX_INPROC_SERVER, 
                                   IID_ITaskbarList3, 
                                   (void**)&pTaskbarList);
    
    if (SUCCEEDED(hr)) {
        pTaskbarList->SetProgressValue(m_mainWindow, percentage, 100);
        pTaskbarList->SetProgressState(m_mainWindow, 
                                       percentage > 0 ? TBPF_NORMAL : TBPF_NOPROGRESS);
        pTaskbarList->Release();
    }
}

void WindowsIntegration::flashTaskbarWindow()
{
    if (!m_mainWindow) {
        HWND hwnd = FindWindow(nullptr, L"DimSnap");
        if (!hwnd) return;
        m_mainWindow = hwnd;
    }
    
    FLASHWINFO flashInfo;
    flashInfo.cbSize = sizeof(FLASHWINFO);
    flashInfo.hwnd = m_mainWindow;
    flashInfo.dwFlags = FLASHW_TRAY | FLASHW_TIMERNOFG;
    flashInfo.uCount = 3;
    flashInfo.dwTimeout = 0;
    
    FlashWindowEx(&flashInfo);
}

void WindowsIntegration::enableAcrylicBlur(HWND hwnd)
{
    // Enable acrylic blur effect for Windows 10/11
    HMODULE user32 = GetModuleHandle(L"user32.dll");
    if (user32) {
        auto SetWindowCompositionAttribute = (BOOL(WINAPI*)(HWND, void*))
            GetProcAddress(user32, "SetWindowCompositionAttribute");
        
        if (SetWindowCompositionAttribute) {
            struct ACCENTPOLICY {
                int nAccentState;
                int nFlags;
                int nColor;
                int nAnimationId;
            };
            
            struct WINCOMPATTRDATA {
                int nAttribute;
                void* pData;
                int ulDataSize;
            };
            
            ACCENTPOLICY policy = {3, 0x20, 0x00FFFFFF, 0};
            WINCOMPATTRDATA data = {19, &policy, sizeof(policy)};
            SetWindowCompositionAttribute(hwnd, &data);
        }
    }
}

void WindowsIntegration::setDarkTitleBar(HWND hwnd)
{
    BOOL useDarkMode = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, 
                          &useDarkMode, sizeof(useDarkMode));
}

#endif // Q_OS_WIN
