#include <JuceHeader.h>


namespace
{
    const juce::Colour labelBlue { 0xff2c5e8a };
    const juce::Colour chassisBeige { 0xffc8c2b6 };
    const juce::Colour akaiRed { 0xffc20439 };
    const juce::Colour panelBlue { 0xff0c30e6 };
}

using namespace juce;

class mLookAndFeel : public juce::LookAndFeel_V4
{
    public:
        mLookAndFeel() {
      
          // setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
          // setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(panelBlue));

        };
        ~mLookAndFeel() {};

        juce::Label* createSliderTextBox(juce::Slider& slider) override
        {
            auto* label = LookAndFeel_V4::createSliderTextBox(slider);

            auto tf = juce::Typeface::createSystemTypefaceFor(BinaryData::LiberationMonoRegular_ttf, BinaryData::LiberationMonoRegular_ttfSize);

            label->setFont(juce::Font(juce::FontOptions(tf).withHeight(16.0f)));
            label->setColour(juce::Label::textColourId, juce::Colours::white);
            label->setColour(juce::Label::backgroundColourId, juce::Colour(panelBlue));
            label->setColour(juce::Label::textWhenEditingColourId, juce::Colour(panelBlue));
            label->setColour(juce::Label::backgroundWhenEditingColourId, juce::Colours::white);
            label->setColour(juce::Label::outlineWhenEditingColourId, juce::Colours::white);
            label->setColour(juce::TextEditor::highlightColourId, juce::Colours::white);
            label->setColour(juce::TextEditor::highlightedTextColourId, juce::Colour(panelBlue));
            label->setColour(juce::CaretComponent::caretColourId, juce::Colour(akaiRed));
            label->setJustificationType(juce::Justification::centred);
            return label;
        };


    void drawRotarySlider (Graphics& g, int x, int y, int width, int height, float sliderPos,
                                       const float rotaryStartAngle, const float rotaryEndAngle, Slider& slider)
    {
        auto bounds = Rectangle<int> (x, y, width, height).toFloat().reduced (4);
        auto center = bounds.getCentre();
        auto radius = jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
		const int pointsNum = 21;
		const float pointsRadius = radius * 0.05f;
		const float ringRadius = radius - pointsRadius;

		for(int i = 0; i < pointsNum; i++){
			const float proportion = float(i) / float((pointsNum - 1));
			const float dotAngle = rotaryStartAngle + proportion * (rotaryEndAngle - rotaryStartAngle); 
			const auto dotCenter = center.getPointOnCircumference(ringRadius, dotAngle);
			const bool active = sliderPos > 0.0f && sliderPos >= proportion - 0.0001;
			
			g.setColour(juce::Colour(active ? labelBlue : juce::Colours::white));
			g.fillEllipse(juce::Rectangle<float>(pointsRadius * 2.0f, pointsRadius * 2.0f).withCentre(dotCenter));
		}	

		auto fillCircle = [&](float r, juce::Colour color) {
			g.setColour(color);
			g.fillEllipse(juce::Rectangle<float>( r * 2.0f, r * 2.0f).withCentre(center));
		};

		fillCircle(radius * 0.7f, juce::Colour(0xff36352e));
		fillCircle(radius * 0.6f, juce::Colour(0xff959189));
		fillCircle(radius * 0.45f, juce::Colour(0xffbcbcbc));

        juce::Point<float> knobMark(center.x + radius * 0.8 * sinf(angle), (center.y - radius * 0.8 * cosf(angle)));
        g.setColour(juce::Colour(akaiRed));
        g.drawLine({center, knobMark}, 9.0f);
    }
    private:
};
