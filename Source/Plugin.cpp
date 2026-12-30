#include "Analysis.h"

struct Clonify : juce::AudioProcessor, juce::Thread
{
    Clonify() : AudioProcessor (BusesProperties().withInput ("In", juce::AudioChannelSet::stereo())
                                                 .withOutput ("Out", juce::AudioChannelSet::stereo())),
                Thread ("analysis") {}
    ~Clonify() override { stopThread (4000); }

    // shared state
    juce::SpinLock lock;
    Profile reference;                 // guarded by lock
    Analyzer input;                    // guarded by lock
    juce::String songName;             // guarded by lock
    std::atomic<bool> hasRef { false }, loading { false }, failed { false };
    std::atomic<float> progress { 0 }, amount { 1.0f };
    std::atomic<float> threshold { 0 }, ratio { 1 }, makeup { 0 }, widthGain { 1 };
    std::array<std::atomic<float>, 1024> scope {};
    std::atomic<int> scopePos { 0 };

    juce::dsp::Convolution eq;
