#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <atomic>
#include <vector>

namespace pd
{
    // Musical lengths, ordered from longest to shortest.
    // D = dotted (1.5 x the plain note), T = triplet (2/3 of the plain note).
    inline constexpr int kNumNotes = 16;
    inline const juce::StringArray kNoteNames { "1/1D", "1/1", "1/2D", "1/2", "1/4D", "1/4",
                                                "1/8D", "1/8", "1/16D", "1/8T", "1/16",
                                                "1/32D", "1/16T", "1/32", "1/64D", "1/64" };
    // Length of each note in quarter notes
    inline constexpr float kNoteQuarters[kNumNotes] = { 6.0f, 4.0f, 3.0f, 2.0f, 1.5f, 1.0f,
                                                        0.75f, 0.5f, 0.375f, 1.0f / 3.0f, 0.25f,
                                                        0.1875f, 1.0f / 6.0f, 0.125f, 0.09375f, 0.0625f };
    // Index of "1/4" in the list above (default for both channels)
    inline constexpr int kDefaultNote = 5;

    namespace ids
    {
        inline constexpr const char* mix        = "mix";
        inline constexpr const char* mode       = "mode";
        inline constexpr const char* base       = "base";
        inline constexpr const char* lenLNote   = "lenLNote";
        inline constexpr const char* lenRNote   = "lenRNote";
        inline constexpr const char* lenLMs     = "lenLMs";
        inline constexpr const char* lenRMs     = "lenRMs";
        inline constexpr const char* feedback   = "feedback";
        inline constexpr const char* saturation = "saturation";
        inline constexpr const char* width      = "width";
        inline constexpr const char* lofi       = "lofi";
        inline constexpr const char* modulation = "modulation";
        inline constexpr const char* flanger = "flanger";
        inline constexpr const char* highpass   = "highpass";
        inline constexpr const char* lowpass    = "lowpass";
    }

    // Simple double-precision biquad (RBJ cookbook), transposed direct form II
    struct Biquad
    {
        double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;

        void reset() { z1 = z2 = 0.0; }
        void setLowpass (double sampleRate, double freq, double q);
        void setHighpass (double sampleRate, double freq, double q);

        inline float process (float x)
        {
            const double xd = (double) x;
            const double y = b0 * xd + z1;
            z1 = b1 * xd - a1 * y + z2;
            z2 = b2 * xd - a2 * y;
            return (float) y;
        }
    };
}

class PDelayProcessor : public juce::AudioProcessor
{
public:
    PDelayProcessor();
    ~PDelayProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "P-Delay"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 12.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    struct Channel
    {
        std::vector<float> buf;
        pd::Biquad hp[2], lp[2];   // two 12 dB/oct stages each = 24 dB/oct
        juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> delay;
        float inE = 0.0f, outE = 0.0f;   // envelope followers for saturation auto gain
        float lofiLow = 0.0f, lofiHold = 0.0f;
        std::vector<float> flangeBuf;
    };

    inline float saturate (Channel& c, float x, float sat);

    Channel ch[2];
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixS, fbS, satS, widthS, lofiS, modS;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> lofiRateS, lofiFilterS;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> flangeS;

    std::atomic<float>* pMix = nullptr;
    std::atomic<float>* pMode = nullptr;
    std::atomic<float>* pBase = nullptr;
    std::atomic<float>* pLenLNote = nullptr;
    std::atomic<float>* pLenRNote = nullptr;
    std::atomic<float>* pLenLMs = nullptr;
    std::atomic<float>* pLenRMs = nullptr;
    std::atomic<float>* pFeedback = nullptr;
    std::atomic<float>* pSaturation = nullptr;
    std::atomic<float>* pWidth = nullptr;
    std::atomic<float>* pLofi = nullptr;
    std::atomic<float>* pModulation = nullptr;
    std::atomic<float>* pFlanger = nullptr;
    std::atomic<float>* pHighpass = nullptr;
    std::atomic<float>* pLowpass = nullptr;

    double sr = 44100.0;
    double modulationPhase = 0.0;
    double flangerPhase = 0.0;
    int flangeSize = 0, flangeWritePos = 0;
    float lofiPhase = 1.0f;
    int bufSize = 0;
    int writePos = 0;
    bool needsDelayInit = true;
    float lastHp = -1.0f, lastLp = -1.0f;
    bool hpWasOn = false, lpWasOn = false;
    float envAttack = 0.1f, envRelease = 0.001f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PDelayProcessor)
};
