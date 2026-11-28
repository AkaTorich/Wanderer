// The window thread's message loop for WandererTest --window, as a host runs it: asleep until a message comes (JUCE's own
// runDispatchLoopUntil wakes every millisecond to look, which by itself costs about one per cent of a core).
// Kept apart from JUCE: windows.h only.
#define NOMINMAX
#include <windows.h>

namespace wanderer::test
{
    void pumpMessagesFor (int milliseconds)
    {
        const ULONGLONG end = GetTickCount64() + (ULONGLONG) milliseconds;
        for (;;)
        {
            const ULONGLONG now = GetTickCount64();
            if (now >= end)
                return;
            MsgWaitForMultipleObjectsEx (0, nullptr, (DWORD) (end - now), QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            MSG message;
            while (PeekMessageW (&message, nullptr, 0, 0, PM_REMOVE))
            {
                TranslateMessage (&message);
                DispatchMessageW (&message);
            }
        }
    }
}
