#include <JuceHeader.h>


using namespace juce;

class mLookAndFeel : public juce::LookAndFeel_V4
{
    public:
        mLookAndFeel() {};
        ~mLookAndFeel() {};


    void drawRotarySlider (Graphics& g, int x, int y, int width, int height, float sliderPos,
                                       const float rotaryStartAngle, const float rotaryEndAngle, Slider& slider)
    {
        auto bounds = Rectangle<int> (x, y, width, height).toFloat().reduced (4);
        auto center = bounds.getCentre();
        auto radius = jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
		
       // g.setColour(juce::Colour(0xff36352e));
       // g.fillEllipse(width*0.1, height*0.1, width*0.8, height*0.8);

		//g.setColour(juce::Colour(0xff959189));
		//g.fillEllipse(width*0.15, height*0.15, width*0.7, height*0.7);

		//g.setColour(juce::Colour(0xffbcbcbc));
		//g.fillEllipse(width*0.22, height*0.22, width*0.55, height*0.55);
        

		const int pointsNum = 11;
		const float pointsRadius = radius * 0.05f;
		const float ringRadius = radius - pointsRadius;

		for(int i = 0; i < pointsNum; i++){
			const float proportion = float(i) / float((pointsNum - 1));
			const float dotAngle = rotaryStartAngle + proportion * (rotaryEndAngle - rotaryStartAngle); 
			const auto dotCenter = center.getPointOnCircumference(ringRadius, dotAngle);
			const bool active = sliderPos > 0.0f && sliderPos >= proportion - 0.0001;
			
			g.setColour(juce::Colour(active ? 0xfff77057 : 0xffbcbcbc));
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
        g.setColour(juce::Colour(0xfff77057));
        g.drawLine({center, knobMark}, 9.0f);
    }
    private:
};
