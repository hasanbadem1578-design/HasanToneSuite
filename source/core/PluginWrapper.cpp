#include <JuceHeader.h>
#include "PluginProcessor.h"

namespace
{
    const char* const pluginName = "HasanToneSuite";
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

class HasanToneSuiteApplication : public juce::JUCEApplication
{
public:
    juce::AudioProcessor* createMainPluginFilter() override
    {
        return createPluginFilter();
    }
};

START_JUCE_APPLICATION(HasanToneSuiteApplication)
