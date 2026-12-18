#include "PluginEditor.h"

namespace
{
    constexpr int optionColumnX = 380;
    constexpr int secondaryColumnX = 488;
}

//==============================================================================
Theme makeLightTheme()
{
    return { juce::Colour (0xffffffff),   // bg
             juce::Colour (0xff000000),   // fg
             juce::Colour (0xff8a8a8a),   // section headers
             juce::Colour (0xff9a9a9a),   // unselected option
             juce::Colour (0xffe2e2e2),   // section lines
             juce::Colour (0xffcfcfcf),   // slider track
             juce::Colour (0xffd8d8d8),   // knob track
             juce::Colour (0xffbdbdbd),   // disabled
             juce::Colour (0xffe6e6e6) }; // disabled track
}

Theme makeDarkTheme()
{
    return { juce::Colour (0xff212121),
             juce::Colour (0xffefefef),
             juce::Colour (0xff8f8f8f),
             juce::Colour (0xff858585),
             juce::Colour (0xff363636),
             juce::Colour (0xff4e4e4e),
             juce::Colour (0xff3e3e3e),
             juce::Colour (0xff666666),
             juce::Colour (0xff363636) };
}

float textWidth (const juce::Font& font, const juce::String& text)
{
    juce::GlyphArrangement ga;
    ga.addLineOfText (font, text, 0.0f, 0.0f);
    return ga.getBoundingBox (0, -1, true).getWidth();
}

//==============================================================================
static juce::String pickTypeface()
{
    // Futura first. If it is not installed, fall back to similar geometric fonts.
    const auto names = juce::Font::findAllTypefaceNames();
    for (auto* n : { "Futura", "Futura PT", "Jost", "Century Gothic", "Avenir Next", "Avenir", "Segoe UI" })
        if (names.contains (n, true))
            return n;
    return juce::Font::getDefaultSansSerifFontName();
}

PLookAndFeel::PLookAndFeel()
{
    typeface = pickTypeface();
    setTheme (makeLightTheme());
}

void PLookAndFeel::setTheme (const Theme& t)
{
    theme = t;
    setColour (juce::ComboBox::textColourId, t.fg);
    setColour (juce::ComboBox::backgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
    setColour (juce::PopupMenu::backgroundColourId, t.bg);
    setColour (juce::PopupMenu::textColourId, t.fg);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, t.ln);
    setColour (juce::PopupMenu::highlightedTextColourId, t.fg);
}

juce::Font PLookAndFeel::font (float height) const
{
    return juce::Font (juce::FontOptions (typeface, height, juce::Font::plain));
}

void PLookAndFeel::drawLinearSlider (juce::Graphics& g, int, int y, int, int height,
                                     float sliderPos, float minSliderPos, float maxSliderPos,
                                     juce::Slider::SliderStyle, juce::Slider& s)
{
    const bool enabled = s.isEnabled();
    const float cy = (float) y + (float) height * 0.5f;

    g.setColour (enabled ? theme.tr : theme.dtr);
    g.drawLine (minSliderPos, cy, maxSliderPos, cy, 1.5f);

    if (enabled)
    {
        g.setColour (theme.fg);
        g.drawLine (minSliderPos, cy, sliderPos, cy, 1.5f);
    }

    g.setColour (enabled ? theme.fg : theme.dis);
    g.fillEllipse (sliderPos - 6.0f, cy - 6.0f, 12.0f, 12.0f);
}

void PLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                     float pos, float startAngle, float endAngle, juce::Slider&)
{
    const float cx = (float) x + (float) width * 0.5f;
    const float cy = (float) y + (float) height * 0.5f;
    const float angle = startAngle + pos * (endAngle - startAngle);
    const float arcR = 40.0f;

    juce::Path track;
    track.addCentredArc (cx, cy, arcR, arcR, 0.0f, startAngle, endAngle, true);
    g.setColour (theme.knt);
    g.strokePath (track, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    juce::Path value;
    value.addCentredArc (cx, cy, arcR, arcR, 0.0f, startAngle, angle, true);
    g.setColour (theme.fg);
    g.strokePath (value, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    const float innerR = 28.0f;
    g.setColour (theme.bg);
    g.fillEllipse (cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);
    g.setColour (theme.fg);
    g.drawEllipse (cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f, 1.5f);

    const float len = 24.0f;
    const float px = cx + len * std::sin (angle);
    const float py = cy - len * std::cos (angle);
    g.drawLine (cx, cy, px, py, 3.0f);
}

void PLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool,
                                 int, int, int, int, juce::ComboBox&)
{
    const float w = (float) width, h = (float) height;

    // underline
    g.setColour (theme.fg);
    g.drawLine (0.0f, h - 1.0f, w, h - 1.0f, 1.0f);

    // chevron
    juce::Path chevron;
    chevron.startNewSubPath (w - 17.0f, h * 0.5f - 3.0f);
    chevron.lineTo (w - 12.0f, h * 0.5f + 3.0f);
    chevron.lineTo (w - 7.0f, h * 0.5f - 3.0f);
    g.strokePath (chevron, juce::PathStrokeType (1.5f));
}

juce::Font PLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return font (19.0f);
}

void PLookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    label.setBounds (0, 0, box.getWidth() - 22, box.getHeight());
    label.setFont (getComboBoxFont (box));
    label.setJustificationType (juce::Justification::centredLeft);
    label.setBorderSize (juce::BorderSize<int> (0));
}

juce::Font PLookAndFeel::getPopupMenuFont()
{
    return font (18.0f);
}

//==============================================================================
OptionSelector::OptionSelector (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID,
                                const juce::StringArray& opts, PLookAndFeel& laf)
    : lf (laf), param (apvts.getParameter (paramID)), options (opts)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);

    attachment = std::make_unique<juce::ParameterAttachment> (*param, [this] (float v)
    {
        selected = juce::jlimit (0, options.size() - 1, (int) std::lround (v));
        repaint();
        if (onChange)
            onChange();
    });
    attachment->sendInitialUpdate();
}

juce::Rectangle<float> OptionSelector::optionBounds (int index) const
{
    const auto f = lf.font (19.0f);
    const float x = index == 0 ? 5.0f : (float) (secondaryColumnX - optionColumnX);
    return { x, 4.0f, textWidth (f, options[index]), 26.0f };
}

void OptionSelector::paint (juce::Graphics& g)
{
    g.setFont (lf.font (19.0f));

    for (int i = 0; i < options.size(); ++i)
    {
        const auto b = optionBounds (i);
        const bool on = (i == selected);

        g.setColour (on ? lf.theme.fg : lf.theme.off);
        g.drawSingleLineText (options[i], (int) b.getX(), 22);

        if (on)
        {
            g.setColour (lf.theme.fg);
            g.fillRect (b.getX(), 28.0f, b.getWidth(), 2.0f);
        }
    }
}

void OptionSelector::mouseUp (const juce::MouseEvent& e)
{
    for (int i = 0; i < options.size(); ++i)
    {
        if (optionBounds (i).expanded (6.0f, 4.0f).contains (e.position))
        {
            if (i != selected)
            {
                selected = i;
                repaint();
                attachment->setValueAsCompleteGesture ((float) i);
                if (onChange)
                    onChange();
            }
            return;
        }
    }
}

//==============================================================================
SliderRow::SliderRow (juce::AudioProcessorValueTreeState& apvts, const juce::String& paramID,
                      PLookAndFeel& laf)
    : lf (laf)
{
    setInterceptsMouseClicks (false, true);

    slider.setSliderStyle (juce::Slider::LinearHorizontal);
    slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    slider.onValueChange = [this] { repaint(); };
    addAndMakeVisible (slider);

    attachment = std::make_unique<SliderAttachment> (apvts, paramID, slider);
}

void SliderRow::resized()
{
    constexpr int labelWidth = 112;
    constexpr int valueWidth = 86;
    slider.setBounds (labelWidth, 4, juce::jmax (0, getWidth() - labelWidth - valueWidth), 24);
}

void SliderRow::paint (juce::Graphics& g)
{
    g.setColour (slider.isEnabled() ? lf.theme.fg : lf.theme.dis);
    g.setFont (lf.font (19.0f));
    g.drawSingleLineText (getName(), 0, 22);
    const auto value = slider.getTextFromValue (slider.getValue());
    const int separator = value.lastIndexOfChar (' ');
    if (splitValueUnits && separator > 0)
    {
        g.drawSingleLineText (value.substring (0, separator), getWidth() - 42, 22,
                              juce::Justification::right);
        g.drawSingleLineText (value.substring (separator + 1), getWidth() - 38, 22);
    }
    else
    {
        g.drawSingleLineText (value, getWidth(), 22, juce::Justification::right);
    }
}

