#include "plugin_processor.h"

// The entry point JUCE's plugin wrappers call (kept apart so the test program can use the processor too)
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new wanderer::WandererProcessor();
}
