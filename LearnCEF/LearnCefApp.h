#pragma once
#include "include/cef_app.h"
#include "include/cef_render_process_handler.h"
#include "include/cef_v8.h"
#include "include/wrapper/cef_closure_task.h"
#include "include/base/cef_callback.h"

#include "LearnCefFileSchemeHandlerFactory.h"

#include <future>
#include <unordered_map>

using namespace std::literals;

class LearnCefApp : 
	public CefApp,
	public CefBrowserProcessHandler,
	public CefRenderProcessHandler,
	public CefV8Handler
{
	struct Invocation_
	{
		CefRefPtr<CefV8Value> pAccept;
		CefRefPtr<CefV8Value> pResolve;
		CefRefPtr<CefV8Context> pV8Context;
		std::future<void> task;
	};

public:
	CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler() override
	{
		return this;
	}

	CefRefPtr<CefRenderProcessHandler> GetRenderProcessHandler() override
	{
		return this;
	}

	void OnContextInitialized() override
	{
		CefRegisterSchemeHandlerFactory("http", "disk", new LearnCefFileSchemeHandlerFactory());
	}

	void OnContextCreated(CefRefPtr<CefBrowser> browser,
		CefRefPtr<CefFrame> frame,
		CefRefPtr<CefV8Context> context) override
	{
		auto global = context->GetGlobal();
		global->SetValue(
			"doStuff",
			CefV8Value::CreateFunction("doStuff", this),
			V8_PROPERTY_ATTRIBUTE_NONE
		);
	}

	bool Execute(const CefString& name,
		CefRefPtr<CefV8Value> object,
		const CefV8ValueList& arguments,
		CefRefPtr<CefV8Value>& retval,
		CefString& exception) override
	{
		const auto id = nextInvocationID_++;
		auto& invocation = invocations_[id];
		invocation.pAccept = arguments[1];
		invocation.pResolve = arguments[2];
		invocation.pV8Context = CefV8Context::GetCurrentContext();
		invocation.task = std::async([this, text = arguments[0]->GetStringValue().ToString(), id] {
			auto ret = MessageBoxA(nullptr, text.c_str(), "hello", MB_SYSTEMMODAL | MB_ICONQUESTION | MB_YESNOCANCEL);

			CefPostTask(TID_RENDERER, base::BindOnce(&LearnCefApp::ResolveDoStuff_, this,
				id, ret == IDYES, ret == IDCANCEL ? "CANCEL"s : ""s
			));
		});
		
		return true;
	}

private:
	void ResolveDoStuff_(uint32_t id, bool yesno, std::string exception)
	{
		auto& invocation = invocations_[id];
		invocation.pV8Context->Enter();
		if (!exception.empty())
		{
			invocation.pResolve->ExecuteFunction({}, CefV8ValueList{ CefV8Value::CreateString(exception) });
		}
		else
		{
			invocation.pAccept->ExecuteFunction({}, CefV8ValueList{ CefV8Value::CreateBool(yesno) });
		}
		invocation.pV8Context->Exit();
		invocations_.erase(id);
	}

	uint32_t nextInvocationID_ = 0;
	std::unordered_map<uint32_t, Invocation_> invocations_;

	IMPLEMENT_REFCOUNTING(LearnCefApp);
};