//==============================================================================
void ThemeButton::paint (juce::Graphics& g)
{
    const auto c = getLocalBounds().getCentre().toFloat();
    g.setColour (lf.theme.fg);
    g.drawEllipse (c.x - 9.0f, c.y - 9.0f, 18.0f, 18.0f, 1.5f);

    juce::Path half;
    half.addPieSegment (c.x - 9.0f, c.y - 9.0f, 18.0f, 18.0f, 0.0f,
                        juce::MathConstants<float>::pi, 0.0f);
    g.fillPath (half);
}

//==============================================================================
PDelayEditor::PDelayEditor (PDelayProcessor& p)
    : juce::AudioProcessorEditor (&p),
      proc (p),
      modeSel (p.apvts, pd::ids::mode, { "Stereo", "Mono" }, laf),
      baseSel (p.apvts, pd::ids::base, { "Musical", "Time" }, laf),
      lenLMs (p.apvts, pd::ids::lenLMs, laf),
      lenRMs (p.apvts, pd::ids::lenRMs, laf),
      feedback (p.apvts, pd::ids::feedback, laf),
      saturation (p.apvts, pd::ids::saturation, laf),
      lofi (p.apvts, pd::ids::lofi, laf),
      chorus (p.apvts, pd::ids::modulation, laf),
      flanger (p.apvts, pd::ids::flanger, laf),
      width (p.apvts, pd::ids::width, laf),
      highpass (p.apvts, pd::ids::highpass, laf),
      lowpass (p.apvts, pd::ids::lowpass, laf),
      themeButton (laf)
{
    setLookAndFeel (&laf);

    // Mix knob
    mix.setSliderStyle (juce::Slider::RotaryVerticalDrag);
    mix.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    mix.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                             juce::MathConstants<float>::pi * 2.75f, true);
    mix.setMouseDragSensitivity (200);
    mix.onValueChange = [this] { repaint(); };
    addAndMakeVisible (mix);
    mixAtt = std::make_unique<SliderAttachment> (p.apvts, pd::ids::mix, mix);

    // Note dropdowns
    for (auto* c : { &lenLNote, &lenRNote })
    {
        c->addItemList (pd::kNoteNames, 1);
        c->setJustificationType (juce::Justification::centredLeft);
        c->setWantsKeyboardFocus (false);
        addAndMakeVisible (*c);
    }
    lenLNoteAtt = std::make_unique<ComboBoxAttachment> (p.apvts, pd::ids::lenLNote, lenLNote);
    lenRNoteAtt = std::make_unique<ComboBoxAttachment> (p.apvts, pd::ids::lenRNote, lenRNote);

    addAndMakeVisible (modeSel);
    addAndMakeVisible (baseSel);
    modeSel.onChange = [this] { updateVisibility(); };
    baseSel.onChange = [this] { updateVisibility(); };

    lenLMs.setName ("Length L");
    lenRMs.setName ("Length R");
    feedback.setName ("Feedback");
    saturation.setName ("Saturation");
    lofi.setName ("LoFi");
    chorus.setName ("Chorus");
    flanger.setName ("Flanger");
    width.setName ("Width");
    highpass.setName ("Highpass");
    lowpass.setName ("Lowpass");
    highpass.setSplitValueUnits (true);
    lowpass.setSplitValueUnits (true);
    for (auto* r : { &lenLMs, &lenRMs, &feedback, &saturation, &lofi, &chorus, &flanger, &width, &highpass, &lowpass })
        addAndMakeVisible (*r);

    addAndMakeVisible (themeButton);
    themeButton.onClick = [this] { applyTheme (! darkTheme, true); };

    const bool startDark = (int) proc.apvts.state.getProperty ("theme", 0) == 1;
    applyTheme (startDark, false);

    setSize (1000, 500);
    updateVisibility();
}

PDelayEditor::~PDelayEditor()
{
    setLookAndFeel (nullptr);
}

