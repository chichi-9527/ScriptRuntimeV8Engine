#include "ScriptRuntime.h"
#include <v8.h>
#include <libplatform/libplatform.h>
#include <v8pp/context.hpp>
#include <v8pp/module.hpp>

#include <unordered_map>


static v8::Isolate* g_Isolate = nullptr;
static v8pp::context* g_Context = nullptr;
static std::unique_ptr<v8::Platform> g_Platform = nullptr;
static v8::ArrayBuffer::Allocator* g_Allocator = nullptr;

static EngineLogCallback g_ExeLogFunc = nullptr; // 存放 EXE 的函數地址


// 2. 實作註冊接口
void RegisterEngineLog(EngineLogCallback callback)
{
    g_ExeLogFunc = callback; // EXE 傳入真正的地址後，指針就不為空了
}

// 3. 中轉函數：TS 調用 engine.printLog 時，實際上是運行這裡
void TS_PrintLog(std::string const& message)
{
    if (g_ExeLogFunc)
    {
        g_ExeLogFunc(message.c_str()); // 順著指針，跨越邊界，呼叫 EXE 內部真正的引擎代碼
    }
}

// 4. 用 v8pp 進行繫結
void InitGameBindings(v8::Isolate* isolate, v8::Local<v8::Object> global_object)
{
    v8pp::module my_engine_module(isolate);

    // 把中轉函數註冊給 TS
    my_engine_module.function("printLog", &TS_PrintLog);

    global_object->Set(isolate->GetCurrentContext(),
        v8pp::to_v8(isolate, "engine"),
        my_engine_module.new_instance()).Check();
}

// 5. 實現基礎生命週期
void InitScriptSystem()
{
    
    g_Platform = v8::platform::NewDefaultPlatform();
    v8::V8::InitializePlatform(g_Platform.get());
    v8::V8::Initialize();

    v8::Isolate::CreateParams create_params;
    g_Allocator = v8::ArrayBuffer::Allocator::NewDefaultAllocator();
    create_params.array_buffer_allocator = g_Allocator;
    g_Isolate = v8::Isolate::New(create_params);

    v8::Isolate::Scope isolate_scope(g_Isolate);
    v8::HandleScope handle_scope(g_Isolate);

    g_Context = new v8pp::context(g_Isolate);
    v8::Context::Scope context_scope(g_Context->impl());

    // 載入繫結
    InitGameBindings(g_Isolate, g_Context->impl()->Global());
}

void ExecuteScript(const char* js_code)
{
    if (!g_Context || !g_Isolate) return;
    v8::Isolate::Scope isolate_scope(g_Isolate);
    v8::HandleScope handle_scope(g_Isolate);
    v8::Context::Scope context_scope(g_Context->impl());

    g_Context->run_script(js_code);
}

void ExecuteScriptFile(const char* js_file)
{
    if (!g_Context || !g_Isolate) return;
    v8::Isolate::Scope isolate_scope(g_Isolate);
    v8::HandleScope handle_scope(g_Isolate);
    v8::Context::Scope context_scope(g_Context->impl());

    g_Context->run_file(js_file);
}

void ShutdownScriptSystem()
{
    delete g_Context; g_Context = nullptr;
    g_Isolate->Dispose(); g_Isolate = nullptr;
    v8::V8::Dispose(); v8::V8::DisposePlatform();
    delete g_Allocator; g_Allocator = nullptr;
}