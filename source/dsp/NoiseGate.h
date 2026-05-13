#pragma once

#include <JuceHeader.h>

namespace hasantone::dsp
{

/**
 * Noise Gate module
 * Real-time safe, zero-latency gating
 */
class NoiseGate
{
public:
    NoiseGate()
        : threshold(-40.0f),
          range(1.0f),
          attack(0.001f),
          release(0.1f),
          envelope(0.0f),
          sampleRate(44100.0)
    {
        updateCoefficients();
    }

    void prepare(double newSampleRate, int /*samplesPerBlock*/)
    {
        sampleRate = newSampleRate;
        envelope = 0.0f;
        updateCoefficients();
    }

    void reset()
    {
        envelope = 0.0f;
    }

    void process(juce::AudioBuffer<float>& buffer)
    {
        auto numChannels = buffer.getNumChannels();
        auto numSamples = buffer.getNumSamples();

        for (int channel = 0; channel < numChannels; ++channel)
        {
            auto* data = buffer.getWritePointer(channel);
            
            for (int sample = 0; sample < numSamples; ++sample)
            {
                // Sidechain: detect input level (absolute value)
                float inputLevel = juce::Decibels::gainToDecibels(juce::jabs(data[sample]));
                
                // Envelope follower
                if (inputLevel > threshold)
                {
                    // Attack: fast rise when above threshold
                    envelope = attackCoeff * envelope + (1.0f - attackCoeff) * 1.0f;
                }
                else
                {
                    // Release: slower fall when below threshold
                    envelope = releaseCoeff * envelope + (1.0f - releaseCoeff) * 0.0f;
                }
                
                // Apply gain reduction
                float gain = juce::jmap(envelope, 1.0f - range, 1.0f);
                data[sample] *= gain;
            }
        }
    }

    // Parameters
    void setThreshold(float dB) { threshold = juce::jlimit(-80.0f, 0.0f, dB); }
    void setRange(float r) { range = juce::jlimit(0.0f, 1.0f, r); }
    void setAttack(float seconds) { attack = juce::jlimit(0.001f, 0.1f, seconds); updateCoefficients(); }
    void setRelease(float seconds) { release = juce::jlimit(0.01f, 1.0f, seconds); updateCoefficients(); }

    float getThreshold() const { return threshold; }
    float getRange() const { return range; }
    float getAttack() const { return attack; }
    float getRelease() const { return release; }

private:
    void updateCoefficients()
    {
        attackCoeff = juce::jexp(-1.0f / (attack * sampleRate));
        releaseCoeff = juce::jexp(-1.0f / (release * sampleRate));
    }

    // Parameters
    float threshold;  // dB, -80 to 0
    float range;      // 0 to 1 (full gating to no gating)
    float attack;     // seconds
    float release;    // seconds
    
    // State
    float envelope;
    double sampleRate;
    
    // Coefficients
    float attackCoeff;
    float releaseCoeff;
};

} // namespace hasantone::dsp
