#pragma once

#ifdef SCRIPTRUNTIME_EXPORTS
#define SCRIPT_API __declspec(dllexport)
#else
#define SCRIPT_API __declspec(dllimport)
#endif // SCRIPTRUNTIME_EXPORTS

using EngineLogCallback = void(*)(const char*);

extern "C" 
{
	SCRIPT_API void RegisterEngineLog(EngineLogCallback callback);

	SCRIPT_API void InitScriptSystem();
	SCRIPT_API void ExecuteScript(const char* js_code);
	SCRIPT_API void ExecuteScriptFile(const char* js_file);
	SCRIPT_API void ShutdownScriptSystem();
}
