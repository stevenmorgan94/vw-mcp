//
//  HeadlessHost.cpp
//

#include "HeadlessHost.h"
#include "Bridge.h"
#include "ScriptRunner.h"
#include "palette/StatusPalette.h"

#if GS_MAC
#include <os/log.h>
#elif _WINDOWS
#include <Windows.h>
#endif

using namespace VectorWorks::Extension;

namespace VwMcp
{
    void Log(const char* message)
    {
#if GS_MAC
        static os_log_t sLog = os_log_create("vw-mcp", "plugin");
        os_log(sLog, "%{public}s", message);
#elif _WINDOWS
        ::OutputDebugStringA("[vw-mcp] ");
        ::OutputDebugStringA(message);
        ::OutputDebugStringA("\n");
#endif
    }

    CHeadlessHost::CHeadlessHost(CallBackPtr)
    {
    }

    CHeadlessHost::~CHeadlessHost()
    {
    }

    void CHeadlessHost::Init(IObjUpdateSupportContext* context)
    {
        // Runs at Vectorworks launch, on the main thread, before any document exists. The bridge stays
        // off: the user turns it on from the status palette (Help > vw-mcp Status..., Start), so nothing
        // listens and no discovery file exists until they do. The one exception is the unattended sweep:
        // the SWEEP_MODE marker (a developer-only file in the data folder) starts it here.
        Bridge::Init();
        if (context)
        {
            context->AcceptNotification(kNotifyBeforeApplicationQuit);
            context->AcceptNotification(kNotifyApplicationShutdown);
        }
        if (SweepMode())
        {
            Log("IObjUpdateSupport::Init: SWEEP_MODE marker present, starting the bridge");
            Bridge::Start();
        }
        else
            Log("IObjUpdateSupport::Init: bridge off until the user starts it in the status palette");
    }

    void CHeadlessHost::OnNotification(IObjUpdateSupportContext* context)
    {
        if (!context) return;
        StatusID which = 0;
        StatusData data = 0;
        context->GetNotification(which, data);
        if (which == kNotifyBeforeApplicationQuit || which == kNotifyApplicationShutdown)
            Bridge::Stop();
    }
}
