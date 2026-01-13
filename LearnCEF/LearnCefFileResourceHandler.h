#pragma once
#include "include/cef_resource_handler.h"
#include "include/cef_parser.h"
#include <fstream>
#include <string>
#include <filesystem>

class LearnCefFileResourceHandler :
	public CefResourceHandler
{
public:
	bool Open(
		CefRefPtr<CefRequest> pRequest,
		bool& handleRequest,
		CefRefPtr<CefCallback> pCallback
	) override
	{
		handleRequest = true;
		CefURLParts urlParts;
		CefParseURL(pRequest->GetURL(), urlParts);
		const auto path = "dist" / std::filesystem::path{CefString(&urlParts.path).ToString()}.relative_path();
		fileSize_ = static_cast<int64_t>(std::filesystem::file_size(path));
		auto ext = path.extension().string();
		ext.erase(std::remove(ext.begin(), ext.end(), '.'), ext.end());
		if (!ext.empty())
		{
			fileMimeType_ = CefGetMimeType(ext);
		}

		fileStream_ = std::ifstream(path, std::ios::binary);

		return bool(fileStream_);
	}

	void GetResponseHeaders(
		CefRefPtr<CefResponse> pResponse,
		int64_t& responseLength,
		CefString& redirectUrl
	) override
	{
		if (!fileMimeType_.empty())
		{
			pResponse->SetMimeType(fileMimeType_);
		}
		pResponse->SetStatus(200);
		responseLength = fileSize_;
	}

	void Cancel() override
	{

	}

	bool Read(
		void* dataOut,
		int bytesToRead,
		int& bytesRead,
		CefRefPtr<CefResourceReadCallback> pCallback
	) override
	{
		if (!dataOut)
		{
			bytesRead = -2;
			return false;
		}

		fileStream_.read(static_cast<char*>(dataOut), bytesToRead);
		bytesRead = static_cast<int>(fileStream_.gcount());

		return bytesRead > 0;
	}
private:
	std::ifstream fileStream_;
	int64_t fileSize_ = 0;
	std::string fileMimeType_;

	IMPLEMENT_REFCOUNTING(LearnCefFileResourceHandler);
};