void PDelayEditor::applyTheme (bool dark, bool store)
{
    darkTheme = dark;
    laf.setTheme (dark ? makeDarkTheme() : makeLightTheme());
    if (store)
        proc.apvts.state.setProperty ("theme", dark ? 1 : 0, nullptr);
    sendLookAndFeelChange();
    repaint();
}

void PDelayEditor::updateVisibility()
{
    const bool mono = modeSel.getSelected() == 1;
    const bool timeBase = baseSel.getSelected() == 1;

    lenLMs.setName (mono ? "Length" : "Length L");
    lenLMs.repaint();
    lenLNote.setVisible (! timeBase);
    lenLMs.setVisible (timeBase);
    lenRNote.setVisible (! timeBase && ! mono);
    lenRMs.setVisible (timeBase && ! mono);

    width.slider.setEnabled (! mono);
    width.repaint();
    repaint();
}

void PDelayEditor::paint (juce::Graphics& g)
{
    const auto& t = laf.theme;
    g.fillAll (t.bg);

    auto text = [&] (const juce::String& s, float size, int x, int baseline, juce::Colour colour)
    {
        g.setColour (colour);
        g.setFont (laf.font (size));
        g.drawSingleLineText (s, x, baseline);
    };
    auto section = [&] (const juce::String& s, int x, int baseline, int right)
    {
        const auto f = laf.font (16.0f).withExtraKerningFactor (0.14f);
        g.setFont (f);
        g.setColour (t.mut);
        g.drawSingleLineText (s, x, baseline);
        g.setColour (t.ln);
        g.drawLine ((float) x + textWidth (f, s) + 12.0f, (float) baseline - 5.0f,
                    (float) right, (float) baseline - 5.0f, 1.0f);
    };

    text ("P-Delay", 32.0f, 28, 46, t.fg);
    text ("DELAY PROCESSOR", 14.0f, 180, 43, t.mut);
    g.setColour (t.ln);
    g.drawHorizontalLine (70, 28.0f, 972.0f);
    g.drawVerticalLine (158, 92.0f, 454.0f);
    g.drawVerticalLine (576, 92.0f, 454.0f);
    g.drawHorizontalLine (464, 28.0f, 972.0f);

    g.setColour (t.fg);
    g.setFont (laf.font (19.0f));
    g.drawSingleLineText ("Mix", 79, 171, juce::Justification::horizontallyCentred);
    g.drawSingleLineText (mix.getTextFromValue (mix.getValue()), 79, 330,
                          juce::Justification::horizontallyCentred);

    section ("DELAY", 180, 108, 552);
    text ("Mode", 19.0f, 180, 150, t.fg);
    text ("Base", 19.0f, 180, 188, t.fg);
    if (baseSel.getSelected() == 0)
    {
        const bool mono = modeSel.getSelected() == 1;
        text (mono ? "Length" : "Length L", 19.0f, 180, 238, t.fg);
        text ("Note", 19.0f, secondaryColumnX, 238, t.mut);
        if (! mono)
        {
            text ("Length R", 19.0f, 180, 276, t.fg);
            text ("Note", 19.0f, secondaryColumnX, 276, t.mut);
        }
    }

    section ("COLOR", 600, 108, 972);
    section ("EQ", 600, 350, 972);
}

void PDelayEditor::resized()
{
    mix.setBounds (34, 205, 90, 90);
    modeSel.setBounds (optionColumnX, 128, 200, 32);
    baseSel.setBounds (optionColumnX, 166, 200, 32);
    lenLNote.setBounds (385, 217, 90, 30);
    lenRNote.setBounds (385, 255, 90, 30);
    lenLMs.setBounds (180, 216, 372, 32);
    lenRMs.setBounds (180, 254, 372, 32);
    feedback.setBounds (180, 366, 372, 32);
    width.setBounds (180, 404, 372, 32);
    lofi.setBounds (600, 128, 372, 32);
    saturation.setBounds (600, 178, 372, 32);
    chorus.setBounds (600, 228, 372, 32);
    flanger.setBounds (600, 278, 372, 32);
    highpass.setBounds (600, 366, 372, 32);
    lowpass.setBounds (600, 404, 372, 32);
    themeButton.setBounds (932, 14, 40, 40);
}
