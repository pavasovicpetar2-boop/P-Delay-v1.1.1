#pragma once
#include "PluginProcessor.h"

using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

//==============================================================================
struct Theme
{
    juce::Colour bg, fg, mut, off, ln, tr, knt, dis, dtr;
};

Theme makeLightTheme();   // white background, black text (default)
Theme makeDarkTheme();    // soft charcoal background, light text

float textWidth (const juce::Font& font, const juce::String& text);

//==============================================================================
class PLookAndFeel : public juce::LookAndFeel_V4
{
public:
    PLookAndFeel();

    void setTheme (const Theme& t);
    juce::Font font (float height) const;

    void drawLinearSlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPos, float minSliderPos, float maxSliderPos,
                           juce::Slider::SliderStyle, juce::Slider&) override;
    int getSliderThumbRadius (juce::Slider&) override { return 6; }

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;

    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    juce::Font getPopupMenuFont() override;

    Theme theme;

private:
    juce::String typeface;
};

//==============================================================================
// Two text options (e.g. Stereo | Mono) bound to a choice parameter.
// The selected option is underlined, the other is grey.
class OptionSelector : public juce::Component
{
public:
    OptionSelector (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID,
                    const juce::StringArray& options, PLookAndFeel& laf);

    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent&) override;

    int getSelected() const { return selected; }
    std::function<void()> onChange;

private:
    juce::Rectangle<float> optionBounds (int index) const;

    PLookAndFeel& lf;
    juce::RangedAudioParameter* param = nullptr;
    juce::StringArray options;
    int selected = 0;
    std::unique_ptr<juce::ParameterAttachment> attachment;
};

//==============================================================================
// A thin horizontal slider with its value shown on the right
class SliderRow : public juce::Component
{
public:
    SliderRow (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID,
               PLookAndFeel& laf);

    void resized() override;
    void paint (juce::Graphics&) override;
    void setSplitValueUnits (bool shouldSplit) { splitValueUnits = shouldSplit; repaint(); }

    juce::Slider slider;

private:
    PLookAndFeel& lf;
    bool splitValueUnits = false;
    std::unique_ptr<SliderAttachment> attachment;
};

//==============================================================================
class ThemeButton : public juce::Component
{
public:
    explicit ThemeButton (PLookAndFeel& laf) : lf (laf)
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }

    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (contains (e.getPosition()) && onClick)
            onClick();
    }

    std::function<void()> onClick;

private:
    PLookAndFeel& lf;
};

//==============================================================================
class PDelayEditor : public juce::AudioProcessorEditor
{
public:
    explicit PDelayEditor (PDelayProcessor&);
    ~PDelayEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void updateVisibility();
    void applyTheme (bool dark, bool store);

    PDelayProcessor& proc;
    PLookAndFeel laf;
    bool darkTheme = false;

    juce::Slider mix;
    OptionSelector modeSel, baseSel;
    juce::ComboBox lenLNote, lenRNote;
    SliderRow lenLMs, lenRMs, feedback, saturation, lofi, chorus, flanger, width, highpass, lowpass;
    ThemeButton themeButton;

    std::unique_ptr<SliderAttachment> mixAtt;
    std::unique_ptr<ComboBoxAttachment> lenLNoteAtt, lenRNoteAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PDelayEditor)
};
