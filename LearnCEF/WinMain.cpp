#define NOMINMAX
#include <Windows.h>
#include <filesystem>

#include "include/cef_app.h"
#include "include/cef_client.h"

#include "LearnCefClient.h"
#include "LearnCefApp.h"
#include "LearnCefBrowserWindow.h"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	const CefMainArgs mainArgs{ hInstance };
	CefRefPtr<LearnCefApp> pApp = new LearnCefApp{};
	if (const auto code = CefExecuteProcess(mainArgs, pApp, nullptr); code >= 0) 
	{
		return code;
	}

	CefSettings settings;
	settings.no_sandbox = true;
	settings.multi_threaded_message_loop = true;
	CefString(&settings.cache_path).FromString((std::filesystem::current_path() / "cef_cache").string());
	settings.log_severity = LOGSEVERITY_INFO;
	CefString(&settings.log_file).FromString((std::filesystem::current_path() / "cef.log").string());

	if (!CefInitialize(mainArgs, settings, pApp, nullptr))
	{
		MessageBoxA(nullptr, "CefInitialize failed", "CEF", MB_OK | MB_ICONERROR);
		return -1;
	}

	CreateBrowserWindow(hInstance);

	MSG msg;
	while (GetMessageA(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}

	CleanupBrowserWindow(hInstance);
	CefShutdown();

	return static_cast<int>(msg.wParam);
}