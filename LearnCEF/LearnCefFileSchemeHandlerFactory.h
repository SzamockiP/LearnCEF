#pragma once
#include "include/cef_scheme.h"
#include "LearnCefFileResourceHandler.h"

class LearnCefFileSchemeHandlerFactory :
	public CefSchemeHandlerFactory
{
public:
	CefRefPtr<CefResourceHandler> Create(
		CefRefPtr<CefBrowser> browser,
		CefRefPtr<CefFrame> frame,
		const CefString& scheme_name,
		CefRefPtr<CefRequest> request) override
	{
		return new LearnCefFileResourceHandler{};
	}

	IMPLEMENT_REFCOUNTING(LearnCefFileSchemeHandlerFactory);
};