#pragma once

#include <JuceHeader.h>
#include "NoiseGate.h"

// V1 Chain: Input -> Gate -> Amp -> EQ -> Cab -> Delay -> Reverb -> Output

namespace hasantone::dsp
{

class DspChain
{
public:
    DspChain() = default;
    
    void prepare(double sampleRate, int samplesPerBlock)
    {
        gate.prepare(sampleRate, samplesPerBlock);
        // Future modules:
        // amp.prepare(sampleRate, samplesPerBlock);
        // eq.prepare(sampleRate, samplesPerBlock);
        // cab.prepare(sampleRate, samplesPerBlock);
        // delay.prepare(sampleRate, samplesPerBlock);
        // reverb.prepare(sampleRate, samplesPerBlock);
        juce::ignoreUnused(samplesPerBlock);
    }
    
    void reset()
    {
        gate.reset();
        // Future: amp.reset(); eq.reset(); etc.
    }
    
    void process(juce::AudioBuffer<float>& buffer)
    {
        // Process through chain
        gate.process(buffer);
        // Future: amp.process(buffer); eq.process(buffer); etc.
    }
    
    // Gate access for parameter updates
    NoiseGate& getGate() { return gate; }
    const NoiseGate& getGate() const { return gate; }
    
private:
    NoiseGate gate;
    // Future: AmpSim amp; ThreeBandEQ eq; CabSim cab; Delay delay; Reverb reverb;
};

} // namespace hasantone::dsp
